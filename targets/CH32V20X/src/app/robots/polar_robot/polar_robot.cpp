#include "src/testbench/tb.h"

#include "core/debug/debug.hpp"
#include "core/clock/time.hpp"
#include "core/async/timer.hpp"
#include "core/string/view/string_view.hpp"
#include "core/string/utils/split_iter.hpp"

#include "primitive/unit/unit.hpp"
#include "robots/vendor/zdt/zdt_frame_factory.hpp"

#include "hal/conn/uart/hw_singleton.hpp"
#include "hal/conn/can/hw_singleton.hpp"

#include "middlewares/script/script_primitive.hpp"
#include "middlewares/repl/repl_server.hpp"
#include "middlewares/gcode/gcode.hpp"

#include "middlewares/algebra/vectors/polar.hpp"
#include "middlewares/algebra/vectors/vec2.hpp"

namespace ymd::robots{

class JointMotorActuatorIntf{
public:
    virtual void activate() = 0;
    virtual void deactivate() = 0;
    virtual void set_angle(Angular<iq16> angle) = 0;
    virtual Angular<iq16> last_angle() = 0;
    virtual void trig_homing() = 0;
    virtual void trig_cali() = 0;
    virtual bool is_homing_done() = 0;

    auto make_repl_list(const StringView name){
        return script::make_list(
            name,
            DEF_CALLABLE_MEMFUNC(trig_homing),
            DEF_CALLABLE_MEMFUNC(is_homing_done),
            DEF_CALLABLE_MEMFUNC(deactivate),
            DEF_CALLABLE_MEMFUNC(activate),
            // DEF_CALLABLE_MEMFUNC(set_angle),
            // repl::make_memfunc("trig_homing", this, &std::decay_t<decltype(*this)>::trig_homing)
            DEF_CALLABLE_MEMFUNC(trig_cali)
        );
    }
};


class MockJointMotorActuator final:
    public JointMotorActuatorIntf{
public:
    void activate() {}
    void deactivate() {}
    void set_angle(Angular<iq16> angle) {
        angle = position_;
    }
    void trig_homing() {}
    void trig_cali() {}
    bool is_homing_done() {return true;}
    Angular<iq16> last_angle(){return 0_deg;}
private:
    Angular<iq16> position_ = 0_deg;
};

class ZdtJointMotorActuator final
    :public JointMotorActuatorIntf{
public:

    struct Config{
        zdtmotor::HommingMode homming_mode;
    };

    ZdtJointMotorActuator(
        const Config & cfg, 
        const zdtmotor::ZdtFrameFactory & factory
    ):
        cfg_(cfg),
        factory_(factory){;}

    void activate(){
        const auto flat_packet = factory_.activate(EN);
        write_packet(flat_packet);
    }

    void deactivate(){
        const auto flat_packet = factory_.activate(DISEN);;
        write_packet(flat_packet);
    }

    void set_angle(Angular<iq16> angle){
        last_angle_ = angle;
        const auto flat_packet = factory_.set_angle(
            angle,
            0.47_iq16
        );
        write_packet(flat_packet);
    }

    Angular<iq16> last_angle(){
        return last_angle_ ;
    }

    void trig_homing(){
        homing_begin_ = Some(clock::millis());
        const auto flat_packet = factory_.trig_homming(cfg_.homming_mode);;
        write_packet(flat_packet);
    }

    void trig_cali(){ 
        const auto flat_packet = factory_.trig_cali();;
        write_packet(flat_packet);
    }

    bool is_homing_done(){
        if(homing_begin_.is_none()){
            trip_and_panic("Homing not started");
            return false;
        }

        return (clock::millis() - homing_begin_.unwrap()) > HOMING_TIMEOUT_;
    }

    void write_packet(const zdtmotor::FlatPacket & packet){
        auto && iter = packet.to_canframe_iter();
        while(iter.has_next()){
            hal::can1.try_write(iter.next()).examine();
        }
    };
private:
    static constexpr Milliseconds HOMING_TIMEOUT_ = 5000ms;

    Config cfg_;
    const zdtmotor::ZdtFrameFactory & factory_;

    Angular<iq16> last_angle_;
    Option<Milliseconds> homing_begin_ = None;
    std::atomic<bool> is_homed_ = false;

    template<typename ... Args>
    void trip_and_panic(Args && ... args){
        deactivate();
        DEBUG_PRINTLN(std::forward<Args>(args)...);
    }

    struct HomingStrategy_Timeout{

    };
};
}


#ifdef USART1_PRESENT
using namespace ymd;

constexpr unsigned char NANJING_GCODE_FILE[] = {
    #embed "nanjing.gcode"
};
using namespace ymd::robots;

#define DBG_UART hal::usart2
#define COMM_UART hal::usart1
#define COMM_CAN hal::can1

#define PHY_SEL_CAN 0
#define PHY_SEL_UART 1

// #define PHY_SEL PHY_SEL_UART
#define PHY_SEL PHY_SEL_CAN

//CAN1 TX/PB9 RX/PB8



class PolarRobotActuator{
public:
    struct Config{
        iq16 rho_transform_scale;
        iq16 theta_transform_scale;
        Angular<iq16> center_bias;

        math::Range2<iq16> rho_range;
        math::Range2<iq16> theta_range;
    };

    struct Params{
        Some<JointMotorActuatorIntf *> radius_joint_;
        Some<JointMotorActuatorIntf *> theta_joint_;
    };


    PolarRobotActuator(
        const Config & cfg, 
        const Params & params
    ):
        cfg_(cfg),
        joint_rho_(params.radius_joint_.deref()),
        joint_theta_(params.theta_joint_.deref())
    {;}


    void set_coord(const math::Polar<iq16> p){

        const auto rho_angle = Angular<iq16>::from_turns(
            p.amplitude * cfg_.rho_transform_scale);

        const auto theta_angle = 
            p.phase * cfg_.theta_transform_scale;

        joint_rho_.set_angle(rho_angle - cfg_.center_bias);
        joint_theta_.set_angle(-theta_angle);
    }

    void activate(){
        joint_rho_.activate();
        joint_theta_.activate();
    }

    void deactivate(){
        joint_rho_.deactivate();
        joint_theta_.deactivate();
    }

    void trig_homing(){
        joint_rho_.trig_homing();   
        joint_theta_.trig_homing();
    }

    bool is_homing_done(){
        return joint_rho_.is_homing_done() 
            && joint_theta_.is_homing_done();
    }

    auto make_repl_list(const StringView name){
        return script::make_list(
            name,
            DEF_CALLABLE_MEMFUNC(trig_homing),
            DEF_CALLABLE_MEMFUNC(is_homing_done),
            DEF_CALLABLE_MEMFUNC(deactivate),
            DEF_CALLABLE_MEMFUNC(activate)
            // DEF_CALLABLE_MEMFUNC(set_coord)
        );
    }

private:
    const Config cfg_;
    JointMotorActuatorIntf & joint_rho_;
    JointMotorActuatorIntf & joint_theta_;

    template<typename ... Args>
    void trip_and_panic(Args && ... args){
        deactivate();
        DEBUG_PRINTLN(std::forward<Args>(args)...);
    }

};

struct Cartesian2ContinuousPolarRegulator final {
    struct State {
        math::Vec2<iq16> coord;
        Angular<iq16> angle;  // 累积角度
    };

    math::Polar<iq16> operator()(const math::Vec2<iq16> coord) {
        if (may_last_state_.is_none()) {
            // 第一次调用，初始化状态
            may_last_state_ = Some(State{
                .coord = coord,
                .angle = coord.angle()  // 初始角度
            });
            return math::Polar<iq16>{coord.length(), coord.angle()};
        }

        // 获取上次状态
        const auto last_state = may_last_state_.unwrap();
        
        // 计算角度变化
        const auto delta_theta = last_state.coord.angle_between(coord);
        const auto new_theta = last_state.angle + delta_theta;

        // DEBUG_PRINTLN(last_state.coord, coord, delta_theta);

        // 更新状态
        may_last_state_ = Some(State{
            .coord = coord,
            .angle = new_theta  // 存储累积角度
        });

        return math::Polar<iq16>{coord.length(), new_theta};
    }

private:
    Option<State> may_last_state_ = None;
};


template<typename T>
constexpr math::Vec2<T> vec_step_to(const math::Vec2<T> from, const math::Vec2<T> to, T step){
    math::Vec2<T> delta = to - from;
    T distance = delta.length();
    if (distance <= step) return to;  // 如果步长足够大，直接到达目标
    return from + delta * (step / distance);  // 按比例移动
}



struct [[nodiscard]] StepPointIterator final{
    struct [[nodiscard]] Config final{
        math::Vec2<iq24> initial_coord;
    };

    explicit constexpr StepPointIterator(
        const Config & cfg
    ):
        now_coord_(cfg.initial_coord){;}

    constexpr void set_target_coord(
        const math::Vec2<iq24> target_coord
    ) {
        may_end_coord_ = Some(target_coord);
    }

    [[nodiscard]] constexpr math::Vec2<iq24> next(const iq24 step){
        if(may_end_coord_.is_none()) return now_coord_;
        now_coord_ = vec_step_to(now_coord_, may_end_coord_.unwrap(), step);
        return now_coord_;
    }

    [[nodiscard]] constexpr bool has_next() const noexcept {
        return may_end_coord_.is_some() and 
            (not now_coord_.is_equal_approx(may_end_coord_.unwrap(), 0.001_iq16));
    }
private:
    math::Vec2<iq24> now_coord_ = math::Vec2<iq24>::ZERO;
    Option<math::Vec2<iq24>> may_end_coord_ = None;
};


struct [[nodiscard]] GcodeParseState final{
    static constexpr auto X_LIMIT = 0.2_iq16;
    static constexpr auto Y_LIMIT = 0.2_iq16;

    static constexpr iq16 max_speed = 0.02_iq16;
    iq16 x2_limit;
    unit::Meter<iq16> x = unit::Meter<iq16>(0);
    unit::Meter<iq16> y = unit::Meter<iq16>(0);
    bool is_rapid;

    constexpr void set_x2_limit(const iq16 _speed){
        x2_limit = MIN(_speed / 1000, max_speed);
    }
};

struct [[nodiscard]] PolarRobotCurveGenerator final{
    struct [[nodiscard]] Config final{
        uint32_t fs;
        iq16 x2_limit;
        math::Vec2<iq24> initial_coord = {0,0};
    };

    explicit constexpr PolarRobotCurveGenerator(const Config & cfg):
        fs_(cfg.fs),
        delta_dist_(cfg.x2_limit / cfg.fs),
        step_iter_(StepPointIterator{StepPointIterator::Config{
            .initial_coord = cfg.initial_coord
        }}){;}

    constexpr void add_end_coord(const math::Vec2<iq24> coord){
        step_iter_.set_target_coord(coord.flip_y());
    }

    constexpr void set_move_speed(const iq16 x2_limit){
        delta_dist_ = (static_cast<iq24>(x2_limit) / fs_);
    }

    constexpr bool has_next(){
        return step_iter_.has_next();
    }

    constexpr math::Vec2<iq24> next(){
        coord_ = step_iter_.next(delta_dist_);
        return coord_;
    }

    constexpr math::Vec2<iq24> last_coord() const noexcept {
        return coord_;
    }
private:    
    uint32_t fs_;
    iq24 delta_dist_;
    math::Vec2<iq24> coord_ = math::Vec2<iq24>::ZERO;
    StepPointIterator step_iter_;
};


void polar_robot_main(){

    DBG_UART.init({
        .remap = hal::USART2_REMAP_PA2_PA3,
        .baudrate = hal::NearestFreq(576_KHz),
    });
    DEBUGGER.retarget(&DBG_UART);
    DEBUGGER.build_config()
        .set_eps(4)
        .set_splitter(",")
        .no_brackets(EN)
        .no_fieldname(EN)
        .force_sync(EN)
        .finalize();

    auto & can = COMM_CAN;
    
    #ifndef MOCK_TEST
    #if PHY_SEL == PHY_SEL_UART

    auto & MOTOR1_UART = hal::usart1;
    auto & MOTOR2_UART = hal::usart1;

    MOTOR1_UART.init({921600});

    zdtmotor factory1{{.node_id = {1}}, &MOTOR1_UART};

    if(&MOTOR1_UART != &MOTOR2_UART){
        MOTOR2_UART.init({921600});
    }

    zdtmotor factory2{{.node_id = {2}}, &MOTOR2_UART};


    #else

    can.init({
        .remap = hal::CAN1_REMAP_PA12_PA11,
        .wiring_mode = hal::CanWiringMode::Normal,
        .bit_timming = hal::CanNominalBitTimming(hal::CanBaudrate::_1M)
    });

    can.enable_hw_retransmit(DISEN);

    can.configure_filter(
        0_nth, 
        hal::CanFifoIndex::_0,
        hal::CanFilterConfig::accept_all()
    ).unwrap();

    constexpr auto id1 = zdtmotor::NodeId::from_u8(1);
    constexpr auto id2 = zdtmotor::NodeId::from_u8(2);
    constexpr auto factory1 = zdtmotor::ZdtFrameFactory::with_node_id(id1);
    constexpr auto factory2 = zdtmotor::ZdtFrameFactory::with_node_id(id2);

    #endif

    auto radius_joint_ = ZdtJointMotorActuator{{
        .homming_mode = zdtmotor::HommingMode::LapsCollision
    }, factory2};

    auto theta_joint_ = ZdtJointMotorActuator {{
        .homming_mode = zdtmotor::HommingMode::LapsEndstop
    }, factory1};
    #else
    MockJointMotorActuator radius_joint_ = {};
    MockJointMotorActuator theta_joint_ = {};
    #endif

    PolarRobotActuator actuator_ = {
        {
            .rho_transform_scale = 25_iq16,
            .theta_transform_scale = iq16(9.53 / TAU),
            .center_bias = 0.0_deg,

            .rho_range = {0.0_iq16, 0.4_iq16},
            .theta_range = {-10_iq16, 10_iq16}
        },
        {
            .radius_joint_ = &radius_joint_, 
            .theta_joint_ = &theta_joint_
        }
    };
    Cartesian2ContinuousPolarRegulator regu_;

    static constexpr uint32_t POINT_GEN_FREQ = 500;
    static constexpr auto POINT_GEN_DURATION_MS = 1000ms / POINT_GEN_FREQ;
    static constexpr auto MAX_MOVE_SPEED = 0.002_iq16; // 2cm / s

    static constexpr auto CURVE_GEN_CONFIG = PolarRobotCurveGenerator::Config{
        .fs = POINT_GEN_FREQ,
        .x2_limit = MAX_MOVE_SPEED
    };

    PolarRobotCurveGenerator curve_gen_{CURVE_GEN_CONFIG};

    const auto GCODE_LINES_NANJING = StringView{
        reinterpret_cast<const char *>(std::begin(NANJING_GCODE_FILE)),
        std::size(NANJING_GCODE_FILE)
    };

    [[maybe_unused]] auto fetch_next_gcode_line = [&] -> Option<StringView>{
        static StringSplitIter line_iter{GCODE_LINES_NANJING, '\n'};
        while(line_iter.has_next()){
            const auto next_line = line_iter.next();
            if(next_line.trim().length() == 0)
                continue;
            return Some(next_line); 
        }
        return None;
    };

    [[maybe_unused]] auto dispatch_gcode_line = [&](const StringView str){
        auto line = gcode::GcodeLine(str);

        ASSERT(line.query_mnemonic().examine().to_letter() == 'G', 
            "only G gcode is supported");

        static GcodeParseState state_;

        auto parse_g_command = [&](const gcode::GcodeWord & arg){
            const uint16_t major = static_cast<uint16_t>(arg.value.unsigned_digit());
            switch(major){
            case 0://rapid move
                curve_gen_.set_move_speed(state_.max_speed);
                curve_gen_.add_end_coord({state_.x.count, state_.y.count});
                break;
            case 1://linear move
                curve_gen_.set_move_speed(state_.x2_limit);
                curve_gen_.add_end_coord({state_.x.count, state_.y.count});
                break;
            case 4:
                break;
            case 21://UseMillimetersUnits
                break;
            case 90://Use abs coord
                break;
            default:
                PANIC("not impleted gcode", major);
                break;
            }
        };

        auto parse_arg = [&](const gcode::GcodeWord & arg){
            switch(arg.letter){
            case 'X': 
                state_.x = unit::MilliMeter<iq16>(arg.value.to_numeric<iq16>());
                break;
            case 'Y':
                state_.y = unit::MilliMeter<iq16>(arg.value.to_numeric<iq16>());
                break;
            case 'F':
                state_.set_x2_limit(arg.value.to_numeric<iq16>());
                break;
            case 'G':
                parse_g_command(arg);
                break;
            }
        };


        {
            auto iter = gcode::GcodeWordsIter(str);
            while(iter.has_next()){
                const auto arg = iter.next().examine();
                // DEBUG_PRINTLN(arg);
                parse_arg(arg);
            }
        }
    };

    [[maybe_unused]] auto poll_gcode = [&]{
        const auto may_line_str = fetch_next_gcode_line();
        if(may_line_str.is_none()) return;
        const auto line = may_line_str.unwrap().trim();

        dispatch_gcode_line(line);
    };

    auto list = script::make_list(
        "polar_robot",
        script::make_function("reset", [&]{
            sys::reset();
        }),

        actuator_.make_repl_list("actuator"),
        radius_joint_.make_repl_list("radius_joint"),
        theta_joint_.make_repl_list("theta_joint"),

        script::make_function("pxy", [&](const iq16 x, const iq16 y){
            curve_gen_.add_end_coord({
                CLAMP2(x, 0.14_iq16),
                CLAMP2(y, 0.14_iq16)
            });
        }),

        script::make_function("next", [&](){
            static math::Vec2<iq16> coord = {0.1_iq16, 0};
            coord = coord.forward_90deg();
            actuator_.set_coord(regu_(coord));
        })
    );

    [[maybe_unused]] auto poll_curve_service = [&]{
        if(not curve_gen_.has_next()){
            poll_gcode();
        }
    };


    [[maybe_unused]] auto repl_service = [&](){ 
        
        static repl::ReplServer repl_server = {
            &DBG_UART, &DBG_UART
        };
        repl_server.invoke(list);
    };

    [[maybe_unused]] auto report_service = [&]{

    };

    actuator_.trig_homing();

    while(true){
        poll_curve_service();

        static auto timer = async::RepeatTimer
            ::from_duration(POINT_GEN_DURATION_MS);

        timer.invoke_if([&]{
            const auto coord = curve_gen_.next();

            actuator_.set_coord(regu_(coord));
        });

        repl_service();
        // report_service();

        DEBUG_PRINTLN_IDLE(
            curve_gen_.last_coord(), 
            radius_joint_.last_angle().to_turns(), 
            theta_joint_.last_angle().to_turns()
            // COMM_CAN.available(),
            // COMM_CAN.get_last_fault(),
            // COMM_CAN.get_rx_errcnt(),
            // COMM_CAN.get_rx_errcnt()
        );

        // can_watch_service();

        // const auto clock_time = clock::seconds();
        // const auto [s0,c0] = sincos(clock_time);
        // const auto [s,c] = std::make_tuple(s0, s0);
        // const auto vec = math::Vec2{s,c};
        // DEBUG_PRINTLN(s,c, atan2(s,c), vec_angle_diff<iq16>(vec, vec.rotated(1.6_r*s0)));
        // clock::delay(1ms);
    }
}
#endif
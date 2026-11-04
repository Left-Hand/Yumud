#include "src/testbench/tb.h"

#include "core/debug/debug.hpp"
#include "core/clock/time.hpp"
#include "core/system.hpp"
#include "core/utils/default.hpp"

#include "core/sdk.hpp"

#include "core/string/owned/thrifty_string.hpp"
#include "core/intrinsics/memop.h"
#include "core/mem/arena.hpp"

#include "hal/analog/adc/adc_lld.hpp"
#include "hal/sysmisc/rcc/rcc_lld.hpp"
#include "hal/timer/hw_singleton.hpp"
#include "hal/conn/uart/hw_singleton.hpp"
#include "hal/gpio/pin.hpp"
#include "hal/analog/adc/hw_singleton.hpp"
#include "hal/conn/uart/hw_singleton.hpp"
#include "hal/conn/spi/hw_singleton.hpp"
#include "hal/conn/can/hw_singleton.hpp"
#include "hal/dma/dma.hpp"


#include "drivers/encoder/magnetic/VCE2755/vce2755.hpp"
#include "drivers/gatedrv/drv832x/drv8323h.hpp"

#include "middlewares/repl/repl.hpp"
#include "middlewares/repl/repl_server.hpp"
#include "middlewares/funcsafety/march_c.hpp"
#include "digipw/SVPWM/svpwm3.hpp"



#include "motor_dsp/dsp_lpf.hpp"
#include "motor_dsp/dsp_vec.hpp"
#include "motor_dsp/dsp_fft32.hpp"

#include "mc_config.hpp"

#include "utilities/roundtrip_traj_generator.hpp"
#include "utilities/demo_traj_generator.hpp"
#include "utilities/mc_home_calc.hpp"


using namespace ymd;
using namespace ymd::remnfoc;


#define DBG_UART hal::usart2



#define TIM_INST TIM1
#define ADC_INST ADC1


#define MC_ASSUME(cond_expr, ...) ({\
    const bool cond = bool(cond_expr);\
    [[assume(cond)]];\
});\


static constexpr double AXIOM_BRONZE_TEMPERATURE_FACTOR = 0.00393f;

template<typename T>
__attribute__((optimize("Ofast")))
static constexpr T trim_coil_resistance(const T ohms_25c, const T celsius){
    constexpr uq32 FACTOR = uq32(AXIOM_BRONZE_TEMPERATURE_FACTOR);
    return ohms_25c + FACTOR * T(celsius - 25);
}

__attribute__((optimize("Os")))
__no_inline static void setup_adc(){
    auto * p_inst_ = ADC1;
    ADC_DeInit(p_inst_);

    lld::rcc_enable_periph(lld::RCC_PERIPH_ADC1);
    RCC_ADCCLKConfig(RCC_PCLK2_Div8);	

    const ADC_InitTypeDef ADC_InitStructure = {
        .ADC_Mode = ADC_Mode_Independent,
        .ADC_ScanConvMode = DISABLE,
        .ADC_ContinuousConvMode = DISABLE,
        .ADC_ExternalTrigConv = ADC_ExternalTrigConv_None,
        .ADC_DataAlign = ADC_DataAlign_Right,
        .ADC_NbrOfChannel = 1,
        .ADC_OutputBuffer = ADC_OutputBuffer_Disable,
        .ADC_Pga = ADC_Pga_1,
    };

    ADC_Init((p_inst_), &ADC_InitStructure);

    constexpr auto adc_sampling_conf = lld::AdcSamplingConfig::from_default()
        .set(hal::AdcChannelSelection::CH1, hal::AdcSampleCycles::T13_5)
        .set(hal::AdcChannelSelection::CH4, hal::AdcSampleCycles::T13_5)
        .set(hal::AdcChannelSelection::CH5, hal::AdcSampleCycles::T13_5)
        .set(hal::AdcChannelSelection::TEMP, hal::AdcSampleCycles::T28_5)
        .set(hal::AdcChannelSelection::VREF, hal::AdcSampleCycles::T13_5)
    ;

    constexpr auto adc_injected_seq = lld::AdcInjectedSequence::from_default()
        .add(hal::AdcChannelSelection::VREF)
        .add(hal::AdcChannelSelection::CH1)
        .add(hal::AdcChannelSelection::CH4)
        .add(hal::AdcChannelSelection::CH5)
        // .add(hal::AdcChannelSelection::TEMP)
    ;

    constexpr auto adc_regular_seq = lld::AdcRegularSequence::from_default()
        .add(hal::AdcChannelSelection::VREF)
    ;

    hal::adc::install_pin(hal::AdcChannelSelection::CH1);
    hal::adc::install_pin(hal::AdcChannelSelection::CH4);
    hal::adc::install_pin(hal::AdcChannelSelection::CH5);

    lld::adc_configure_sampling(p_inst_, adc_sampling_conf);
    lld::adc_configure_injected_sequence(p_inst_, adc_injected_seq);
    lld::adc_configure_regular_sequence(p_inst_, adc_regular_seq);

    lld::adc_enable_temp_vref(p_inst_, EN);

    lld::adc_enable_scan(p_inst_, EN);  

    ADC_ExternalTrigConvCmd((p_inst_), ENABLE);
    ADC_ExternalTrigInjectedConvCmd((p_inst_), ENABLE);

    lld::adc_enable_dma(p_inst_, DISEN);
    
    ADC_ClearITPendingBit((p_inst_), ADC_IT_JEOC | ADC_IT_AWD | ADC_IT_EOC);

    lld::adc_enable_auto_inject(p_inst_, DISEN);
    lld::adc_set_injected_trigger(p_inst_, hal::AdcInjectedTrigger::T1CC4);
    lld::adc_cmd(p_inst_, EN);
}


__attribute__((optimize("Os")))
static void setup_timer(){
    auto & timer = hal::timer1;
    timer.init({
        .remap = hal::TIM1_REMAP_A8_A9_A10_A11__A7_B0_B1,
        // .count_freq = hal::NearestFreq(CONF_FOC_FREQ * 2),
        .count_freq = hal::timer::ArrAndPsc{TIMER_ARR_VALUE,1-1},
        // .count_mode = hal::TimerCountMode::CenterAlignedDualTrig,
        // .count_mode = hal::TimerCountMode::CenterAligned,
        .count_mode = hal::TimerCountMode::CenterAlignedDownTrig,
        // .count_mode = hal::TimerCountMode::Up
    })  .unwrap()
        .alter_to_pins({
            hal::TimerChannelSelection::CH1,
            hal::TimerChannelSelection::CH2,
            hal::TimerChannelSelection::CH3,
            hal::TimerChannelSelection::CH4,

            hal::TimerChannelSelection::CH1N,
            hal::TimerChannelSelection::CH2N,
            hal::TimerChannelSelection::CH3N,
        }).unwrap()
        ;

    timer.configure_bdtr(CONF_DEADTIME_NANOS, Default);
    timer.enable_arr_sync(EN);

    timer.oc<1>().init(Default);
    timer.oc<2>().init(Default);
    timer.oc<3>().init(Default);    
    timer.oc<4>().init({
        .oc_mode = hal::TimerOcMode::ActiveAboveCvr,
        .cvr_sync_en = EN,
        .valid_level = HIGH,
        .out_en = EN
    });


    {
        timer.oc<1>().cvr() = TIMER_ARR_VALUE >> 1;
        timer.oc<2>().cvr() = TIMER_ARR_VALUE >> 1;
        timer.oc<3>().cvr() = TIMER_ARR_VALUE >> 1;
        timer.oc<4>().cvr() = TIMER_ARR_VALUE - 8;
    }


    timer.ocn<1>().init(Default);
    timer.ocn<2>().init(Default);
    timer.ocn<3>().init(Default);
}


__attribute__((optimize("Os")))
static void set_drv8323_7level(hal::PinErased pin, const drivers::drv8323::SevenLevel level){
    using namespace drivers::drv8323;
    using Level = SevenLevel;

    switch(level){
        case Level::Gnd:
            pin.mode_outpp();
            pin.set_low();
            break;
        case Level::PullDown18k:
            pin.mode_inpd();
            pin.set_low();
            break;
        case Level::PullDown75k:
            pin.mode_inpd();
            pin.set_low();
            break;
        case Level::HiZ:
            pin.mode_inflt();
            pin.set_low();
            break;
        case Level::PullUp75k:
            pin.mode_inpu();
            pin.set_high();
            break;
        case Level::PullUp18k:
            pin.mode_inpu();
            pin.set_high();
            break;
        case Level::Vdd:
            pin.mode_outpp();
            pin.set_high();
            break;
    }
}

__attribute__((optimize("Os")))
static void set_drv8323_4level(hal::PinErased pin, const drivers::drv8323::FourLevel level){
    using namespace drivers::drv8323;
    using Level = FourLevel;

    switch(level){
        case Level::Gnd:
            pin.mode_outpp();
            pin.set_low();
            break;
        case Level::PullDown47k:
            pin.mode_inpd();
            pin.set_low();
            break;
        case Level::HiZ:
            pin.mode_inflt();
            pin.set_low();
            break;
        case Level::Vdd:
            pin.mode_outpp();
            pin.set_high();
            break;
    }
}

namespace exphal{

template<size_t I>
requires (I < 16)
using PA = hal::PinTag<hal::PortSource('A'), I>;

}


__attribute__((optimize("Os")))
static void setup_drv8323(){
    auto drv8323_en_pin_ = exphal::PA<11>().into();
    auto drv8323_slp_pin_ = hal::PA<12>().into();
    auto drv8323_nfault_pin_ = hal::PA<6>().into();
    drv8323_nfault_pin_.mode_inpu();

    drv8323_en_pin_.mode_outpp();
    drv8323_en_pin_.set_low();
    drv8323_slp_pin_.mode_outpp();
    drv8323_slp_pin_.set_low();

    auto drv8323_pwmmode_pin_      = hal::PB<4>().into();
    auto drv8323_vds_pin_       = hal::PB<3>().into();
    auto drv8323_idrive_pin_    = hal::PB<5>().into();
    auto drv8323_gain_pin_      = hal::PA<15>().into();


    using namespace drivers;


    set_drv8323_4level(drv8323_pwmmode_pin_.erase(), drv8323::PWMMODE_6X_LVL);
    set_drv8323_7level(drv8323_idrive_pin_.erase(), drv8323::IDRIVE_MAXIUM_LVL);
    set_drv8323_4level(drv8323_gain_pin_.erase(), drv8323::AMPLIFIER_GAIN_40X_LVL);
    set_drv8323_7level(drv8323_vds_pin_.erase(), drv8323::VDS_OCP_60mV_LVL);
}


__attribute__((optimize("Ofast")))
static void set_uvw_dutycycle(UvwCoord<iq16> dutycycle){
    auto * inst = TIM_INST;
    
    const uint16_t half_arr = TIMER_ARR_VALUE >> 1;
    
    auto convert = [&](const iq16 channel_dutycycle) -> uint16_t{
        return uint16_t(int32_t((channel_dutycycle.to_bits() * TIMER_ARR_VALUE) >> 16) + half_arr);
    };

    
    inst->CH1CVR = convert(dutycycle.template get<0>());
    inst->CH2CVR = convert(dutycycle.template get<1>());
    inst->CH3CVR = convert(dutycycle.template get<2>());
};

static std::array<int32_t, 3> adc_get_uvw_bvalue(){
    auto * inst = ADC_INST;
    const auto values = lld::adc_get_injected_conversion_values(inst);
    return {values[1], values[2], values[3]};
};

static void adc_launch_currsense_conversion(){
    //adc has been launched by timer, do nothing
}



static bool adc_is_currsense_converstion_complete(){
    static constexpr uint32_t JEOC_FLAG_MASK = 1u << 2;
    if(ADC_INST->STATR & JEOC_FLAG_MASK){
        ADC_INST->STATR = ADC_INST->STATR & (~JEOC_FLAG_MASK);
        return true;
    }
    return false;
};



static void stop_pwm(){
    TIM_INST->CTLR1 &= (uint16_t)(~((uint16_t)TIM_CEN));
    TIM_INST->BDTR &= (uint16_t)(~((uint16_t)TIM_MOE));
};

static void start_pwm(){
    TIM_INST->CTLR1 |= (uint16_t)TIM_CEN;
    TIM_INST->BDTR |= (uint16_t)TIM_MOE;
};




using Ltd2o = dsp::adrc::LinearTrackingDifferentiator<iq16, 2>;

struct alignas(4) [[nodiscard]] AllIdentification final{
    std::array<EncoderClibrateEps, ENCODER_SIDESHAFT_EPS_TABLE_CAPACITY> encoder_eps_table;
    uq32 encoder_initial_abs_position32_raw;
    uq32 encoder_initial_abs_position32;
    iiq32 home_relinit_position64;

    std::array<int32_t, 3> uvw_bvalue_offset;

    constexpr void fill_zero(){
        #pragma GCC diagnostic push
        #pragma GCC diagnostic ignored "-Wclass-memaccess"
        memset(this, 0, sizeof(*this));
        #pragma GCC diagnostic pop
    }
};



static constexpr size_t CONF_SIDESHAFT_CALIBRATE_OVERSAMPLES = 16;
static constexpr size_t CONF_SIDESHAFT_CALIBRATE_STEPS_PER_ITEM = 256 * 2;
static constexpr size_t CONF_SIDESHAFT_CALIBRATE_STEPS_PER_SAMPLE = 
    CONF_SIDESHAFT_CALIBRATE_STEPS_PER_ITEM / CONF_SIDESHAFT_CALIBRATE_OVERSAMPLES;
static constexpr size_t CONF_CALIBRATE_REVS_PER_DIRECTION = 2;


struct alignas(4) [[nodiscard]] AllConf final{
    uint32_t fs;
    uint32_t pole_pairs;
    iiq32 x1_hardlimit_min_relhome;
    iiq32 x1_hardlimit_max_relhome;
    iq20 resistor_ohm;
    iq20 inductor_mh;
    uint32_t hcutoff_ltd_r;

    iq20 calibrate_curr_limit;

    alignas(4) HomeMethod home_method;
    uq32 home_abs_offset;


    constexpr void fill_zero(){
        #pragma GCC diagnostic push
        #pragma GCC diagnostic ignored "-Wclass-memaccess"
        memset(this, 0, sizeof(*this));
        #pragma GCC diagnostic pop
    }
};

static constexpr void init_default_conf(AllConf & conf){
    static constexpr size_t POLE_PAIRS = MotorProfile::POLE_PAIRS;
    static constexpr size_t HIGHCUTOFF_ENCODER_LTD2O_R = 900;

    static constexpr auto PRV_DEFAULT_CONF = AllConf{
        .fs = CONF_FOC_FREQ,
        .pole_pairs = POLE_PAIRS,
        .x1_hardlimit_min_relhome = CONF_CONSTRAIN_MIN_RELHOME_POSITION,
        .x1_hardlimit_max_relhome = CONF_CONSTRAIN_MAX_RELHOME_POSITION,
        .resistor_ohm = PHASE_RESISTOR_OHM,
        .inductor_mh = PHASE_INDUCTOR_MH,
        .hcutoff_ltd_r = HIGHCUTOFF_ENCODER_LTD2O_R,
        .calibrate_curr_limit = 2,
        .home_method = HomeMethod::Nearest,
        .home_abs_offset = 0.8_uq32
    };

    conf = PRV_DEFAULT_CONF;
}

static constexpr auto DEFAULT_CONF = [] -> AllConf{
    AllConf conf;
    init_default_conf(conf);
    return conf;
}();

struct alignas(4) [[nodiscard]] AllPerformer final{
    uint32_t fs;
    uq32 ts;

    uint32_t pole_pairs;
    uint32_t pole_pairs_6x;
    uq32 inv_pole_pairs;

    dsp::PiCofficients current_pi_coeffs;
    Ltd2o highcutoff_encoder_lto2o;
    dsp::adrc::FhanPrecomputed<iq16> curve_nltd_fhan;

    motioner::RoundtripTrajGenerator roundtrip_calc;
    size_t sideshaft_calibrate_steps_per_rev;
    uq32 calibrate_steps2turns_factor;
    iq20 calibrate_curr_limit;

    constexpr void fill_zero(){
        #pragma GCC diagnostic push
        #pragma GCC diagnostic ignored "-Wclass-memaccess"
        memset(this, 0, sizeof(*this));
        #pragma GCC diagnostic pop
    }
};


static constexpr void init_performer_from_conf(AllPerformer & perfomer, const AllConf & conf){


}

static constexpr void init_default_performer(AllPerformer & perfomer){
    static constexpr size_t POLE_PAIRS = MotorProfile::POLE_PAIRS;
    static constexpr size_t POLE_PAIRS_6X = POLE_PAIRS * 6;
    static constexpr uq32 INV_POLE_PAIRS = calc_uq32_rcp(POLE_PAIRS); 

    {
        perfomer.fs = CONF_FOC_FREQ;
        perfomer.ts = TSAMPLE;
    }

    {
        perfomer.pole_pairs = POLE_PAIRS;
        perfomer.pole_pairs_6x = POLE_PAIRS_6X;
        perfomer.inv_pole_pairs = INV_POLE_PAIRS;
    }

    {

        static constexpr auto CURRENT_REGULATOR_CFG = dsp::LrSeriesCurrentRegulatorConfig{
            .fs = CONF_FOC_FREQ,
            .fc = PREFERD_CURRENT_CUTOFF_FREQ,
            .phase_inductor_mh = PHASE_INDUCTOR_MH,
            .phase_resistor_ohm = PHASE_RESISTOR_OHM,
        };

        static constexpr auto PI_CONTROLLER_COEFFS = CURRENT_REGULATOR_CFG.try_into_precomputed().unwrap();
        perfomer.current_pi_coeffs = PI_CONTROLLER_COEFFS;
    }



    static constexpr size_t HIGHCUTOFF_ENCODER_LTD2O_R = 900;
    [[maybe_unused]] static constexpr auto HIGHCUTOFF_ENCODER_LTD2O = Ltd2o::try_from({
        .fs = CONF_FOC_FREQ, 
        .r = HIGHCUTOFF_ENCODER_LTD2O_R
    }).unwrap();

    perfomer.highcutoff_encoder_lto2o = HIGHCUTOFF_ENCODER_LTD2O;


    [[maybe_unused]] static constexpr auto CURVE_NLTD_FHAN = dsp::adrc::FhanPrecomputed<iq16>::from({
        .r = CURVE_X3_LIMIT,
        .h = 0.003_iq16,
    });

    perfomer.curve_nltd_fhan = CURVE_NLTD_FHAN;


    {

        static_assert(POLE_PAIRS * 6 < ENCODER_SIDESHAFT_EPS_TABLE_CAPACITY);

        static constexpr size_t SIDESHAFT_CALIBRATE_STEPS_PER_REV = (CONF_SIDESHAFT_CALIBRATE_STEPS_PER_ITEM * POLE_PAIRS_6X);
        
        static constexpr auto RBTRIP_PARAMS = motioner::RoundtripParaments{
            .fs = CONF_FOC_FREQ,
            // .revs_per_direction = 2, 
            .cruising_ticks = 2 * SIDESHAFT_CALIBRATE_STEPS_PER_REV,
            .ticks_per_rev = SIDESHAFT_CALIBRATE_STEPS_PER_REV,
            .x1_initial = iiq32(-0.25), 
        };

        static constexpr auto ROUNDTRIP_CALC = motioner::RoundtripTrajGenerator::from(RBTRIP_PARAMS);
        perfomer.roundtrip_calc = ROUNDTRIP_CALC;
        perfomer.sideshaft_calibrate_steps_per_rev =SIDESHAFT_CALIBRATE_STEPS_PER_REV;

        constexpr uq32 FACTOR = uq32::from_rcp(SIDESHAFT_CALIBRATE_STEPS_PER_REV);
        perfomer.calibrate_steps2turns_factor = FACTOR;
        perfomer.calibrate_curr_limit = 2;
    }
}








[[maybe_unused]] __no_inline 
static void process_current_uvwcalc(
    AllStateVar & state, 
    const AllPerformer & perfomer, 
    const AllIdentification & i12n,
    FeatureSwitches fn_switches, 
    std::array<int32_t, 3U> uvw_bvalue
){
    
    state.uvw_curr_raw = UvwCoord<iq20>{
        .u = CURRENT_AMPS_PER_ADC_LSB *
            (int32_t(uvw_bvalue[0]) - int32_t(i12n.uvw_bvalue_offset[0])),
        .v = CURRENT_AMPS_PER_ADC_LSB *
            (int32_t(uvw_bvalue[1]) - int32_t(i12n.uvw_bvalue_offset[1])),
        .w = CURRENT_AMPS_PER_ADC_LSB *
            (int32_t(uvw_bvalue[2]) - int32_t(i12n.uvw_bvalue_offset[2])),
    };

    state.uvw_curr_fastlp[0] = lpf_1000hz(state.uvw_curr_fastlp[0], state.uvw_curr_raw[0]);
    state.uvw_curr_fastlp[1] = lpf_1000hz(state.uvw_curr_fastlp[1], state.uvw_curr_raw[1]);
    state.uvw_curr_fastlp[2] = lpf_1000hz(state.uvw_curr_fastlp[2], state.uvw_curr_raw[2]);


    state.prev_alphabeta_curr_raw = state.alphabeta_curr_raw;
    state.alphabeta_curr_raw = AlphaBetaCoord<iq20>::from_uvw(state.uvw_curr_raw);
    //#endregion
};





[[maybe_unused]] __no_inline 
static void process_encoder_pll(
    AllStateVar & state, 
    AllPerformer & perfomer,
    const FeatureSwitches fn_switches, 
    iiq32 x1
){
    #if 1
    {
        constexpr size_t pll_fc = 40;
        constexpr size_t zeta = 2;
        constexpr size_t kp = size_t(zeta * 2 * pll_fc);
        constexpr size_t ki = pll_fc * pll_fc;
        const uq32 kidt = perfomer.ts * ki;
        const uq16 kpdt = uq16::from_bits(uint64_t(perfomer.ts.to_bits()) * kp >> 16) ;

        auto & pll_state = state.encoder_pll_state;

        const iq20 e1 = mc_math::sub_clamp2_downcast_iq20_roundlsb(x1, pll_state.x1, X1_DIFF_LIMIT);
        pll_state.x2_integral = mc_math::clamp2(pll_state.x2_integral + e1 * kidt, X2_DIFF_LIMIT);

        pll_state.x2 = pll_state.x2_integral + e1 * kpdt;
        const auto delta_x1 = mc_math::make_iiq32(pll_state.x2_integral * perfomer.ts) + mc_math::make_iiq32(e1) * kpdt;
        pll_state.x1 = pll_state.x1 + delta_x1; 
    }
    #endif
}


[[maybe_unused]] __no_inline 
static void process_feedback_position_ltd(
    AllStateVar & state, 
    AllPerformer & perfomer,
    const FeatureSwitches fn_switches, 
    iiq32 x1
){
    #if 1
    {
        auto & state_2o = state.relinit_ltd_state;

        auto & x1_now = state_2o.x1;
        auto & x2_now = state_2o.x2;
        

        const iq20 e1 = mc_math::sub_clamp2_downcast_iq20_roundlsb(x1, x1_now, X1_DIFF_LIMIT);

        const iq20 e2 = - x2_now;


        x1_now = x1_now + static_cast<iiq32>(extended_mul(x2_now, perfomer.ts));
        x2_now = x2_now + mc_math::roundlsb_downcast<20>(
            extended_mul(iq20(2 * e2), perfomer.highcutoff_encoder_lto2o.r_dt) 
            + extended_mul(iq20(e1), perfomer.highcutoff_encoder_lto2o.r2_dt));
    }
    #endif
}




[[maybe_unused]] 
static void process_traj_presmooth(
    AllStateVar & state, 
    AllPerformer & perfomer,
    FeatureSwitches fn_switches,
    const iiq32 traj_x1,
    const iq20 traj_x2,
    [[maybe_unused]] const iq16 traj_x3
){
    const auto traj_smooth_method = fn_switches.traj_smooth_method;
    const bool traj_frontend_smooth_en = (traj_smooth_method != TrajSmoothMethod::Disabled);
    
    if(traj_frontend_smooth_en){
        //启用此项 为轨迹规划器提供准确的前馈速度 使得规划输出与原始位置信号几乎零迟滞

        const bool use_traj_x2 = (traj_smooth_method == TrajSmoothMethod::UseX1AndX2);

        auto & now_state = state.presmooth_traj_state;

        const auto x1_now = now_state.x1;
        const auto x2_now = now_state.x2;

        auto ref_x1 = traj_x1;
        auto ref_x2 = (use_traj_x2 ? traj_x2 : iq20(0));

        // const iq20 e1 = mc_math::sub_clamp2_downcast_iq20_roundlsb(ref_x1, x1_now, X1_DIFF_LIMIT);
        const iq20 e1 = mc_math::sub_clamp2_downcast_iq20_roundlsb(ref_x1, x1_now, X1_DIFF_LIMIT);
        const iq20 e2 = mc_math::clamp2(ref_x2 - x2_now, X2_DIFF_LIMIT);

        const auto x1_next = x1_now + static_cast<iiq32>(extended_mul(x2_now, perfomer.ts));
        auto x2_next = x2_now + mc_math::roundlsb_downcast<20>(
            extended_mul(iq20(2 * e2), perfomer.highcutoff_encoder_lto2o.r_dt) 
            + extended_mul(iq20(e1), perfomer.highcutoff_encoder_lto2o.r2_dt));

        x2_next = mc_math::clamp2(x2_next, CURVE_X2_LIMIT * 3);

        now_state.x1 = x1_next;
        now_state.x2 = x2_next;
    }else{
        state.presmooth_traj_state.x1 = traj_x1;
        //无前馈速度
        state.presmooth_traj_state.x2 = 0;
    }
}


[[maybe_unused]]
static void process_traj_shape(
    AllStateVar & state, 
    AllPerformer & perfomer,
    FeatureSwitches fn_switches,
    const iiq32 hp_traj_x1,
    const iq20 hp_traj_x2,
    [[maybe_unused]] const iq16 hp_traj_x3
){
    const auto traj_smooth_method = fn_switches.traj_smooth_method;
    //基于fhan的梯形速度规划
    auto & curve_state = state.curve_state;

    const bool do_comp_traj_x1 = traj_smooth_method == TrajSmoothMethod::UseX1AndZero;

    //使用终值定理得到无静差时补偿量为x2 * 2/r
    const auto x1_traj_comp = do_comp_traj_x1 ? iq20(hp_traj_x2 * perfomer.highcutoff_encoder_lto2o.two_inv_r) : iq20(0);

    iiq32 x1_traj = hp_traj_x1 + mc_math::make_iiq32(x1_traj_comp);
    auto x2_traj = hp_traj_x2;

    //考虑到限位区进行目标调整 如果误差距离小于制动距离则接管替换目标为前瞻刹停位
    {
        static constexpr uq32 INV_TWO_X3_LIMIT = uq32(1.0 / (2 * CONF_CURVE_X3_LIMIT_F));


        //按照理想来说应该不用乘一个系数 而是直接x=v^2/2a计算预停距离 
        // 但是不知道为什么要乘个倍数才能无过冲，也不知道这个系数是否普适
        // 交给日后确认吧
        static constexpr uq32 FACTOR = INV_TWO_X3_LIMIT * 3;

        //多缓冲点 避免快接近的时候又继续加速造成的速度波动和微弱过冲
        static constexpr iiq32 ADDITIONAL_BUFFERING = iiq32(0.01f);

        const auto lookahead_x1_delta = mc_math::square_to_iiq32_lossy(x2_traj) * 
            uuq32::from_bits(FACTOR.to_bits());

        if(x2_traj > 0){
            const auto x1_brake = x1_traj + lookahead_x1_delta + ADDITIONAL_BUFFERING;
            if(x1_brake > state.x1_hardlimit_max_relinit){
                x1_traj = state.x1_hardlimit_max_relinit;
                x2_traj = 0;
            }
        }else{
            const auto x1_brake = x1_traj - lookahead_x1_delta - ADDITIONAL_BUFFERING;
            if(x1_brake < state.x1_hardlimit_min_relinit){
                x1_traj = state.x1_hardlimit_min_relinit;
                x2_traj = 0;
            }
        }

    }


    auto e1 = mc_math::sub_clamp2_downcast_iq20_roundlsb(x1_traj, curve_state.x1, X1_DIFF_LIMIT);

    const bool auto_curve_retrack_en = fn_switches.auto_curve_retrack_en;
    const bool do_curve_retrack_when_needed = auto_curve_retrack_en;
    static constexpr auto RETRACK_E1_THRESHOLD = iiq32(0.1);
    static constexpr auto RETRACK_LEAD_X1 = iiq32(0.02);

    if(do_curve_retrack_when_needed){
        const auto x1_encoder = state.relinit_ltd_state.x1;
        if(math::abs(curve_state.x1 - x1_encoder) > RETRACK_E1_THRESHOLD){
            const iiq32 x1_curve_retrack = mc_math::step_to(x1_encoder, x1_traj, RETRACK_LEAD_X1);
            const auto x2_curve_retrack = state.relinit_ltd_state.x2;

            curve_state.x1 = x1_curve_retrack;
            curve_state.x2 = x2_curve_retrack;
            state.retrack_count++;
            e1 = mc_math::sub_clamp2_downcast_iq20_roundlsb(x1_traj, x1_curve_retrack, 100);
        }
    }
    
    const iq20 e2 = mc_math::clamp2(x2_traj - curve_state.x2, X2_DIFF_LIMIT);

    const auto u = perfomer.curve_nltd_fhan({iq16(e1), iq16(e2)});

    const auto next_x1 = curve_state.x1 + iiq32(extended_mul(curve_state.x2, TSAMPLE));
    const auto next_x2 = mc_math::clamp2(curve_state.x2 + iq20(u) * TSAMPLE, CURVE_X2_LIMIT);

    const auto delta_x2 = next_x2 - curve_state.x2;

    curve_state.x1 = next_x1;
    curve_state.x2 = next_x2;
    // curve_state.x3 = math::closer_to_zero(iq16(u), lpf_2000hz(curve_state.x3, iq16(delta_x2) * CONF_FOC_FREQ));
    curve_state.x3 = iq16(delta_x2) * CONF_FOC_FREQ;
    curve_state.u = u;
}


[[maybe_unused]] __no_inline 
static void process_mechanical_loop(
    AllStateVar & state, 
    FeatureSwitches fn_switches,
    const iiq32 curve_x1_relinit,
    const iq20 curve_x2,
    const iq16 curve_x3
){
    //#region 力矩转电流

    auto now_x2 = state.relinit_ltd_state.x2;
    if(math::abs(now_x2) < 0.03_iq20) now_x2 = 0;
    const auto now_x1 = state.relinit_ltd_state.x1;

    constexpr auto torque_curr_step_limit = TORQUE_CURR_STEP_LIMIT;
    constexpr auto torque_curr_limit = TORQUE_CURR_LIMIT;

    const auto loop_wiring = fn_switches.loop_wiring;

    const iq20 ka = 0.0006_iq20;
    const auto x3comp_torque_curr = ka * curve_x3 * fn_switches.interia_forwardfeedback_en;

    const iq20 kf = 0.01_iq20;
    const auto x2comp_torque_curr = kf * curve_x2 * fn_switches.damping_forwardfeedback_en;

    state.torque_curr_x3comp = x3comp_torque_curr;
    state.torque_curr_x2comp = x2comp_torque_curr;

    switch(loop_wiring){
        case LoopWiring::SeriesPi:{
            #if 1
            //GIM4310
            const iq20 kpp_normal = 44;
            const iq20 kpp_big = 20;
            const iq20 kpp = fn_switches.override_big_position_kp ? kpp_big : kpp_normal;
            // const iq20 kp = 1.2_iq20;
            constexpr iq20 kp = 0.6_iq20;
            constexpr iq20 ki = 6.66_iq20;
            // constexpr iq20 ki = 6.66_iq20;
            #else
            //Jc4310
            const iq20 kpp_normal = 30;
            const iq20 kpp_big = 30;
            const iq20 kpp = fn_switches.override_big_position_kp ? kpp_big : kpp_normal;
            // const iq20 kp = 1.2_iq20;
            constexpr iq20 kp = 0.57_iq20;
            constexpr iq20 ki = 14.66_iq20;
            #endif
            constexpr auto ki_discrete = ki / CONF_FOC_FREQ;

            const iq20 ref_x2 = iq20(mc_math::mul_roundlsb_clamp2(fixed_downcast<20>(curve_x1_relinit - now_x1), kpp, X2_DIFF_LIMIT));

            state.mechanical_pi_ref_x2 = ref_x2;
            const iq20 e2 = mc_math::clamp2((ref_x2 + curve_x2) - now_x2, X2_DIFF_LIMIT);
            state.mechanical_pi_e2 = e2;

            auto desired_torque_curr_cmd = state.torque_curr_integral 
                + mc_math::mul_roundlsb(kp, e2)
                + x2comp_torque_curr
                + x3comp_torque_curr
            ;

            desired_torque_curr_cmd = mc_math::clamp2(desired_torque_curr_cmd, torque_curr_limit);
            desired_torque_curr_cmd = (3 * state.torque_curr_cmd + desired_torque_curr_cmd) >> 2;
            state.torque_curr_cmd = mc_math::step_to(state.torque_curr_cmd, desired_torque_curr_cmd, torque_curr_step_limit);

            auto torque_curr_integral_delta = 
                e2 * ki_discrete
                + (state.torque_curr_cmd - desired_torque_curr_cmd)
            ;
            auto torque_curr_integral = state.torque_curr_integral + mc_math::clamp2(
                torque_curr_integral_delta,
                torque_curr_step_limit
            );

            state.torque_curr_integral = mc_math::clamp2(torque_curr_integral, torque_curr_limit);
            break;
        }

        case LoopWiring::Mit:{
            const iq20 kp = 12.7_iq16;
            const iq20 kd = 0.26_iq16;

            const iq20 e1 = mc_math::sub_clamp2_downcast_iq20_roundlsb(curve_x1_relinit, now_x1, X1_DIFF_LIMIT);
            const iq20 e2 = iq20(mc_math::clamp2(curve_x2 - now_x2, X2_DIFF_LIMIT));
            
            iq20 torque_curr_cmd = (kp * e1) + (kd * e2)
                + x2comp_torque_curr
                + x3comp_torque_curr
            ;
            torque_curr_cmd = mc_math::clamp2(torque_curr_cmd, torque_curr_limit);

            state.torque_curr_integral = 0;
            state.torque_curr_cmd = mc_math::step_to(state.torque_curr_cmd, torque_curr_cmd, torque_curr_step_limit);
            break;
        }
    }

    state.torque_curr_veryslowlp = lpf_10hz(state.torque_curr_veryslowlp, state.torque_curr_cmd);
};




[[maybe_unused]] __no_inline static void process_disturb_ob_loop(AllStateVar & state, const FeatureSwitches fn_switches){

};




[[maybe_unused]] __no_inline static 
void process_deadcomp_generate(
    AllStateVar & state, 
    const FeatureSwitches fn_switches
){
    // const bool deadtime_comp_en = true;
    const bool deadtime_comp_en = fn_switches.deadtime_compensate_en;

    if(deadtime_comp_en){
        // https://www.zhihu.com/question/270446098/answer/3215795384
        // 《SVPWM逆变器死区补偿的研究与实现》 魏凯

        const auto uvw_curr_fastlp = state.uvw_curr_fastlp;
        [[maybe_unused]] const auto weak_flip_threshold = CURRENT_AMPS_PER_ADC_LSB * 3;
        [[maybe_unused]] const auto strong_flip_threshold = CURRENT_AMPS_PER_ADC_LSB * 6;
        static constexpr auto DEADTIME_COMP_DUTYCYCLE = iq16(
            (CONF_DEADTIME_NANOS.count() * CONF_FOC_FREQ * 1e-9)
        );

        // [[maybe_unused]] static constexpr auto f = (float)DEADTIME_COMP_DUTYCYCLE;

        [[maybe_unused]] static constexpr auto ONE_BY_3 = uq32(1.0 / 3.0);
        [[maybe_unused]] static constexpr auto TWO_BY_3 = uq32(2.0 / 3.0);
        [[maybe_unused]] static constexpr auto ONE_BY_SQRT3 = uq32(1.0 / 1.73205080757);


        UvwCoord<iq16> uvw_dutycycle_deadcomp;
        [[maybe_unused]] auto & state_sign = state.deadcomp_state.uvw_sign;
        [[maybe_unused]] auto & state_strong = state.deadcomp_state.uvw_strong;
        [[maybe_unused]] auto prev_sign = state.deadcomp_state.uvw_sign;
        [[maybe_unused]] auto prev_strong = state.deadcomp_state.uvw_strong;
        
        #if 0

        #define REDETECT_PHASE(idx)\
        if(prev_strong[idx]){\
            if(prev_sign[idx] >= 0){\
                if(uvw_curr_fastlp[idx] < strong_flip_threshold){\
                    state_sign[idx] = -1;\
                    state_strong[idx] = false;\
                }\
            }else{\
                if(uvw_curr_fastlp[idx] > -strong_flip_threshold){\
                    state_sign[idx] = 1;\
                    state_strong[idx] = false;\
                }\
            }\
        }else{\
            if(prev_sign[idx] >= 0){\
                if(uvw_curr_fastlp[idx] < -weak_flip_threshold){\
                    state_sign[idx] = -1;\
                    state_strong[idx] = true;\
                }\
            }else{\
                if(uvw_curr_fastlp[idx] > weak_flip_threshold){\
                    state_sign[idx] = 1;\
                    state_strong[idx] = true;\
                }\
            }\
        }
        #else

        #define REDETECT_PHASE(idx)\
        state_sign[idx] = uvw_curr_fastlp[idx] > 0 ? 1 : -1;

        #endif


        REDETECT_PHASE(0)
        REDETECT_PHASE(1)
        REDETECT_PHASE(2)
        // uvw_dutycycle_deadcomp[0] = (prev_sign[1] + prev_sign[2]) * DEADTIME_COMP_DUTYCYCLE;
        // uvw_dutycycle_deadcomp[1] = (prev_sign[2] + prev_sign[0]) * DEADTIME_COMP_DUTYCYCLE;
        // uvw_dutycycle_deadcomp[2] = (prev_sign[0] + prev_sign[1]) * DEADTIME_COMP_DUTYCYCLE;

        uvw_dutycycle_deadcomp[0] = (prev_sign[0]) * (DEADTIME_COMP_DUTYCYCLE * TWO_BY_3);
        uvw_dutycycle_deadcomp[1] = (prev_sign[1]) * (DEADTIME_COMP_DUTYCYCLE * TWO_BY_3);
        uvw_dutycycle_deadcomp[2] = (prev_sign[2]) * (DEADTIME_COMP_DUTYCYCLE * TWO_BY_3);

        state.uvw_dutycycle_deadcomp = uvw_dutycycle_deadcomp;
        state.uvw_dutycycle_genout += uvw_dutycycle_deadcomp;
    }
}


static DqCoord<iq20> torque_curr_to_dq_curr(
    AllStateVar & state, 
    const FeatureSwitches fn_switches, 
    iq20 tc_ref
){

    {

        iq20 d_curr_ref = 0;
        iq20 q_curr_ref = tc_ref;
        


        const bool do_mtpa = fn_switches.mtpa_en;
        const bool do_fw = fn_switches.mtpv_en;


        constexpr auto ld_lq_diff = Q_AXIS_INDUCTOR_MH - D_AXIS_INDUCTOR_MH;

        constexpr auto lambda = 1000 * FLUX_LINKAGE;
        // constexpr auto ld_lq_diff_by_lambda = ld_lq_diff / lambda;

        if(do_mtpa){
            #if 0
            // \frac{\left(l-\sqrt{l^{2}+8\cdot\left(d\right)^{2}x^{2}}\right)}{4d}
            constexpr auto inv_4_ld_lq_diff = 1 / (4 * ld_lq_diff);
            constexpr auto ld_lq_diff_x2sqr2 = ld_lq_diff * iq20(2.828);

            const auto d_curr_set_tmp = (lambda - math::mag(lambda, ld_lq_diff_x2sqr2 * (tc_ref))) * inv_4_ld_lq_diff;

			const auto q_curr_set_tmp = [&] -> iq20{
                // if(math::abs(d_curr_set_tmp) > math::abs(tc_ref)) return 0;
                iq20 abs_iq = math::heightleg(tc_ref, d_curr_set_tmp);
                return (tc_ref < 0) ? -abs_iq : abs_iq;
            }();

            #else
            //use taylor
            // -\frac{d}{l}x^{2}
            // x-\frac{d^{2}}{2l^{2}}x^{3}
            constexpr auto taylor_d_curr_coeff = -ld_lq_diff / lambda;
            constexpr auto taylor_iq_coeff = 2 * math::square(ld_lq_diff / lambda);

            const auto approx_tc_ref = iq12(tc_ref);
            const auto approx_tc_ref_2 = math::square(approx_tc_ref);
            const auto approx_tc_ref_3 = approx_tc_ref_2 * (approx_tc_ref);

            d_curr_ref = taylor_d_curr_coeff * approx_tc_ref_2 ;
            q_curr_ref = tc_ref - iq20(taylor_iq_coeff * (approx_tc_ref_3));
            #endif

            state.mtpa_d_curr = d_curr_ref;
            state.mtpa_q_curr = q_curr_ref;
            
        }

        //TODO mtpv
        if(do_fw){
        }

        return {d_curr_ref, q_curr_ref};
    }
}



__no_inline static 
void process_current_loop(
    AllStateVar & state, 
    AllPerformer & perfomer,
    const FeatureSwitches fn_switches, 
    Angular<uq32> elec_angle,
    iq16 elec_speed,
    DqCoord<iq20> dq_curr_ref
){

    const auto elec_omega_rads = elec_speed * iq16(TAU);

    const auto elec_sincos = SinCosIq31::from_angle(elec_angle);

    //#endregion

    {
        const auto dq_curr_raw = state.alphabeta_curr_raw.inv_rotate(elec_sincos);
        state.dq_curr_fastlp[0] = lpf_2000hz(state.dq_curr_fastlp[0], dq_curr_raw[0]);
        state.dq_curr_fastlp[1] = lpf_2000hz(state.dq_curr_fastlp[1], dq_curr_raw[1]);
        state.dq_curr_raw = dq_curr_raw;
    }

    state.dq_curr_ref = dq_curr_ref;

    state.alphabeta_curr_ref = state.dq_curr_ref.rotate(elec_sincos);
    state.uvw_curr_ref = state.alphabeta_curr_ref.to_uvw();

    // state.backcalc_torque_curr = q_curr_ref * (1 + ld_lq_diff_by_lambda * d_curr_ref);

    {
        iq20 d_volt_decouple = 0;
        iq20 q_volt_decouple = 0;

        const bool is_speed_stable = true;
        const auto omega_rads = elec_omega_rads * is_speed_stable;
        
        const auto phase_ind = PHASE_INDUCTOR_MH * uq32(0.001);
        
        
        const bool cross_decoupling_enabled = fn_switches.cross_decoupling_en;

        if(cross_decoupling_enabled){
            d_volt_decouple -= phase_ind * state.dq_curr_raw.q * omega_rads;
            q_volt_decouple += phase_ind * state.dq_curr_raw.d * omega_rads;
        }

        const bool bemf_decoupling_enabled = fn_switches.bemf_decoupling_en;

        if(bemf_decoupling_enabled){
            q_volt_decouple += FLUX_LINKAGE * omega_rads;
        }

        state.dq_volt_decouple.d = d_volt_decouple;
        state.dq_volt_decouple.q = q_volt_decouple;
    }



    {//pi
        const iq20 kp = perfomer.current_pi_coeffs.kp;
        const iq20 ki_discrete = perfomer.current_pi_coeffs.ki_discrete;

        auto dq_volt_ff = 
            state.dq_volt_decouple
            // +
        ;

        if(fn_switches.current_harmonic_suppression_en){
            dq_volt_ff.d += state.harmonic_suppression_state.delta_vd6_in;
            dq_volt_ff.q += state.harmonic_suppression_state.delta_vq6_in;
        }
        
        const iq20 d_curr_err = (state.dq_curr_ref[0] - state.dq_curr_raw[0]);
        const iq20 q_curr_err = (state.dq_curr_ref[1] - state.dq_curr_raw[1]);

        state.dq_volt_integral[0] = state.dq_volt_integral[0] + d_curr_err * ki_discrete;
        state.dq_volt_integral[1] = state.dq_volt_integral[1] + q_curr_err * ki_discrete;
        
        
        // https://davidmolony.github.io/MESC_Firmware/operation/CONTROL.html
        // Vd preferencing circle limiter
        // There may be reasons to prefer Vd to Vq. 
        // One such reason is that when we apply the field weakening, 
        // we need to ensure there is sufficient voltage available to generate the d axis current. 
        // Since the field weakening current is typically set lower than the torque current, 
        // a linear implementation of the circle limiter will result in reduced d axis current 
        // with increasing throttle

        DqCoord<iq20> dq_volt_ctrl = Zero;
        
        {
            const iq20 d_volt_limit = CTRL_VOLT_LIMIT;
            const iq20 d_volt_desired = 
                dq_volt_ff.d 
                + d_curr_err * kp + 
                state.dq_volt_integral.d
            ;
            dq_volt_ctrl.d = mc_math::clamp2(d_volt_desired, d_volt_limit);
            state.dq_volt_integral.d += (dq_volt_ctrl.d - d_volt_desired);
        }
        
        {
            const iq20 q_volt_limit = CTRL_VOLT_LIMIT * mc_math::sat_ucircle(uq32(math::abs(dq_volt_ctrl.d) * INV_CTRL_VOLT_LIMIT));
            const iq20 q_volt_desired = 
                dq_volt_ff.q 
                + q_curr_err * kp 
                + state.dq_volt_integral.q
            ;
            dq_volt_ctrl.q = mc_math::clamp2(q_volt_desired, q_volt_limit);
            state.dq_volt_integral.q += (dq_volt_ctrl.q - q_volt_desired);
        }

        state.dq_volt_ctrl = dq_volt_ctrl;
    }


    const auto inv_busbar_volt = INV_BUSBAR_VOLT;
    const auto inv_busbar_volt_3by2 = (inv_busbar_volt * 3u) >> 1;

    // process_hfi_generate();

    state.alphabeta_dutycycle_final = (state.dq_volt_ctrl * inv_busbar_volt_3by2).rotate(elec_sincos);
    state.alphabeta_volt_final = state.alphabeta_dutycycle_final * BUSBAR_VOLT;

    {
        state.uvw_dutycycle_genout = SVM(state.alphabeta_dutycycle_final);
        process_deadcomp_generate(state, fn_switches);
    }
};


template<typename Stage, size_t STAGE_WIDTH>
struct alignas(4) [[nodiscard]] WordSizeCounter{
    size_t bits;

    static constexpr size_t COUNT_VALUE_WIDTH = 32 - STAGE_WIDTH;

    [[nodiscard]] constexpr auto stage(this auto && self) {
        return make_bitfield_proxy<COUNT_VALUE_WIDTH, 32, Stage>(&self.bits);
    }

    [[nodiscard]] constexpr auto count_value(this auto && self) {
        return make_bitfield_proxy<0, COUNT_VALUE_WIDTH, size_t>(&self.bits);
    }
};



static constexpr bool calc_is_disconn(const iq20 meas, const iq20 ref){
    const auto abs_ref = math::abs(ref);
    if(abs_ref < CURRENT_NOISE_STDVAR) return false;
    const auto abs_meas = math::abs(meas);
    return (abs_meas * 30 < abs_ref) and (abs_meas < CURRENT_NOISE_STDVAR);
}

static constexpr std::partial_ordering compare_bvalue(const int32_t bvalue){
    static constexpr int32_t HI_THRESHOLD = ADC_MIDPOINT_BVALUE + CONF_ADC_MIDPOINT_OFFSET_BVALUE_TOLERANCE;
    static constexpr int32_t LO_THRESHOLD = ADC_MIDPOINT_BVALUE - CONF_ADC_MIDPOINT_OFFSET_BVALUE_TOLERANCE;
    if(bvalue >= HI_THRESHOLD) return std::partial_ordering::greater;
    if(bvalue <= LO_THRESHOLD) return std::partial_ordering::less;
    return std::partial_ordering::equivalent;
};




static TimerTick get_tmrtick() {
    auto * inst = TIM_INST;
    if(lld::timer_is_up_counting(inst)){
        return TimerTick{
            .counter_value = static_cast<uint16_t>(inst->CNT),
            .is_up_counting = true
        };
    }else{
        return TimerTick{
            .counter_value = static_cast<uint16_t>(inst->CNT),
            .is_up_counting = false
        };
    }
};

static constexpr iq16 _tmrticks_to_us(const int32_t count){
    static constexpr uint32_t factor = (1ull << 16) * (1.0 / 144);
    return iq16::from_bits((count) * factor);
}

static constexpr iq16 tmrticks_to_us(const TimerTick tick){
    int32_t counter_value = int32_t(tick.counter_value);
    if(tick.is_up_counting) counter_value = TIMER_ARR_VALUE + counter_value;
    else counter_value = TIMER_ARR_VALUE - counter_value;
    return _tmrticks_to_us(counter_value);
}



void remnfoc_main(){
    //等待板载外围原件稳定（如SPI编码器）
    clock::delay(12ms);

    DBG_UART.init({
        .remap = hal::USART2_REMAP_PA2_PA3,
        // .baudrate = hal::NearestFreq(DEBUG_UART_BAUD),
        // .baudrate = hal::NearestFreq(6000000),
        .baudrate = hal::NearestFreq(576000),
        .rx_strategy = CommStrategy::Dma,
        .tx_strategy = CommStrategy::Blocking,
    });

    DEBUGGER.retarget(&DBG_UART);
    DEBUGGER.build_config()
        .set_eps(5)
        .set_splitter(",")
        .no_brackets(EN)
        .no_fieldname(EN)
        .force_sync(EN)
        .finalize();

    clock::delay(2ms);


    // #region 初始化ADC


    setup_adc();
    // 确保adc已初始化稳定
    clock::delay(2ms);

    // #endregion


    // #region 初始化DRV8323
    setup_drv8323();


    // #endregion


    // #region 初始化定时器

    setup_timer();
    hal::PA<6>().into().mode_inflt();

    stop_pwm();

    //确保pwm完全停止
    clock::delay(2ms);

    // #endregion 初始化定时器

    auto timming_watch_pin_ = hal::PA<12>().into();
    timming_watch_pin_.mode_outpp();

    // #region 配置编码器

    auto mag_encoder_cs_pin_ = hal::PB<12>().into().erase();
    mag_encoder_cs_pin_.mode_outpp();

    auto & spi_ = hal::spi2;

    spi_.init({
        .remap = hal::SpiRemap::_0,
        .baudrate = hal::NearestFreq(18_MHz)
    });

    #if 1
    using MagEncoder = drivers::VCE2755;


    spi_.bind_cs_pin(0_nth, mag_encoder_cs_pin_);
    const auto spi_rank = hal::SpiSlaveRank(0);

    auto mag_encoder_ = MagEncoder{&spi_, spi_rank};

    mag_encoder_.init(Default).examine();
    mag_encoder_.set_direction(CW).examine();
    mag_encoder_.set_filter_bandwidth(MagEncoder::FilterBandwidth::_8BW0).examine();
    // mag_encoder_.set_filter_bandwidth(MagEncoder::FilterBandwidth::_BW0).examine();


    auto mag_encoder_launch_conversion = [&] -> void{
    };

    auto mag_encoder_blockfor_angle = [&] -> Angular<uq32>{
        return mag_encoder_.get_angle().examine().parse().unwrap();
    };

    for(size_t i = 0; i < 100; i++){
        mag_encoder_launch_conversion();
        auto angle = mag_encoder_blockfor_angle();
        (void)angle;
        clock::delay(100us);
    }
    #endif


    // #endregion


    // #region 初始化LED
    auto led_blue_pin_ = hal::PC<14>().into();
    auto led_red_pin_ = hal::PC<15>().into();
    auto led_green_pin_ = hal::PC<13>().into();

    led_red_pin_.mode_outpp();
    led_blue_pin_.mode_outpp();
    led_green_pin_.mode_outpp();

    [[maybe_unused]] auto poll_led_blink = [&]{
        const auto millis_u32 = uint32_t(clock::millis().count());
        led_red_pin_.write(BoolLevel::from((millis_u32 % 256u) > 128u));
        led_blue_pin_.write(BoolLevel::from((millis_u32 % 512u) > 256u));
        led_green_pin_.write(BoolLevel::from((millis_u32 % 1024u) > 512u));
    };


    // #endregion


    auto behaviour_flag_ = OpFlags::from_default();
    behaviour_flag_.dc_calibrate_req = true;

    // behaviour_flag_.sideshaft_calibrate_req = false;
    behaviour_flag_.sideshaft_calibrate_req = true;

    auto i12n_flag_ = IdentifactionFlag::from_default();

    auto fn_switches_ = FeatureSwitches::from_default();
    fn_switches_.current_harmonic_suppression_en = 0;
    fn_switches_.elec_angle_source = ElecAngleSource::MagEncoder;
    fn_switches_.loop_wiring = LoopWiring::SeriesPi;
    fn_switches_.override_big_position_kp = false;

    fn_switches_.reverse_encoder = false;
    // fn_switches_.reverse_encoder = true;

    // fn_switches_.invert_phase = true;
    fn_switches_.invert_phase = false;
    
    // fn_switches_.traj_smooth_method = TrajSmoothMethod::UseX1AndZero;
    // fn_switches_.traj_smooth_method = TrajSmoothMethod::Disabled;
    fn_switches_.traj_smooth_method = TrajSmoothMethod::UseX1AndX2;

    fn_switches_.auto_curve_retrack_en = true;
    fn_switches_.damping_forwardfeedback_en = false;

    fn_switches_.interia_forwardfeedback_en = false;
    // fn_switches_.interia_forwardfeedback_en = true;

    // fn_switches_.sideshaft_compensate_en = true;
    fn_switches_.sideshaft_compensate_en = false;

    static constexpr size_t ARENA_SIZE = 4096;

    #if 0
    // auto arena_heap_resource = std::make_unique<uint8_t[]>(ARENA_SIZE);
    const auto arena_context = std::span(arena_heap_resource.get(), ARENA_SIZE);
    #else
    alignas(4)  static  std::array<uint8_t, ARENA_SIZE> arena_static_resource;
    const auto arena_context = std::span(arena_static_resource);
    #endif

    if(auto p_broken_ram_byte = funcsafety::march_c_test(arena_context.data(), ARENA_SIZE)){
        DEBUG_PRINTLN("march_c test failed", reinterpret_cast<uintptr_t>(p_broken_ram_byte));
        PANIC{};
    }
    auto arena_allocater_ = mem::ArenaAllocater::from(std::span(arena_context.data(), ARENA_SIZE));

    #define ALLOC_FROM_ARENA(type) reinterpret_cast<type *>(arena_allocater_.allocate(sizeof(type)))
    auto & all_state_ = *ALLOC_FROM_ARENA(AllStateVar);
    all_state_.fill_zero();
    
    auto & all_conf_ = *ALLOC_FROM_ARENA(AllConf);
    all_conf_.fill_zero();
    all_conf_ = DEFAULT_CONF;
    auto & all_perfomer_ = *ALLOC_FROM_ARENA(AllPerformer);
    all_perfomer_.fill_zero();
    init_default_performer(all_perfomer_);


    auto & all_i12n_ = *ALLOC_FROM_ARENA(AllIdentification);
    all_i12n_.fill_zero();


    auto foc_ctrlloop = [&]{

        
        adc_launch_currsense_conversion();
        mag_encoder_launch_conversion();

        auto & state = all_state_;
        auto & perfomer = all_perfomer_;
        auto & conf = all_conf_;
        auto & i12n = all_i12n_; 

        //do clone, avoid external modify during isr
        const volatile uint32_t fn_switches_bits = std::bit_cast<uint32_t>(fn_switches_);
        const auto fn_switches = std::bit_cast<FeatureSwitches>(uint32_t(fn_switches_bits));

        // const volatile uint32_t behaviour_flag_bits = std::bit_cast<uint32_t>(behaviour_flag_);
        // const auto op_flag = std::bit_cast<FeatureSwitches>(uint32_t(behaviour_flag_bits));
        auto & op_flag = behaviour_flag_;
        auto & equp_flag = i12n_flag_;


        const bool is_sideshaft_calibrate_done = !op_flag.sideshaft_calibrate_req;


        //趁着编码器还在读取先做点不依赖实时位置的计算
        {
            [[maybe_unused]] const auto now_secs = clock::seconds();

            auto & traj_state = state.traj_state;
            #if 1
            [[maybe_unused]] static constexpr auto demo_pattern = 
                // DemoTrajPattern::Sine
                DemoTrajPattern::LargeSine
                // DemoTrajPattern::Stop
                // DemoTrajPattern::Stairs
                // DemoTrajPattern::Miniwave
                // DemoTrajPattern::ScanSquare
                // DemoTrajPattern::Saw
                // DemoTrajPattern::Triangle
            ;

            traj_state = calc_demo_traj(now_secs, demo_pattern);
            #endif
            #if 0
            static uint32_t tick = 0;
            tick++;
            if(tick >= CONF_FOC_FREQ * 14) tick = 0;


            auto samp_point = perfomer.roundtrip_calc.sample_tick(tick);


            traj_state.x1 = samp_point.x1;
            traj_state.x2 = samp_point.x2;
            traj_state.x3 = samp_point.x3;

            #endif
            
            state.x1_hardlimit_min_relinit = conf.x1_hardlimit_min_relhome + i12n.home_relinit_position64;
            state.x1_hardlimit_max_relinit = conf.x1_hardlimit_max_relhome + i12n.home_relinit_position64;

            {
                const auto traj_x1_relhome = traj_state.x1;
                const auto traj_x1_relinit = traj_x1_relhome + i12n.home_relinit_position64;

                //稍微前瞻一段距离 避免硬钳位的亡羊补牢式过冲
                const auto traj_x1_relinit_lookahead = traj_x1_relinit +
                    mc_math::make_iiq32(state.presmooth_traj_state.x2 * uq32(perfomer.highcutoff_encoder_lto2o.two_inv_r));


                auto traj_x1_relinit_constrained = traj_x1_relinit;
                auto traj_x2_constrained = traj_state.x2;
                auto traj_x3_constrained = traj_state.x3;

                if(traj_x1_relinit_lookahead < state.x1_hardlimit_min_relinit){
                    traj_x1_relinit_constrained = state.x1_hardlimit_min_relinit;
                    traj_x2_constrained = 0;
                    traj_x3_constrained = 0;
                }else if(traj_x1_relinit_lookahead > state.x1_hardlimit_max_relinit){
                    traj_x1_relinit_constrained = state.x1_hardlimit_max_relinit;
                    traj_x2_constrained = 0;
                    traj_x3_constrained = 0;
                }

                state.traj_x1_relinit_constrained = traj_x1_relinit_constrained;
                state.traj_x2_constrained = traj_x2_constrained;
                state.traj_x3_constrained = traj_x3_constrained;

                process_traj_presmooth(state, perfomer, fn_switches, 
                    traj_x1_relinit_constrained,
                    traj_x2_constrained,
                    traj_x3_constrained);
            };


            auto & hp_traj_state = state.presmooth_traj_state;
            process_traj_shape(state, perfomer, fn_switches, hp_traj_state.x1, hp_traj_state.x2, hp_traj_state.x3);
        }


        auto encoder_position_raw = mag_encoder_blockfor_angle().to_turns();


        #if 0
        {
            static constexpr size_t LG2_SIMULATED_ENCODER_RESOLUTION = 16;
            static constexpr uint32_t MASK = ((1u << LG2_SIMULATED_ENCODER_RESOLUTION) - 1) << (32 - LG2_SIMULATED_ENCODER_RESOLUTION);
            encoder_position_raw.bits &= MASK;
        }
        #endif

        auto warp_encoder_err = [&](const uq32 ref, const uq32 meas) -> iq32{
            return ((iq32(ref) - iq32(meas)) * perfomer.pole_pairs) * perfomer.inv_pole_pairs;
        };


        auto calc_encoder_correction = [&](const iq32 * table_data, const uq32 raw_turns) -> iq32{
            auto major_index = fxmath::intrinsics::mul32hu(perfomer.pole_pairs_6x, raw_turns.to_bits());
            const auto fract = uq32::from_bits(raw_turns.to_bits() * perfomer.pole_pairs_6x);

            auto minor_index = mc_math::warp_index(major_index + 1, perfomer.pole_pairs_6x);


            const auto & major_element = table_data[major_index];
            const auto & next_element = table_data[minor_index];
            
            const auto major_element_value = major_element;
            const auto minor_element_value = next_element;

            static constexpr size_t RIGHT_SHIFTS = mc_math::pow2(CONF_SIDESHAFT_CALIBRATE_OVERSAMPLES * CONF_CALIBRATE_REVS_PER_DIRECTION);
            const auto table_eps = lerp_fixed_uq32(major_element_value, minor_element_value, fract) >> RIGHT_SHIFTS;
            return table_eps;
        };


        auto correct_encoder_position = [&](const iq32 * table_data, uq32 raw_turns) -> uq32{
            if(is_sideshaft_calibrate_done & fn_switches.sideshaft_compensate_en){
                const auto table_eps = calc_encoder_correction(table_data, raw_turns);
                return raw_turns + table_eps;
            }else{
                return raw_turns;
            }
        };

        state.encoder_raw_abs_position32 = encoder_position_raw;
        const auto encoder_abs_position32 = correct_encoder_position(
            i12n.encoder_eps_table.data(), encoder_position_raw);
            

        //更新编码器的相对位置
        {

            //没记录的话进行初始化
            //已记录的话进行增量
            if(not equp_flag.is_encoder_initial_position_recorded){
                i12n.encoder_initial_abs_position32_raw = encoder_position_raw;
                
                i12n.encoder_initial_abs_position32 = correct_encoder_position(
                    i12n.encoder_eps_table.data(), i12n.encoder_initial_abs_position32_raw);

                //直接将绝对位置同步到当前位置
                state.encoder_relinit_position64 = 0;
                equp_flag.is_encoder_initial_position_recorded = true;
            }else{

                const auto encoder_diff_position64 = 
                    mc_math::uq32_wrapped_diff(state.encoder_abs_position32, encoder_abs_position32);

                state.encoder_relinit_position64 += mc_math::conditional_neg_iiq32(
                    encoder_diff_position64, fn_switches.reverse_encoder);
            }

            state.encoder_abs_position32 = encoder_abs_position32;
        }


        //处理零位相关逻辑
        {
            if(not equp_flag.is_home_position_recorded){
                const auto home_method = 
                    HomeMethod::Nearest
                    // HomeMethod::CeilZero
                ;
    
                //计算原点绝对多圈位置
                //TODO 结合
                const auto home_abs_position64 = calc_home_abs_position64(
                    home_method, 
                    i12n.encoder_initial_abs_position32, 
                    conf.home_abs_offset
                );
    
                //使用原点绝对多圈位置推算原点相对多圈位置
                i12n.home_relinit_position64 = home_abs_position64 - mc_math::make_iiq32(i12n.encoder_initial_abs_position32);
    
                equp_flag.is_home_position_recorded = true;
            }
        }

        process_feedback_position_ltd(state, perfomer, fn_switches, state.encoder_relinit_position64);

        #if 0
        // nothing use pll currently
        // process_encoder_pll(state, fn_switches, state.encoder_abs_position64);
        #endif

        // const auto elec_align_offset = 0.8_uq32;
        // const auto elec_align_offset = 0.3_uq32;
        const auto elec_align_offset = 0.25_uq32;

        const bool invert_phase_en = bool(fn_switches.invert_phase);
        const bool reverse_encoder_en = bool(fn_switches.reverse_encoder);
        const auto sensed_elec_angle = Angular<uq32>::from_turns(
            mc_math::conditional_neg_uq32(encoder_abs_position32 * perfomer.pole_pairs, reverse_encoder_en ^ invert_phase_en) 
            //如果交换相线 则需要把电角度移动180度以反相
            + mc_math::conditional_addhalf_uq32(elec_align_offset, invert_phase_en)
        );

        const auto mech_speed = state.relinit_ltd_state.x2;

        state.sensed_elec_angle = sensed_elec_angle;
        state.sensed_elec_speed = iq16(mech_speed) * perfomer.pole_pairs;


        state.elec_angle = state.sensed_elec_angle;
        state.elec_speed = state.sensed_elec_speed;


        while(not adc_is_currsense_converstion_complete());
        state.uvw_adc_bvalue = adc_get_uvw_bvalue();


        {
            constexpr auto LOW_HFI_DUTYCYCLE = iq20(0.05_iq16);
            static constexpr size_t PRESTART_CYCLES = 32 * 32;
            enum class [[nodiscard]] Stage:uint8_t{
                Reset,
                Init,
                Prestart,
                Average,
                Validate,
                Succeed = 0x0e,
                Failed = 0x0f,
            };

            using Counter = WordSizeCounter<Stage, 4>;

            auto & fsm_ctx = state.dc_cali_fsm_ctx;
            const auto now_counter = Counter{fsm_ctx.counter};
            const auto now_stage = now_counter.stage().get();
            const auto now_count_value = now_counter.count_value().get();

            if(op_flag.dc_calibrate_req){
                fsm_ctx.reset();
                op_flag.dc_calibrate_req = false;
                equp_flag.is_dc_calibrated = false;
            }

            {
                Stage next_stage = Stage::Failed;
                uint32_t next_count_value = 0;
                int32_t hfi_wavegen_index = -1;

                auto gaurd = make_scope_guard([&]{
                    Counter counter{0};
                    counter.stage().set(next_stage);
                    counter.count_value().set(next_count_value);
                    fsm_ctx.counter = counter.bits;
                });

                switch(now_stage){
                    case Stage::Reset:{
                        next_stage = Stage::Init;
                        next_count_value = 0;
                        break;
                    }
                    case Stage::Init:{

                        next_stage = Stage::Prestart;
                        next_count_value = 0;
                        break;
                    }

                    case Stage::Prestart:{
                        hfi_wavegen_index = now_count_value;

                        if(now_count_value >= PRESTART_CYCLES){
                            next_stage = Stage::Average;
                            next_count_value = 0;
                        }else{
                            next_stage = Stage::Prestart;
                            next_count_value = now_count_value + 1;
                        }
                        break;
                    }

                    case Stage::Average:{
                        fsm_ctx.uvw_bvalue_offset_acc = {
                            std::get<0>(fsm_ctx.uvw_bvalue_offset_acc) + int32_t(std::get<0>(state.uvw_adc_bvalue)),
                            std::get<1>(fsm_ctx.uvw_bvalue_offset_acc) + int32_t(std::get<1>(state.uvw_adc_bvalue)),
                            std::get<2>(fsm_ctx.uvw_bvalue_offset_acc) + int32_t(std::get<2>(state.uvw_adc_bvalue))
                        };

                        hfi_wavegen_index = now_count_value;
                        if(now_count_value >= DC_CAL_TIMES){
                            next_stage = Stage::Validate;
                            next_count_value = 0;
                        }else{
                            next_stage = Stage::Average;
                            next_count_value = now_count_value + 1;
                        }
                        break;
                    }

                    case Stage::Validate:{
                        fsm_ctx.uvw_bvalue_offset = {
                            int32_t(std::get<0>(fsm_ctx.uvw_bvalue_offset_acc) >> CONF_LG2_DC_CAL_TIMES),
                            int32_t(std::get<1>(fsm_ctx.uvw_bvalue_offset_acc) >> CONF_LG2_DC_CAL_TIMES),
                            int32_t(std::get<2>(fsm_ctx.uvw_bvalue_offset_acc) >> CONF_LG2_DC_CAL_TIMES)
                        };

                        const auto u_compare_res = compare_bvalue(fsm_ctx.uvw_bvalue_offset[0]);
                        const auto v_compare_res = compare_bvalue(fsm_ctx.uvw_bvalue_offset[1]);
                        const auto w_compare_res = compare_bvalue(fsm_ctx.uvw_bvalue_offset[2]);

                        bool passed = true;

                        auto raise_midpoint_outofrange_exception_ifneeded = [&](std::partial_ordering compare_order){
                            if(compare_order != std::partial_ordering::equivalent){
                                passed = false;
                            }
                        };

                        raise_midpoint_outofrange_exception_ifneeded(u_compare_res);
                        raise_midpoint_outofrange_exception_ifneeded(v_compare_res);
                        raise_midpoint_outofrange_exception_ifneeded(w_compare_res);
                        

                        if(passed){
                            next_stage = Stage::Succeed;
                            next_count_value = 0;
                            i12n.uvw_bvalue_offset = fsm_ctx.uvw_bvalue_offset;
                            equp_flag.is_dc_calibrated = true;
                        }else{
                            next_stage = Stage::Failed;
                            next_count_value = 0;
                            // sys::abort(AbortInfo::from_reason("midpoint out of range"));
                        }
                        break;
                    }
                    case Stage::Succeed:{
                        next_stage = Stage::Succeed;
                        break;
                    }

                    case Stage::Failed:{
                        next_stage = Stage::Failed;
                        break;
                    }
                }

                auto is_stage_complete = [](const Stage stage){
                    return uint8_t(stage) >= uint8_t(Stage::Succeed);
                };

                if(not is_stage_complete(now_stage)){
                    if(hfi_wavegen_index >= 0){
                        const auto [s,c] = dsp::SINCOS_32STEP_TABLE[hfi_wavegen_index & (32 - 1)];
                        state.alphabeta_dutycycle_final = AlphaBetaCoord<iq20>{
                            .alpha = c * LOW_HFI_DUTYCYCLE,
                            .beta = s * LOW_HFI_DUTYCYCLE
                        };
                    }else{
                        state.alphabeta_dutycycle_final = AlphaBetaCoord<iq20>::ZERO;
                    }


                    state.alphabeta_volt_final = state.alphabeta_dutycycle_final * BUSBAR_VOLT;

                    state.uvw_dutycycle_genout = (SVM(state.alphabeta_dutycycle_final * iq16(1.5)));
                    goto ctrlloop_end;
                }
            }
        }

        if(equp_flag.is_dc_calibrated == false){
            state.alphabeta_dutycycle_final = AlphaBetaCoord<iq20>::ZERO;
            state.alphabeta_volt_final = state.alphabeta_dutycycle_final * BUSBAR_VOLT;
            state.uvw_dutycycle_genout = (SVM(state.alphabeta_dutycycle_final * iq16(1.5)));
            goto ctrlloop_end;
        }

        process_current_uvwcalc(state, perfomer, i12n, fn_switches, state.uvw_adc_bvalue);

        state.u_disconn_dbs.add_sample(calc_is_disconn(state.uvw_curr_raw[0], state.uvw_curr_raw[1] + state.uvw_curr_raw[2]));
        state.v_disconn_dbs.add_sample(calc_is_disconn(state.uvw_curr_raw[1], state.uvw_curr_raw[0] + state.uvw_curr_raw[2]));
        
        state.unblance_curr_abs_lp = lpf_50hz(
            state.unblance_curr_abs_lp,
            math::abs(state.uvw_curr_raw.numeric_sum())
        );

        state.busbar_curr_raw = (state.uvw_curr_raw.dot(state.uvw_dutycycle_genout));
        state.busbar_curr_lp = lpf_50hz(state.busbar_curr_lp, state.busbar_curr_raw);
    

        state.encoder_conversion_complete_tick = get_tmrtick();

        // #if 0
        // {
        //     enum class [[nodiscard]] Stage:uint8_t{
        //         Reset,
        //         Init,
        //         TestU,
        //         TestV,
        //         TestW,
        //         Forward,
        //         Backward,
        //         Succeed = 0x0e,
        //         Failed = 0x0f,
        //     };

        //     using Counter = WordSizeCounter<Stage, 4>;

        //     {
        //         const auto now_counter = Counter{fsm_ctx.counter};
        //         const auto now_stage = now_counter.stage().get();
        //         const auto now_count_value = now_counter.count_value().get();

        //         Stage next_stage = Stage::Failed;
        //         uint32_t next_count_value = 0;

        //         auto gaurd = make_scope_guard([&]{
        //             Counter counter{0};
        //             counter.stage().set(next_stage);
        //             counter.count_value().set(next_count_value);
        //             fsm_ctx.counter = counter.bits;
        //         });


        //         switch(now_stage){
        //             case Stage::Reset:{
        //                 next_stage = Stage::Init;
        //                 next_count_value = 0;
        //                 break;
        //             }
        //             case Stage::Init:{
        //                 next_stage = Stage::;
        //                 next_count_value = 0;
        //                 break;
        //             }

        //             case Stage::Ramp:{
        //                 break;
        //             }

        //             default:
        //                 break;
        //         }
        //     }
        // }
        // #endif



        {

            enum class [[nodiscard]] Stage:uint8_t{
                Init,
                Ramp,
                Forward,
                Backward,
                Succeed = 0x0e,
                Failed = 0x0f,
            };


            using Counter = WordSizeCounter<Stage, 4>;

            const bool do_sideshaft_calibrate = (fn_switches.sideshaft_compensate_en) and (!is_sideshaft_calibrate_done);
            if(do_sideshaft_calibrate){
                auto steps_to_turns = [&](const size_t steps) -> uq32{
                    const size_t rem = steps % perfomer.sideshaft_calibrate_steps_per_rev;
                    return rem * perfomer.calibrate_steps2turns_factor;
                };

                static constexpr size_t LG2_STEPS_CURRENT_RAMP = 14u;
                
                constexpr auto override_fn_switches = SIDESHAFT_CALIBRATE_SWITCHES;

                const iq20 torque_curr_delta = perfomer.calibrate_curr_limit >> LG2_STEPS_CURRENT_RAMP;
                
                auto & fsm_ctx = state.encoder_cali_fsm_ctx;


                const auto now_counter = Counter{fsm_ctx.counter};
                const auto now_stage = now_counter.stage().get();
                const auto now_count_value = now_counter.count_value().get();

                Stage next_stage = Stage::Failed;
                uint32_t next_count_value = 0;

                auto gaurd = make_scope_guard([&]{
                    Counter counter{0};
                    counter.stage().set(next_stage);
                    counter.count_value().set(next_count_value);
                    fsm_ctx.counter = counter.bits;
                });

                switch(now_stage){
                    case Stage::Init:{
                        next_stage = Stage::Ramp;
                        next_count_value = 0;
                        break;
                    }

                    case Stage::Ramp:{
                        next_stage = Stage::Ramp;
                        next_count_value = now_count_value + 1;

                        if(next_count_value >= (1u << LG2_STEPS_CURRENT_RAMP)){
                            next_stage = Stage::Forward;
                            next_count_value = 0;
                        }

                        const auto torque_curr = torque_curr_delta * now_count_value;

                        fsm_ctx.cmd_mech_turns = 0;
                        fsm_ctx.torque_curr = torque_curr;
                        break;
                    }

                    case Stage::Forward:{
                        next_stage = Stage::Forward;
                        next_count_value = now_count_value + 1;
                        if(next_count_value >= perfomer.sideshaft_calibrate_steps_per_rev * CONF_CALIBRATE_REVS_PER_DIRECTION){
                            next_stage = Stage::Backward;
                            next_count_value = 0;
                        }

                        const auto now_steps = now_count_value;

                        const auto cmd_mech_turns = fsm_ctx.cmd_mech_turns = steps_to_turns(now_steps);
                        
                        const auto mech_eps = warp_encoder_err(cmd_mech_turns, encoder_position_raw);

                        const auto fract = (encoder_position_raw * perfomer.pole_pairs_6x);
                        const auto trunc = fxmath::intrinsics::mul32hu(perfomer.pole_pairs_6x, encoder_position_raw.to_bits());

                        const auto table_index = mc_math::warp_index(trunc + (fract >= 0.5_uq32), perfomer.pole_pairs_6x);

                        if(now_count_value % (CONF_SIDESHAFT_CALIBRATE_STEPS_PER_SAMPLE) == 0){
                            i12n.encoder_eps_table[table_index] += mech_eps;
                        }

                        fsm_ctx.torque_curr = perfomer.calibrate_curr_limit;
                        fsm_ctx.debug.mech_eps_before = mech_eps;
                        fsm_ctx.debug.index = table_index;
                        break;
                    }
                    
                    case Stage::Backward:{
                        next_stage = Stage::Backward;
                        next_count_value = now_count_value + 1;

                        if(next_count_value >= perfomer.sideshaft_calibrate_steps_per_rev * CONF_CALIBRATE_REVS_PER_DIRECTION){
                            next_stage = Stage::Succeed;
                            next_count_value = 0;
                        }

                        const auto now_steps = now_count_value;

                        const auto cmd_mech_turns = fsm_ctx.cmd_mech_turns = steps_to_turns(now_steps);
                        
                        const auto table_eps = calc_encoder_correction(i12n.encoder_eps_table.data(), encoder_position_raw);
                        [[maybe_unused]] const auto enc_mech_turns_after = encoder_position_raw + table_eps;

                        fsm_ctx.debug.mech_eps_before = warp_encoder_err(cmd_mech_turns, encoder_position_raw);
                        fsm_ctx.debug.mech_eps_after = warp_encoder_err(cmd_mech_turns, enc_mech_turns_after);

                        fsm_ctx.torque_curr = perfomer.calibrate_curr_limit;

                        break;
                    }
                    case Stage::Succeed:{
                        op_flag.sideshaft_calibrate_req = false;
                        break;
                    }
                    case Stage::Failed:{
                        break;
                    }
                }
                
                const auto dq_curr_ref = DqCoord<iq20>{fsm_ctx.torque_curr, 0};
                const iq16 elecspeed_ff = 0;
                process_current_loop(state, perfomer, override_fn_switches, 
                    Angular<uq32>::from_turns(fsm_ctx.cmd_mech_turns * perfomer.pole_pairs - 0.5_uq32), 
                    elecspeed_ff, 
                    dq_curr_ref
                );

                goto ctrlloop_end;
            }
        }

        {
            const auto curve_x1_relinit = state.curve_state.x1;
            const auto curve_x2 = state.curve_state.x2;
            const auto curve_x3 = state.curve_state.x3;
            process_mechanical_loop(state, fn_switches, curve_x1_relinit, curve_x2, curve_x3);

            auto dq_curr_ref = torque_curr_to_dq_curr(
                state, fn_switches,
                state.torque_curr_cmd
            );

            process_current_loop(state, perfomer, fn_switches, 
                state.elec_angle, state.elec_speed, dq_curr_ref);

            goto ctrlloop_end;
        }

    ctrlloop_end:
        {
            set_uvw_dutycycle(state.uvw_dutycycle_genout);
        }
    };

    auto foc_telemetry = [&]{

    };

    auto isr_foc = [&]{
        static constexpr auto CONF_FOC_ISR_MARGIN_US = Microseconds(7); 
        static constexpr auto FOC_ISR_BUDGET_ELAPSED_US = Microseconds((1'000'000ull / CONF_FOC_FREQ)) - CONF_FOC_ISR_MARGIN_US;
        auto & state = all_state_;

        timming_watch_pin_.set_high();
        state.isr_entry_tick = get_tmrtick();

        foc_ctrlloop();

        state.ctrlloop_complete_tick = get_tmrtick();
        foc_telemetry();

        state.isr_exit_tick = get_tmrtick();
        timming_watch_pin_.set_low();
    };

    hal::timer1.register_nvic<hal::TimerIT::CC4>(hal::NvicPriorityCode::highest(),  EN);
    hal::timer1.enable_interrupt<hal::TimerIT::CC4>(EN);
    hal::timer1.set_isr_callback([&](const hal::TimerEvent & event){
        switch(event){
            case hal::TimerEvent::CC4:{
                isr_foc();
                break;
            }
            default:
                break;
        }
    });

    hal::timer1.start();

    start_pwm();

    clock::delay(2ms);

    const auto TEMP_TRIMER = hal::TemperatureTrimer::load();

    // DEBUG_PRINTLN("pwup");

    [[maybe_unused]] auto poll_repl_activity = [&]{
        [[maybe_unused]] static repl::ReplServer repl_server{&DBG_UART, &DBG_UART};
        // repl_server.enable_echo(DISEN);
        repl_server.enable_echo(EN);

        [[maybe_unused]] static const auto list = script::make_list(
            "root",
            script::make_function(StringView("tc"), [&](iq20 torque_curr_cmd){
                if(math::abs(torque_curr_cmd) > 10) return;
                all_state_.torque_curr_cmd = torque_curr_cmd;
            }),

            script::make_function(StringView("dce"), [&](const bool en){
                fn_switches_.deadtime_compensate_en = en;
            }),

            
            script::make_function(StringView("esrc"), [&](const uint8_t s){
                fn_switches_.elec_angle_source = ElecAngleSource(s);
            }),

            script::make_function(StringView("lpw"), [&](const uint8_t s){
                fn_switches_.loop_wiring = LoopWiring(s);
            }),

            script::make_function(StringView("tj1"), [&](const iq16 x){
                all_state_.traj_state.x1 = mc_math::make_iiq32(x);
            }),
            
            script::make_function(StringView("sce"), [&](const bool en){
                fn_switches_.sideshaft_compensate_en = en;
            }),

            script::make_function(StringView("ehse"), [&](const bool en){
                fn_switches_.encoder_harmonic_suppression_en = en;
            }),

            script::make_function(StringView("echo"), [&](StringView str){
                DEBUG_PRINTLN(str);
            }),
            
            script::make_function(StringView("rst"), [&](){
                sys::reset();
            })

        );

        repl_server.invoke(list);
    };
    


    while(true){
        auto & state = all_state_;

        poll_repl_activity();

        // const auto angle = mag_encoder_.update().examine().parse().unwrap();
        [[maybe_unused]] const auto now_secs = clock::seconds();
        const uint32_t temp_bvalue = static_cast<uint32_t>(ADC1->IDATAR1);

        state.temperature_state.die().celsius = lpf_10hz(
            state.temperature_state.die().celsius, TEMP_TRIMER.parse_bvalue_u12(temp_bvalue));

        #if 0
        // {
            const auto offset = state.hfi_state.spinhfi_bin0_real_response;
            const auto amp = math::mag(state.hfi_state.spinhfi_bin2_real_response, hfi_state.spinhfi_bin2_imag_response) * 2;
            static constexpr auto factor = (int)(iq12(CONF_FOC_FREQ) / iq12(CONF_HFI_MODU_DEPTH_LIMIT * BUSBAR_VOLT));
            [[maybe_unused]] const auto lq_est_mh = iq20(1000.0 / factor) / (offset - amp);
            [[maybe_unused]] const auto ld_est_mh = iq20(1000.0 / factor) / (offset + amp);
        // }

        // {
            [[maybe_unused]] const auto mag_volt = math::mag(state.dq_volt_integral[0], state.dq_volt_integral[1]);
            [[maybe_unused]] const auto inv_mag_curr = math::inv_mag(state.alphabeta_curr_raw[0], state.alphabeta_curr_raw[1]);
        // }
        #endif


        if(false)DEBUG_PRINTLN(
            math::fixed_downcast<16>(state.traj_state.x1),
            math::fixed_downcast<16>(state.curve_state.x1),
            math::fixed_downcast<16>(state.relinit_ltd_state.x1),
            // iq16::from_bits(int32_t(differential_int64(state.differ, state.curve_state.x1.to_bits()) >> 6)),
            math::fixed_downcast<16>(state.curve_state.x1) - math::fixed_downcast<16>(state.relinit_ltd_state.x1),
            state.relinit_ltd_state.x2,
            tmrticks_to_us(state.isr_exit_tick) - tmrticks_to_us(state.isr_entry_tick)
        );

        // auto & ec_state = state.encoder_calibrate_state;

        [[maybe_unused]] auto make_curr_eps_code = [](const iq20 curr_err) -> int16_t{
            // int16_t bits = (curr_err.to_bits() >> 8) & ((1u << 12) - 1);
            static constexpr size_t LG2_RESOLUTION = 12;
            static constexpr size_t Q_NUM = 20;
            static constexpr size_t LEFT_SHIFTS = LG2_RESOLUTION + (32u - Q_NUM); 
            int32_t bits = fxmath::intrinsics::mul32hsu(curr_err.to_bits(), 1u << LEFT_SHIFTS);
            return int16_t(bits);
        };

        #if 0
        if(false) DEBUG_PRINTLN(
            profiler_.try_nth_record(0),
            profiler_.try_nth_record(1)
        );
        #endif

        if(false)DEBUG_PRINTLN(
            state.dc_cali_fsm_ctx.counter >> 28,
            (state.dc_cali_fsm_ctx.counter & ((1 << 28) - 1)),
            // state.dc_cali_fsm_ctx.uvw_bvalue_offset_acc[0],
            iq12::from_bits(state.dc_cali_fsm_ctx.uvw_bvalue_offset_acc[0]),
            iq12::from_bits(state.dc_cali_fsm_ctx.uvw_bvalue_offset_acc[1]),
            iq12::from_bits(state.dc_cali_fsm_ctx.uvw_bvalue_offset_acc[2]),
            state.uvw_adc_bvalue,
            // iq20(iq12::from_bits(state.dc_cali_fsm_ctx.uvw_bvalue_offset_acc[0])),
            state.uvw_curr_raw,
            tmrticks_to_us(state.isr_exit_tick)
        );
        if(true)DEBUG_PRINTLN(
        // if(false)DEBUG_PRINTLN(
            // state.encoder_raw_abs_position32,
            // math::fixed_downcast<16>(state.traj_state.x1),
            math::fixed_downcast<16>(state.traj_x1_relinit_constrained),
            math::fixed_downcast<16>(state.presmooth_traj_state.x1),
            math::fixed_downcast<16>(state.presmooth_traj_state.x2),
            // math::fixed_downcast<16>(state.encoder_relinit_position64),
            state.relinit_ltd_state.x1,
            state.relinit_ltd_state.x2,
            // state.traj_state.x1,
            // math::fixed_downcast<16>(state.curve_state.x1),
            // math::fixed_downcast<16>(state.curve_state.x2),
            // math::fixed_downcast<16>(state.curve_state.x1),
            // math::fixed_downcast<16>(state.relinit_ltd_state.x1),
            // state.x1_hardlimit_min_relinit,
            // state.x1_hardlimit_max_relinit,
            // state.curve_state.x2,
            // state.curve_state.x3,
            // traj_x1 + lookahead_x1_delta,
            // state.relinit_ltd_state.x2,
            // 100 * state.encoder_pll_state.x1),/
            // (state.encoder_relinit_position64 - state.curve_state.x1) * int(3000 * TAU),
            // state.encoder_relinit_position64.to_bits() >> (32 - 18),
            // state.encoder_pll_state.x2,

            // ADC_LSB_PER_CURRENT_AMPS * state.uvw_curr_ref.u + state.dc_cali_fsm_ctx.uvw_bvalue_offset[0],
            // state.uvw_adc_bvalue,
            // state.uvw_curr_raw,
            // state.uvw_curr_ref,
            // state.temperature_state.die().celsius,
            // state.encoder_initial_abs_position32,
            // state.home_abs_position64,
            // state.home_relinit_position64,

            // state.presmooth_traj_state.x2,
            // state.curve_state.x2,
            // state.sensed_elec_angle.to_turns(),
            // state.sensed_elec_speed,
            // state.torque_curr_cmd,
            // math::fixed_downcast<16>(),
            // state.peac_state.hat_b2,
            // state.peac_state.debug.e,
            // state.peac_state.harm * 100,
            // state.relinit_ltd_state.x2,
            // state.pi_ref_x2,
            // state.torque_curr_cmd,
            // state.pi_e2,
            // state.pi_ref_x2,
            // state.hp_pi_ref_x2,
            // state.torque_curr_integral,
            // state.dq_curr_ref,
            // state.torque_curr_veryslowlp,
            // iq20::from(float(math::bf16(float(state.torque_curr_veryslowlp)))),
            // make_curr_eps_code(state.torque_curr_veryslowlp),
            // state.retrack_count,
            // state.busbar_curr_lp,
            // state.debug.traj_e1,
            // math::fixed_downcast<16>(state.debug.traj_x1),
            // math::fixed_downcast<16>(state.debug.curve_x1_relinit),
            // state.peac_state.debug.harm_turns,
            // state.peac_state.harm_c,
            // state.temperature_state.die().celsius,
            // tmrticks_to_us(state.isr_entry_tick),
            // tmrticks_to_us(state.encoder_conversion_complete_tick),
            tmrticks_to_us(state.ctrlloop_complete_tick),
            tmrticks_to_us(state.isr_exit_tick)
        );

        poll_led_blink();
        // toggle_red_led();
        // repl_service_poller();
    }

}


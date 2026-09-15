#include "src/testbench/tb.h"

#include "core/math/realmath.hpp"
#include "core/system.hpp"
#include "core/clock/clock.hpp"
#include "core/debug/debug.hpp"
#include "core/clock/time.hpp"
#include "core/utils/default.hpp"

#include "hal/gpio/pin.hpp"
#include "hal/conn/uart/hw_singleton.hpp"
#include "hal/timer/bipolarity_abstract.hpp"
#include "hal/timer/hw_singleton.hpp"
#include "hal/analog/adc/hw_singleton.hpp"
#include "hal/conn/uart/soft/soft_uart.hpp"


#include "dsp/filter/butterworth/side.hpp"
#include "dsp/filter/butterworth/band.hpp"

#include "dsp/filter/homebrew/debounce_filter.hpp"
#include "dsp/controller/adrc/nonlinear/nltd2o.hpp"
#include "dsp/controller/adrc/linear/ltd2o.hpp"
#include "dsp/homebrew/edge_counter.hpp"
#include "dsp/controller/smc/sliding_mode_ctrl.hpp"

#include "digipw/ctrl/pi_controller.hpp"

using namespace ymd;


static constexpr size_t ISR_FREQ = 19200 * 2;
static constexpr iq16 SAMPLE_RES = 0.008_iq16;
static constexpr iq16 INA240_BETA = 100;
static constexpr iq16 VOLT_BAIS = 1.65_iq16;



static iq16 volt_2_current(iq16 volt){
    static constexpr auto INV_SCALE = 1 / (SAMPLE_RES * INA240_BETA);
    return (volt - VOLT_BAIS) *INV_SCALE;
}


using LowpassFilter = dsp::ButterLowpassFilter<iq16, 2>;
using HighpassFilter = dsp::ButterHighpassFilter<iq16, 2>;
using BandpassFilter = dsp::ButterBandpassFilter<iq16, 4>;

[[maybe_unused]] static 
void at8222_tb(){

    hal::usart2.init({
        hal::USART2_REMAP_PA2_PA3,
        hal::NearestFreq(4000000), 
        CommStrategy::Disabled
    });

    DEBUGGER.retarget(&hal::usart2);
    DEBUGGER.build_config()
        .set_eps(4)
        .set_splitter(",")
        .no_brackets(EN)
        .no_fieldname(EN)
        .force_sync(EN)
        .finalize();


    auto & timer = hal::timer3;

    //鍥犱负鏄腑蹇冨榻愮殑椤堕儴瑙﹀彂 鎵€浠ラ鐜囩炕锟�?
    timer.init({
        .remap = hal::TIM3_REMAP_B4_B5_B0_B1,
        .count_freq = hal::NearestFreq(ISR_FREQ * 2),
        .count_mode = hal::TimerCountMode::CenterAlignedUpTrig
    })
            .unwrap()
        .alter_to_pins({
            hal::TimerChannelSelection::CH1,
            hal::TimerChannelSelection::CH2,
            hal::TimerChannelSelection::CH3,
        })
        .unwrap();
    timer.start();

    auto & pwm_pos = timer.oc<1>();
    auto & pwm_neg = timer.oc<2>();

    
    pwm_pos.init(Default);
    pwm_neg.init(Default);


    hal::adc1.init(
        {
            {hal::AdcChannelSelection::VREF, hal::AdcSampleCycles::T28_5}
        },{
            // {hal::AdcChannelSelection::CH4, hal::AdcSampleCycles::T28_5},
            {hal::AdcChannelSelection::CH4, hal::AdcSampleCycles::T28_5},
        }, {}
    );

    hal::adc1.set_injected_trigger(hal::AdcInjectedTrigger::T3CC4);
    hal::adc1.enable_auto_inject(DISEN);
    // hal::adc1.set_pga(AdcPga::X16);

    timer.set_trgo_source(hal::TimerTrgoSource::OC4R);

    timer.oc<4>().init([]{
        auto config = timer.oc<4>().default_config();
        return config;
    }());

    // timer.oc(4).cvr() = timer.arr() - 1; 
    // timer.oc(4).cvr() = int(timer.arr() * 0.1_r); 
    timer.oc<4>().cvr() = int(1); 
    
    LowpassFilter lpf{LowpassFilter::Config{
        .fc = 640,
        .fs = ISR_FREQ
    }};

    
    LowpassFilter lpf_mid{LowpassFilter::Config{
        .fc = 200,
        .fs = ISR_FREQ
    }};

    BandpassFilter bpf{BandpassFilter::Config{
        // .fl = 300,
        // .fh = 800,
        .fs = ISR_FREQ,
        .fl = 150,
        .fh = 400
    }};


    dsp::EdgeCounter ect;
    
    iq16 curr = 0;
    [[maybe_unused]]iq16 current_mid = 0;

    // IController pi_ctrl{
    //     IController::Config{
    //         .ki = 0.4_r,
    //         .out_min = 0.7_r,
    //         .out_max = 0.97_r,
    //         .fs = ISR_FREQ
    //     }
    // };

    // myPIController pi_ctrl{
    //     myPIController::Config{
    //         .kp = 0.0_r,
    //         .ki = 0.2_r,
    //         .out_min = 0.7_r,
    //         .out_max = 0.97_r,
    //         .fs = ISR_FREQ
    //     }
    // };

    // dsp::SlidingModeController pi_ctrl{{
    //     .c = 0.16_q24,
    //     .q = 0.0005_q24,
    //     // .c = 01.6_q24,
    //     // .q = 0.0000005_q24,

    //     .out_min = 0.7_r,
    //     .out_max = 0.97_r,

    //     .fs = ISR_FREQ
    // }};
    
    // digipw::PiController pi_ctrl{{
    //     .fs = ISR_FREQ
    //     .kp = 0.01_r,
    //     .ki = 0.01_r,
    //     .out_min = 0.7_r,
    //     .out_max = 0.97_r,
    // }};

    #if 0
    dsp::TrackingDifferentiatorOrdered<2> td{{
        // .r = 14.96_r,
        // .r = 7.9_r,
        // .r = 7.99_r,
        // .r = 48.00_r,
        // .r = 38.00_r,
        .r = 125.5_r,
        // .r = 6.5_r,
        .fs = ISR_FREQ
    }};

    #endif

    // volatile uint32_t exe_micros = 0;
    iq16 spd_targ = 0;
    iq16 pos_targ = 0;

    iq16 trackin_sig = 0;
    iq16 volt = 0;

    auto watch_gpio = hal::PA<3>().into();
    watch_gpio.mode_outpp();


    hal::adc1.register_nvic(hal::NvicPriorityCode::highest(),  EN);
    hal::adc1.enable_interrupt(hal::AdcIT::JEOC, EN);
    hal::adc1.set_isr_callback(
        [&](const hal::AdcEvent ev){
            switch(ev){
            case hal::AdcEvent::EndOfInjectedConversion:{
                watch_gpio.write(~watch_gpio.read());
                volt = hal::adc1.injected_conv_result(1);
                const auto current_raw = volt_2_current(volt);

                lpf.update(current_raw);
                lpf_mid.update(current_raw);
                // curr = lpf.get();
                curr = current_raw;
                watch_gpio.write(~watch_gpio.read());
                // bpf.update(current_raw);

                bpf.update(current_raw);
                current_mid = lpf_mid.get();

                ect.update(bool(bpf.output() > 0));

                [[maybe_unused]] const auto pos = ect.count() * 0.01_iq16;

                // static constexpr auto kp = 267.0_r;
                // static constexpr auto kd = 0.0_r;
                // const auto spd_cmd = kp * (pos_targ - pos) + kd * (spd_targ - spd);
                // pi_ctrl.update(spd_targ, spd);
                // pwm_pos = pi_ctrl.get();
                // pwm_pos = 0.87_r * abs(math::sinpu(time()));
                // pwm_pos = 0.7_r + 0.17_r * abs(math::sinpu(time()));
                // pwm_pos = 0.13_r + 0.817_r * abs(math::sinpu(time()));
                pwm_pos.set_dutycycle(0_iq16);
                // pwm_neg = LERP(0.32_r, 0.32_r, sin(time()) * 0.5_r + 0.5_r);
                // pwm_neg = LERP(0.32_r, 0.32_r, sin(time()) * 0.5_r + 0.5_r);
                pwm_neg.set_dutycycle(0.9_iq16);
                break;}
            default: break;
            }
        }
    );



    hal::BipolarityTimerOcPair motdrv{
        pwm_pos, pwm_neg
    };


    while(true){
        // const auto duty = sin(4 * time()) * 0.2_r + 0.7_r;
        // motdrv = duty;
        // pwm_neg = 0.5_r;
        // pwm_pos = ABS(duty);

        // pwm_pos = 0.9_r + 0.1_r * sin(5 * time());
        // spd_targ = 7.0_r + 3 * sin(5 * time());
        // spd_targ = 8.0_r + 1.0_r * ((sin(2.0_r * time())) > 0 ? 1 : -1);
        // spd_targ = 8.0_r + 1.0_r * math::sinpu(2.0_r * time());
        const auto now_secs = clock::seconds();

        #define TEST_MODE 1

        #if TEST_MODE == 0
        spd_targ = 12;
        pos_targ = 10.0_iq16 * now_secs + 2*frac(now_secs);
        #elif TEST_MODE == 1
        spd_targ = 7.0_iq16 + 1.0_iq16 * math::sinpu(1.3_iq16 * now_secs);
        pos_targ = 7.0_iq16 * now_secs + iq16(-1.0/6) * math::cospu(1.3_iq16 * now_secs);
        #endif
        // spd_targ = 9.0_r + 1.0_r * ((sin(1.0_r * time())) > 0 ? 1 : ;
        // spd_targ = 9.0_r + 1.0_r * -1;
        // spd_targ = 16.57_r;
        // trackin_sig = sign(sin(now_secs * 3));
        // trackin_sig = iq16(int(sin(now_secs * 3) * 32)) / 32;
        // trackin_sig = iq16(int(0.2_r * sin(now_secs * 3) * 32)) / 32;
        // trackin_sig = iq16(int(0.2_r * now_secs * 32)) / 32;
        // trackin_sig = 1/(1 + exp(4 * tpzpu(3 * now_secs)));
        trackin_sig = 10 * CLAMP2(math::sinpu(7 * now_secs), 0.5_iq16);
        // trackin_sig = tpzpu(t);
        
        // DEBUG_PRINTLN_IDLE(pos_targ, spd_targ, bpf.get(), volt, pi_ctrl.get(), bpf.get(), , exe_micros);
        // DEBUG_PRINTLN_IDLE(td.get(), lpf.get() * 90 ,volt,spd_targ, exe_micros);
        DEBUG_PRINTLN_IDLE(curr * 1000,current_mid * 1000, volt, curr > current_mid);
        // DEBUG_PRINTLN_IDLE(trackin_sig, td.get());
        // DEBUG_PRINTLN(bool(pwm_pos.io()), bool(pwm_neg.io()));
        
    }
}

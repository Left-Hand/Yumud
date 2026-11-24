#include "src/testbench/tb.h"
#include "core/clock/time.hpp"
#include "core/clock/clock.hpp"
#include "core/math/realmath.hpp"
#include "core/stream/ostream.hpp"
#include "core/utils/default.hpp"

#include "hal/conn/uart/hw_singleton.hpp"
#include "hal/gpio/pin.hpp"
#include "hal/timer/hw_singleton.hpp"

#include "core/sdk.hpp"

#include "drivers/Modem/dshot/dshot.hpp"


#define PWM_TB_GPIO
// #define PWM_TB_TIMEROC
// #define PWM_TB_CO


using namespace ymd;


//参考资料
// https://blog.csdn.net/weixin_49337111/article/details/135677928


void pwm_dma_tx_main(){
    auto & DBG_UART = hal::usart2;
    DBG_UART.init({
        .remap = hal::USART2_REMAP_PA2_PA3,
        // .baudrate = hal::NearestFreq(DEBUG_UART_BAUD),
        // .baudrate = hal::NearestFreq(6000000),
        .baudrate = hal::NearestFreq(576000),
        .tx_strategy = CommStrategy::Blocking,
    });

    DEBUGGER.retarget(&DBG_UART);
    DEBUGGER.build_config()
        .set_eps(4)
        .set_splitter(",")
        .no_brackets(EN)
        .no_fieldname(EN)
        .force_sync(EN)
        .finalize();
    // DEBUGGER.force_sync(EN);

    // auto & timer = hal::timer1;
    // timer.init({
    //     .remap = hal::TIM3_REMAP_B4_B5_B0_B1,
    //     // .count_freq = hal::NearestFreq(36000),
    //     .count_freq = hal::NearestFreq(20000),
    //     .count_mode = hal::TimerCountMode::Up
    // }).unwrap()
    // .alter_to_pins({
    //     hal::TimerChannelSelection::CH1,
    //     hal::TimerChannelSelection::CH2,
    // }).unwrap();
    // timer.enable_arr_sync(EN);
    // timer.bdtr().init({100ns});
    // // timer.enable_arr_sync(DISEN);
    // timer.start();
    
    
    // auto & oc1 = timer.oc<1>();
    // oc1.init(Default);
    // auto & oc2 = timer.oc<2>();
    // oc2.init(Default);
    // auto & oc3 = timer.oc<3>();


    auto & timer = hal::timer3;
    timer.init({
        .remap = hal::TIM3_REMAP_B4_B5_B0_B1,
        // .count_freq = hal::NearestFreq(36000),
        // .count_freq = hal::NearestFreq(20000),
        .count_freq = hal::NearestFreq(20000),
        .count_mode = hal::TimerCountMode::Up
    }).unwrap()
    .alter_to_pins({
        hal::TimerChannelSelection::CH1,
        hal::TimerChannelSelection::CH2,
        hal::TimerChannelSelection::CH3,
        hal::TimerChannelSelection::CH4,
    }).unwrap();
    timer.enable_arr_sync(EN);
    // timer.bdtr().init({100ns});
    // timer.enable_arr_sync(DISEN);

    TIM_ICInitTypeDef      TIM_ICInitStructure;    
    // TIM_TimeBaseInitTypeDef TIM_TimeBaseInitStructure;
    
    // TIM_TimeBaseInitStructure.TIM_Period = 65535;
    // TIM_TimeBaseInitStructure.TIM_Prescaler = 0;
    // TIM_TimeBaseInitStructure.TIM_ClockDivision = TIM_CKD_DIV1;
    // TIM_TimeBaseInitStructure.TIM_CounterMode = TIM_CounterMode_Up;
    // TIM_TimeBaseInitStructure.TIM_RepetitionCounter = 0;
    // TIM_TimeBaseInit(TIM3, &TIM_TimeBaseInitStructure);

    static constexpr auto priority = hal::NvicPriorityCode::from_pre_sub_d2(0, 1);
    lld::nvic_set_irqn_priority(TIM3_IRQn, priority);
    lld::nvic_enable_irqn(TIM3_IRQn, true);
    
    TIM_ICInitStructure.TIM_Channel = TIM_Channel_3;
    TIM_ICInitStructure.TIM_ICPolarity = TIM_ICPolarity_Rising;
    TIM_ICInitStructure.TIM_ICSelection = TIM_ICSelection_DirectTI;
    TIM_ICInitStructure.TIM_ICPrescaler = TIM_ICPSC_DIV1;


    //系数过大会导致锯齿严重 3比较合适
    // TIM_ICInitStructure.TIM_ICFilter = 0xF;
    // TIM_ICInitStructure.TIM_ICFilter = 0x1;
    // TIM_ICInitStructure.TIM_ICFilter = 0x3;
    TIM_ICInitStructure.TIM_ICFilter = 0x0;
    
    TIM_ICInit(TIM3, &TIM_ICInitStructure);
    

    TIM_DMACmd(TIM3, TIM_DMA_CC4, ENABLE);
    TIM_Cmd(TIM3, ENABLE);
    
    TIM_ITConfig(TIM3, TIM_IT_CC3, ENABLE);
    timer.start();
    auto & oc4 = timer.oc<4>();


    // DShotChannel ch1{oc3};
    drivers::dshot::DShotChannel ch2{oc4};

    // ch1.init();
    ch2.init();


    auto watch_pin_ = hal::PA<4>().into();
    watch_pin_.mode_outpp();

    volatile uint32_t high_val = 0;
    volatile uint32_t low_val = 0;
    volatile uint32_t trig_times = 0;

    hal::timer3.set_isr_callback([&](const hal::TimerEvent & event){
        switch(event){
            case hal::TimerEvent::CC3:{
                trig_times++;
                // if(is_up_edge == 1){
                //     high_val = TIM_GetCapture3(TIM3);
                //     TIM_OC3PolarityConfig(TIM3, TIM_ICPolarity_Falling);    //下降沿捕获    
                //     TIM_SetCounter(TIM3, 0);
                //     watch_pin_.set_low();
                //     is_up_edge = false;
                // }else{
                    low_val = TIM_GetCapture3(TIM3);
                //     TIM_OC3PolarityConfig(TIM3, TIM_ICPolarity_Rising);    //上升沿捕获
                //     watch_pin_.set_high();
                //     is_up_edge = true;
                // }
                break;
            }
            default: break;
        }
    });


    while(true){
        const auto now_secs = clock::seconds();

        // const auto dutycycle = 0.4_iq16 * iq16(math::sinpu(4 * now_secs)) + 0.5_iq16;
        // oc1.set_dutycycle(dutycycle);
        // oc2.set_dutycycle(dutycycle);
        const auto dutycycle = 0.4_iq16 * iq16(math::sinpu(4 * now_secs)) + 0.5_iq16;
        const auto dutycycle_int = static_cast<uint16_t>(600 * dutycycle);
        ch2.set_content(dutycycle_int);
        clock::delay(10ms);
        DEBUG_PRINTLN(
            // now_secs, 
            // oc1.cvr(), 
            // oc1.arr(), 
            // trig_cnt_, 
            // TIM3->CH1CVR,
            // TIM3->CH2CVR,
            trig_times,
            TIM3->CH3CVR,
            TIM3->CH4CVR,

            low_val,
            high_val
            // TIM1->CH1CVR,
            // TIM1->ATRLR

            // TIM3->CH4CVR
        );
    }

}
#include "src/testbench/tb.h"

#include "hal/conn/uart/hw_singleton.hpp"
#include "hal/gpio/pin.hpp"

#include "core/clock/clock.hpp"
#include "core/debug/debug.hpp"

#include "drivers/lidar/m10/m10_lidar.hpp"
#include "core/async/timer.hpp"

using namespace ymd;
using drivers::m10::M10_ParseReceiver;


void m10_main(){
    DEBUGGER_INST.init({
        .remap = hal::USART2_REMAP_PA2_PA3,
        .baudrate = hal::NearestFreq(576_KHz),
    });

    DEBUGGER.retarget(&DEBUGGER_INST);

    #if defined(CH32V20X)
    auto & m10_uart_ = hal::usart1;
    #elif defined(CH32V30X)
    auto & m10_uart_ = hal::usart2;

    #else
    static_assert(false, "Unsupported MCU");
    #endif

    using M10Event = drivers::m10::Event;

    uq24 last_turns_ = 0;
    auto m10_ev_handler = [&](const M10Event & ev){
        if(ev.is<M10Event::DataReady>()){
            const auto & packet = ev.unwrap_as<M10Event::DataReady>().sector;
            const auto turns = packet.start_angle.to_turns();
            const auto spin_rate = packet.spin_speed.to_tps();
            const auto meters = packet.distances[0].to_meters();

            DEBUG_PRINTLN(
                turns - last_turns_,
                spin_rate,
                meters
            );

            last_turns_ = turns;
        }else if(ev.is<M10Event::InvalidCrc>()){
            DEBUG_PRINTLN(ev.unwrap_as<M10Event::InvalidCrc>());
            PANIC{};
        }
    };

    auto m10_parser = M10_ParseReceiver(m10_ev_handler);
    m10_uart_.init({
        .remap = hal::USART1_REMAP_PA9_PA10,
        .baudrate = hal::NearestFreq(drivers::m10::DEFAULT_UART_BAUD)
    });


    auto red_led_pin_ = hal::PC<13>().into();
    auto blue_led_pin_ = hal::PC<14>().into();
    red_led_pin_.mode_outpp();
    blue_led_pin_.mode_outpp();

    auto blink_service_poller = [&]{

        red_led_pin_.write(BoolLevel::from((
            uint32_t(clock::millis().count()) % 200) > 100));
        blue_led_pin_.write(BoolLevel::from((
            uint32_t(clock::millis().count()) % 400) > 200));
    };

    m10_uart_.set_isr_callback([&](const hal::UartEvent ev){
        switch(ev.kind()){
            case hal::UartEvent::RxIdle:{
                while(m10_uart_.available()){
                    uint8_t byte;
                    const auto read_len = m10_uart_.try_read_byte(byte);
                    if(read_len == 0) break;
                    m10_parser.push_byte(byte);
                }
            }
                break;
            case hal::UartEvent::RxOverrun:{
                PANIC{};
            }
                break;
            default:
                break;
        }
    });



    while(true){


        blink_service_poller();

        static auto report_timer = async::RepeatTimer::from_duration(3ms);
        report_timer.invoke_if([&]{
            // DEBUG_PRINTLN_IDLE(received_bytes_cnt_);
            // if(bytes.size() == 0) return;
            // if(DEBUGGER.pending() != 0) return;
            // PANIC{bytes};

            // for(const auto byte : bytes){
            //     DEBUG_PRINT(byte);
            // }
    });
    }
}

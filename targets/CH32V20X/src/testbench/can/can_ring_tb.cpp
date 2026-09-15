#include "../tb.h"

#include "core/debug/debug.hpp"

#include "hal/conn/can/hw_singleton.hpp"
#include "hal/timer/hw_singleton.hpp"

#include "hal/gpio/pin.hpp"
#include "hal/conn/uart/hw_singleton.hpp"


using namespace ymd;

void can_ring_main(){
    DEBUGGER_INST.init({
        .remap = hal::USART2_REMAP_PA2_PA3,
        .baudrate = hal::NearestFreq(576_KHz), 
        .tx_strategy = CommStrategy::Blocking
    });

    DEBUGGER.retarget(&DEBUGGER_INST);
    DEBUGGER.build_config()
        .set_eps(4)
        .set_splitter(",")
        .no_brackets(EN)
        .no_fieldname(EN)
        .force_sync(EN)
        .finalize();
    
    auto led_pin_ = hal::PC<14>().into();
    led_pin_.mode_outpp();
    led_pin_.write(HIGH);

    auto & can = hal::can1;
    can.init({
        .remap = hal::CAN1_REMAP_PA12_PA11,
        .wiring_mode = hal::CanWiringMode::Loopback,
        .bit_timming = hal::CanNominalBitTimming(hal::CanBaudrate::_1M)
    });

    auto write_frame = [&](const hal::ClassicCanFrame & frame){
        DEBUG_PRINTLN("tx", frame);
        return can.try_write(frame);
    };

    static constexpr auto UNREACHABLE_FRAMES = std::to_array({
        hal::ClassicCanFrame::from_parts(
            hal::CanStdId::from_bits(0x100), 
            hal::ClassicCanPayload::from_list({0, 1, 3})
        ),
        hal::ClassicCanFrame::from_parts(
            hal::CanStdId::from_bits(0x300), 
            hal::ClassicCanPayload::from_bytes(std::bit_cast<std::array<uint8_t, 4>>(0x12345678))
        ),
        hal::ClassicCanFrame::from_parts(
            hal::CanExtId::from_bits(0x400), 
            hal::ClassicCanPayload::from_bytes(std::bit_cast<std::array<uint8_t, 4>>(0x12345678))
        )
    });

    static constexpr auto REACHABLE_FRAMES = std::to_array({
        hal::ClassicCanFrame::from_parts(
            hal::CanStdId::from_bits(0x200), 
            hal::ClassicCanPayload::from_list({0, 1, 2})
        ),
        hal::ClassicCanFrame::from_parts(
            hal::CanStdId::from_bits(0x200), 
            hal::ClassicCanPayload::from_bytes(std::bit_cast<std::array<uint8_t, 4>>(0x12345678))
        ),
    });

    while(true){
        for(const auto & frame : UNREACHABLE_FRAMES){
            write_frame(frame).examine();
            clock::delay(2ms);
        }

        for(const auto & frame : REACHABLE_FRAMES){
            write_frame(frame).examine();
            clock::delay(2ms);
        }

        clock::delay(10ms);

        if(can.available()){
            DEBUG_PRINTLN(can.available());
            while(can.available()){
                auto rx_frame = can.try_read().unwrap().clone();
                DEBUG_PRINTLN("rx", rx_frame);
            }
        }else{
            DEBUG_PRINTLN("no frame received");
        }

        clock::delay(200ms);
    }

}
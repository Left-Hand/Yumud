#include "src/testbench/tb.h"

#include "core/debug/debug.hpp"

#include "hal/conn/uart/hw_singleton.hpp"
#include "hal/conn/spi/hw_singleton.hpp"

#include "drivers/encoder/magnetic/VCE2755/vce2755.hpp"
#include "hal/gpio/pin.hpp"

using namespace ymd;
using namespace ymd::drivers;


void vce2755_main(){
    // DEBUGGER_INST.init(DEBUG_UART_BAUD, CommStrategy::Blocking);
    hal::usart2.init({
        .remap = hal::USART2_REMAP_PA2_PA3,
        .baudrate = hal::NearestFreq(576_KHz),
        .tx_strategy = CommStrategy::Blocking,
    });
    DEBUGGER.retarget(&DEBUGGER_INST);
    DEBUGGER.build_config()
        .set_eps(4)
        .set_splitter(",")
        .no_brackets(EN)
        .no_fieldname(EN)
        .force_sync(EN)
        .finalize();

    auto & spi = hal::spi2;

    spi.init({
        .remap = hal::SpiRemap::_0,
        .baudrate = hal::NearestFreq(18_MHz)
    });

    auto spi_cs_pin_ = hal::PB<12>().into().erase();
    spi_cs_pin_.mode_outpp();
    spi.bind_cs_pin(0_nth, spi_cs_pin_);
    VCE2755 vce2755{&spi, hal::SpiSlaveRank(0)};
    vce2755.init({
        .direction = CW
    }).examine();

    while(true){
        const auto angle_packet = vce2755.get_angle().examine();
        const auto lap_angle = angle_packet.parse().unwrap();
        DEBUG_PRINTLN(
            lap_angle.to_turns(),
            static_cast<int32_t>(lap_angle.to_turns().to_bits() >> (32 - 18))
        );
    }
}
#include "src/testbench/tb.h"
#include "core/debug/debug.hpp"

#include "hal/conn/spi/hw_singleton.hpp"
#include "hal/conn/uart/hw_singleton.hpp"

#include "drivers/opticalflow/PMW3901/PMW3901.hpp"
#include "hal/gpio/pin.hpp"


using namespace ymd;

using namespace ymd::drivers;

void pmw3901_main(){

    hal::usart2.init({
        .remap = hal::UartRemap::_0,
        .baudrate = hal::NearestFreq(576000),
    });
    DEBUGGER.retarget(&hal::usart2);
    DEBUGGER.build_config()
        .set_eps(4)
        .set_splitter(",")
        .no_brackets(EN)
        .no_fieldname(EN)
        .force_sync(EN)
        .finalize();
    DEBUG_PRINTLN(std::setprecision(4));

    auto & spi = hal::spi1;

    spi.init({
        .remap = hal::SpiRemap::_0,
        .baudrate = hal::NearestFreq(4_MHz)
    });
    auto spi_cs_pin_ = hal::PA<15>().into().erase();
    spi.bind_cs_pin(0_nth, spi_cs_pin_);
    PMW3901 pmw{&spi, hal::SpiSlaveRank(0)};
    pmw.init().unwrap();

    while(true){

        const auto begin_us = clock::micros();
        auto packet = pmw.update().unwrap();
        DEBUG_PRINTLN(clock::micros() - begin_us, packet.dx, packet.dy);
        clock::delay(1ms);
    }
}

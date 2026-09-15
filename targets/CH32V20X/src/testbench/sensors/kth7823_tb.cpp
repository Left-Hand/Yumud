#include "src/testbench/tb.h"

#include "core/debug/debug.hpp"

#include "hal/conn/uart/hw_singleton.hpp"
#include "hal/conn/spi/hw_singleton.hpp"

#include "drivers/encoder/magnetic/KTH7823/KTH7823.hpp"
#include "hal/gpio/pin.hpp"

using namespace ymd;
using namespace ymd::drivers;


void kth7823_main(){
    hal::usart2.init({
        .remap = hal::USART2_REMAP_PA2_PA3,
        .baudrate = hal::NearestFreq(576_KHz),
    });
    DEBUGGER.retarget(&DEBUGGER_INST);
    DEBUGGER.build_config()
        .set_eps(4)
        .set_splitter(",")
        .no_brackets(EN)
        .no_fieldname(EN)
        .force_sync(EN)
        .finalize();
    auto & spi = hal::spi1;
    spi.init({
        .remap = hal::SPI1_REMAP_PA5_PA6_PA7_PA4,
        .baudrate = hal::NearestFreq(9_MHz)
    });

    auto spi_cs_pin = hal::PA<15>().into().erase();
    spi.bind_cs_pin(0_nth, spi_cs_pin);

    kth7823::KTH7823 mag_enc{
        &spi, 
        hal::SpiSlaveRank(0)
    };

    while(true){
        const auto lap_angle = mag_enc.get_angle().examine();
        DEBUG_PRINTLN(lap_angle.to_turns());
        clock::delay(10ms);
    }
}
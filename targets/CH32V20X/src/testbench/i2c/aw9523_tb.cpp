#include "src/testbench/tb.h"

#include "core/debug/debug.hpp"

#include "hal/conn/uart/hw_singleton.hpp"
#include "hal/conn/i2c/soft/soft_i2c.hpp"
#include "hal/gpio/pin.hpp"

#include "drivers/ioexpand/AW9523/aw9523.hpp"

#include "core/math/realmath.hpp"
#include "core/clock/time.hpp"

using namespace ymd;
using namespace ymd::drivers;

#define DBG_UART hal::usart2
#define SCL_PIN hal::PB<0>()
#define SDA_PIN hal::PB<1>()

using drivers::AW9523;

void aw9523_main(){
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

    auto scl_pin_ = SCL_PIN.into().erase();
    auto sda_pin_ = SDA_PIN.into().erase();  
    hal::SoftI2c i2c = hal::SoftI2c{scl_pin_, sda_pin_};

    i2c.init({
        .baudrate = hal::NearestFreq(200_KHz)
    });

    AW9523 aw9523{&i2c};
    
    aw9523.init({
        .current_limit = AW9523::CurrentLimit::Low
    }).examine();

    aw9523.enable_led_mode(hal::PinMask::from_u16(0x0000))
        .examine();

    while(true){
        const auto dutycycle = (0.5_iq16 + 0.5_iq16 * math::sin(clock::seconds()));
        aw9523.set_led_current_dutycycle(
            hal::PinMask::from_u16(0xffff),
            dutycycle
        ).examine();
        clock::delay(5ms);
        DEBUG_PRINTLN(clock::millis(), dutycycle);
    }

}
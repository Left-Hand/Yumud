#include "core/debug/debug.hpp"

#include "hal/conn/uart/hw_singleton.hpp"
#include "hal/conn/i2c/soft/soft_i2c.hpp"
#include "hal/gpio/pin.hpp"

#include "src/testbench/tb.h"
#include "middlewares/algebra/vectors/vectorx.hpp"

#include "drivers/Adc/ADS7830/ads7830.hpp"

using namespace ymd;
using namespace ymd::drivers;

#define DBG_UART hal::usart2
#define SCL_PIN hal::PB<0>()
#define SDA_PIN hal::PB<1>()

using drivers::ADS7830;



void ads7830_main(){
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
    auto scl_pin = SCL_PIN.into().erase();
    auto sda_pin = SDA_PIN.into().erase();
    hal::SoftI2c i2c = hal::SoftI2c{scl_pin, sda_pin};

    i2c.init({
        .baudrate = hal::NearestFreq(400_KHz)
    });

    ADS7830 ads7830{&i2c, hal::I2cSlaveAddr<7>::from_u7(0b10010110 >> 1)};
    
    using SensorsValue = VectorX<uint8_t, ADS7830::CHANNEL_COUNT>;

    auto get_sensors_value = [&]() -> SensorsValue{
        SensorsValue result = SensorsValue::from_uninitialized();

        auto read_channel = [&](size_t i) -> uint8_t{
            return ads7830.read_pos_channel(
                ADS7830::ChannelSelection::from_nth(i).unwrap()
            ).examine().to_u8();
        };
    
        for (size_t i = 0; i < 4; i++){
            result[i] = read_channel(i + 4);
        }

        for (size_t i = 4; i < 8; i++){
            result[i] = read_channel(i - 4);
        }

        return result;        
    };


    ads7830.init().examine();
    const auto adc_data_bias = get_sensors_value();
    while(true){
        const auto adc_data = get_sensors_value();

        const auto gray_data = adc_data.substract_bounded(adc_data_bias);
        DEBUG_PRINTLN(gray_data > 15);
        clock::delay(5ms);
    }

}
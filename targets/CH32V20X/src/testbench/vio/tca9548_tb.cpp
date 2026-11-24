#include "../tb.h"

#include "core/debug/debug.hpp"

#include "hal/conn/i2c/soft/soft_i2c.hpp"
#include "hal/conn/uart/hw_singleton.hpp"
#include "hal/gpio/pin.hpp"

#include "drivers/busexpand/TCA9548A/TCA9548A.hpp"
#include "drivers/imu/MPU6050/MPU6050.hpp"


using namespace ymd;

#define UART hal::usart2
#define SCL_PIN hal::PA<12>()
#define SDA_PIN hal::PA<15>()

void tca9548_main(){

    UART.init({
        .remap = hal::UartRemap::_0,
        .baudrate = hal::NearestFreq(576_KHz), 
    });
    DEBUGGER.retarget(&UART);
    DEBUGGER.build_config()
        .set_eps(4)
        .set_splitter(",")
        .no_brackets(EN)
        .no_fieldname(EN)
        .force_sync(EN)
        .finalize();
    
    auto scl_pin_ = SCL_PIN.into().erase();
    auto sda_pin_ = SDA_PIN.into().erase();

    hal::SoftI2c i2c{scl_pin_, sda_pin_};

    i2c.init({hal::NearestFreq(400_KHz)});

    auto tca = drivers::TCA9548A(&i2c, hal::I2cSlaveAddr<7>::from_u7(0x70));

    auto & vi2c = tca[0];   

    auto & act_i2c = vi2c;

    using Mems = drivers::MPU6050;
    auto mpu = Mems{&act_i2c};
    
    mpu.init({
        .packge = Mems::Package::MPU6050,
        .acc_fs = Mems::AccFs::_2G,
        .gyr_fs = Mems::GyrFs::_1000deg
    }).examine();


    while(true){
        mpu.update().examine();
        DEBUG_PRINTLN(clock::millis(), mpu.get_acc().unwrap());
        DEBUG_PRINTLN(clock::millis(), tca.validate());
        clock::delay(20ms);
    }

}
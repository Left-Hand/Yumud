#include "core/debug/debug.hpp"

#include "hal/conn/uart/hw_singleton.hpp"
#include "hal/conn/i2c/soft/soft_i2c.hpp"
#include "hal/gpio/pin.hpp"

#include "src/testbench/tb.h"

#include "drivers/Proximeter/VL6180X/VL6180X.hpp"

using namespace ymd;
using namespace ymd::drivers;

#define UART hal::usart2
#define SCL_PIN hal::PB<0>()
#define SDA_PIN hal::PB<1>()

using drivers::VL6180X;

[[maybe_unused]]
static void vl6180x_range_single_shot_tb(VL6180X & vl6180){
    vl6180.init().unwrap();
    vl6180.configure_default().unwrap();

    vl6180.invoke_read_range().unwrap();
    while(true){
        DEBUG_PRINTLN(
            vl6180.read_range_millimeters().unwrap()
        );
    }
}

[[maybe_unused]]
static void vl6180x_range_single_shot_scaling_tb(VL6180X & vl6180){
    static constexpr auto SCALING = 2;

    vl6180.init().unwrap();
    vl6180.configure_default().unwrap();
    vl6180.set_scaling(SCALING).unwrap();

    vl6180.invoke_read_range().unwrap();
    while(true){

        const auto res = vl6180.read_range_millimeters();

        if(res.is_err()){
            // DEBUG_PRINTLN(res.unwrap_err());
        }else{
            DEBUG_PRINTLN(res.unwrap());
            vl6180.invoke_read_range().unwrap();
        }
        clock::delay(1ms);
    }
}


[[maybe_unused]]
static void vl6180x_range_interleaved_continuous_tb(VL6180X & vl6180){ 
    vl6180.init().unwrap();
    vl6180.configure_default().unwrap();

    // Reduce range max convergence time and ALS integration
    // time to 30 ms and 50 ms, respectively, to allow 10 Hz
    // operation (as suggested by table "Interleaved mode
    // limits (10 Hz operation)" in the datasheet).
    vl6180.set_max_convergence_time(30).unwrap();
    vl6180.set_inter_measurement_period(50).unwrap();


    // stop continuous mode if already active
    vl6180.stop_continuous().unwrap();
    // in case stopContinuous() triggered a single-shot
    // measurement, wait for it to complete
    clock::delay(1300ms);
    // start interleaved continuous mode with period of 100 ms
    vl6180.start_interleaved_continuous(100).unwrap();
    vl6180.start_ambient_continuous(100).unwrap();
    vl6180.start_range_continuous(100).unwrap();


    while(true){
        DEBUG_PRINTLN(
            vl6180.read_ambient().unwrap_or(114514),
            vl6180.read_range_millimeters().unwrap_or(114514)
        );
    }
}

void vl6180x_main(){
    DEBUGGER_INST.init({
        hal::USART2_REMAP_PA2_PA3,
        hal::NearestFreq(576000),
    });
    DEBUGGER.retarget(&UART);
    DEBUGGER.build_config()
        .set_eps(4)
        .set_splitter(",")
        .no_brackets(EN)
        .no_fieldname(EN)
        .force_sync(EN)
        .finalize();
    // DEBUGGER.no_brackets();
    auto scl_pin_ = SCL_PIN.into().erase();
    auto sda_pin_ = SDA_PIN.into().erase();
    hal::SoftI2c i2c{scl_pin_, sda_pin_};
    i2c.init({
        .baudrate = hal::NearestFreq(400_KHz)
    });



    // VL6180X vl6180{i2c, I2cSlaveAddr<7>::from_u7(0)};
    VL6180X vl6180{&i2c};

    // vl6180x_range_single_shot_tb(vl6180);
    vl6180x_range_single_shot_scaling_tb(vl6180);
    // vl6180x_range_interleaved_continuous_tb(vl6180);
}
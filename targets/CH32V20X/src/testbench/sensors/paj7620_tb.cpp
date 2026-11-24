#include "src/testbench/tb.h"
#include "hal/conn/i2c/soft/soft_i2c.hpp"
#include "core/debug/debug.hpp"
#include "hal/conn/uart/hw_singleton.hpp"
#include "hal/gpio/pin.hpp"

#include "drivers/Proximeter/PAJ7620/paj7620.hpp"

using namespace ymd;

using namespace ymd::drivers;

#define UART_DEST_FPGA 0
#define UART_DEST_PC 1

#define UART_DEST UART_DEST_PC
// #define UART_DEST UART_DEST_FPGA

#define SCL_PIN hal::PD<2>()
#define SDA_PIN hal::PC<12>()
void paj7620_main(){
    hal::usart2.init({
        .remap = hal::USART2_REMAP_PA2_PA3,
        .baudrate = hal::NearestFreq(576_KHz),
    });
    
    auto scl_pin_ = SCL_PIN.into().erase();
    auto sda_pin_ = SDA_PIN.into().erase();  

    hal::SoftI2c i2c = hal::SoftI2c{scl_pin_, sda_pin_};
    i2c.init({hal::NearestFreq(400_KHz)});


    PAJ7620 paj{&i2c};

    paj.init().examine();

    while(true){
        clock::delay(100ms);
        paj.update().examine();

        #if UART_DEST == UART_DEST_FPGA
        logger.write(paj.detect());
        #elif UART_DEST == UART_DEST_PC
        DEBUG_PRINTLN(
            paj.detect()
                .unwrap()
                .to_bitset()
        );
        #endif
        // DEBUG_PRINTLN(std::bitset<8>(6));
    }
    while(true);

    // while(true){
    //     servo_left.setRadian(0);
    //     servo_right.setRadian(0);
    // }
}
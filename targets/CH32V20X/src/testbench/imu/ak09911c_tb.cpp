#include "src/testbench/tb.h"

#include "core/debug/debug.hpp"
#include "core/math/realmath.hpp"

#include "hal/conn/i2c/soft/soft_i2c.hpp"
#include "hal/conn/i2c/i2cdrv.hpp"
#include "hal/timer/hw_singleton.hpp"
#include "hal/conn/uart/hw_singleton.hpp"
#include "hal/gpio/pin.hpp"

#include "drivers/imu/AK09911C/AK09911C.hpp"

#include "robots/gesture/mahony.hpp"

using namespace ymd;

using namespace ymd::drivers;

// #define UART usart2
#define UART hal::usart2
#define SCL_PIN hal::PB<3>()
#define SDA_PIN hal::PB<5>()

static constexpr uint ISR_FREQ = 100;
static constexpr auto INV_ISR_FREQ = (1.0_uq24 / ISR_FREQ);


static void ak09911c_test(drivers::AK09911C & aku){

    aku.init().examine();
    aku.set_mode(AK09911C::Mode::Cont4).examine();
    DEBUG_PRINTLN("app started");

    auto rotation = math::Quat<iq24>::from_uninitialized();
    auto measure = [&](){
        aku.update().examine();
        const auto dir = aku.read_mag().examine();
        rotation = rotation.slerp(math::Quat<iq24>::from_direction(dir), 0.05_iq16);
    };

    auto & timer = hal::timer1;
    timer.init({
        .remap = hal::TIM1_REMAP_A8_A9_A10_A11__B13_B14_B15,
        .count_freq = hal::NearestFreq(ISR_FREQ),
        .count_mode = hal::TimerCountMode::Up
    })        .unwrap()
        .alter_to_pins({
            hal::TimerChannelSelection::CH1,
            hal::TimerChannelSelection::CH2,
            hal::TimerChannelSelection::CH3,
        })
        .unwrap();
    


    timer.register_nvic<hal::TimerIT::Update>(hal::NvicPriorityCode::highest(),  EN);
    timer.enable_interrupt<hal::TimerIT::Update>(EN);
    timer.set_isr_callback([&](hal::TimerEvent ev){
        switch(ev){
        case hal::TimerEvent::Update:{
            measure();
            break;
        }
        default: break;
        }
    });
    
    timer.start();
    while(true){
        // DEBUG_PRINTLN(aku.update());
        DEBUG_PRINTLN(clock::millis(), rotation, aku.read_mag());
    }
}

void ak09911c_main(){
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

    auto scl_pin_ = SCL_PIN.into().erase();
    auto sda_pin_ = SDA_PIN.into().erase();

    hal::SoftI2c i2c{scl_pin_, sda_pin_};
    i2c.init({
        .baudrate = hal::NearestFreq(200_KHz)
    });

    clock::delay(200ms);


    AK09911C aku{&i2c};

    // auto & spi = spi1;
    // spi.init(18_MHz);
    // AK09911C aku = {SpiDrv(spi, spi.allocate_cs_pin(hal::PA<15>()).value())};

    ak09911c_test(aku);
}
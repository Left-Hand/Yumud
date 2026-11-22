#pragma once

#include "hal/gpio/pin.hpp"
#include "core/utils/Option.hpp"

namespace ymd::drivers{

namespace ttp229{
class TTP229{
public:
    hal::PinErased sck_pin;
    hal::PinErased sdo_pin;

    [[nodiscard]] uint16_t update(){
        uint16_t map = 0;
        sck_pin.set_low();

        for (size_t i = 0; i < 16; i++){
            sck_pin.set_high();
            sck_pin.set_low();
            map <<= 1; 
            map |= sdo_pin.read().to_bool();
        }

        return map;
    }
    bool is_idle(){
        return sdo_pin.read() == LOW;
    }
};


}


};
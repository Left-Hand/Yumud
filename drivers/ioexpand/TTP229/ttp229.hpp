#pragma once

#include "hal/gpio/pin.hpp"
#include "core/utils/Option.hpp"

namespace ymd::drivers{


class TTP229{
public:
    explicit TTP229(
        hal::PinErased sck_pin,
        hal::PinErased sdo_pin
    ):
        sck_pin_(sck_pin), 
        sdo_pin_(sdo_pin){;}

    ~TTP229(){;}

    void update();
    [[nodiscard]] bool is_idle();
    Option<uint8_t> get_num(){return num_;}
private:
    Option<uint8_t> num_ = None;
    uint16_t map_ = 0;
    hal::PinErased sck_pin_;
    hal::PinErased sdo_pin_;
};

};
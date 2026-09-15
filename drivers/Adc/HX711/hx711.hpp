#pragma once


#include "core/math/real.hpp"
#include "hal/gpio/gpio.hpp"


namespace ymd::hal{
    class Gpio;
};

namespace ymd::drivers{


struct HX711_Prelude{
    enum class [[nodiscard]] ConvType:uint8_t{
        A128 = 1, B32 = 2, A64 = 3
    };
    static constexpr iq16 GRAVITY_G = iq16(9.8);
};


struct HX711_Transport{
    hal::PinErased  sck_pin;
    hal::PinErased  sdo_pin;

    uint32_t read_data(const HX711_Prelude::ConvType conv_type);
};




class HX711 final:public HX711_Prelude{

public:
    explicit HX711(
        hal::PinErased  sck_pin, 
        hal::PinErased  sdo_pin
    ):
        transport_(sck_pin, sdo_pin){;}

    void init();
    bool is_idle();

    void update(){
        if(is_idle()) last_bits_ = read_data();
    }

    void inverse(const Enable en){
        inversed = (en == EN);
    }
    void compensate(){
        while(!is_idle());
        update();
        zero_offset_ = last_bits_;
    }

    int32_t get_weight_data(){
        return inversed ? int32_t(last_bits_ - zero_offset_) : int32_t(zero_offset_ - last_bits_);
    }


    void set_conv_type(const ConvType convtype){
        conv_type_ = convtype;
    }
private:
    HX711_Transport transport_;
    ConvType conv_type_ = ConvType::A128;

    uint32_t last_bits_;
    uint32_t zero_offset_;
    bool inversed = false;
    uint32_t read_data(void);
};

}
#pragma once

#include "gpio_primitive.hpp"
#include "gpio_lld.hpp"

namespace ymd::hal{
struct [[nodiscard]] PinCrtpBase{



    void mode_outpp(this auto && self){self.set_mode(GpioMode::OutPP);}
    void mode_outod(this auto && self){self.set_mode(GpioMode::OutOD);}
    void mode_afpp(this auto && self){self.set_mode(GpioMode::OutAfPP);}
    void mode_afod(this auto && self){self.set_mode(GpioMode::OutAfOD);}
    void mode_inana(this auto && self){self.set_mode(GpioMode::InAnalog);}
    void mode_inflt(this auto && self){self.set_mode(GpioMode::InFloating);}
    void mode_inpu(this auto && self){self.set_mode(GpioMode::InPullUP);}
    void mode_inpd(this auto && self){self.set_mode(GpioMode::InPullDN);}

    void set_high(this auto && self){
        const auto mask = (1u << self.pin_index_adjusted());
        lld::gpio_set_high(self.p_inst(), mask);
    }

    void set_low(this auto && self){
        const auto mask = (1u << self.pin_index_adjusted());
        lld::gpio_set_low(self.p_inst(), mask);
    }


    void write(this auto && self, const BoolLevel val){
        const auto mask = (1u << self.pin_index_adjusted());
        lld::gpio_write_one(self.p_inst(), mask, val);
    }


    template<typename Self>
    Self & operator = (this Self && self, const BoolLevel level){
        self.write(level);
        return self;
    }


    BoolLevel read(this auto && self){
        const auto mask = (1u << self.pin_index_adjusted());
        return BoolLevel::from(lld::gpio_read_all(self.p_inst()) & mask);
    }

    [[nodiscard]] bool is_low(this auto && self) noexcept {
        return self.read() == BoolLevel::LOW;}

    [[nodiscard]] bool is_high(this auto && self) noexcept {
        return self.read() == BoolLevel::HIGH;}
};

}
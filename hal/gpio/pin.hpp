#pragma once

#include "pin_base.hpp"
#include "gpio_primitive.hpp"
#include "gpio_lld.hpp"


namespace ymd::hal{

struct [[nodiscard]] PinErased final: public PinCrtpBase{
public:
    //nonnull


    static PinErased with_adjust(void * _p_inst, size_t _pin_index) noexcept{
        return from_raw_parts(
            _p_inst,
            lld::gpio_fix_index(_p_inst, _pin_index)
        );
    }

    static PinErased from_raw_parts(void * _p_inst, size_t _pin_index_adjusted) noexcept{
        PinErased self;
        self.p_inst_ = _p_inst;
        self.pin_index_adjusted_ = _pin_index_adjusted;
        return self;
    }

    [[nodiscard]] void * p_inst() const noexcept {return p_inst_;}
    [[nodiscard]] size_t pin_index_adjusted() const noexcept {return pin_index_adjusted_;}

    void set_mode(const GpioMode mode) noexcept{
        lld::gpio_set_mode(p_inst_, pin_index_adjusted_, mode);
    }

private:
    void * p_inst_;

    size_t pin_index_adjusted_;
};

struct [[nodiscard]] NullablePinErased final{
public:
    //maynull
    void * p_inst;

    size_t pin_index_adjusted;

    NullablePinErased(PinErased sanitized){
        *this = from(sanitized);
    }

    NullablePinErased() = default;

    static auto from(PinErased sanitized) -> NullablePinErased{
        NullablePinErased self;
        self.p_inst = sanitized.p_inst();
        self.pin_index_adjusted = sanitized.pin_index_adjusted();
        return self;
    }

    static NullablePinErased with_adjust(void * _p_inst, size_t _pin_index) noexcept{
        NullablePinErased self;
        self.p_inst = _p_inst;
        self.pin_index_adjusted = lld::gpio_fix_index(_p_inst, _pin_index);
        return self;
    }

    constexpr void set_null() noexcept{
        p_inst = nullptr;
        pin_index_adjusted = 0;
    }

    static constexpr NullablePinErased from_null() noexcept{
        NullablePinErased self;
        self.set_null();
        return self;
    }

    constexpr bool is_null() const noexcept{
        return p_inst == nullptr;
    }

    constexpr PinErased unwrap_unchecked() const noexcept{
        return PinErased::from_raw_parts(p_inst, pin_index_adjusted);
    }
};




template<PortSource PORT_SRC , size_t PIN_INDEX>
struct [[nodiscard]] Pin final: public PinCrtpBase{



    Pin():
        p_inst_(lld::portsource_to_inst(PORT_SRC)),
        pin_index_adjusted_(lld::gpio_fix_index(p_inst_, PIN_INDEX)){;}


    void set_mode(const GpioMode mode){
        lld::gpio_set_mode(p_inst_, pin_index_adjusted_, mode);
    }
    
    PinErased erase(){
        return PinErased::from_raw_parts(p_inst_, pin_index_adjusted_);
    }

    [[nodiscard]] void * p_inst() const noexcept {return p_inst_;}
    [[nodiscard]] size_t pin_index_adjusted() const noexcept {return pin_index_adjusted_;}

private:
    void * p_inst_;
    size_t pin_index_adjusted_;

    friend struct PinErased;
};

template<PortSource PORT_SRC , size_t PIN_INDEX>
struct [[nodiscard]] PinTag final{
    auto into() const {
        return Pin<PORT_SRC, PIN_INDEX>();
    }
};


template<size_t I>
requires (I < 16)
static constexpr auto PA(){
    return PinTag<PortSource('A'), I>();
}

template<size_t I>
requires (I < 16)
static constexpr auto PB(){
    return PinTag<PortSource('B'), I>();
}

template<size_t I>
requires (I < 16)
static constexpr auto PC(){
    return PinTag<PortSource('C'), I>();
}

template<size_t I>
requires (I < 16)
static constexpr auto PD(){
    return PinTag<PortSource('D'), I>();
}

template<size_t I>
requires (I < 16)
static constexpr auto PE(){
    return PinTag<PortSource('E'), I>();
}

}
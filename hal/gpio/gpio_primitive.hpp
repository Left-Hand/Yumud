#pragma once

#include <cstdint>
#include <cstddef>
#include <bit>
#include "core/constants/enums.hpp"
#include "core/utils/nth.hpp"


namespace ymd::hal{

using PortSource = char;
// enum class [[nodiscard]] PortSource:uint8_t{
//     PA = 'A',
//     PB = 'B',
//     PC = 'C',
//     PD = 'D',
//     PE = 'E',
//     PF = 'F'
// };


struct [[nodiscard]] PinMask{
public:
    uint16_t bits;

    [[nodiscard]] static constexpr PinMask zero(){
        PinMask self;
        self.bits = 0;
        return self;
    }

    [[nodiscard]] static constexpr PinMask from_bits(uint16_t b){
        PinMask self;
        self.bits = b;
        return self;
    }

    [[nodiscard]] static constexpr PinMask from_u16(uint16_t b){
        return from_bits(b);
    }


    [[nodiscard]] constexpr bool test(Nth nth) const noexcept {
        return bits & (1 << nth.count());
    }

    [[nodiscard]] constexpr PinMask modify(Nth nth, const BoolLevel level) const noexcept {
        if(level == HIGH) return PinMask::from_bits(bits | (1 << nth.count()));
        else return PinMask::from_bits(bits & (~(1 << nth.count())));
    }

    [[nodiscard]] constexpr PinMask set_bit(Nth nth) const noexcept {
        return PinMask::from_bits(bits | (1 << nth.count()));
    }

    [[nodiscard]] constexpr PinMask clr_bit(Nth nth) const noexcept {
        return PinMask::from_bits(bits & (~(1 << nth.count())));
    }

    [[nodiscard]] constexpr PinMask operator | (const PinMask other) const noexcept {
        return PinMask::from_bits(bits | other.bits);
    }

    [[nodiscard]] constexpr PinMask operator & (const PinMask other) const noexcept {
        return PinMask::from_bits(bits & other.bits);
    }

    [[nodiscard]] constexpr PinMask operator ~() const noexcept {
        return PinMask::from_bits(~bits);
    }

    [[nodiscard]] constexpr bool operator == (const PinMask & other) const noexcept {
        return  bits == other.bits;
    }

    [[nodiscard]] explicit constexpr operator bool() const noexcept {
        return bits;
    }

    [[nodiscard]] constexpr bool any() const noexcept {
        return bits;
    }

    [[nodiscard]] constexpr uint16_t to_u16() const noexcept {
        return bits;
    }
};


enum class [[nodiscard]] PinName:uint8_t{
    #define PINNAME_CREATE_TEMPLATE(x, n)\
    P##x##0 = n | 0b00000, P##x##1, P##x##2, P##x##3, P##x##4, P##x##5, P##x##6, P##x##7,\
    P##x##8, P##x##9, P##x##10, P##x##11, P##x##12, P##x##13, P##x##14, P##x##15,\
    P##x##16, P##x##17, P##x##18, P##x##19, P##x##20, P##x##21, P##x##22, P##x##23,\
    P##x##24, P##x##25, P##x##26, P##x##27, P##x##28, P##x##29, P##x##30, P##x##31\

    #ifdef GPIOA_PRESENT
    PINNAME_CREATE_TEMPLATE(A, 0)
    #endif

    #ifdef GPIOB_PRESENT
    ,
    PINNAME_CREATE_TEMPLATE(B, 1)
    #endif

    #ifdef GPIOC_PRESENT
    ,
    PINNAME_CREATE_TEMPLATE(C, 2)
    #endif

    #ifdef GPIOD_PRESENT
    ,
    PINNAME_CREATE_TEMPLATE(D, 3)
    #endif

    #ifdef GPIOE_PRESENT
    ,
    PINNAME_CREATE_TEMPLATE(E, 4)
    #endif

    #ifdef GPIOF_PRESENT
    ,
    PINNAME_CREATE_TEMPLATE(F, 5)
    #endif

    #ifdef GPIOG_PRESENT
    ,
    PINNAME_CREATE_TEMPLATE(G, 6)
    #endif
};

class [[nodiscard]] GpioMode{
public:
    enum class [[nodiscard]] Kind:uint8_t{
        InAnalog = 0b0000,
        InFloating = 0b0100,
        InPullUP = 0b1000,
        InPullDN = 0b1100,
        OutPP = 0b0011,
        OutOD = 0b0111,
        OutAfPP = 0b1011,
        OutAfOD = 0b1111
    };
    using enum Kind;

    constexpr GpioMode(const Kind kind):kind_(kind){;}

    [[nodiscard]] constexpr bool operator ==(const Kind kind) const 
        {return kind_ == kind;}
    [[nodiscard]] constexpr bool operator ==(const GpioMode other) const
        {return kind_ == other.kind_;}
    [[nodiscard]] constexpr bool is_input() const noexcept {
        return (kind_ == InAnalog) 
        || (kind_ == InFloating) 
        || (kind_ == InPullUP) 
        || (kind_ == InPullDN);
    }

    [[nodiscard]] constexpr bool is_output() const noexcept {
        return (kind_ == OutPP)
        || (kind_ == OutOD)
        || (kind_ == OutAfPP)
        || (kind_ == OutAfOD);
    }

    [[nodiscard]] constexpr bool is_outpp() const noexcept {
        return (kind_ == OutPP)
        || (kind_ == OutAfPP);
    }

    [[nodiscard]] constexpr bool is_outod() const noexcept {
        return (kind_ == OutOD)
        || (kind_ == OutAfOD);
    }

    [[nodiscard]] constexpr uint8_t to_u8() const noexcept {
        return std::bit_cast<uint8_t>(kind_);
    }
private:
    Kind kind_;
};

}


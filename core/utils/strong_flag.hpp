#pragma once

#include <cstdint>

namespace ymd{


//强烈谴责标准委员会的std::ios::fmtflags之流把enum借作积类型的罪行
template<typename Bits, typename Derived>
struct [[nodiscard]] alignas(sizeof(Bits)) StrongFlagBase /* final */{
    Bits bits;

    static constexpr Derived from_bits(Bits bits){
        Derived self;
        self.bits = bits;
        return self;
    }

    friend constexpr Derived operator |(StrongFlagBase<Bits, Derived> self, const Derived other) {
        return {Bits(self.bits | other.bits)};
    }

    friend constexpr Derived operator |(Derived self, const StrongFlagBase<Bits, Derived> other) {
        return {Bits(self.bits | other.bits)};
    }

    friend constexpr Derived operator |(Derived self, const Derived other) {
        return {Bits(self.bits | other.bits)};
    }

    friend constexpr Derived operator &(StrongFlagBase<Bits, Derived> self, const Derived other) {
        return {Bits(self.bits & other.bits)};
    }

    friend constexpr Derived operator &(Derived self, const StrongFlagBase<Bits, Derived> other) {
        return {Bits(self.bits & other.bits)};
    }

    friend constexpr Derived operator &(Derived self, const Derived other) {
        return {Bits(self.bits & other.bits)};
    }

    template<typename Self>
    constexpr Self operator ~(this const Self self) {
        return {Bits(~self.bits)};
    }

    template<typename Self>
    [[nodiscard]] constexpr explicit 
    operator bool(this const Self self) {
        return bool(self.bits);
    }
};

template<typename Derived>
using StrongFlag8Base = StrongFlagBase<uint8_t, Derived>;

template<typename Derived>
using StrongFlag16Base = StrongFlagBase<uint16_t, Derived>;

template<typename Derived>
using StrongFlag32Base = StrongFlagBase<uint32_t, Derived>;
}
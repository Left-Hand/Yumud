#pragma once

#include <cstdint>
#include <cstddef>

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

    static constexpr Derived zero(){
        return from_bits(Bits(0));
    }

    constexpr Bits to_bits() const {
        return bits;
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
    constexpr Self operator <<(this const Self self, size_t shifts) {
        return {Bits(self.bits << shifts)};
    }

    template<typename Self>
    constexpr Self operator >>(this const Self self, size_t shifts) {
        return {Bits(self.bits >> shifts)};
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
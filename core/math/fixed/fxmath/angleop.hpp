#pragma once

#include "port.hpp"
#include "../fixed.hpp"
#include <cstddef>


#ifndef M_PI
#define M_PI (3.1415926535897932384626433832795028841971693993751058209749445923078164062862089986280L)
#endif


namespace ymd::math{


template<size_t Q, typename D>
requires (sizeof(D) == 4)
DEF_FXMATH_DECLARE_LEAN4_PROVEN
DEF_FXMATH_ATTRIBUTE_INLINE_FUNC
static constexpr fixed<32, uint32_t> pu_to_uq32(const fixed<Q, D> x){
    const uint32_t unsigned_bits = [&] -> uint32_t{
        if constexpr(std::is_signed_v<D>){
            return std::bit_cast<uint32_t>(x.to_bits());
        } else {
            return x.to_bits();
        }
    }();
    
    const uint32_t shifted_bits = unsigned_bits << (32 - Q);
    return fixed<32, uint32_t>::from_bits(shifted_bits);
}

template<size_t Q, typename D>
requires (sizeof(D) == 4)
DEF_FXMATH_DECLARE_LEAN4_PROVEN
DEF_FXMATH_ATTRIBUTE_INLINE_FUNC
static constexpr fixed<32, uint32_t> rad_to_uq32(const fixed<Q, D> x){
    // \frac{4}{2\pi}\cdot2^{32} = 2734261102.30573
    constexpr uint64_t UQ32_FACTOR_BITS = 2734261102;
    static constexpr size_t RIGHT_SHIFTS = Q + 2;

    auto safe_shift = []<typename T>(const T bits) -> T{
        if constexpr(RIGHT_SHIFTS >= 64) return 0; 
        return static_cast<T>(bits >> RIGHT_SHIFTS);
    };

    if constexpr(std::is_signed_v<D>){
        const int64_t product = static_cast<int64_t>(UQ32_FACTOR_BITS) * int32_t(x.to_bits());
        const int64_t shifted = safe_shift(product);
        return fixed<32, uint32_t>::from_bits(static_cast<uint32_t>(shifted));
    } else {
        const uint64_t product = static_cast<uint64_t>(UQ32_FACTOR_BITS) * uint32_t(x.to_bits());
        const uint64_t shifted = safe_shift(product);
        return fixed<32, uint32_t>::from_bits(static_cast<uint32_t>(shifted));
    }
}

template<size_t Q, typename D>
requires (sizeof(D) == 4)
DEF_FXMATH_DECLARE_LEAN4_PROVEN
DEF_FXMATH_ATTRIBUTE_INLINE_FUNC
static constexpr fixed<32, uint32_t> deg_to_uq32(const fixed<Q, D> x){
    // \frac{256}{360}\cdot2^{32} = 3054198966.04444
    constexpr uint64_t UQ32_FACTOR_BITS = 3054198966;
    static constexpr size_t RIGHT_SHIFTS = Q + 8;

    auto safe_shift = []<typename T>(const T bits) -> T{
        if constexpr(RIGHT_SHIFTS >= 64) return 0; 
        return static_cast<T>(bits >> RIGHT_SHIFTS);
    };

    if constexpr(std::is_signed_v<D>){
        const int64_t product = static_cast<int64_t>(UQ32_FACTOR_BITS) * int32_t(x.to_bits());
        const int64_t shifted = safe_shift(product);
        return fixed<32, uint32_t>::from_bits(static_cast<uint32_t>(shifted));
    } else {
        const uint64_t product = static_cast<uint64_t>(UQ32_FACTOR_BITS) * uint32_t(x.to_bits());
        const uint64_t shifted = safe_shift(product);
        return fixed<32, uint32_t>::from_bits(static_cast<uint32_t>(shifted));
    }
}

__attribute__((const, always_inline)) 
DEF_FXMATH_DECLARE_LEAN4_PROVEN
DEF_FXMATH_ATTRIBUTE_INLINE_FUNC
static constexpr fixed<29, int32_t> uq32_to_rad(const fixed<32, uint32_t> x){
    // 2^{29}\cdot2\pi = 3373259426.13050;
    constexpr uint32_t FACTOR_BITS = 3373259426;

    const int32_t signed_iq32_bits = std::bit_cast<int32_t>(x.to_bits());
    const int32_t result_iq29_bits = (int64_t(signed_iq32_bits) * FACTOR_BITS) >> 32;
    return fixed<29, int32_t>::from_bits(result_iq29_bits);
}



}
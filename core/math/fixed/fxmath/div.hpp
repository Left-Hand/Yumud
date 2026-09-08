#pragma once

#include "constants.hpp"
#include "port.hpp"

namespace ymd::fxmath::impl{


template<size_t ITER_TIMES>
DEF_FXMATH_DECLARE_LEAN4_PROVEN
DEF_FXMATH_ATTRIBUTE_INLINE_FUNC
static constexpr uint32_t div_poly(uint32_t uq32_input2){
    int32_t lut_index = (uq32_input2 >> 25) - 64;
    DEF_FXMATH_ASSUME(lut_index >= 0);
    DEF_FXMATH_ASSUME(lut_index < 64);

    const uint32_t lut_item = (uint32_t)IQ6DIV_LOOPUP[lut_index];
    DEF_FXMATH_ASSUME(lut_item < (1u << 7));
    uint32_t uq31_guess = lut_item << 25;

    auto do_iter = [&](){
        uint32_t temp = intrinsics::mul32hu(uq31_guess, uq32_input2);
        uint32_t uq30_guess = intrinsics::mul32hu(uq31_guess, uint32_t(-(temp)));
        DEF_FXMATH_ASSUME((uq30_guess >> 31) == 0);
        uq31_guess = uq30_guess << 1;
    };

    do_iter();
    do_iter();
    if constexpr(ITER_TIMES >= 3) do_iter();

    return uq31_guess;
}


template<size_t Q>
DEF_FXMATH_DECLARE_LEAN4_PROVEN
DEF_FXMATH_ATTRIBUTE_INLINE_FUNC
static constexpr auto div_core_parts(uint32_t arg1, uint32_t arg2){
    struct Result{
        uint32_t r;
        bool sat_hi;
    };
    const size_t leading_zeros = intrinsics::clz32_nonzero(arg2);
    const uint32_t uq32_input2 = arg2 << leading_zeros;
    constexpr size_t ITER_TIMES = (Q > 14) ? 3 : 2;
    const uint32_t uq32_ratio = div_poly<ITER_TIMES>(uq32_input2);
    const int32_t left_shifts = ((int32_t(Q) - 31) + int32_t(leading_zeros));
    if (left_shifts <= 0) {
        const uint32_t lo = (left_shifts < 0) ? (arg1 >> (-left_shifts)) : arg1;
        const uint32_t r = intrinsics::mul32hu(lo, uq32_ratio);
        const bool sat_hi = false;
        return Result{r, sat_hi};
    } else {
        const uint32_t hi = arg1 >> (32 - left_shifts);
        const uint32_t lo = (left_shifts == 32) ? 0u : (arg1 << left_shifts);
        const uint32_t t = intrinsics::mul32(hi, uq32_ratio);   /* hi·ratio 低 32 */
        const uint32_t c = intrinsics::mul32hu(hi, uq32_ratio); /* hi·ratio 高 32 */
        const uint32_t u = intrinsics::mul32hu(lo, uq32_ratio); /* lo·ratio 高 32 */
        const uint32_t rl = t + u;
        const bool carry = (rl < t);
        const uint32_t r = rl;
        const bool sat_hi = (c + uint32_t(carry)) > 0;
        return Result{r, sat_hi};
    }
}



template<size_t Q, bool NEVER_SAT = false>
DEF_FXMATH_DECLARE_LEAN4_PROVEN
DEF_FXMATH_ATTRIBUTE_HOT_FUNC
constexpr int32_t div32i_nonzero(int32_t arg1, int32_t arg2){
    const bool is_inverted = (arg1 ^ arg2) >> 31;


    auto safe_abs_i32 = [](int32_t x) -> uint32_t{
        const uint32_t u = std::bit_cast<uint32_t>(x);
        const uint32_t sign = u >> 31;
        return (u ^ -sign) + sign;   // 等价于 (x<0 ? -x : x)
    };


    const uint32_t abs_a = safe_abs_i32(arg1);
    const uint32_t abs_b = safe_abs_i32(arg2);

    const auto [r, sat_hi] = div_core_parts<Q>(abs_a, abs_b);

    if (is_inverted) {
        /* 负结果：result+1 ≤ 2^31（-2^31 可表示）；超过才饱和 INT32_MIN */
        if constexpr (not NEVER_SAT){
            if (sat_hi || r >= 0x80000000u) return INT32_MIN;
        }
        return (int32_t)(0u - (r + 1));   /* 无符号补码取负，含 -2^31 边界 */
    } else {
        /* 正结果：result+1 ≤ 2^31-1；超过饱和 INT32_MAX */
        if constexpr (not NEVER_SAT){
            if (sat_hi || r >= 0x7FFFFFFFu) return INT32_MAX;
        }
        return (int32_t)(r + 1);
    }
}

template<size_t Q, bool NEVER_SAT = false>
DEF_FXMATH_DECLARE_LEAN4_PROVEN
DEF_FXMATH_ATTRIBUTE_HOT_FUNC
constexpr uint32_t div32u_nonzero(uint32_t arg1, uint32_t arg2){
    const auto [r, sat_hi] = div_core_parts<Q>(arg1, arg2);
    if constexpr(not NEVER_SAT){
        /* result = (sat_hi·2^32 + r) + 1；≥ 2^32 或 +1 回绕 → 饱和 0xFFFFFFFF */
        if (sat_hi || r == 0xFFFFFFFFu) return 0xFFFFFFFFu;
    }
    return r + 1;
}

template<size_t Q, bool NEVER_SAT = false>
DEF_FXMATH_DECLARE_LEAN4_PROVEN
DEF_FXMATH_ATTRIBUTE_HOT_FUNC
constexpr uint32_t rcp32u_nonzero(uint32_t arg){
    if constexpr(Q == 32) return UINT32_MAX;
    constexpr uint32_t ONE = [&] -> uint32_t {
        if constexpr(Q == 32) return UINT32_MAX;
        else return uint32_t(uint32_t(1) << Q);
    }();

    const auto [r, sat_hi] = div_core_parts<32>(ONE, arg);
    if constexpr(not NEVER_SAT){
        /* result = (sat_hi·2^32 + r) + 1；≥ 2^32 或 +1 回绕 → 饱和 0xFFFFFFFF */
        if (sat_hi || r == 0xFFFFFFFFu) return 0xFFFFFFFFu;
    }
    return r + 1;
}


}

namespace ymd::math{

template<size_t Q, typename T>
struct fixed;

template<size_t Q>
constexpr fixed<Q, uint32_t> rcp(const fixed<Q, uint32_t> x) {
    return fixed<Q, uint32_t>::from_bits(fxmath::impl::rcp32u_nonzero<Q>(x.to_bits()));
}
}

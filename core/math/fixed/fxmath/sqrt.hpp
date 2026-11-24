#pragma once

#include "port.hpp"
#include "constants.hpp"

namespace ymd::fxmath::impl{
enum class [[nodiscard]] SqrtNormStrategy {
    SQRT,
    ISQRT,
    MAG,
    IMAG
};

struct alignas(size_t) [[nodiscard]] SqrtIntermediate final{
    // ≥ 0x40000000
    uint32_t uq32_input;

    int32_t exponent;

    template<size_t Q, const SqrtNormStrategy STRATEGY>
    DEF_FXMATH_DECLARE_LEAN4_PROVEN
    DEF_FXMATH_ATTRIBUTE_INLINE_FUNC
    static constexpr SqrtIntermediate 
    from_sqrt32u_nonzero(uint32_t uqn_input_x) noexcept {
        static_assert((STRATEGY == SqrtNormStrategy::SQRT) or (STRATEGY == SqrtNormStrategy::ISQRT));

        //when Q is odd, convert it to even call
        if constexpr((32 - Q) % 2 == 1) {
            if (0x8000'0000 & uqn_input_x){
                return _from_sqrt32u_nonzero_qeven<STRATEGY>(uqn_input_x >> 1, Q - 1);
            }else{
                return _from_sqrt32u_nonzero_qeven<STRATEGY>(uqn_input_x << 1, Q + 1);
            }
        }
        return _from_sqrt32u_nonzero_qeven<STRATEGY>(uqn_input_x, Q);
    }

    template<const SqrtNormStrategy STRATEGY>
    DEF_FXMATH_DECLARE_LEAN4_PROVEN
    DEF_FXMATH_ATTRIBUTE_INLINE_FUNC
    static constexpr SqrtIntermediate 
    _from_sqrt32u_nonzero_qeven(uint32_t uqn_input_x, size_t Q) noexcept  {
        static_assert((STRATEGY == SqrtNormStrategy::SQRT) or (STRATEGY == SqrtNormStrategy::ISQRT));

        int32_t exponent;

        /* start with positive exponent for sqrt */
        if constexpr(STRATEGY == SqrtNormStrategy::SQRT) {
            exponent = (32 - Q) >> 1;
        }else {
            /* start with negative exponent for isqrt */
            exponent = -((32 - int32_t(Q)) >> 1);
        }

        if (uqn_input_x < 0x40000000){
            DEF_FXMATH_ASSUME(uqn_input_x != 0);
            const int32_t leading_zeros = intrinsics::clz32_nonzero(uqn_input_x);
            const int32_t shifts_needed = leading_zeros >> 1;
            const uint32_t uq32_input = uqn_input_x << (2 * shifts_needed);
            if constexpr(STRATEGY != SqrtNormStrategy::ISQRT) {
                exponent -= shifts_needed;
            } else {
                exponent += shifts_needed;
            }

            return { 
                .uq32_input = uq32_input, 
                .exponent = exponent 
            };
        }else{
            const uint32_t uq32_input = uqn_input_x;


            return { 
                .uq32_input = uq32_input, 
                .exponent = exponent 
            };
        }

    }

    template<size_t Q, const SqrtNormStrategy STRATEGY>
    DEF_FXMATH_DECLARE_LEAN4_PROVEN
    DEF_FXMATH_ATTRIBUTE_INLINE_FUNC
    static constexpr SqrtIntermediate 
    from_sqrt64u_nonzero(uint64_t uuqn_input_x) noexcept {
        static_assert((STRATEGY == SqrtNormStrategy::SQRT) or (STRATEGY == SqrtNormStrategy::ISQRT));
        DEF_FXMATH_ASSUME(uuqn_input_x != 0);
        //when Q is odd, convert it to even call
        if constexpr((32 - Q) % 2 == 1) {
            if (0x8000'0000 & (uuqn_input_x >> 32)){
                DEF_FXMATH_ASSUME(Q >= 1);
                return _from_sqrt64u_nonzero_qeven<STRATEGY>(uuqn_input_x >> 1, Q - 1);
            }else{
                return _from_sqrt64u_nonzero_qeven<STRATEGY>(uuqn_input_x << 1, Q + 1);
            }
        }

        return _from_sqrt64u_nonzero_qeven<STRATEGY>(uuqn_input_x, Q);

    }


    template<const SqrtNormStrategy STRATEGY>
    DEF_FXMATH_DECLARE_LEAN4_PROVEN
    DEF_FXMATH_ATTRIBUTE_INLINE_FUNC
    static constexpr SqrtIntermediate 
    _from_sqrt64u_nonzero_qeven(uint64_t uuqn_input_x, size_t Q) noexcept {
        static_assert((STRATEGY == SqrtNormStrategy::SQRT) or (STRATEGY == SqrtNormStrategy::ISQRT));
        DEF_FXMATH_ASSUME(uuqn_input_x != 0);
        DEF_FXMATH_ASSUME((32 - Q) % 2 == 0);


        int32_t exponent;

        if constexpr (STRATEGY == SqrtNormStrategy::SQRT) {
            exponent = (32 - Q) >> 1;
        } else {
            exponent = -((32 - int32_t(Q)) >> 1);
        }

        const uint32_t high = static_cast<uint32_t>(uuqn_input_x >> 32);
        const uint32_t low  = static_cast<uint32_t>(uuqn_input_x);

        int32_t leading_bitpos;   // 当前 64 位值中最高 1 的位置 (0 … 63)
        if (high != 0){
            leading_bitpos = 63 - intrinsics::clz32_nonzero(high);
        } else {
            //高低位不可能同时为0
            DEF_FXMATH_ASSUME(low != 0);
            leading_bitpos = 31 - intrinsics::clz32_nonzero(low);   // low 一定非零（已排除 0）
        }

        // ---------- 3. 目标最高位位置：与 leading_bitpos 同奇偶，30 或 31 ----------
        const int32_t target_bitpos = 30 + (leading_bitpos & 1);

        // ---------- 4. 计算偶数移位量，一次性完成规范化 ----------
        const int32_t right_shifts = leading_bitpos - target_bitpos;   // 正数：右移；负数：左移

        if (right_shifts >= 0) {
            uuqn_input_x >>= right_shifts;
            int32_t k = right_shifts >> 1;
            if constexpr (STRATEGY == SqrtNormStrategy::SQRT || 
                        STRATEGY == SqrtNormStrategy::MAG) {
                exponent += k;      // 右移 → 数值变小 → 指数增大
            } else {                  // ISQRT
                exponent -= k;      // 右移 → 逆幅度数值变大 → 指数减小
            }
        } else {
            uuqn_input_x <<= -right_shifts;
            int32_t k = (-right_shifts) >> 1;
            if constexpr (STRATEGY == SqrtNormStrategy::SQRT || 
                        STRATEGY == SqrtNormStrategy::MAG) {
                exponent -= k;      // 左移 → 数值变大 → 指数减小
            } else {                  // ISQRT
                exponent += k;      // 左移 → 逆幅度数值变小 → 指数增大
            }
        }

        // ---------- 5. 低 32 位即为规范化后的 iq32 数值 ----------
        uint32_t uq32_input = static_cast<uint32_t>(uuqn_input_x);


        DEF_FXMATH_ASSUME(uq32_input >= 0x40000000);

        return { 
            .uq32_input = uq32_input, 
            .exponent = exponent 
        };
    }

    template<size_t Q, const SqrtNormStrategy STRATEGY>
    DEF_FXMATH_ATTRIBUTE_INLINE_FUNC
    static constexpr SqrtIntermediate 
    from_sqsum64u_nonzero(uint64_t sqsum_u64) noexcept {
        static_assert((STRATEGY == SqrtNormStrategy::MAG) or (STRATEGY == SqrtNormStrategy::IMAG));
        DEF_FXMATH_ASSUME(sqsum_u64 != 0);

        return _from_sqsum64u_nonzero<STRATEGY>(sqsum_u64, Q);
    }

    template<const SqrtNormStrategy STRATEGY>
    DEF_FXMATH_DECLARE_LEAN4_PROVEN
    DEF_FXMATH_ATTRIBUTE_INLINE_FUNC
    static constexpr SqrtIntermediate 
    _from_sqsum64u_nonzero(uint64_t sqsum_u64, size_t Q) noexcept {
        static_assert((STRATEGY == SqrtNormStrategy::MAG) or (STRATEGY == SqrtNormStrategy::IMAG));
        DEF_FXMATH_ASSUME(sqsum_u64 != 0);

        int32_t exponent;
        if constexpr (STRATEGY == SqrtNormStrategy::MAG) {
            exponent = (32 - int32_t(Q));      // 幅度：指数初始为正
        } else {
            exponent = (int32_t(Q) - 32);      // 逆幅度：指数初始为负
        }

        /* ------------------------------------------------------------
        *  将64位平方和规范化，使高32位 ≥ 0x40000000。
        *  每次左移2位，同时调整指数。
        *  利用 clz 一次计算所需移位次数，消除循环。
        * ------------------------------------------------------------
        */
        const uint32_t high = static_cast<uint32_t>(sqsum_u64 >> 32);
        const uint32_t low  = static_cast<uint32_t>(sqsum_u64);

        int32_t leading_bitpos;                          // 整个64位数中最高1的位置 (0 … 63)
        if (high != 0){
            // 高32位非零：最高位位于高32位内
            leading_bitpos = 63 - intrinsics::clz32_nonzero(high);
        } else {
            DEF_FXMATH_ASSUME(low != 0);
            // 高32位为零，但整个数非零：最高位位于低32位内
            leading_bitpos = 31 - intrinsics::clz32_nonzero(low);
        }

        // 目标：最高位移至第62位（高32位 ≥ 0x40000000 对应64位的第62位）
        // 需要左移的位数 = 62 - bit_pos，每次移2位 → 次数 k = ceil((62 - leading_bitpos)/2)
        uint32_t k = (63 - leading_bitpos) >> 1;       // 向上取整，且保证非负
        sqsum_u64 <<= (2 * k);             // 整体左移

        if constexpr (STRATEGY == SqrtNormStrategy::MAG) {
            exponent -= k;            // 左移使数值变大，幅度指数减小
        } else {
            exponent += k;            // 逆幅度指数增大
        }

        /* 此时高32位一定 ≥ 0x40000000，截取高32位作为iq32格式数值 */
        return {
            .uq32_input = static_cast<uint32_t>(sqsum_u64 >> 32),
            .exponent = exponent
        };

    }
};




template<size_t ITER_TIMES>
DEF_FXMATH_DECLARE_LEAN4_PROVEN
DEF_FXMATH_ATTRIBUTE_INLINE_FUNC
[[nodiscard]] static constexpr uint32_t 
sqrt_poly(uint32_t uq30_guess, const uint32_t uq32_input){
    /*
    * Calculate square root, inverse square root and the magnitude of two inputs
    * using a Newton-Raphson iterative method. This method takes an initial guess
    * and performs an error correction with each iteration. The equation is:
    *
    *     x1 = x0 - f(x0)/f'(x0)
    *
    * Where f' is the derivative of f. The approximation for inverse square root
    * is:
    *
    *     g' = g * (1.5 - (x/2) * g * g)
    *
    *     g' = new guess approximation
    *     g = best guess approximation
    *     x = input
    *
    * The inverse square root is multiplied by the initial input x to get the
    * square root result for square root and magnitude functions.
    *
    *     root(x) = x * 1/root(x)
    */
    {
        #define NEWTON_ITER\
        {\
            DEF_FXMATH_ASSUME((uq30_guess >> 31) == 0);\
            const uint32_t uiq31_guess = uq30_guess << 1;\
            const uint32_t uiq32_temp = intrinsics::mul32hu(uq32_input, uiq31_guess);\
            const uint32_t uiq31_temp = (0xC0000000 - intrinsics::mul32hu(uiq32_temp, uiq31_guess));\
            uq30_guess = intrinsics::mul32hu(uiq31_guess, uiq31_temp);\
        }\

        /* Iterate through Newton-Raphson algorithm. */

        NEWTON_ITER;
        NEWTON_ITER;

        //3rd iterate is only meaningful when Q bigger than 14
        if constexpr(ITER_TIMES >= 3){
            NEWTON_ITER;
        }

        #undef NEWTON_ITER
    }
    return uq30_guess;
}


template<size_t Q, const SqrtNormStrategy STRATEGY, size_t ITER_TIMES>
DEF_FXMATH_DECLARE_LEAN4_PROVEN
DEF_FXMATH_ATTRIBUTE_INLINE_FUNC
[[nodiscard]] constexpr uint32_t finalize_sqrt_compute(SqrtIntermediate self) noexcept {
    const uint32_t uq32_input = self.uq32_input;
    int32_t exponent = self.exponent;

    const size_t index = uint32_t(((uq32_input >> 25) - 32));
    DEF_FXMATH_ASSUME(index < 128);

    /* Use left most byte as index into lookup table (range: 32-128) */
    const uint32_t uiq30_guess_initial = static_cast<uint32_t>(IQ14SQRT_LOOKUP[index]) << 16;

    const uint32_t uq30_guess = sqrt_poly<ITER_TIMES>(uiq30_guess_initial, uq32_input);

    uint32_t uq31_result;
    /* Calculate sqrt(x) for both sqrt and mag */
    if constexpr(STRATEGY == SqrtNormStrategy::SQRT || STRATEGY == SqrtNormStrategy::MAG) {
        /*
        * uq30_guess contains the inverse square root approximation, multiply
        * by uq32_input to get square root result.
        */
        DEF_FXMATH_ASSUME((uq30_guess >> 31) == 0);
        uq31_result = intrinsics::mul32hu((uq30_guess << 1), (uq32_input));


        /*
        * Shift the result right by 31 - Q.
        */
        exponent -= (31 - int32_t(Q));

        /* Saturate value for any right_shifts larger than 1 (only need this for mag) */
        if constexpr(STRATEGY == SqrtNormStrategy::MAG) {
            if (exponent > 0) [[unlikely]] {
                return 0xffffffff;
            }
        }

        /* Shift left by 1 check only needed for iq30 and iq31 mag/sqrt */
        if constexpr(Q >= 30) {
            if (exponent > 0) {
                uq31_result <<= 1;
                return uq31_result;
            }
        }
    }else {
        /* Separate handling for isqrt and imag. */

        /*
        * Shift the result right by 31 - Q, add one since we use the uiq30
        * result without shifting.
        */
        exponent = exponent - (31 - Q) + 1;
        uq31_result = uq30_guess;

        // ISQRT saturation with grey-zone degradation: exp > 0 时真值 =
        // uq30_guess << exp，仅当溢出 u32 才真饱和；否则返回真值
        if (exponent > 0) [[unlikely]]{
            if (exponent >= 32) return 0xffffffff;   /* g >= 2^30 ⇒ g<<exp 必溢出 */
            if (uq30_guess >= (1u << (32 - exponent))) return 0xffffffff;
            return uq30_guess << exponent;          /* 灰色区：返回真值 */
        }
    }



    
    const int32_t right_shifts = -exponent;
    /* Shift uq31_result right by -exponent —— 使用 clz 优化 */
    if (right_shifts <= 0) {
        // DEF_FXMATH_ASSUME(false);
        return uq31_result;
    }

    // Mask-right_shifts guard: right_shifts >= 32 
    // ⇒ 真值 (res + 2^(right_shifts-1))/2^right_shifts < 1，
    //    舍入为 0；x86/RISC-V 移位 mask(right_shifts & 31) 会返回未移位值。
    if (right_shifts >= 32) [[unlikely]] {
        return 0;
    }

    const uint32_t half_rounder = 1u << (right_shifts - 1);
    return (uq31_result + half_rounder) >> right_shifts;
}

template<size_t Q>
DEF_FXMATH_DECLARE_LEAN4_E2E_PROVEN
DEF_FXMATH_ATTRIBUTE_INLINE_FUNC
constexpr math::fixed<Q, uint32_t> sqrt32u_nonzero(const math::fixed<Q, uint32_t> x) noexcept {
    const auto mid = SqrtIntermediate::template from_sqrt32u_nonzero<Q, SqrtNormStrategy::SQRT>(
        x.to_bits()
    );
    return math::fixed<Q, uint32_t>::from_bits(
        finalize_sqrt_compute<Q, SqrtNormStrategy::SQRT, 3>(mid)
    );
}

template<size_t Q>
DEF_FXMATH_DECLARE_LEAN4_E2E_PROVEN
DEF_FXMATH_ATTRIBUTE_INLINE_FUNC
constexpr math::fixed<Q, uint32_t> inv_sqrt32u_nonzero(const math::fixed<Q, uint32_t> x){
    const auto mid = SqrtIntermediate::template from_sqrt32u_nonzero<Q, SqrtNormStrategy::ISQRT>(
        x.to_bits()
    );
    return math::fixed<Q, uint32_t>::from_bits(
        finalize_sqrt_compute<Q, SqrtNormStrategy::ISQRT, 3>(mid)
    );
}

template<size_t Q>
DEF_FXMATH_DECLARE_LEAN4_E2E_PROVEN
DEF_FXMATH_ATTRIBUTE_INLINE_FUNC
constexpr math::fixed<Q, uint32_t> sqrt64u_nonzero(const math::fixed<Q, uint64_t> x){
    const auto mid = SqrtIntermediate::template from_sqrt64u_nonzero<Q, SqrtNormStrategy::SQRT>(
        x.to_bits()
    );
    return math::fixed<Q, uint32_t>::from_bits(
        finalize_sqrt_compute<Q, SqrtNormStrategy::SQRT, 3>(mid)
    );
}

template<size_t Q>
DEF_FXMATH_DECLARE_LEAN4_E2E_PROVEN
DEF_FXMATH_ATTRIBUTE_INLINE_FUNC
constexpr math::fixed<Q, uint32_t> inv_sqrt64u_nonzero(const math::fixed<Q, uint64_t> x){
    const auto mid = SqrtIntermediate::template from_sqrt64u_nonzero<Q, SqrtNormStrategy::ISQRT>(
        x.to_bits()
    );
    return math::fixed<Q, uint32_t>::from_bits(
        finalize_sqrt_compute<Q, SqrtNormStrategy::ISQRT, 3>(mid)
    );
}

// 计算单个值的平方（辅助函数）
template<typename T>
DEF_FXMATH_DECLARE_LEAN4_E2E_PROVEN
DEF_FXMATH_ATTRIBUTE_INLINE_FUNC
constexpr uint64_t _square_value(const T val) {
    using extended_t = std::conditional_t<std::is_signed_v<T>, int64_t, uint64_t>;
    auto bits = static_cast<extended_t>(val.to_bits());
    return static_cast<uint64_t>(bits * bits);
}

// 使用折叠表达式计算多个值的平方和
template<typename... Args>
requires (sizeof...(Args) > 0)
DEF_FXMATH_DECLARE_LEAN4_E2E_PROVEN
DEF_FXMATH_ATTRIBUTE_INLINE_FUNC
constexpr uint64_t _sum_of_squares(Args ... args) {

    return (_square_value(args) + ...);

}

template<size_t Q>
DEF_FXMATH_DECLARE_LEAN4_E2E_PROVEN
DEF_FXMATH_ATTRIBUTE_INLINE_FUNC
constexpr math::fixed<Q, uint32_t> mag_sqsum64u_nonzero(uint64_t sum) {
    const auto mid = SqrtIntermediate::template from_sqsum64u_nonzero<Q, SqrtNormStrategy::MAG>(
        sum
    );
    return math::fixed<Q, uint32_t>::from_bits(
        finalize_sqrt_compute<Q, SqrtNormStrategy::MAG, 3>(mid)
    );
}

template<size_t Q>
DEF_FXMATH_DECLARE_LEAN4_E2E_PROVEN
DEF_FXMATH_ATTRIBUTE_INLINE_FUNC
constexpr math::fixed<Q, uint32_t> inv_mag_sqsum64u_nonzero(uint64_t sum) {
    const auto mid = SqrtIntermediate::template from_sqsum64u_nonzero<Q, SqrtNormStrategy::IMAG>(
        sum
    );
    return math::fixed<Q, uint32_t>::from_bits(
        finalize_sqrt_compute<Q, SqrtNormStrategy::IMAG, 3>(mid)
    );
}


}


namespace ymd::math{

template<size_t Q>
DEF_FXMATH_DECLARE_LEAN4_E2E_PROVEN
DEF_FXMATH_ATTRIBUTE_HOT_FUNC
constexpr fixed<Q, int32_t> sqrt(const fixed<Q, int32_t> x){
    if(x.to_bits() == 0) [[unlikely]] return 0;
    if(x.to_bits() < 0) [[unlikely]] __builtin_trap();
    return fixed<Q, int32_t>(fxmath::impl::sqrt32u_nonzero(
        fixed<Q, uint32_t>::from_bits(std::bit_cast<uint32_t>(x.to_bits()))
    ));
}

template<size_t Q>
DEF_FXMATH_DECLARE_LEAN4_E2E_PROVEN
DEF_FXMATH_ATTRIBUTE_HOT_FUNC
constexpr fixed<Q, int32_t> ssqrt(const fixed<Q, int32_t> x){
    if(x.to_bits() == 0) [[unlikely]] return 0;
    if(x.to_bits() < 0){
        return -fixed<Q, int32_t>(fxmath::impl::sqrt32u_nonzero(
            fixed<Q, uint32_t>::from_bits(std::bit_cast<uint32_t>(-x.to_bits()))
        ));
    }else{
        return fixed<Q, int32_t>(fxmath::impl::sqrt32u_nonzero(
            fixed<Q, uint32_t>::from_bits(std::bit_cast<uint32_t>(x.to_bits()))
        ));
    }
}

template<size_t Q>
DEF_FXMATH_DECLARE_LEAN4_E2E_PROVEN
DEF_FXMATH_ATTRIBUTE_HOT_FUNC
constexpr fixed<Q, uint32_t> sqrt(const fixed<Q, uint32_t> x){
    if(x.to_bits() == 0) [[unlikely]] return 0;
    return fixed<Q, uint32_t>(fxmath::impl::sqrt32u_nonzero(x));
}


template<size_t Q>
DEF_FXMATH_DECLARE_LEAN4_E2E_PROVEN
DEF_FXMATH_ATTRIBUTE_HOT_FUNC
constexpr fixed<Q, int32_t> sqrt(const fixed<Q, int64_t> x){
    if(x.to_bits() == 0) [[unlikely]] return 0;
    if(x.to_bits() < 0) [[unlikely]] __builtin_trap();
    return fixed<Q, int32_t>(fxmath::impl::sqrt64u_nonzero(
        fixed<Q, uint64_t>::from_bits(std::bit_cast<uint64_t>(x.to_bits()))
    ));
}

template<size_t Q>
DEF_FXMATH_DECLARE_LEAN4_E2E_PROVEN
DEF_FXMATH_ATTRIBUTE_HOT_FUNC
constexpr fixed<Q, int32_t> ssqrt(const fixed<Q, int64_t> x){
    if(x.to_bits() == 0) [[unlikely]] return 0;
    if(x.to_bits() < 0){
        return -fixed<Q, int32_t>(fxmath::impl::sqrt64u_nonzero(
            fixed<Q, uint64_t>::from_bits(std::bit_cast<uint64_t>(-x.to_bits()))
        ));
    }else{
        return fixed<Q, int32_t>(fxmath::impl::sqrt64u_nonzero(
            fixed<Q, uint64_t>::from_bits(std::bit_cast<uint64_t>(x.to_bits()))
        ));
    }
}

template<size_t Q>
DEF_FXMATH_DECLARE_LEAN4_E2E_PROVEN
DEF_FXMATH_ATTRIBUTE_HOT_FUNC
constexpr fixed<Q, uint32_t> sqrt(const fixed<Q, uint64_t> x){
    if(x.to_bits() == 0) [[unlikely]] return 0;
    return fixed<Q, uint32_t>(fxmath::impl::sqrt64u_nonzero(x));
}

template<size_t Q>
DEF_FXMATH_DECLARE_LEAN4_E2E_PROVEN
DEF_FXMATH_ATTRIBUTE_HOT_FUNC
constexpr fixed<Q, int32_t> inv_sqrt(const fixed<Q, int32_t> x){
    if(x.to_bits() == 0) [[unlikely]] return 0;
    return fixed<Q, int32_t>(fxmath::impl::inv_sqrt32u_nonzero(
        fixed<Q, uint32_t>::from_bits(std::bit_cast<uint32_t>(x.to_bits()))
    ));
}

template<size_t Q>
DEF_FXMATH_DECLARE_LEAN4_E2E_PROVEN
DEF_FXMATH_ATTRIBUTE_HOT_FUNC
constexpr fixed<Q, uint32_t> inv_sqrt(const fixed<Q, uint32_t> x){
    if(x.to_bits() == 0) [[unlikely]] return 0;
    return fixed<Q, uint32_t>(fxmath::impl::inv_sqrt32u_nonzero<Q>(x));
}


template<typename D, size_t Q, typename... Args>
DEF_FXMATH_DECLARE_LEAN4_E2E_PROVEN
DEF_FXMATH_ATTRIBUTE_HOT_FUNC
constexpr fixed<Q, uint32_t> mag(const fixed<Q, D> first, Args ... rest) {
    uint64_t sum = fxmath::impl::_sum_of_squares(first, rest...);
    if(sum == 0) return 0;
    return fxmath::impl::mag_sqsum64u_nonzero<Q>(sum);
}

template<typename D, size_t Q, typename... Args>
DEF_FXMATH_DECLARE_LEAN4_E2E_PROVEN
DEF_FXMATH_ATTRIBUTE_HOT_FUNC
constexpr fixed<Q, uint32_t> inv_mag(const fixed<Q, D> first, Args ... rest) {
    uint64_t sum = fxmath::impl::_sum_of_squares(first, rest...);
    if(sum == 0) return 0;
    return fxmath::impl::inv_mag_sqsum64u_nonzero<Q>(sum);
}

}
#pragma once

#include "port.hpp"
#include "constants.hpp"
#include "angleop.hpp"
#include <tuple>

namespace ymd::fxmath::impl{
/*
 * Perform the calculation where the input is only in the first quadrant
 * using one of the following two functions.
 *
 * This algorithm is derived from the following trig identities:
 *     sin(k + x) = sin(k)*cos(x) + cos(k)*sin(x)
 *     cos(k + x) = cos(k)*cos(x) - sin(k)*sin(x)
 *
 * First we calculate an index k and the remainder x according to the following
 * formulas:
 *
 *     k = 0x3F & int32_t(Radian*64)
 *     x = fract(Radian*64)/64
 *
 * Two lookup tables store the values of sin(k) and cos(k) for all possible
 * indexes. The remainder, x, is folded into [0, 1/64) and the result is
 * reconstructed with a Taylor polynomial of degree 2 (sine_poly_taylor_2o, used by the
 * `*_approx` variants) or degree 3 (sine_poly_taylor_3o, the default):
 *
 *     sin(x) = x - (x^3)/6     (Taylor-3 truncation: ~28.6 bits)
 *     cos(x) = 1 - (x^2)/2     (Taylor-3 truncation: ~28.6 bits)
 *
 * Combining the trig identities with the Taylor series approximiations gives
 * the following two functions:
 *
 *     cos(Radian) = C(k) + x*(-S(k) + 0.5*x*(-C(k) + 0.333*x*S(k)))
 *     sin(Radian) = S(k) + x*(C(k) + 0.5*x*(-S(k) - 0.333*x*C(k)))
 *
 *     where  S(k) = Sin table value at offset "k"
 *            C(k) = Cos table value at offset "k"
 *
 * Using a lookup table with a 6 bit index (52 indexes since the input range is
 * only 0 - 0.785398) and third order Taylor series gives ~28.6 bits from the
 * Taylor part alone.  The full fixed-point implementation is machine-verified
 * (Lean 4) to be within 2^-26 (~26 bits, i.e. ~1.5e-8) of the
 * true sin/cos for ALL 2^32 period-unit inputs.
 */
struct alignas(4) [[nodiscard]] IqSincosIntermediate{
    using Self = IqSincosIntermediate;

    struct SinCosResult{
        math::fixed<31, int32_t> sine;
        math::fixed<31, int32_t> cosine;
    };

    uint32_t uq32_x_offset;
    int32_t iq31_sine_coeff;
    int32_t iq31_cosine_coeff;
    uint32_t sect_num; 

    struct alignas(4) [[nodiscard]] OpFlag final{
        uint32_t swapped:1;
        uint32_t neg_s:1;
        uint32_t neg_c:1;
    };


    static constexpr uint32_t SINE_MAGIC_COMPRESSED_FLAG = 0
        | (((0 << 0u) |  (0 << 1u) | (0 << 2u)) << 0u)
        | (((1 << 0u) |  (1 << 1u) | (0 << 2u)) << 4u)
        | (((1 << 0u) |  (1 << 1u) | (0 << 2u)) << 8u)
        | (((0 << 0u) |  (0 << 1u) | (0 << 2u)) << 12u)
        | (((0 << 0u) |  (1 << 1u) | (1 << 2u)) << 16u)
        | (((1 << 0u) |  (0 << 1u) | (1 << 2u)) << 20u)
        | (((1 << 0u) |  (0 << 1u) | (1 << 2u)) << 24u)
        | (((0 << 0u) |  (1 << 1u) | (1 << 2u)) << 28u);

    static constexpr uint32_t COSINE_MAGIC_COMPRESSED_FLAG = 0
        | (((1 << 0u) |  (1 << 1u) | (0 << 2u)) << 0u)
        | (((0 << 0u) |  (0 << 1u) | (0 << 2u)) << 4u)
        | (((0 << 0u) |  (1 << 1u) | (1 << 2u)) << 8u)
        | (((1 << 0u) |  (0 << 1u) | (1 << 2u)) << 12u)
        | (((1 << 0u) |  (0 << 1u) | (1 << 2u)) << 16u)
        | (((0 << 0u) |  (1 << 1u) | (1 << 2u)) << 20u)
        | (((0 << 0u) |  (0 << 1u) | (0 << 2u)) << 24u)
        | (((1 << 0u) |  (1 << 1u) | (0 << 2u)) << 28u);

    static constexpr OpFlag decompress_magic(const uint32_t sect_num, const uint32_t magic){
        return std::bit_cast<OpFlag>((magic >> (sect_num << 2)) & 0b111);
    }



    static constexpr std::array<int32_t, 2> perform_opflag(
        const OpFlag flag, 
        int32_t s, int32_t c
    ){
        const bool swapped = flag.swapped;
        const bool neg_s = flag.neg_s;
        const bool neg_c = flag.neg_c;

        auto conditional_neg = [](const bool cond, int32_t x) -> int32_t{
            const int32_t mask = -int32_t(cond);
            return (x ^ mask) + cond;
        };

        
        s = conditional_neg(neg_s, s);
        c = conditional_neg(neg_c, c);
        
        // {
        //     const int32_t mask = -(int32_t)swapped;      // neg（1 条）
        //     const int32_t t   = (s ^ c) & mask;       // xor + and（2 条）
        //     s ^= t; c ^= t;                            // xor ×2（2 条）
        // }
        intrinsics::conditional_swap(s, c, swapped);
        return {s, c};
    }

    template<typename Fn>
    DEF_FXMATH_DECLARE_LEAN4_PROVEN 
    DEF_FXMATH_ATTRIBUTE_INLINE_FUNC 
    constexpr math::fixed<31, int32_t> exact_sine_series(this Self self, Fn && taylor_law) noexcept{
        const auto opflag = decompress_magic(self.sect_num, SINE_MAGIC_COMPRESSED_FLAG);
        const auto [s, c] = perform_opflag(opflag, self.iq31_sine_coeff, self.iq31_cosine_coeff);
        return math::fixed<31, int32_t>::from_bits(std::forward<Fn>(taylor_law)(self.uq32_x_offset, s, c));
    }

    template<typename Fn>
    DEF_FXMATH_DECLARE_LEAN4_PROVEN 
    DEF_FXMATH_ATTRIBUTE_INLINE_FUNC 
    constexpr math::fixed<31, int32_t> exact_cosine_series(this Self self, Fn && taylor_law) noexcept{
        const auto opflag = decompress_magic(self.sect_num, COSINE_MAGIC_COMPRESSED_FLAG);
        const auto [s, c] = perform_opflag(opflag, self.iq31_sine_coeff, self.iq31_cosine_coeff);
        return math::fixed<31, int32_t>::from_bits(std::forward<Fn>(taylor_law)(self.uq32_x_offset, s, c));
    }

    template<typename Fn>
    DEF_FXMATH_DECLARE_LEAN4_PROVEN 
    DEF_FXMATH_ATTRIBUTE_INLINE_FUNC 
    constexpr auto exact_sincos(this Self self, Fn && taylor_law) noexcept {
        return SinCosResult{
            self.exact_sine_series(std::forward<Fn>(taylor_law)),
            self.exact_cosine_series(std::forward<Fn>(taylor_law))
        };
    }
};


namespace sincos_exact_laws{
// 以下常量**硬编码为精确整数值**（不用浮点/宏运算），避免编译环境（M_PI 精度、
// long double 宽度、-fsingle-precision-constant 等）导致的行为差异。
static constexpr uint32_t TWO_BY_3_UQ31 = 1431655766u; // ⌊2³¹·(2/3)⌋+1

static constexpr uint32_t ONE_BY_3_UQ31 = 715827884u;  // ⌊2³¹·(1/3)⌋+1
static constexpr uint32_t ONE_BY_64_UQ32 = 67108864u;  // 2²⁶

// uq32_offset ∈ [0, 1/64] 远远小于1/2 无论是mul32hsu还是mul32hss都能胜任 
// 考虑到对arm的兼容性：arm架构不支持原生的mul32hsu 内部使用mul32hss实现
DEF_FXMATH_DECLARE_LEAN4_PROVEN 
DEF_FXMATH_ATTRIBUTE_INLINE_FUNC
static constexpr uint32_t _mul32hsu(const int32_t a, const uint32_t b) noexcept {
    DEF_FXMATH_ASSUME(b < ONE_BY_64_UQ32);
    return intrinsics::mul32hss(a, b);
}

//将这些latex公式复制到desmos中打开
//拖动x0 观察有效位数

// s\ =\sin\left(x_{0}\right)
// c\ =\cos\left(x_{0}\right)

// h_{1}\left(x\right)=s\ +\ x\ \cdot\left(c\ +\ 0.5x\left(-s-\frac{1}{3}cx\right)\right)
// h_{2}\left(x\right)=s\ +\ x\ \cdot\left(c\ +\ 0.5x\left(-s\right)\right)

// w_{1}\left(x\right)=-\frac{\ln\left(\operatorname{abs}\left(h_{1}\left(x\right)-\sin\left(x+a\right)\right)\right)}{\ln\left(2\right)}
// w_{2}\left(x\right)=-\frac{\ln\left(\operatorname{abs}\left(h_{2}\left(x\right)-\sin\left(x+x_{0}\right)\right)\right)}{\ln\left(2\right)}

// res1: w_{1}\left(\frac{\pi}{4}\cdot\frac{1}{52}\right)
// res2: w_{2}\left(\frac{\pi}{4}\cdot\frac{1}{52}\right)

//二阶泰勒公式在x0处近似为二次方程
//三阶泰勒公式在x0处近似为三次方程

//形式化验证(Lean 4 机器验证)结论:
//  二阶泰勒公式(sine_poly_taylor_2o): 截断误差 x^3/6 >= 2^-20.6, 整数截断 <= 2^-25
//  三阶泰勒公式(sine_poly_taylor_3o): 泰勒余项 x^4/24 <= 2^-28.6, 整数截断 <= 2^-29
//  完整 sinpu/cospu 实现: |sinpu(X) - sin(theta)| <= 2^-26 ≈ 1.5e-8 (26 位)
//     (对所有 2^32 个 per-unit 输入成立, 精度高于 float32 尾数 24 位)


DEF_FXMATH_DECLARE_LEAN4_PROVEN 
DEF_FXMATH_ATTRIBUTE_INLINE_FUNC
[[nodiscard]] static constexpr int32_t 
sine_poly_taylor_2o(uint32_t uq32_x_offset, int32_t iq31_sine_coeff, int32_t iq31_cosine_coeff) noexcept {
    int32_t iq31_res = 0;

    /* -S(k) */
    iq31_res = -(iq31_sine_coeff + iq31_res);

    /* 0.5*x*(-S(k)) */
    iq31_res = iq31_res >> 1;

    iq31_res = _mul32hsu(iq31_res, uq32_x_offset);

    /* C(k) + 0.5*x*(-S(k)) */
    iq31_res = iq31_cosine_coeff + iq31_res;

    /* x*(C(k) + 0.5*x*(-S(k))) */

    iq31_res = _mul32hsu(iq31_res,  uq32_x_offset);

    /* sin(Radian) = S(k) + x*(C(k) + 0.5*x*(-S(k))) */
    iq31_res = iq31_sine_coeff + iq31_res;

    return iq31_res;
}


DEF_FXMATH_DECLARE_LEAN4_PROVEN 
DEF_FXMATH_ATTRIBUTE_INLINE_FUNC
[[nodiscard]] static constexpr int32_t 
sine_poly_taylor_3o(uint32_t uq32_x_offset, int32_t iq31_sine_coeff, int32_t iq31_cosine_coeff) noexcept {
    int32_t iq31_res;

    iq31_res = static_cast<int32_t>(intrinsics::mul32hu(TWO_BY_3_UQ31, uq32_x_offset));

    iq31_res = intrinsics::mul32hss(iq31_res, iq31_cosine_coeff);

    /* -S(k) - 0.333*x*C(k) */
    iq31_res = -(iq31_sine_coeff + iq31_res);

    /* 0.5*x*(-S(k) - 0.333*x*C(k)) */
    iq31_res = iq31_res >> 1;
    iq31_res = _mul32hsu(iq31_res, uq32_x_offset);

    /* C(k) + 0.5*x*(-S(k) - 0.333*x*C(k)) */
    iq31_res = iq31_cosine_coeff + iq31_res;

    /* x*(C(k) + 0.5*x*(-S(k) - 0.333*x*C(k))) */
    iq31_res = _mul32hsu(iq31_res, uq32_x_offset);

    /* sin(Radian) = S(k) + x*(C(k) + 0.5*x*(-S(k) - 0.333*x*C(k))) */
    iq31_res = iq31_sine_coeff + iq31_res;

    return iq31_res;
}



};

DEF_FXMATH_DECLARE_LEAN4_PROVEN 
DEF_FXMATH_ATTRIBUTE_INLINE_FUNC
constexpr IqSincosIntermediate make_sincospu_intermdeiate(uint32_t uq32_x_pu) noexcept {
    constexpr uint32_t UQ32_QUAT_PI_BITS = 3373259426u; // ⌊2³⁰·π⌋（硬编码，不依赖 M_PI 宏）

    //将一个周期拆分为八个区块 每个区块长度pi/4 一个象限对应两个区块
    //获取区块索引
    const uint32_t sect_num = static_cast<uint32_t>((uq32_x_pu) >> (32 - 3));
    
    //将x由锯齿波变为三角波 即单位圆左侧时进行镜像反转

    auto conditional_mask32 = [&](bool cond) -> uint32_t{
        return static_cast<uint32_t>(-int32_t(cond));
    };

    //condtional 0xffffffff mask
    const uint32_t inverse_mask = conditional_mask32(sect_num & 0b1);
    uq32_x_pu = (uq32_x_pu ^ inverse_mask);

    //将x继续塌陷 从[0, 2 * pi)变为[0, pi/4) 后期通过诱导公式映射到八个区块的任一区块
    const uint32_t uq32_eeq_x = intrinsics::mul32hu(uq32_x_pu << 3, UQ32_QUAT_PI_BITS);

    //获取每个扇区的偏移值
    const uint32_t uq32_x_offset = (uq32_eeq_x) & ((1u << 26) - 1);

    //计算查找表索引
    const uint32_t lut_index = uint32_t(uq32_eeq_x >> 26);

    const auto & pair = fxmath::impl::IQ31_SINCOS_TABLE[lut_index];
    const int32_t iq31_sine_coeff = pair[0];
    const int32_t iq31_cosine_coeff = pair[1];

    return fxmath::impl::IqSincosIntermediate{
        uq32_x_offset, 
        iq31_sine_coeff,
        iq31_cosine_coeff,
        sect_num
    };
}


}

namespace ymd::math{
template<size_t Q, typename D>
requires (sizeof(D) == 4)
DEF_FXMATH_DECLARE_LEAN4_E2E_PROVEN 
DEF_FXMATH_ATTRIBUTE_HOT_FUNC
constexpr math::fixed<31, int32_t> sin(const math::fixed<Q, D> x){
    return fxmath::impl::make_sincospu_intermdeiate(rad_to_uq32(x).to_bits())
        .exact_sine_series(fxmath::impl::sincos_exact_laws::sine_poly_taylor_3o);
}

template<size_t Q, typename D>
requires (sizeof(D) == 4)
DEF_FXMATH_DECLARE_LEAN4_E2E_PROVEN 
DEF_FXMATH_ATTRIBUTE_HOT_FUNC
constexpr math::fixed<31, int32_t> cos(const math::fixed<Q, D> x) noexcept{
    return fxmath::impl::make_sincospu_intermdeiate(rad_to_uq32(x).to_bits())
        .exact_cosine_series(fxmath::impl::sincos_exact_laws::sine_poly_taylor_3o);
}

template<size_t Q, typename D>
requires (sizeof(D) == 4)
DEF_FXMATH_DECLARE_LEAN4_E2E_PROVEN 
DEF_FXMATH_ATTRIBUTE_HOT_FUNC
constexpr math::fixed<31, int32_t> sin_approx(const math::fixed<Q, D> x) noexcept{
    return fxmath::impl::make_sincospu_intermdeiate(rad_to_uq32(x).to_bits())
        .exact_sine_series(fxmath::impl::sincos_exact_laws::sine_poly_taylor_2o);
}

template<size_t Q, typename D>
requires (sizeof(D) == 4)
DEF_FXMATH_DECLARE_LEAN4_E2E_PROVEN 
DEF_FXMATH_ATTRIBUTE_HOT_FUNC
constexpr math::fixed<31, int32_t> cos_approx(const math::fixed<Q, D> x) noexcept{
    return fxmath::impl::make_sincospu_intermdeiate(rad_to_uq32(x).to_bits())
        .exact_cosine_series(fxmath::impl::sincos_exact_laws::sine_poly_taylor_2o);
}


template<size_t Q, typename D>
requires (sizeof(D) == 4)
DEF_FXMATH_DECLARE_LEAN4_E2E_PROVEN 
DEF_FXMATH_ATTRIBUTE_HOT_FUNC
constexpr math::fixed<31, int32_t> sinpu(const math::fixed<Q, D> x) noexcept{
    return fxmath::impl::make_sincospu_intermdeiate(pu_to_uq32(x).to_bits())
        .exact_sine_series(fxmath::impl::sincos_exact_laws::sine_poly_taylor_3o);
}

template<size_t Q, typename D>
requires (sizeof(D) == 4)
DEF_FXMATH_DECLARE_LEAN4_E2E_PROVEN 
DEF_FXMATH_ATTRIBUTE_HOT_FUNC
constexpr math::fixed<31, int32_t> cospu(const math::fixed<Q, D> x) noexcept{
    return fxmath::impl::make_sincospu_intermdeiate(pu_to_uq32(x).to_bits())
        .exact_cosine_series(fxmath::impl::sincos_exact_laws::sine_poly_taylor_3o);
}

template<size_t Q, typename D>
requires (sizeof(D) == 4)
DEF_FXMATH_DECLARE_LEAN4_E2E_PROVEN 
DEF_FXMATH_ATTRIBUTE_HOT_FUNC
constexpr math::fixed<31, int32_t> sinpu_approx(const math::fixed<Q, D> x) noexcept{
    return fxmath::impl::make_sincospu_intermdeiate(pu_to_uq32(x).to_bits())
        .exact_sine_series(fxmath::impl::sincos_exact_laws::sine_poly_taylor_2o);
}

template<size_t Q, typename D>
requires (sizeof(D) == 4)
DEF_FXMATH_DECLARE_LEAN4_E2E_PROVEN 
DEF_FXMATH_ATTRIBUTE_HOT_FUNC
constexpr math::fixed<31, int32_t> cospu_approx(const math::fixed<Q, D> x) noexcept{
    return fxmath::impl::make_sincospu_intermdeiate(pu_to_uq32(x).to_bits())
        .exact_cosine_series(fxmath::impl::sincos_exact_laws::sine_poly_taylor_2o);
}


template<size_t Q, typename D>
requires (sizeof(D) == 4)
DEF_FXMATH_DECLARE_LEAN4_E2E_PROVEN 
DEF_FXMATH_ATTRIBUTE_HOT_FUNC
constexpr std::array<math::fixed<31, int32_t>, 2> 
sincos(const math::fixed<Q, D> x) noexcept{
    const auto res = fxmath::impl::make_sincospu_intermdeiate(rad_to_uq32(x).to_bits())
        .exact_sincos(fxmath::impl::sincos_exact_laws::sine_poly_taylor_3o);
    return {res.sine, res.cosine};
}

template<size_t Q, typename D>
requires (sizeof(D) == 4)
DEF_FXMATH_DECLARE_LEAN4_E2E_PROVEN 
DEF_FXMATH_ATTRIBUTE_HOT_FUNC
constexpr std::array<math::fixed<31, int32_t>, 2> 
sincospu(const math::fixed<Q, D> x) noexcept{
    const auto res = fxmath::impl::make_sincospu_intermdeiate(pu_to_uq32(x).to_bits())
        .exact_sincos(fxmath::impl::sincos_exact_laws::sine_poly_taylor_3o);
    return {res.sine, res.cosine};
}

template<size_t Q, typename D>
requires (sizeof(D) == 4)
DEF_FXMATH_DECLARE_LEAN4_E2E_PROVEN 
DEF_FXMATH_ATTRIBUTE_HOT_FUNC
constexpr std::array<math::fixed<31, int32_t>, 2> 
sincospu_approx(const math::fixed<Q, D> x) noexcept{
    const auto res = fxmath::impl::make_sincospu_intermdeiate(pu_to_uq32(x).to_bits())
        .exact_sincos(fxmath::impl::sincos_exact_laws::sine_poly_taylor_2o);
    return {res.sine, res.cosine};
}

template<size_t Q, typename D>
requires (sizeof(D) == 4)
DEF_FXMATH_DECLARE_LEAN4_E2E_PROVEN 
DEF_FXMATH_ATTRIBUTE_HOT_FUNC
constexpr std::array<math::fixed<31, int32_t>, 2> 
sincos_approx(const math::fixed<Q, D> x) noexcept{
    const auto res = fxmath::impl::make_sincospu_intermdeiate(rad_to_uq32(x).to_bits())
        .exact_sincos(fxmath::impl::sincos_exact_laws::sine_poly_taylor_2o);
    return {res.sine, res.cosine};
}

template<size_t Q, typename D>
DEF_FXMATH_DECLARE_LEAN4_E2E_PROVEN 
DEF_FXMATH_ATTRIBUTE_HOT_FUNC
constexpr fixed<16, int32_t> 
tan(const fixed<Q, D> x) noexcept {
    const auto [s, c] = sincos(x);
    return iq16(s) / iq16(c);
}


template<size_t Q, typename D>
DEF_FXMATH_DECLARE_LEAN4_E2E_PROVEN 
DEF_FXMATH_ATTRIBUTE_HOT_FUNC
constexpr fixed<16, int32_t> 
tanpu(const fixed<Q, D> x) noexcept {
    const auto [s, c] = sincospu(x);
    return iq16(s) / iq16(c);
}


//为了避免计算tan的倒数时调用了两次除法 提供cot函数
template<size_t Q, typename D>
DEF_FXMATH_DECLARE_LEAN4_E2E_PROVEN 
DEF_FXMATH_ATTRIBUTE_HOT_FUNC
constexpr fixed<16, int32_t> 
cot(const fixed<Q, D> x) noexcept {
    const auto [s, c] = sincos(x);
    return iq16(c) / iq16(s);
}



//为了避免计算tan的倒数时调用了两次除法 提供cot函数
template<size_t Q, typename D>
DEF_FXMATH_DECLARE_LEAN4_E2E_PROVEN 
DEF_FXMATH_ATTRIBUTE_HOT_FUNC
constexpr fixed<16, int32_t> 
cotpu(const fixed<Q, D> x) noexcept {
    const auto [s, c] = sincospu(x);
    return iq16(c) / iq16(s);
}

}
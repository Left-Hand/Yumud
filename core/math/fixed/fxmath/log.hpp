#pragma once

#include "port.hpp"
#include "constants.hpp"


namespace ymd::fxmath::impl{




struct [[nodiscard]] alignas(4) LnIntermediate final{

    using Self = LnIntermediate;


    int32_t iq32_input;
    int32_t exponent;

    static constexpr size_t TABLE_LENGTH = std::size(IQ30LOG_COEFFS);

    static constexpr uint32_t IQ31_TWOTHIRD = 1431655765u; // 0x55555555
    static constexpr uint32_t IQ31_ONE = 0x80000000;


    // ============ 归一化 + 组合 ============
    template<size_t Q>
    DEF_FXMATH_DECLARE_LEAN4_PROVEN
    DEF_FXMATH_ATTRIBUTE_INLINE_FUNC
    static constexpr Self from_nonzero(uint32_t x) {
        DEF_FXMATH_ASSUME(x != 0);

        // 归一化（无分支：sltu + 变量移位）
        const uint32_t lz = intrinsics::clz32_nonzero(x);          // x ≥ 1 由守卫保证
        const uint32_t sh = lz - uint32_t(lz != 0);                // lz=0 → 0
        uint32_t m = x << sh;
        uint32_t k = sh;
        const bool c = bool(m < IQ31_TWOTHIRD);            // sltu
        m <<= c;                                                    // 变量移位
        k += c;
        const int32_t exponent = (31 - Q) - (int32_t)k;

        // 多项式输入

        const int32_t iq32_input = int32_t(uint32_t(m - IQ31_ONE) << 1);
        return Self{iq32_input, exponent };
    }
};

DEF_FXMATH_DECLARE_LEAN4_PROVEN
// DEF_FXMATH_ATTRIBUTE_INLINE_FUNC
__attribute__((noinline))
static constexpr int32_t ln_poly(const int32_t x) noexcept {
    int32_t r = static_cast<int32_t>(IQ30LOG_COEFFS[0]);

    //分块计算，避免编译器将所有寄存器加载入上下文撑爆寄存器可用量引入栈内存
    r = intrinsics::horner32ssu_bulk4(r, x, {
        IQ30LOG_COEFFS[1], IQ30LOG_COEFFS[2], IQ30LOG_COEFFS[3], IQ30LOG_COEFFS[4]});
    r = intrinsics::horner32ssu_bulk4(r, x, {
        IQ30LOG_COEFFS[5], IQ30LOG_COEFFS[6], IQ30LOG_COEFFS[7], IQ30LOG_COEFFS[8]});
    r = intrinsics::horner32ssu_bulk4(r, x, {
        IQ30LOG_COEFFS[9], IQ30LOG_COEFFS[10], IQ30LOG_COEFFS[11], IQ30LOG_COEFFS[12]});
    r = intrinsics::mul32hss(r, x);
    constexpr int32_t c13 = static_cast<int32_t>(IQ30LOG_COEFFS[13]);
    return intrinsics::mul32hss(x, r + c13);   // 尾乘
}


template<size_t Q>
DEF_FXMATH_DECLARE_LEAN4_PROVEN
DEF_FXMATH_ATTRIBUTE_INLINE_FUNC
constexpr int32_t finalize_ln_compute(int32_t iq30_result, const int32_t exponent) noexcept {
    const int32_t sign = exponent >> 31;                        // srai，0 或 -1
    const int32_t abs_exp = (exponent ^ sign) - sign;           // |exp|（小范围，安全）
    const int32_t t = int32_t(intrinsics::mul32hu(UQ32_LN2, (uint32_t)abs_exp << Q));

    // 无符号回绕wrapping_add((t ^ sign) - sign)
    return int32_t(uint32_t(iq30_result >> (30 - Q)) 
        + ((uint32_t(t) ^ uint32_t(sign)) - uint32_t(sign)));
}


template<size_t Q>
DEF_FXMATH_DECLARE_LEAN4_PROVEN
static constexpr uint32_t ln32u_mininput_v = [] -> uint32_t{
    // \ln\left(\frac{b_{0}}{2^{Q}}\right)=\frac{I32MIN}{2^{Q}}
    // => e^{\left(\frac{-2^{31}}{2^{x}}+\ln\left(2^{x}\right)\right)}
    // 向上取整
    constexpr uint32_t arr[] = {0x00000010, 0x00015FC3, 0x00960AAE, 0x08A95552, 0x2F16AC6D};
    if(Q < 27) return 1;
    return arr[Q - 27];
}();


template<size_t Q>
DEF_FXMATH_DECLARE_LEAN4_PROVEN
// DEF_FXMATH_ATTRIBUTE_INLINE_FUNC
__attribute__((noinline))
constexpr int32_t ln32u(const math::fixed<Q, uint32_t> x) {
    const uint32_t uqn_input_bits = x.to_bits();

    if(uqn_input_bits == 0) [[unlikely]] return INT32_MIN;

    //计算最小输入下界，若小于这个下界则可能发生溢出，钳位到最小值
    if (uqn_input_bits < ln32u_mininput_v<Q>) [[unlikely]] {
        return INT32_MIN;
    }
    
    const auto mid = fxmath::impl::LnIntermediate::template from_nonzero<Q>(uqn_input_bits);
    return finalize_ln_compute<Q>(ln_poly(mid.iq32_input), mid.exponent);
}


}

namespace ymd::math{



template<size_t Q>
DEF_FXMATH_DECLARE_LEAN4_PROVEN
DEF_FXMATH_ATTRIBUTE_HOT_FUNC
constexpr fixed<Q, int32_t> ln(const fixed<Q, uint32_t> x) {
    return fixed<Q, int32_t>::from_bits(fxmath::impl::ln32u<Q>(x));
}

template<size_t Q>
DEF_FXMATH_DECLARE_LEAN4_PROVEN
DEF_FXMATH_ATTRIBUTE_HOT_FUNC
constexpr fixed<Q, int32_t> lg(const fixed<Q, uint32_t> x) {
    // lg10 换算：⌊(1/2.30258509299)·2³²⌋ = fixed<32,uint32_t>(1.0/LN10).to_bits()（硬编码，消除浮点除法）
    constexpr uint32_t INV_LN10_BITS = 1865280596u; // 0x6F2DEC54
    constexpr auto INV_LN10 = fixed<32, uint32_t>::from_bits(INV_LN10_BITS);
    return fixed<Q, int32_t>::from_bits(
        fxmath::intrinsics::mul32hsu(fxmath::impl::ln32u<Q>(x), INV_LN10.to_bits()));
}




}
#pragma once

#include "port.hpp"
#include "constants.hpp"
#include "div.hpp"
#include "log.hpp"
#include "sqrt.hpp"

namespace ymd::fxmath{
    
namespace impl{



struct alignas(4) [[nodiscard]] ExpIntermediate final{
    using Self = ExpIntermediate;

    uint32_t uq32_fract;
    uint32_t uqn_trunc;

    template<size_t Q>
    __attribute__((always_inline,  optimize( "-Ofast" )))
    static constexpr ExpIntermediate from(int32_t iqn_input){
        //此层保留模板信息，大大减小固件中存所有表的体积
        constexpr auto & initial_lut = EXP_TRUNC_INITIAL<Q>;
        constexpr uint32_t integer_offset = EXP_OFFSET_LUT[Q - 1];

        //此后擦除，真正开始计算流程
        return _from(iqn_input, Q, initial_lut, integer_offset);
    }

    __attribute__((always_inline,  optimize( "-Ofast" )))
    static constexpr ExpIntermediate _from(
        int32_t iqn_input, 
        size_t Q, 
        const ExpTruncInitial &initial_lut, 
        const uint32_t integer_offset
    ){
        DEF_FXMATH_ASSUME(Q <= 30);
        

        /* 整数部分查表（floor 索引，正负对称；MIN 单点越界 → 0：该处 e^x·2^Q ≈ 1 ulp） */
        #if 0
        const int32_t index = int32_t(iqn_input >> Q) + int32_t(integer_offset);
        uint32_t trunc;
        if (index < 0) {
            trunc = 0;
        } else {
            trunc = initial_lut[static_cast<uint32_t>(index)];
        }
        #else
        
        const int32_t index = int32_t(iqn_input >> Q) + int32_t(integer_offset);

        // mask = 0xFFFFFFFF 当 index < 0，否则为 0
        const uint32_t mask = static_cast<uint32_t>(index >> 31);

        // 当 index < 0 时 idx = 0，否则 idx = index
        const uint32_t idx = static_cast<uint32_t>(index & ~static_cast<int32_t>(mask));

        // 当 index < 0 时 ~mask = 0，结果为 0；否则 ~mask = 0xFFFFFFFF，保留 LUT 值
        uint32_t trunc = initial_lut[idx] & ~mask;
        #endif

        /* 提取正小数 f（低 Q 位提到高位；正负输入位模式对称，无需分支） */
        uint32_t uq32_fract = static_cast<uint32_t>(iqn_input) << (32 - Q);

        #if 0
        /* 归一化：f ≥ ln2 时 e^f = 2·e^(f−ln2)，整数部分 ×2 */
        if (uq32_fract >= uint32_t(UQ32_LN2)) {
            uq32_fract -= uint32_t(UQ32_LN2);
            trunc <<= 1;
        }
        #else
        const bool do_fix = uq32_fract >= uint32_t(UQ32_LN2);
        trunc <<= do_fix;
        const uint32_t fix_mask = uint32_t(-int32_t(do_fix));
        uq32_fract -= (UQ32_LN2) & fix_mask;

        #endif

        return ExpIntermediate{uq32_fract, trunc};
    }
};

__attribute__((always_inline,  optimize( "-Ofast" )))
[[nodiscard]] constexpr uint32_t finalize_exp_compute(ExpIntermediate self) noexcept {

    // \frac{2^{31}}{\left(10-i\right)!}
    DEF_FXMATH_ATTRIBUTE_HOT_TABLE static constexpr uint32_t IQ31EXP_COEFFS[11] = {
        0x0000024F, 0x0000171D, 0x0000D00D, 0x00068068, 0x002D82D8, 0x01111111, 
        0x05555555, 0x15555555, 0x40000000, 0x80000000, 0x80000000
    };

    uint32_t uq31_result = IQ31EXP_COEFFS[0];

    #define ITER_NTH_COEFF(n)\
        uq31_result = intrinsics::mul32hu(self.uq32_fract, uq31_result);\
        uq31_result += (n);\

    //表很小，操作步骤少，直接手动展开
    ITER_NTH_COEFF(IQ31EXP_COEFFS[1])
    ITER_NTH_COEFF(IQ31EXP_COEFFS[2])
    ITER_NTH_COEFF(IQ31EXP_COEFFS[3])
    ITER_NTH_COEFF(IQ31EXP_COEFFS[4])
    ITER_NTH_COEFF(IQ31EXP_COEFFS[5])
    ITER_NTH_COEFF(IQ31EXP_COEFFS[6])
    ITER_NTH_COEFF(IQ31EXP_COEFFS[7])
    ITER_NTH_COEFF(IQ31EXP_COEFFS[8])
    ITER_NTH_COEFF(IQ31EXP_COEFFS[9])

    uq31_result = intrinsics::mul32hu(self.uq32_fract, uq31_result);
    uq31_result += (IQ31EXP_COEFFS[10] );

    #undef ITER_NTH_COEFF


    const uint32_t uqn_res = intrinsics::mul32hu_round(self.uqn_trunc, uq31_result);


    #if 0
    auto has_single_bit = [](uint32_t x) -> bool{
    // auto has_single_bit = [](uint32_t x) {
        return ((x) & (x - 1)) == 0;
    };


    // x = 0（f=0 且表项恰 2^(Q+1)）：e^0 = 1 必须精确，跳过 +1
    if ((self.uq32_fract == 0) && has_single_bit(self.uqn_trunc)) {
        return uqn_res;
    }
    return uqn_res == UINT32_MAX ? UINT32_MAX : uqn_res + 1;
    #else
    bool do_inc = (((self.uq32_fract) | ((self.uqn_trunc) & (self.uqn_trunc - 1))) != 0);
    do_inc &= (uqn_res != UINT32_MAX);
    return uqn_res + (do_inc);
    #endif
}


template<size_t Q>
__attribute__((always_inline,  optimize( "-Ofast" )))
constexpr uint32_t exp32u_sat(int32_t iqn_input) noexcept {
    static_assert(Q <= 30, "out of table range");
    constexpr int32_t iqn_min = static_cast<int32_t>(IQN_EXP_MIN[Q - 1]);
    constexpr int32_t iqn_max = static_cast<int32_t>(IQN_EXP_MAX[Q - 1]);
    if (iqn_input < iqn_min) return 0;
    if (iqn_input > iqn_max) return UINT32_MAX;
    return finalize_exp_compute(ExpIntermediate::template from<Q>(iqn_input));
}

template<size_t Q>
__attribute__((always_inline,  optimize( "-Ofast" )))
constexpr int32_t sinh32i(int32_t x) noexcept {
    const uint32_t e_pos = exp32u_sat<Q>(x);
    const uint32_t e_neg = exp32u_sat<Q>(-x);
    if (e_pos >= e_neg) return int32_t((e_pos - e_neg) >> 1);
    return -int32_t((e_neg - e_pos) >> 1);
}


template<size_t Q>
__attribute__((always_inline,  optimize( "-Ofast" )))
constexpr uint32_t cosh32u(int32_t x) noexcept {
    const uint32_t e_pos = exp32u_sat<Q>(x);
    const uint32_t e_neg = exp32u_sat<Q>(-x);
    return (e_pos >> 1) + (e_neg >> 1);
}

template<size_t Q>
__attribute__((always_inline,  optimize( "-Ofast" )))
constexpr int32_t tanh32i(int32_t x) noexcept {
    const uint32_t e2 = exp32u_sat<Q>(int32_t(uint32_t(x) << 1));
    const uint32_t b = (e2 > UINT32_MAX - (uint32_t(1) << Q)) ? UINT32_MAX : (e2 + (uint32_t(1) << Q));
    const uint32_t term = (rcp32u_nonzero<Q, true>(b) >> (32 - Q)) << 1;
    return int32_t(uint32_t(1) << Q) - int32_t(term);
}


template<size_t Q>
__attribute__((always_inline,  optimize( "-Ofast" )))
constexpr uint32_t sigmoid32u(int32_t x) noexcept {
    const uint32_t e_neg = exp32u_sat<Q>(-x);
    const uint32_t b = (e_neg > UINT32_MAX - (uint32_t(1) << Q)) ? UINT32_MAX : (e_neg + (uint32_t(1) << Q));
    return rcp32u_nonzero<Q, true>(b) >> (32 - Q);
}

template<size_t Q>
__attribute__((always_inline,  optimize( "-Ofast" )))
constexpr int32_t artanh32i(int32_t x) noexcept {
    const int32_t num = int32_t(uint32_t(1) << Q) + x;
    const int32_t den = int32_t(uint32_t(1) << Q) - x;
    const uint32_t ratio = div32u_nonzero<Q, false>(uint32_t(num), uint32_t(den));
    const auto ln_mid = fxmath::impl::LnIntermediate::template from_nonzero<Q>(uint32_t(ratio));
    return finalize_ln_compute<Q>(ln_poly(ln_mid.iq32_input), ln_mid.exponent) >> 1;
}


template<size_t Q>
__attribute__((always_inline,  optimize( "-Ofast" )))
constexpr int32_t arsinh32i(int32_t x) noexcept {
    if (x < 0) {
        if (x == INT32_MIN) return INT32_MIN; /* 域外（−x 溢出，√·2^Q 超 u32），饱和 */
        return -arsinh32i<Q>(-x);
    }
    const uint64_t x2_bits = (uint64_t(int64_t(x) * int64_t(x))) + (uint64_t(1) << (2* Q));
    const auto sqrt_mid = SqrtIntermediate::template from_sqrt64u_nonzero<Q, SqrtNormStrategy::SQRT>(x2_bits >> Q);
    const uint32_t s = finalize_sqrt_compute<Q, SqrtNormStrategy::SQRT, 3>(sqrt_mid);
    const int32_t inside = x + int32_t(s);
    const auto ln_mid = fxmath::impl::LnIntermediate::template from_nonzero<Q>(uint32_t(inside));
    return finalize_ln_compute<Q>(ln_poly(ln_mid.iq32_input), ln_mid.exponent);
}

}

}

namespace ymd::math{
template<size_t Q>
constexpr math::fixed<Q, uint32_t> exp(const math::fixed<Q, int32_t> x) {
    static_assert(Q <= 30, "out of table range");
    return math::fixed<Q, uint32_t>::from_bits(fxmath::impl::exp32u_sat<Q>(x.to_bits()));
}

/** sinh（i32 输出，值域 ±e^|x|/2）。 */
template<size_t Q>
constexpr math::fixed<Q, int32_t> sinh(const math::fixed<Q, int32_t> x) {
    static_assert(Q <= 30, "out of table range");
    return math::fixed<Q, int32_t>::from_bits(fxmath::impl::sinh32i<Q>(x.to_bits()));
}

/** cosh（u32 输出，≥ 2^Q）。 */
template<size_t Q>
constexpr math::fixed<Q, uint32_t> cosh(const math::fixed<Q, int32_t> x) {
    static_assert(Q <= 30, "out of table range");
    return math::fixed<Q, uint32_t>::from_bits(fxmath::impl::cosh32u<Q>(x.to_bits()));
}

/** tanh（i32 输出，∈ (−2^Q, 2^Q)）。 */
template<size_t Q>
constexpr math::fixed<Q, int32_t> tanh(const math::fixed<Q, int32_t> x) {
    static_assert(Q <= 30, "out of table range");
    return math::fixed<Q, int32_t>::from_bits(fxmath::impl::tanh32i<Q>(x.to_bits()));
}

/** sigmoid（u32 输出，∈ (0, 2^Q]）。 */
template<size_t Q>
constexpr math::fixed<Q, uint32_t> sigmoid(const math::fixed<Q, int32_t> x) {
    static_assert(Q <= 30, "out of table range");
    return math::fixed<Q, uint32_t>::from_bits(fxmath::impl::sigmoid32u<Q>(x.to_bits()));
}

/** artanh = ½ln((1+x)/(1−x))（i32 输出；有效域 ratio ≤ 2³¹，Q=30 时 |x| ≤ 1/3）。 */
template<size_t Q>
constexpr math::fixed<Q, int32_t> artanh(const math::fixed<Q, int32_t> x) {
    static_assert(Q <= 30, "out of table range");
    return math::fixed<Q, int32_t>::from_bits(fxmath::impl::artanh32i<Q>(x.to_bits()));
}

/** arsinh = ln(x+√(x²+1))（i32 输出；|x| 大时 √·2^Q 超 u32 需 ln(2x) 分支）。 */
template<size_t Q>
constexpr math::fixed<Q, int32_t> arsinh(const math::fixed<Q, int32_t> x) {
    static_assert(Q <= 30, "out of table range");
    return math::fixed<Q, int32_t>::from_bits(fxmath::impl::arsinh32i<Q>(x.to_bits()));
}

}
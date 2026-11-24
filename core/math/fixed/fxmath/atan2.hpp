#pragma once

#include "port.hpp"
#include "constants.hpp"
#include "angleop.hpp"

#include "div.hpp"

namespace ymd::fxmath::impl{

struct alignas(4) [[nodiscard]] Atan2Flag final{
    using Self = Atan2Flag;

    static constexpr size_t PROP_BITPOS_BASE = 0;

    static constexpr size_t PROP_BITPOS_IS_SWAPPED = PROP_BITPOS_BASE + 1;
    static constexpr size_t PROP_BITPOS_X_IS_NEG = PROP_BITPOS_BASE + 2;
    static constexpr size_t PROP_BITPOS_Y_IS_NEG = PROP_BITPOS_BASE + 0;

    static constexpr uint32_t IS_SWAPPED_MASK = uint32_t(1u) << PROP_BITPOS_IS_SWAPPED;
    static constexpr uint32_t X_IS_NEG_MASK = uint32_t(1u) << PROP_BITPOS_X_IS_NEG;
    static constexpr uint32_t Y_IS_NEG_MASK = uint32_t(1u) << PROP_BITPOS_Y_IS_NEG;

    uint32_t bits;

    DEF_FXMATH_DECLARE_AXIOM
    DEF_FXMATH_ATTRIBUTE_INLINE_FUNC
    constexpr Atan2Flag add_is_swapped(this Self self, bool cond) noexcept {
        self.bits |= (cond << PROP_BITPOS_IS_SWAPPED);
        return self;
    }

    DEF_FXMATH_DECLARE_AXIOM
    DEF_FXMATH_ATTRIBUTE_INLINE_FUNC
    constexpr Atan2Flag add_x_is_neg(this Self self, bool cond) noexcept {
        self.bits |= (cond << PROP_BITPOS_X_IS_NEG);
        return self;
    }

    DEF_FXMATH_DECLARE_AXIOM
    DEF_FXMATH_ATTRIBUTE_INLINE_FUNC
    constexpr Atan2Flag add_y_is_neg(this Self self, bool cond) noexcept {
        self.bits |= (cond << PROP_BITPOS_Y_IS_NEG);
        return self;
    }

    DEF_FXMATH_DECLARE_AXIOM
    DEF_FXMATH_ATTRIBUTE_INLINE_FUNC
    static constexpr Self zero() noexcept{
        return std::bit_cast<Self>(uint32_t(0));
    }
};


DEF_FXMATH_DECLARE_LEAN4_PROVEN
DEF_FXMATH_ATTRIBUTE_INLINE_FUNC
[[nodiscard]] constexpr math::fixed<32, uint32_t> 
atan2_apply_flag(const Atan2Flag flag, const uint32_t x_sectlocal_pu) noexcept {
    const uint32_t x = x_sectlocal_pu;



    // -------------------------------------------------------------
    // y_is_neg | x_is_neg | is_swapped |
    // -------------------------------------------------------------
    //    0     |    0     |     0      |  x
    //    0     |    0     |     1      |  PI_OVER_2 - x
    //    0     |    1     |     0      |  PI - x
    //    0     |    1     |     1      |  PI_OVER_2 + x
    //    1     |    0     |     0      |  ~x
    //    1     |    0     |     1      |  ~(PI_OVER_2 - x)
    //    1     |    1     |     0      |  ~(PI - x)
    //    1     |    1     |     1      |  ~(PI_OVER_2 + x)
    // -------------------------------------------------------------
    // 按位取反不是 Bug，而是 Feature,确保+0和-0被映射为两个值
    // 通过牺牲 1 个 LSB 的精度，避免了 0 与 2π 在边界上的重叠歧义，使得输出值域严格处于 (0,2π]
    // 而非 [0,2π)。这是一种经典的防缠绕（Anti-Windup） 技巧

    #if 0
    const uint32_t sect_num = flag.bits;
    const uint32_t uq32_result_pu = [&]() -> uint32_t {
        constexpr uint32_t _PI_OVER_2 = 0x40000000u;  // π/2
        constexpr uint32_t _PI        = 0x80000000u;  // π
        constexpr auto IS_SWAPPED_MASK = Atan2Flag::IS_SWAPPED_MASK;
        constexpr auto X_IS_NEG_MASK = Atan2Flag::X_IS_NEG_MASK;
        constexpr auto Y_IS_NEG_MASK = Atan2Flag::Y_IS_NEG_MASK;
        switch (sect_num) {
            case 0 :  // y_neg=0, x_neg=0, swap=0  → 无操作
                return x;
            case IS_SWAPPED_MASK :  // y_neg=0, x_neg=0, swap=1  → 仅 swap
                return _PI_OVER_2 - x;
            case X_IS_NEG_MASK :  // y_neg=0, x_neg=1, swap=0  → 仅 x_neg
                return _PI - x;
            case X_IS_NEG_MASK | IS_SWAPPED_MASK :  // y_neg=0, x_neg=1, swap=1  → swap 后 x_neg
                return _PI_OVER_2 + x;
            case Y_IS_NEG_MASK :  // y_neg=1, x_neg=0, swap=0  → 仅 y_neg（取反）
                return ~x;
            case Y_IS_NEG_MASK | IS_SWAPPED_MASK :  // y_neg=1, x_neg=0, swap=1  → swap 后 y_neg
                return ~(_PI_OVER_2 - x);
            case Y_IS_NEG_MASK | X_IS_NEG_MASK :  // y_neg=1, x_neg=1, swap=0  → x_neg 后 y_neg
                return ~(_PI - x);
            case Y_IS_NEG_MASK | X_IS_NEG_MASK | IS_SWAPPED_MASK :  // y_neg=1, x_neg=1, swap=1  → swap → x_neg → y_neg
                return ~(_PI_OVER_2 + x);
            default:
                DEF_FXMATH_ASSUME(0);
        }
    }();
    #else
    const uint32_t l2_bits = (flag.bits >> 1);
    const uint32_t magic_offset = l2_bits << 1;
    const uint32_t magic2_offset = l2_bits;
    constexpr uint32_t MAGIC = 0b01100100;
    constexpr uint32_t MAGIC2 = 0b0110;
    const uint32_t base = ((MAGIC >> magic_offset) & 0b11) << 30;
    const bool do_neg = (MAGIC2 >> magic2_offset)& 0b01;
    uint32_t uq32_result_pu = base + ((x ^ (-int32_t(do_neg)))+ do_neg);
    const bool do_inverse = bool(flag.bits & 0b01);
    const uint32_t inverse_mask = uint32_t(-int32_t(do_inverse));
    uq32_result_pu ^= inverse_mask;

    #endif

    return math::fixed<32, uint32_t>::from_bits(uq32_result_pu);
};



// * Calculate atan2 using a 3rd order Taylor series. The coefficients are stored
// * in a lookup table with 17 ranges to give an accuracy of XX bits.
// *
// * The input to the Taylor series is the ratio of the two inputs and must be
// * in the range of 0 <= input <= 1. If the y argument is larger than the x
// * argument we must apply the following transformation:
// *
// *     atan(y/x) = pi/2 - atan(x/y)
// */
DEF_FXMATH_DECLARE_LEAN4_PROVEN
DEF_FXMATH_ATTRIBUTE_INLINE_FUNC
[[nodiscard]] static constexpr uint32_t atan_transform_ratio_to_pu(uint32_t uq32_ratio) noexcept {
    // uq32_ratio ∈ [0, 1)

    const auto & coeffs = fxmath::impl::UQ32ATAN_COEFFS_LUT[(uq32_ratio >> 27)];
    /*
    * Calculate atan(x) using the following Taylor series:
    *
    *     atan(x) = ((c3*x + c2)*x + c1)*x + c0
    */

    int32_t iq32_result_pu = 0;

    /* c3*x */
    iq32_result_pu = intrinsics::mul32hsu(coeffs[0], uq32_ratio);

    /* c3*x + c2 */
    iq32_result_pu = iq32_result_pu + coeffs[1];

    /* (c3*x + c2)*x */
    iq32_result_pu = intrinsics::mul32hsu(iq32_result_pu, uq32_ratio);

    /* (c3*x + c2)*x + c1 */
    iq32_result_pu = iq32_result_pu + coeffs[2];

    /* ((c3*x + c2)*x + c1)*x */
    iq32_result_pu = intrinsics::mul32hsu(iq32_result_pu, uq32_ratio);

    /* ((c3*x + c2)*x + c1)*x + c0 */
    iq32_result_pu = iq32_result_pu + coeffs[3];
    return iq32_result_pu;
}


DEF_FXMATH_DECLARE_LEAN4_PROVEN
DEF_FXMATH_ATTRIBUTE_HOT_FUNC
constexpr math::fixed<32, uint32_t> atan2pu32(
    const int32_t iqn_y,
    const int32_t iqn_x
) noexcept { 
    static constexpr uint32_t ONE_EIGHTH_UQ32 = (1u << (32 - 3));
    Atan2Flag flag = Atan2Flag::zero();

    uint32_t abs_y = [&]{
        const uint32_t u = std::bit_cast<uint32_t>(iqn_y);
        const uint32_t sign = u >> 31;
        flag = flag.add_y_is_neg(sign);
        return (u ^ (-sign)) + sign;   // 等价于 (x<0 ? -x : x)
    }();

    uint32_t abs_x = [&]{
        const uint32_t u = std::bit_cast<uint32_t>(iqn_x);
        const uint32_t sign = u >> 31;
        flag = flag.add_x_is_neg(sign);
        return (u ^ (-sign)) + sign;   // 等价于 (x<0 ? -x : x)
    }();



    if (abs_x == abs_y) [[unlikely]]{
        return atan2_apply_flag(flag, ONE_EIGHTH_UQ32);}

    const bool is_swapped = abs_y > abs_x;
    intrinsics::conditional_swap(abs_y, abs_x, is_swapped);
    //use nonbrach-bithack
    //（y < x）此除法绝对不饱和
    const uint32_t uq32_ratio = fxmath::impl::div32u_nonzero<32, true>(
        abs_y, abs_x);


    
    flag = flag.add_is_swapped(is_swapped);
    
    const uint32_t uq32_result_pu = atan_transform_ratio_to_pu(uq32_ratio);
    return atan2_apply_flag(flag, uq32_result_pu);
}

template<size_t Q>
DEF_FXMATH_DECLARE_LEAN4_PROVEN
DEF_FXMATH_ATTRIBUTE_HOT_FUNC
constexpr math::fixed<32, uint32_t> atanpu32(
    const int32_t iqn_y
) noexcept {
    static constexpr uint32_t ONE_EIGHTH_UQ32 = (1u << (32 - 3));
    Atan2Flag flag = Atan2Flag::zero();
    uint32_t uq32_ratio;


    const uint32_t abs_uqn_y = [&]{
        const uint32_t u = std::bit_cast<uint32_t>(iqn_y);
        const uint32_t sign = u >> 31;
        flag = flag.add_y_is_neg(sign);
        return (u ^ -sign) + sign;   // 等价于 (x<0 ? -x : x)
    }();

    constexpr uint32_t ONE_BITS = (1u << Q);

    if (abs_uqn_y == ONE_BITS) [[unlikely]]{
        return atan2_apply_flag(flag, ONE_EIGHTH_UQ32);}


    if (abs_uqn_y > ONE_BITS) {
        flag = flag.add_is_swapped(true);

        //（1 < y）此除法绝对不饱和
        uq32_ratio = ymd::fxmath::impl::rcp32u_nonzero<Q, true>(abs_uqn_y);
    }else{
        uq32_ratio = abs_uqn_y << (32 - Q);
    }

    const uint32_t uq32_result_pu = atan_transform_ratio_to_pu(uq32_ratio);
    return atan2_apply_flag(flag, uq32_result_pu);
}

}

namespace ymd::math{

template<size_t Q>
DEF_FXMATH_ATTRIBUTE_INLINE_FUNC
constexpr math::fixed<32, uint32_t> atan2pu(
    math::fixed<Q, int32_t> iqn_input_y, 
    math::fixed<Q, int32_t> iqn_input_x
) noexcept {
    return fxmath::impl::atan2pu32(iqn_input_y.to_bits(), iqn_input_x.to_bits());
}



template<size_t Q>
DEF_FXMATH_ATTRIBUTE_INLINE_FUNC
constexpr math::fixed<29, int32_t> atan2(
    math::fixed<Q, int32_t> iqn_input_y, 
    math::fixed<Q, int32_t> iqn_input_x
) noexcept {
    return ymd::math::uq32_to_rad(atan2pu<Q>(iqn_input_y, iqn_input_x));
}

template<size_t Q>
DEF_FXMATH_ATTRIBUTE_INLINE_FUNC
constexpr math::fixed<32, uint32_t> atanpu(
    math::fixed<Q, int32_t> iqn_input_y
) noexcept{
    return fxmath::impl::atanpu32<Q>(iqn_input_y.to_bits());
}


template<size_t Q>
DEF_FXMATH_ATTRIBUTE_INLINE_FUNC
constexpr math::fixed<29, int32_t> atan(
    math::fixed<Q, int32_t> iqn_input_y
) noexcept {
    return ymd::math::uq32_to_rad(atanpu<Q>(iqn_input_y));
}

}
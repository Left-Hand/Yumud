#pragma once

// #include "../fixed.hpp"

#include "port.hpp"
#include "constants.hpp"

#include "sqrt.hpp"

namespace ymd::fxmath::impl{

/*
 * Calculate asin using a 4th order Taylor series for inputs in the range of
 * zero to 0.5. The coefficients are stored in a lookup table with 17 ranges
 * to give an accuracy of 26 bits.
 *
 * For inputs greater than 0.5 we apply the following transformation:
 *
 *     asin(x) = PI/2 - 2*asin(sqrt((1 - x)/2))
 *
 * This transformation is derived from the following trig identities:
 *
 *     (1) asin(x) = PI/2 - acos(x)
 *     (2) sin(t/2)^2 = (1 - cos(t))/2
 *     (3) cos(t) = x
 *     (4) t = acos(x)
 *
 * Identity (2) can be simplified to give equation (5):
 *
 *     (5) t = 2*asin(sqrt((1 - cos(t))/2))
 *
 * Substituing identities (3) and (4) into equation (5) gives equation (6):
 *
 *     (6) acos(x) = 2*asin(sqrt((1 - x)/2))
 *
 * The final step is substituting equation (6) into identity (1):
 *
 *     asin(x) = PI/2 - 2*asin(sqrt((1 - x)/2))
 *
 * Acos is implemented using asin and identity (1).
 */


DEF_FXMATH_DECLARE_LEAN4_PROVEN
DEF_FXMATH_ATTRIBUTE_INLINE_FUNC
static constexpr int32_t asin_poly(const int32_t * coeffs, uint32_t abs_uq32_x){
    /*
     * Calculate asin(x) using the following Taylor series:
     *
     *     asin(x) = (((c4*x + c3)*x + c2)*x + c1)*x + c0
     */

    int32_t r;
    /* c4*x */
    r = intrinsics::mul32hsu((coeffs[0]), abs_uq32_x);

    /* c4*x + c3 */
    r += coeffs[1];

    /* (c4*x + c3)*x */
    r = intrinsics::mul32hsu(r, abs_uq32_x);

    /* (c4*x + c3)*x + c2 */
    r += coeffs[2];

    /* ((c4*x + c3)*x + c2)*x */
    r = intrinsics::mul32hsu(r, abs_uq32_x);

    /* ((c4*x + c3)*x + c2)*x + c1 */
    r += coeffs[3];

    /* (((c4*x + c3)*x + c2)*x + c1)*x */
    r = intrinsics::mul32hsu(r, abs_uq32_x);

    /* (((c4*x + c3)*x + c2)*x + c1)*x + c0 */
    r += coeffs[4];
    return r;
}

DEF_FXMATH_DECLARE_LEAN4_PROVEN
DEF_FXMATH_ATTRIBUTE_INLINE_FUNC
constexpr math::fixed<29, int32_t> asin32_nonneg(uint32_t abs_uq32_x){
    bool is_acos = false;

    // acos(x) = -(2 * asin(sqrt(1-x)/2)-pi/2)
    // -2\arcsin\left(\sqrt{\frac{\left(1-x\right)}{2}}\right)-\frac{\pi}{2}
    {
        const uint32_t uq32_input_temp = uint32_t( - abs_uq32_x);
        if (uq32_input_temp == 0x80000000u) [[unlikely]]{
            static constexpr int32_t IQ29_PI_BY_6_BITS = 281104952;
            return math::fixed<29, int32_t>::from_bits(IQ29_PI_BY_6_BITS);
        }else if (uq32_input_temp < 0x80000000u) {
            uint32_t z;

            // (√2 / 2)·2^32
            static constexpr uint32_t MAGIC = 3037000500U;
            if(uq32_input_temp == 0) [[unlikely]] z = 0;
            else{
                const uint32_t sqrt_x = fxmath::impl::sqrt32u_nonzero<32>(
                        math::fixed<32, int32_t>::from_bits(uq32_input_temp)).to_bits();
                z = intrinsics::mul32hu(sqrt_x, MAGIC);
            }
            abs_uq32_x = z;
            is_acos = true;
        } else {
            is_acos = false;
        }
    }


    /* Calculate the index using the left 6 most bits of the input. */
    /* Set the coefficient pointer. */
    // const size_t lut_index = std::min(size_t(abs_uq32_x >> 27), 15u);
    DEF_FXMATH_ASSUME(abs_uq32_x < (16u << 27));
    const size_t lut_index = size_t(abs_uq32_x >> 27);

    const auto & piq29_coeffs = IQ29ASIN_COEFFS[lut_index];
    int32_t iq29_result = asin_poly(piq29_coeffs.data(), abs_uq32_x);


    /* check if we switched to acos */
    if (is_acos) {
        constexpr int32_t IQ29_HALF_PI_BITS = 0x3243f6a8;
        iq29_result = iq29_result << 1;
        iq29_result -= IQ29_HALF_PI_BITS;      // this is equivalent to the above
        iq29_result = -iq29_result;       // but avoids using temporary registers
    }

    return math::fixed<29, int32_t>::from_bits(iq29_result);
}

template<size_t Q>
DEF_FXMATH_DECLARE_LEAN4_PROVEN
DEF_FXMATH_ATTRIBUTE_INLINE_FUNC
static constexpr math::fixed<29, int32_t> 
asin32i(const math::fixed<Q, int32_t> x){
    static_assert(Q <= 32);
    const uint32_t ux = std::bit_cast<uint32_t>(x.to_bits());
    if(ux == 0) [[unlikely]] return 0;
    const uint32_t is_negative  = (ux >> 31);
    uint32_t abs_x = (ux ^ -is_negative) + is_negative;

    // 将自变量域钳入[-1,1]
    // should return nan,but simply saturate
    // saturate is only needed when (Q < 32)
    if constexpr(Q < 32){
        constexpr uint32_t ONE_BITS = (uint32_t(1) << Q);
        if(abs_x > ONE_BITS) [[unlikely]]{
            abs_x = ONE_BITS;
        }
    }

    const uint32_t abs_uq32_x = [&]() -> uint32_t{
        return uint32_t(abs_x << (32 - Q));
    }();

    auto iq29_result = fxmath::impl::asin32_nonneg(abs_uq32_x);

    auto conditional_mask32 = [&](bool cond) -> uint32_t{
        return static_cast<uint32_t>(-int32_t(cond));
    };


    iq29_result.bits ^= conditional_mask32(is_negative);

    return iq29_result;
}
}

namespace ymd::math{

template<size_t Q>
// DEF_FXMATH_ATTRIBUTE_HOT_FUNC 
static constexpr fixed<29, int32_t> 
asin(const fixed<Q, int32_t> x){
    return fxmath::impl::asin32i(x);
}

template<size_t Q>
// DEF_FXMATH_ATTRIBUTE_HOT_FUNC 
static constexpr fixed<29, int32_t> 
acos(const fixed<Q, int32_t> x){
    constexpr int32_t IQ29_HALF_PI_BITS = 843314856; // ⌊(π/2)·2²⁹⌋
    return fixed<29, int32_t>::from_bits(IQ29_HALF_PI_BITS) - fxmath::impl::asin32i(x);
}

template<size_t Q>
DEF_FXMATH_ATTRIBUTE_HOT_FUNC 
static constexpr fixed<32, uint32_t> 
asinpu(const fixed<Q, int32_t> x){
    return rad_to_uq32(asin(x));
}

template<size_t Q>
DEF_FXMATH_ATTRIBUTE_HOT_FUNC 
static constexpr fixed<32, uint32_t> 
acospu(const fixed<Q, int32_t> x){
    return rad_to_uq32(acos(x));
}
}
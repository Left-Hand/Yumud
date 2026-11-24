#pragma once

#include "core/math/realmath.hpp"
#include "core/math/fixed/fixed_tmp.hpp"

namespace ymd::mc_math{

template<size_t Q, typename D>
requires(sizeof(D) == 4)
__always_inline __attribute__((const, optimize( "-Ofast" )))
static constexpr iiq32 make_iiq32(const math::fixed<Q, D> x){
    const D bits = x.to_bits();
    constexpr size_t LEFT_SHIFTS = 32 - Q;
    return iiq32::from_bits(int64_t(bits) << LEFT_SHIFTS);
} 

template<size_t Q, typename D>
requires(sizeof(D) == 4)
__always_inline __attribute__((const, optimize( "-Ofast" )))
static constexpr iiq32 square_to_iiq32_lossy(const math::fixed<Q, D> x){
    constexpr size_t RIGHT_SHIFTS = Q - (32 /2);
    const D bits = D(x.to_bits() >> RIGHT_SHIFTS);
    return iiq32::from_bits(int64_t(bits) * int64_t(bits));
} 

__always_inline __attribute__((const, optimize( "-Ofast" )))
static constexpr uq32 iiq32_crop_frac(const iiq32 x){
    return uq32::from_bits(uint32_t(x.to_bits() & UINT32_MAX));
}

__always_inline __attribute__((const, optimize( "-Ofast" )))
static constexpr int32_t iiq32_crop_revs(const iiq32 x){
    return int32_t(x.to_bits() >> 32);
}

__always_inline __attribute__((const, optimize( "-Ofast" )))
static constexpr iiq32 iiq32_add_revs(const iiq32 x, const int32_t n_revs){
    const auto frac = iiq32_crop_frac(x);
    const int32_t revs = iiq32_crop_revs(x);
    return iiq32::from_bits(int64_t(int64_t(revs + n_revs) << 32) | frac.to_bits());
}


// static_assert(iiq32_add_revs(iiq32(0.2f), 1).to_bits() == iiq32(1.2f).to_bits());

template<size_t Q_final, typename D_final, size_t Q, typename D>
__always_inline __attribute__((const, optimize( "-Ofast" )))
static constexpr math::fixed<Q_final, D_final> 
sub_clamp2_downcast(math::fixed<Q, D> lhs, math::fixed<Q, D> rhs, math::fixed<Q_final, D_final> ma){
    constexpr size_t RIGHT_SHIFTS = Q - Q_final;
    D y_bits = D((lhs.to_bits() - rhs.to_bits()));
    const D ma_bits = D(ma.to_bits()) << RIGHT_SHIFTS;
    if(y_bits > ma_bits) y_bits = ma_bits;
    if(y_bits < -ma_bits) y_bits = -ma_bits;
    return math::fixed<Q_final, D_final>::from_bits(y_bits >> RIGHT_SHIFTS);
}

static_assert(sub_clamp2_downcast(iiq32(1000), iiq32(-200), iq20(1000)).to_bits() == iq20(1000).to_bits());
static_assert(sub_clamp2_downcast(iiq32(6000), iiq32(-800), iq20(1000)).to_bits() == iq20(1000).to_bits());
static_assert(sub_clamp2_downcast(iiq32(-6000), iiq32(-800), iq20(1000)).to_bits() == iq20(-1000).to_bits());
static_assert(sub_clamp2_downcast(iiq32(0), iiq32(-800), iq20(1000)).to_bits() == iq20(800).to_bits());



__always_inline __attribute__((const, optimize( "-Ofast" )))
static constexpr math::fixed<20, int32_t> 
sub_clamp2_downcast_iq20_roundlsb(iiq32 lhs, iiq32 rhs, int32_t ma){
    #if 0
    constexpr size_t RIGHT_SHIFTS = (32 - 20) - 1;

    int64_t y_bits = int64_t((lhs.to_bits() - rhs.to_bits()));
    const int32_t head_bits = int32_t(y_bits >> 32);

    if(head_bits > ma) return iq20(ma);
    if(head_bits < -ma) return iq20(-ma);
    int32_t final_bits = int32_t(y_bits >> RIGHT_SHIFTS);
    return iq20::from_bits(int32_t(final_bits + 1) >> 1);
    #else
    return sub_clamp2_downcast<20, int32_t>(lhs, rhs, iq20(ma));
    #endif
}

static_assert(sub_clamp2_downcast_iq20_roundlsb(iiq32(1000), iiq32(-200), (1000)).to_bits() == iq20(1000).to_bits());
static_assert(sub_clamp2_downcast_iq20_roundlsb(iiq32(6000), iiq32(-800), (1000)).to_bits() == iq20(1000).to_bits());
static_assert(sub_clamp2_downcast_iq20_roundlsb(iiq32(-6000), iiq32(-800), (1000)).to_bits() == iq20(-1000).to_bits());
static_assert(sub_clamp2_downcast_iq20_roundlsb(iiq32(0), iiq32(-800), (1000)).to_bits() == iq20(800).to_bits());



static constexpr size_t pow2(const size_t x){
    [[assume(std::has_single_bit(x))]];
    return __builtin_ctz(x);
}

static_assert(pow2(1) == 0);
static_assert(pow2(2) == 1);
static_assert(pow2(16) == 4);

static constexpr std::tuple<uq32, int32_t> iiq32_depart(const iiq32 x){
    const uq32 prev_lap = uq32::from_bits(uint32_t(x.to_bits() & UINT32_MAX));
    int32_t floor_turns = int32_t(x.to_bits() >> 32);

    return {prev_lap, floor_turns};
} 


static constexpr iiq32 uq32_wrapped_diff(const uq32 last, const uq32 now){
    const iiq32 diff = iiq32::from_bits(
        static_cast<int64_t>(now.to_bits()) - static_cast<int64_t>(last.to_bits())
    );
    if(diff > iiq32(0.5)) return diff - 1;
    if(diff < iiq32(-0.5)) return diff + 1;
    return diff;
};

static_assert(uq32_wrapped_diff(0.35_uq32, 0.6_uq32).to_bits() == iiq32(0.25).to_bits());
static_assert(uq32_wrapped_diff(0.75_uq32, 0.50_uq32).to_bits() == iiq32(-0.25).to_bits());
static_assert(uq32_wrapped_diff(0.05_uq32, 0.80_uq32).to_bits() == iiq32(-0.25).to_bits());

static constexpr iiq32 iiq32_inc_uq32_wrapped(const iiq32 state, const uq32 last, const uq32 now){
    const auto diff = uq32_wrapped_diff(last, now);
    return state + diff;
}

// __no_inline
static constexpr iiq32 uq32_wrapped_update(
    iiq32 prev_absolute_position, 
    uq32 lap_position
){
    #if 0
    auto [prev_lap, floor_turns] = iiq32_depart(prev_absolute_position);
    const uint32_t lap_u32 = lap_position.to_bits();
    const uint32_t prev_lap_u32 = prev_lap.to_bits();

    if(lap_u32 - prev_lap_u32 > uint32_t(0x8000'0000)) [[unlikely]]{ 
        floor_turns--;
    }else if(prev_lap_u32 - lap_u32 > uint32_t(0x8000'0000)) [[unlikely]]{
        floor_turns++;
    }

    return iiq32::from_bits(int64_t(floor_turns) << 32 | lap_u32);
    #else
    // iiq32 diff = iiq32::from_bits(
    //     static_cast<int64_t>(lap_position.to_bits()) - static_cast<int64_t>(prev_absolute_position.to_bits() & UINT32_MAX)
    // );
    // if(diff > iiq32(0.5)) diff -= 1;
    // if(diff < iiq32(-0.5)) return diff += 1;
    // return prev_absolute_position + diff;

    return iiq32_inc_uq32_wrapped(
        prev_absolute_position, 
        uq32::from_bits(uint32_t(prev_absolute_position.to_bits() & UINT32_MAX)),
        lap_position);
    #endif
}

static constexpr uq32 conditional_neg_uq32(const uq32 x, const bool cond){
    uint32_t mask = uint32_t(-int32_t(cond));
    uint32_t bits = x.to_bits() ^ mask;
    return uq32::from_bits(bits);
}

static constexpr uq32 conditional_addhalf_uq32(const uq32 x, const bool cond){
    uint32_t addition = uint32_t(cond) << 31;
    uint32_t bits = x.to_bits() + addition;
    return uq32::from_bits(bits);
}

static constexpr iiq32 conditional_neg_iiq32(const iiq32 x, const bool cond){
    if(cond) return -x;
    return x;
}

// static_assert(conditional_neg_uq32(uq32(0.875), false).to_bits() == uq32(0.875).to_bits());
// static_assert(conditional_neg_uq32(uq32(0.875), true).to_bits() == uq32(0.125).to_bits());
// static_assert(conditional_neg_uq32(uq32(0.125), false).to_bits() == uq32(0.125).to_bits());
// static_assert(conditional_neg_uq32(uq32(0.125), true).to_bits() == uq32(0.875).to_bits());


[[nodiscard]] static constexpr size_t 
warp_index(const size_t x, const size_t len){
    size_t next = x;
    if(next > len) 
        next -= len;
    return next;
};


template<size_t Q1, size_t Q2, 
    typename D1, typename D2, 
    typename D = math::tmp::extended_mul_underlying_t<D1, D2>
    >
static constexpr math::fixed<Q1 + Q2, D> mul_extended_roundlsb(const math::fixed<Q1, D1> a, const math::fixed<Q2, D2> b) {
    return math::fixed<Q1 + Q2, D>::from_bits(static_cast<D>(a.to_bits()) * static_cast<D>(b.to_bits()));
}

template<size_t Q, size_t P>
static constexpr math::fixed<Q, int32_t> roundlsb_downcast(
    const math::fixed<P, int64_t> x
){
    int32_t bits = int32_t(x.to_bits() >> (P - Q - 1));
    bits = (bits + 1) >> 1;
    return math::fixed<Q, int32_t>::from_bits(bits);
}

template<size_t S, typename T>
static constexpr T rightshift_roundlsb(T x){
    x >>= (S - 1);
    x += 1;
    x >>= 1;
    return x;
}

static_assert(rightshift_roundlsb<2>(1022) == 256);
static_assert(rightshift_roundlsb<2>(1021) == 255);
static_assert(rightshift_roundlsb<2>(1024) == 256);
static_assert(rightshift_roundlsb<2>(1025) == 256);
static_assert(rightshift_roundlsb<2>(1027) == 257);
static_assert(rightshift_roundlsb<2>(-1024) == -256);

template<size_t Q, size_t P>
static constexpr math::fixed<Q, int32_t> mul_roundlsb(
    const math::fixed<Q, int32_t> lhs,
    const math::fixed<P, int32_t> rhs
){
    int32_t bits = int32_t((static_cast<int64_t>(lhs.to_bits()) * rhs.to_bits()) >> (P - 1));
    bits = (bits + 1) >> 1;
    return math::fixed<Q, int32_t>::from_bits(bits);
}



template<size_t Q, size_t P>
static constexpr math::fixed<Q, int32_t> mul_roundlsb_clamp2(
    const math::fixed<Q, int32_t> lhs,
    const math::fixed<P, int32_t> rhs,
    const math::fixed<Q, int32_t> ma
){
    int32_t bits = int32_t((static_cast<int64_t>(lhs.to_bits()) * rhs.to_bits()) >> (P - 1));
    bits = (bits + 1) >> 1;
    const int32_t ma_bits = ma.to_bits();
    if(bits > ma_bits) bits = ma_bits;
    if(bits < -ma_bits) bits = -ma_bits;
    return math::fixed<Q, int32_t>::from_bits(bits);
}

template<size_t Q, size_t P>
static constexpr math::fixed<Q, int32_t> mul_roundlsb_clamp2(
    const math::fixed<Q, int32_t> lhs,
    const int32_t rhs,
    const math::fixed<Q, int32_t> ma
){
    int32_t bits = lhs.to_bits();
    const int32_t ma_bits = ma.to_bits();
    if(bits > ma_bits) bits = ma_bits;
    if(bits < -ma_bits) bits = -ma_bits;
    return math::fixed<Q, int32_t>::from_bits(bits);
}

template<size_t Q, size_t P>
static constexpr math::fixed<Q, int32_t> mul_roundlsb_clamp2(
    const math::fixed<Q, int32_t> lhs,
    const math::fixed<P, int32_t> rhs,
    const int32_t ma
){
    return mul_roundlsb_clamp2(lhs, rhs, math::fixed<Q, int32_t>::from_bits(ma << Q));
}

static_assert(mul_roundlsb(4.0_iq20, 3.0_iq16).to_bits() == 12 << 20);
static_assert(mul_roundlsb(14.0_iq20, 3.0_iq16).to_bits() == 42 << 20);
static_assert(mul_roundlsb(14.0_iq20, -3.0_iq16).to_bits() == -42 << 20);
static_assert(mul_roundlsb_clamp2(4.0_iq20, 3.0_iq16, 13_iq20).to_bits() == 12 << 20);
static_assert(mul_roundlsb_clamp2(4.0_iq20, 3.0_iq16, 6_iq20).to_bits() == 6 << 20);
static_assert(mul_roundlsb_clamp2(4.0_iq20, 3.0_iq16, 6).to_bits() == 6 << 20);



template<typename D>
__always_inline __attribute__((const, optimize( "-Ofast" )))
static constexpr D clamp_int(const D x, const D mi, const D ma){
    if (__builtin_expect(x < mi, 0)) {
        return mi;
    }
    if (__builtin_expect(x > ma, 0)) {
        return ma;
    }
    return x;
} 


template<typename D>
__always_inline __attribute__((const, optimize( "-Ofast" )))
static constexpr D clamp2_int(const D x, const D side){
    return clamp_int<D>(x, -side, side);
}


template<size_t Q, typename D>
__always_inline __attribute__((const, optimize( "-Ofast" )))
static constexpr math::fixed<Q, D> step_to(
    math::fixed<Q, D> x, 
    math::fixed<Q, D> y, 
    math::fixed<Q, D> step
){
    const auto x_bits = clamp_int<D>(y.to_bits(), x.to_bits() - step.to_bits(), x.to_bits() + step.to_bits());
    return math::fixed<Q, D>::from_bits(x_bits);
}


template<size_t Q, typename D>
__always_inline __attribute__((const, optimize( "-Ofast" )))
static constexpr math::fixed<Q, D> clamp(math::fixed<Q, D> x, math::fixed<Q, D> mi, math::fixed<Q, D> ma){
    const auto y_bits = clamp_int<D>(x.to_bits(), mi.to_bits(), ma.to_bits());
    return math::fixed<Q, D>::from_bits(y_bits);
}



template<size_t Q, typename D>
__always_inline __attribute__((const, optimize( "-Ofast" )))
static constexpr math::fixed<Q, D> clamp2(math::fixed<Q, D> x, D ma){
    const auto y_bits = clamp2_int<D>(x.to_bits(), ma << Q);
    return math::fixed<Q, D>::from_bits(y_bits);
}


template<size_t Q, typename D>
__always_inline __attribute__((const, optimize( "-Ofast" )))
static constexpr math::fixed<Q, D> clamp2(math::fixed<Q, D> x, math::fixed<Q, D> ma){
    const auto y_bits = clamp2_int<D>(x.to_bits(), ma.to_bits());
    return math::fixed<Q, D>::from_bits(y_bits);
}



//一个数值稳定(可证明)用于求解sqrt(1 - (x)^2)的函数
//令δ(x) = sqrt(1 - (x)^2) - f(x), 可满足δ(x)恒大于0，同时使得δ(x)在考虑性能的同时足够小
//可用于对二维向量需要限定模长大小(缩放到单位圆形)的场合已知一边求解另一边
__always_inline __attribute__((const, optimize( "-Ofast" )))
static constexpr uq32 sat_ucircle(const uq32 x){
    // \left(1-x^{4}\right)+\frac{1}{2}x^{8}\cdot\left(1-x^{4}\right)
    // \left(-0.125x-0.125\right)x^{4}-\frac{1}{2}x^{2}

    const uint32_t x_u32 = x.to_bits();
    const uint32_t x2_u32 = fxmath::intrinsics::mul32hu(x_u32, x_u32);
    const uint32_t x4_u32 = fxmath::intrinsics::mul32hu(x2_u32, x2_u32);

    uint32_t res1 = (1 << (32 - 3));

    // -0.125x-0.125
    res1 = fxmath::intrinsics::mul32hu(res1, x_u32) + (1 << (32 - 3));
    // \left(-0.125x-0.125\right)x
    res1 = fxmath::intrinsics::mul32hu(res1, x4_u32);

    res1 += (x2_u32 >> 1);
    res1 = ~res1;
    
    const uint32_t one_minus_x4_u32 = ~x4_u32;
    const uint32_t x8_u32 = fxmath::intrinsics::mul32hu(x4_u32, x4_u32);
    uint32_t res2 = one_minus_x4_u32;
    res2 += fxmath::intrinsics::mul32hu(x8_u32 >> 1, one_minus_x4_u32);

    return uq32::from_bits(std::min(res1, res2));
}


template<size_t Q>
static constexpr math::fixed<Q, uint32_t> heightleg(
    const math::fixed<Q, int32_t> hypotenuse,
    const math::fixed<Q, int32_t> baseside
){
    const auto hypotenuse_sq64 = uint64_t(int64_t(hypotenuse.to_bits()) * hypotenuse.to_bits());
    const auto baseside_sq64 = uint64_t(int64_t(baseside.to_bits()) * baseside.to_bits());
    if(hypotenuse_sq64 <= baseside_sq64) return 0;

    return math::fixed<Q, uint32_t>::from_bits(
        fxmath::impl::SqrtIntermediate::template 
            from_sqsum64u_nonzero<Q, fxmath::impl::SqrtNormStrategy::MAG>(hypotenuse_sq64 - baseside_sq64)
        .template compute<Q, fxmath::impl::SqrtNormStrategy::MAG>()
    );
}

}
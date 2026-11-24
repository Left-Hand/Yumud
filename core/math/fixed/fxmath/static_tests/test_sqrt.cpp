#include "setup_test.hpp"
#include "core/math/fixed/fxmath/sqrt.hpp"

namespace {

// ============================================================================
// test_sqrt.cpp —— sqrt32u / inv_sqrt32u / sqrt64u / inv_sqrt64u / mag / inv_mag
//
// 精度声明的来源：
//   - 偶 Q ISQRT 界（Lean `invSqrtQ_correct` 机器验证，INVSQRT_BOUNDS.md）：
//     |qQVal Q (invSqrtQuBits Q N x) - 1/√(x/2^Q)| <= 1/2/2^Q + 2^(Q/2-1)·budget N
//     budget: N=2 -> 2^-21+2^-25, N>=3 -> 2^-27+2^-32
//   - 奇 Q ISQRT 界（Lean `invSqrtOddQuBitsUp_correct`）：
//     1/2/2^Q + 2^((Q+1)/2-1)·budget N（C++ `ITER_TIMES>=3 and Q>16` 时 N=3）
//   - sqrt64u Q=31 界（Lean `sqrt64uBits_correct`）：2^-26（x<2^31）
//   - 容差 = 实测最坏误差 × 16
// ============================================================================


template<size_t Q> using uq_t = math::fixed<Q, uint32_t>;

// ===== constexpr 参考实现（独立于被测 LUT+Newton 定点算法）=====

// 整数平方根（牛顿，纯 64 位）
static constexpr uint64_t isqrt_u64(uint64_t n){
    if(n == 0) return 0;
    uint64_t x = n, y = (x + 1) / 2;
    while(y < x){ x = y; y = (x + n / x) / 2; }
    return x;
}

// SQRT 参考（round-half-up，Q 偶 ≤ 30）：round(√x · 2^(Q/2)) = (isqrt(4x·2^Q)+1)/2
static constexpr uint32_t ref_sqrt_bits(size_t Q, uint32_t x){
    return uint32_t((isqrt_u64(uint64_t(x) << (Q + 2)) + 1) >> 1);
}

// 扫描容差（bits，实测最坏 × 16，见文件头注释）
template<size_t Q> static constexpr uint32_t isqrt_tol(){ return 8; }  // 默认
template<> constexpr uint32_t isqrt_tol<20>(){ return 256; }
template<> constexpr uint32_t isqrt_tol<22>(){ return 512; }
template<> constexpr uint32_t isqrt_tol<24>(){ return 16; }
template<> constexpr uint32_t isqrt_tol<28>(){ return 32; }
template<> constexpr uint32_t isqrt_tol<30>(){ return 32; }
template<size_t Q> static constexpr uint32_t sqrt_tol(){ return 8; }  // 默认
template<> constexpr uint32_t sqrt_tol<32>(){ return 16; }

// ISQRT 扫描（含饱和正确性检查）：对每个 x，
//   r == 0xFFFFFFFF → 真值必须 >= 2^(32-Q)（钳制正确）
//   否则            → |r/2^Q - 1/√(x/2^Q)| <= tol bits
template<size_t Q, size_t N>
static constexpr bool isqrt_scan_ok(const uint32_t (&xs)[N], uint32_t tol){
    constexpr double scale = double(1ull << Q);
    for(size_t i = 0; i < N; i++){
        const uint32_t x = xs[i];
        const uint32_t r = fxmath::impl::inv_sqrt32u_nonzero<Q>(uq_t<Q>::from_bits(x)).to_bits();
        const double target = 1.0 / std::sqrt(double(x) / scale);
        if(r == 0xFFFFFFFFu){
            // 真饱和：真值 >= 2^(32-Q)（允许 1 ulp 边界余量）
            if(target < double(1ull << (32 - Q)) - 1.0) return false;
        }else{
            double err = double(r) / scale - target;
            if(err < 0) err = -err;
            if(err * scale > double(tol)) return false;
        }
    }
    return true;
}

// SQRT 扫描：|r/2^Q - √(x/2^Q)| <= tol bits
template<size_t Q, size_t N>
static constexpr bool sqrt_scan_ok(const uint32_t (&xs)[N], uint32_t tol){
    constexpr double scale = double(1ull << Q);
    for(size_t i = 0; i < N; i++){
        const uint32_t x = xs[i];
        const uint32_t r = fxmath::impl::sqrt32u_nonzero<Q>(uq_t<Q>::from_bits(x)).to_bits();
        const double target = std::sqrt(double(x) / scale);
        double err = double(r) / scale - target;
        if(err < 0) err = -err;
        if(err * scale > double(tol)) return false;
    }
    return true;
}

// ISQRT 单调性（非饱和域：x 递增 → r 不增；饱和段跳过）
template<size_t Q, size_t N>
static constexpr bool isqrt_mono_ok(const uint32_t (&xs)[N]){
    uint32_t prev = 0;
    bool have = false;
    for(size_t i = 0; i < N; i++){
        const uint32_t r = fxmath::impl::inv_sqrt32u_nonzero<Q>(uq_t<Q>::from_bits(xs[i])).to_bits();
        if(r == 0xFFFFFFFFu) continue;  // 饱和段
        if(have && r > prev) return false;
        prev = r;
        have = true;
    }
    return true;
}

// SQRT 单调性（x 递增 → r 不降）
template<size_t Q, size_t N>
static constexpr bool sqrt_mono_ok(const uint32_t (&xs)[N]){
    uint32_t prev = 0;
    bool have = false;
    for(size_t i = 0; i < N; i++){
        const uint32_t r = fxmath::impl::sqrt32u_nonzero<Q>(uq_t<Q>::from_bits(xs[i])).to_bits();
        if(have && r < prev) return false;
        prev = r;
        have = true;
    }
    return true;
}

// ISQRT·SQRT 互逆：(r1/2^Q)·(r2/2^Q) ≈ 1。
// 两值互为倒数（乘积=1），小值一方的 1 ulp 舍入相对误差大，
// 故限定 x/2^Q ∈ [1/4, 4]（值 ∈ [0.5, 2]，1 ulp 相对 <= 2^-(Q-1)），
// 容差 = 4·2^-(Q-1)（4 ulp 相对余量）。
template<size_t Q, size_t N>
static constexpr bool isqrt_sqrt_inverse_ok(const uint32_t (&xs)[N]){
    constexpr double scale = double(1ull << Q);
    constexpr double tol = 4.0 / double(1ull << (Q - 1));
    for(size_t i = 0; i < N; i++){
        const uint32_t x = xs[i];
        if(double(x) < scale / 4.0 || double(x) > 4.0 * scale) continue;
        const uint32_t r1 = fxmath::impl::inv_sqrt32u_nonzero<Q>(uq_t<Q>::from_bits(x)).to_bits();
        if(r1 == 0xFFFFFFFFu) continue;
        const uint32_t r2 = fxmath::impl::sqrt32u_nonzero<Q>(uq_t<Q>::from_bits(x)).to_bits();
        const double prod = (double(r1) / scale) * (double(r2) / scale);
        double err = prod - 1.0;
        if(err < 0) err = -err;
        if(err > tol) return false;
    }
    return true;
}

// ===== 扫描点集（含 2 的幂、±1、边界、饱和/灰色区）=====
static constexpr uint32_t scan_pts[] = {
    1, 2, 3, 4, 5, 7, 8, 15, 16, 31, 32, 63, 64, 127, 128, 255, 256,
    511, 512, 1023, 1024, 4095, 4096, 16383, 16384, 65535, 65536,
    1u << 17, 1u << 20, 1u << 24, 1u << 28, (1u << 30) - 1, 1u << 30,
    (1u << 31) - 1, 1u << 31
};

// ===== 2 的幂精确性（模板；穷举验证 EXACT）=====
// SQRT: sqrt32u<Q>(2^(Q+2k)) == 2^(Q+k)（√(2^(2k)) = 2^k 精确）
template<size_t Q, size_t... Ks>
static constexpr bool sqrt_pow2_ok(){
    return ((fxmath::impl::sqrt32u_nonzero<Q>(
                uq_t<Q>::from_bits(1u << (Q + 2 * Ks))).to_bits() == (1u << (Q + Ks))) && ...);
}
// ISQRT: inv_sqrt32u<Q>(2^(Q+2k)) == 2^(Q-k)（1/√(2^(2k)) = 2^-k 精确）
template<size_t Q, size_t... Ks>
static constexpr bool inv_sqrt_pow2_ok(){
    return ((fxmath::impl::inv_sqrt32u_nonzero<Q>(
                uq_t<Q>::from_bits(1u << (Q + 2 * Ks))).to_bits() == (1u << (Q - Ks))) && ...);
}


[[maybe_unused]] static void test_sqrt(){


    {
        static constexpr uint32_t b1 = fxmath::impl::sqrt32u_nonzero<32>(uq32::from_bits(1u << (32-2))) .to_bits();
        static constexpr uint32_t b2 = fxmath::impl::sqrt32u_nonzero<32>(uq32::from_bits(1u << (32-4))) .to_bits();
        static_assert(abs_err<uint32_t>(b1, uq32::from_bits(1u << (32-1)).to_bits()) <= 2);
        static_assert(abs_err<uint32_t>(b2, uq32::from_bits(1u << (32-2)).to_bits()) <= 2);
    }

    {

        static constexpr uint32_t b1 = fxmath::impl::sqrt32u_nonzero<32>(uq32::from_bits(1u << (32-16))) .to_bits();
        static constexpr uint32_t b2 = fxmath::impl::sqrt32u_nonzero<32>(uq32::from_bits(1u << (32-18))) .to_bits();
        static_assert(b1
            == uq32::from_bits(1u << (32-8)).to_bits());
        static_assert(b2
            == uq32::from_bits(1u << (32-9)).to_bits());
    }

    static_assert(math::sqrt(iq16(0)) == iq16(0));
    static_assert(math::sqrt(iq16(4)) == iq16(2));
    static_assert(math::sqrt(iq16(16)) == iq16(4));
    static_assert(math::sqrt(iq16(64)) == iq16(8));
    static_assert(math::sqrt(iq16(128 * 128)) == iq16(128));

    static_assert(math::sqrt(uq16::from_bits(1)).to_bits() == 0x100);
    static_assert(math::sqrt(uq16::from_bits(4)).to_bits() == 0x200);
    static_assert(math::sqrt(uq16(0)) == uq16(0));
    static_assert(math::sqrt(uq16(4)) == uq16(2));
    static_assert(math::sqrt(uq16(16)) == uq16(4));
    static_assert(math::sqrt(uq16(64)) == uq16(8));
    static_assert(math::sqrt(std::numeric_limits<uq16>::max()) == uq16(256));

    static_assert(math::sqrt(iiq16(0)) == iq16(0));
    static_assert(math::sqrt(iiq16(4)) == iq16(2));
    static_assert(math::sqrt(iiq16(16)) == iq16(4));
    static_assert(math::sqrt(iiq16(64)) == iq16(8));
    static_assert(math::sqrt(iiq16(36)) == iq16(6));
    static_assert(math::sqrt(iiq16(16)) == iq16(4));

    static_assert(err64(math::sqrt(uq32(0.25)).to_bits(), uq32(0.5).to_bits()) <= 4);
    static_assert(err64(math::sqrt(uq32(1.0/16)).to_bits(), uq32(1.0/4).to_bits()) <= 4);
    static_assert(err64(math::sqrt(uq32(1.0/64)).to_bits(), uq32(1.0/8).to_bits()) <= 4);
    static_assert(err64(math::sqrt(uq32(1.0/256)).to_bits(), uq32(1.0/16).to_bits()) <= 4);

    static_assert(err64(math::sqrt(iq20(0.25)).to_bits(), iq20(0.5).to_bits()) <= 4);
    static_assert(err64(math::sqrt(iq20(1.0/16)).to_bits(), iq20(1.0/4).to_bits()) <= 4);
    static_assert(err64(math::sqrt(iq20(1.0/64)).to_bits(), iq20(1.0/8).to_bits()) <= 4);
    static_assert(err64(math::sqrt(iq20(1.0/256)).to_bits(), iq20(1.0/16).to_bits()) <= 4);

    static_assert(err64(math::sqrt(iq21(0.25)).to_bits(), iq21(0.5).to_bits()) <= 4);
    static_assert(err64(math::sqrt(iq21(1.0/16)).to_bits(), iq21(1.0/4).to_bits()) <= 4);
    static_assert(err64(math::sqrt(iq21(1.0/64)).to_bits(), iq21(1.0/8).to_bits()) <= 4);
    static_assert(err64(math::sqrt(iq21(1.0/256)).to_bits(), iq21(1.0/16).to_bits()) <= 4);

    static_assert(math::inv_sqrt(iq10(16)) == iq10(0.25));
    static_assert(math::inv_sqrt(iq16(16)) == iq16(0.25));
    static_assert(math::inv_sqrt(uq16(16)) == uq16(0.25));

    static_assert(math::mag(iq2(3), iq2(4)) == iq2(5));
    static_assert(math::mag(iq16(3), iq16(4)) == iq16(5));
    static_assert(math::mag(iq26(3), iq26(4)) == iq26(5));

    static_assert(math::inv_mag(iq16(3), iq16(4)).to_bits() == iq16(0.2).to_bits());
    static_assert(math::inv_mag(iq16(12), iq16(5)).to_bits() == iq16(1.0/13).to_bits());

    static_assert(math::mag(iq16(3), iq16(4)) == iq16(5));
    static_assert(math::mag(iq26(3), iq26(4)) == iq26(5));

    static_assert(math::inv_mag(iq16(3), iq16(4)).to_bits() == iq16(0.2).to_bits());
    static_assert(math::inv_mag(iq16(12), iq16(5)).to_bits() == iq16(1.0/13).to_bits());

    static_assert(math::mag(iq16(0), iq16(0), iq16(0)) == iq16(0));
    static_assert(math::mag(iq16(1), iq16(2), iq16(2)) == iq16(3));
    static_assert(math::mag(iq16(3), iq16(4), iq16(12)) == iq16(13));
    static_assert(math::mag(iq16(1), iq16(1), iq16(1), iq16(1)) == iq16(2));

    static_assert(math::inv_mag(iq16(1), iq16(2), iq16(2)).to_bits() == iq16(1.0/3).to_bits());

    // ---- A. 2 的幂精确性（SQRT / ISQRT，穷举验证 EXACT）----
    static_assert(sqrt_pow2_ok<8, 0, 1, 2, 3, 4, 5, 6, 7>());    // x = 2^8..2^22
    static_assert(sqrt_pow2_ok<12, 0, 1, 2, 3, 4, 5>());         // x = 2^12..2^22
    static_assert(sqrt_pow2_ok<16, 0, 1, 2, 3, 4, 5, 6>());      // x = 2^16..2^28
    static_assert(sqrt_pow2_ok<20, 0, 1, 2, 3, 4>());            // x = 2^20..2^28
    static_assert(inv_sqrt_pow2_ok<8, 0, 1, 2, 3, 4>());         // x = 2^8..2^16
    static_assert(inv_sqrt_pow2_ok<12, 0, 1, 2, 3, 4>());        // x = 2^12..2^20
    static_assert(inv_sqrt_pow2_ok<16, 0, 1, 2, 3, 4, 5, 6>());  // x = 2^16..2^28
    static_assert(inv_sqrt_pow2_ok<20, 0, 1, 2, 3, 4>());        // x = 2^20..2^28

    // ---- B. mask 移位修复回归（shift>=32 → 0；用户 2026-08 修改）----
    // 数学：shift>=32 时 (g + 2^(shift-1))/2^shift < 1（g<2^31）→ 舍入为 0
    static_assert(fxmath::impl::inv_sqrt32u_nonzero<8>(uq_t<8>::from_bits(0x40000000)).to_bits() == 0x00000000); // Q=8 shift=34
    static_assert(fxmath::impl::inv_sqrt32u_nonzero<6>(uq_t<6>::from_bits(0x00200000)).to_bits() == 0x00000000); // Q=6 shift=32
    static_assert(fxmath::impl::inv_sqrt32u_nonzero<4>(uq_t<4>::from_bits(0x00008000)).to_bits() == 0x00000000); // Q=4 shift>=32
    static_assert(fxmath::impl::inv_sqrt32u_nonzero<2>(uq_t<2>::from_bits(0x00000200)).to_bits() == 0x00000000); // Q=2 shift>=32
    static_assert(fxmath::impl::inv_sqrt32u_nonzero<9>(uq_t<9>::from_bits(0x20000000)).to_bits() == 0x00000000); // 奇Q=9 up 委托 shift''=32
    static_assert(fxmath::impl::inv_sqrt32u_nonzero<9>(uq_t<9>::from_bits(0x80000000)).to_bits() == 0x00000000); // 奇Q=9 down 委托 shift''=33
    static_assert(fxmath::impl::inv_sqrt32u_nonzero<7>(uq_t<7>::from_bits(0x02000000)).to_bits() == 0x00000000);
    static_assert(fxmath::impl::inv_sqrt32u_nonzero<5>(uq_t<5>::from_bits(0x00080000)).to_bits() == 0x00000000);

    // ---- C. 饱和灰色区降级修复回归（真值<2^32 不再错杀；用户 2026-08 修改）----
    // Q=21 x=1: 真值 2^31·√2 ≈ 3037000500（修复前错误饱和 0xFFFFFFFF）
    static_assert(fxmath::impl::inv_sqrt32u_nonzero<21>(uq_t<21>::from_bits(1)).to_bits() == 0xB504F334);
    static_assert(fxmath::impl::inv_sqrt32u_nonzero<21>(uq_t<21>::from_bits(2)).to_bits() == 0x7FFFFFFF);
    static_assert(fxmath::impl::inv_sqrt32u_nonzero<21>(uq_t<21>::from_bits(3)).to_bits() == 0x6882F5C0);
    static_assert(fxmath::impl::inv_sqrt32u_nonzero<21>(uq_t<21>::from_bits(4)).to_bits() == 0x5A82799A);
    static_assert(fxmath::impl::inv_sqrt32u_nonzero<21>(uq_t<21>::from_bits(8)).to_bits() == 0x40000000);
    // Q=23 灰色区 x∈(32,63]
    static_assert(fxmath::impl::inv_sqrt32u_nonzero<23>(uq_t<23>::from_bits(63)).to_bits() == 0xB6734990);
    static_assert(fxmath::impl::inv_sqrt32u_nonzero<23>(uq_t<23>::from_bits(32)).to_bits() == 0xFFFFFFFE);
    // 偶 Q 灰色区
    static_assert(fxmath::impl::inv_sqrt32u_nonzero<22>(uq_t<22>::from_bits(4)).to_bits() == 0xFFFFFFFE);
    static_assert(fxmath::impl::inv_sqrt32u_nonzero<25>(uq_t<25>::from_bits(2048)).to_bits() == 0xFFFFFFFE);

    // ---- D. 奇 Q 委托代表点（ISQRT）----
    static_assert(fxmath::impl::inv_sqrt32u_nonzero<9>(uq_t<9>::from_bits(1)).to_bits() == 0x00002D41);
    static_assert(fxmath::impl::inv_sqrt32u_nonzero<9>(uq_t<9>::from_bits(7)).to_bits() == 0x0000111B);
    static_assert(fxmath::impl::inv_sqrt32u_nonzero<9>(uq_t<9>::from_bits(100)).to_bits() == 0x00000487);
    static_assert(fxmath::impl::inv_sqrt32u_nonzero<11>(uq_t<11>::from_bits(1)).to_bits() == 0x00016A0A);
    static_assert(fxmath::impl::inv_sqrt32u_nonzero<11>(uq_t<11>::from_bits(15)).to_bits() == 0x00005D7A);
    static_assert(fxmath::impl::inv_sqrt32u_nonzero<11>(uq_t<11>::from_bits(1000)).to_bits() == 0x00000B73);
    static_assert(fxmath::impl::inv_sqrt32u_nonzero<13>(uq_t<13>::from_bits(1)).to_bits() == 0x000B504F);
    static_assert(fxmath::impl::inv_sqrt32u_nonzero<13>(uq_t<13>::from_bits(31)).to_bits() == 0x00020831);
    static_assert(fxmath::impl::inv_sqrt32u_nonzero<15>(uq_t<15>::from_bits(1)).to_bits() == 0x005A827A);
    static_assert(fxmath::impl::inv_sqrt32u_nonzero<15>(uq_t<15>::from_bits(63)).to_bits() == 0x000B6735);
    static_assert(fxmath::impl::inv_sqrt32u_nonzero<17>(uq_t<17>::from_bits(1)).to_bits() == 0x02D413CD);
    static_assert(fxmath::impl::inv_sqrt32u_nonzero<17>(uq_t<17>::from_bits(127)).to_bits() == 0x00404061);
    static_assert(fxmath::impl::inv_sqrt32u_nonzero<19>(uq_t<19>::from_bits(1)).to_bits() == 0x16A09E67);
    static_assert(fxmath::impl::inv_sqrt32u_nonzero<19>(uq_t<19>::from_bits(255)).to_bits() == 0x016ABF74);
    static_assert(fxmath::impl::inv_sqrt32u_nonzero<19>(uq_t<19>::from_bits(4096)).to_bits() == 0x005A827A);

    // ---- E. 偶 Q 代表点（ISQRT）----
    static_assert(fxmath::impl::inv_sqrt32u_nonzero<8>(uq_t<8>::from_bits(1)).to_bits() == 0x00001000);
    static_assert(fxmath::impl::inv_sqrt32u_nonzero<8>(uq_t<8>::from_bits(255)).to_bits() == 0x00000101);
    static_assert(fxmath::impl::inv_sqrt32u_nonzero<12>(uq_t<12>::from_bits(1)).to_bits() == 0x00040000);
    static_assert(fxmath::impl::inv_sqrt32u_nonzero<12>(uq_t<12>::from_bits(4095)).to_bits() == 0x00001001);
    static_assert(fxmath::impl::inv_sqrt32u_nonzero<16>(uq_t<16>::from_bits(1)).to_bits() == 0x01000000);
    static_assert(fxmath::impl::inv_sqrt32u_nonzero<16>(uq_t<16>::from_bits(65535)).to_bits() == 0x00010001);
    static_assert(fxmath::impl::inv_sqrt32u_nonzero<16>(uq_t<16>::from_bits(65536)).to_bits() == 0x00010000);
    static_assert(fxmath::impl::inv_sqrt32u_nonzero<20>(uq_t<20>::from_bits(1)).to_bits() == 0x40000000);
    static_assert(fxmath::impl::inv_sqrt32u_nonzero<20>(uq_t<20>::from_bits(1024)).to_bits() == 0x02000000);
    static_assert(fxmath::impl::inv_sqrt32u_nonzero<20>(uq_t<20>::from_bits(1048576)).to_bits() == 0x00100000);

    // ---- F. SQRT 代表点 ----
    static_assert(fxmath::impl::sqrt32u_nonzero<16>(uq_t<16>::from_bits(1)).to_bits() == 0x00000100);
    static_assert(fxmath::impl::sqrt32u_nonzero<16>(uq_t<16>::from_bits(1048576)).to_bits() == 0x00040000);
    static_assert(fxmath::impl::sqrt32u_nonzero<16>(uq_t<16>::from_bits(1073741825)).to_bits() == 0x00800000);
    static_assert(fxmath::impl::sqrt32u_nonzero<16>(uq_t<16>::from_bits(2147483647)).to_bits() == 0x00B504F3);
    static_assert(fxmath::impl::sqrt32u_nonzero<21>(uq_t<21>::from_bits(1)).to_bits() == 0x000005A8);
    static_assert(fxmath::impl::sqrt32u_nonzero<21>(uq_t<21>::from_bits(16777216)).to_bits() == 0x005A827A);
    static_assert(fxmath::impl::sqrt32u_nonzero<32>(uq32::from_bits(1)).to_bits() == 0x00010000);
    static_assert(fxmath::impl::sqrt32u_nonzero<32>(uq32::from_bits(65536)).to_bits() == 0x01000000);
    static_assert(fxmath::impl::sqrt32u_nonzero<32>(uq32::from_bits(2147483647)).to_bits() == 0xB504F334);

    // ---- G. 64 位（sqrt64u / inv_sqrt64u）----
    using uq64_31 = math::fixed<31, uint64_t>;
    using uq64_16 = math::fixed<16, uint64_t>;
    // sqrt64u<31>: result/2^31 ≈ √(x/2^31)，x ∈ [1, 2^33)（Lean sqrt64uBits_correct 界 2^-26）
    static_assert(fxmath::impl::sqrt64u_nonzero<31>(uq64_31::from_bits(1ull)).to_bits() == 0x0000B505);      // √(1/2^31)·2^31 = 2^15.5
    static_assert(fxmath::impl::sqrt64u_nonzero<31>(uq64_31::from_bits(2ull)).to_bits() == 0x00010000);      // √(2/2^31)·2^31 = 2^16
    static_assert(fxmath::impl::sqrt64u_nonzero<31>(uq64_31::from_bits(65536ull)).to_bits() == 0x00B504F3);
    static_assert(fxmath::impl::sqrt64u_nonzero<31>(uq64_31::from_bits(1073741824ull)).to_bits() == 0x5A82799A);
    static_assert(fxmath::impl::sqrt64u_nonzero<31>(uq64_31::from_bits(2147483648ull)).to_bits() == 0x7FFFFFFE); // x=2^31: √1·2^31 → Q>=30 左移分支
    static_assert(fxmath::impl::sqrt64u_nonzero<31>(uq64_31::from_bits(4294967296ull)).to_bits() == 0xB504F334);
    static_assert(fxmath::impl::sqrt64u_nonzero<31>(uq64_31::from_bits(8589934591ull)).to_bits() == 0xFFFFFFFE); // x=2^33-1
    // inv_sqrt64u<31>: x>=2^31 不饱和（真值 <= 2^31），x<2^31 饱和（真值 > 2^31）
    static_assert(fxmath::impl::inv_sqrt64u_nonzero<31>(uq64_31::from_bits(1ull)).to_bits() == 0xFFFFFFFF);
    static_assert(fxmath::impl::inv_sqrt64u_nonzero<31>(uq64_31::from_bits(2ull)).to_bits() == 0xFFFFFFFF);
    static_assert(fxmath::impl::inv_sqrt64u_nonzero<31>(uq64_31::from_bits(2147483648ull)).to_bits() == 0x7FFFFFFF);
    static_assert(fxmath::impl::inv_sqrt64u_nonzero<31>(uq64_31::from_bits(4294967295ull)).to_bits() == 0x5A82799B);
    static_assert(fxmath::impl::inv_sqrt64u_nonzero<31>(uq64_31::from_bits(8589934591ull)).to_bits() == 0x40000000);
    // inv_sqrt64u<16>（ISQRT 可用域）
    static_assert(fxmath::impl::inv_sqrt64u_nonzero<16>(uq64_16::from_bits(1ull)).to_bits() == 0x01000000);
    static_assert(fxmath::impl::inv_sqrt64u_nonzero<16>(uq64_16::from_bits(2ull)).to_bits() == 0x00B504F3);
    static_assert(fxmath::impl::inv_sqrt64u_nonzero<16>(uq64_16::from_bits(65536ull)).to_bits() == 0x00010000);

    // ---- H. 真饱和正确性（真值 >= 2^(32-Q) → 0xFFFFFFFF）----
    static_assert(fxmath::impl::inv_sqrt32u_nonzero<22>(uq_t<22>::from_bits(1)).to_bits() == 0xFFFFFFFF); // 真值 2^33
    static_assert(fxmath::impl::inv_sqrt32u_nonzero<22>(uq_t<22>::from_bits(2)).to_bits() == 0xFFFFFFFF); // 真值 2^32.5
    static_assert(fxmath::impl::inv_sqrt32u_nonzero<22>(uq_t<22>::from_bits(3)).to_bits() == 0xFFFFFFFF); // 真值 > 2^32
    static_assert(fxmath::impl::inv_sqrt32u_nonzero<24>(uq_t<24>::from_bits(1)).to_bits() == 0xFFFFFFFF); // 真值 2^36
    static_assert(fxmath::impl::inv_sqrt32u_nonzero<24>(uq_t<24>::from_bits(7)).to_bits() == 0xFFFFFFFF);
    static_assert(fxmath::impl::inv_sqrt32u_nonzero<28>(uq_t<28>::from_bits(1)).to_bits() == 0xFFFFFFFF); // 真值 2^42
    static_assert(fxmath::impl::inv_sqrt32u_nonzero<30>(uq_t<30>::from_bits(1)).to_bits() == 0xFFFFFFFF); // 真值 2^45
    static_assert(fxmath::impl::inv_sqrt32u_nonzero<23>(uq_t<23>::from_bits(1)).to_bits() == 0xFFFFFFFF); // 真值 2^34.5
    static_assert(fxmath::impl::inv_sqrt32u_nonzero<23>(uq_t<23>::from_bits(16)).to_bits() == 0xFFFFFFFF); // 真值 2^32.5

    // ---- I. 结构化扫描（constexpr double 参考 + 饱和正确性，容差 = 实测×16）----
    // ISQRT：Q=8/12/16（N=2，C++ Q<=16 两迭代）；Q=20/21/22/24/28/30（N=3，Q>16）
    static_assert(isqrt_scan_ok<8>(scan_pts, isqrt_tol<8>()));
    static_assert(isqrt_scan_ok<12>(scan_pts, isqrt_tol<12>()));
    static_assert(isqrt_scan_ok<16>(scan_pts, isqrt_tol<16>()));
    static_assert(isqrt_scan_ok<20>(scan_pts, isqrt_tol<20>()));
    static_assert(isqrt_scan_ok<21>(scan_pts, isqrt_tol<21>()));
    static_assert(isqrt_scan_ok<22>(scan_pts, isqrt_tol<22>()));
    static_assert(isqrt_scan_ok<24>(scan_pts, isqrt_tol<24>()));
    static_assert(isqrt_scan_ok<28>(scan_pts, isqrt_tol<28>()));
    static_assert(isqrt_scan_ok<30>(scan_pts, isqrt_tol<30>()));
    // SQRT：Q=16/21/32
    static_assert(sqrt_scan_ok<16>(scan_pts, sqrt_tol<16>()));
    static_assert(sqrt_scan_ok<21>(scan_pts, sqrt_tol<21>()));
    static_assert(sqrt_scan_ok<32>(scan_pts, sqrt_tol<32>()));

    // ---- J. 便捷 API 补充 + mag/inv_mag 平方和语义 ----
    static_assert(math::inv_sqrt(uq16(0)).to_bits() == 0);              // 零输入 → 0
    static_assert(math::inv_sqrt(uq16(16)).to_bits() == uq16(0.25).to_bits());
    static_assert(math::sqrt(uq32(0)).to_bits() == 0);
    // mag_sqsum64u 的 sum 是 bits 平方和：iq16(3),iq16(4) → 25·2^32
    static_assert(fxmath::impl::mag_sqsum64u_nonzero<16>(25ull << 32).to_bits() == iq16(5).to_bits());
    static_assert(fxmath::impl::mag_sqsum64u_nonzero<16>((9ull << 32) + (16ull << 32)).to_bits() == iq16(5).to_bits());
    static_assert(fxmath::impl::mag_sqsum64u_nonzero<26>(25ull << 52).to_bits() == iq26(5).to_bits());
    static_assert(fxmath::impl::inv_mag_sqsum64u_nonzero<16>(25ull << 32).to_bits() == iq16(0.2).to_bits());
    static_assert(fxmath::impl::inv_mag_sqsum64u_nonzero<16>((9ull << 32) + (16ull << 32)).to_bits() == iq16(0.2).to_bits());
    // 毕达哥拉斯三元组（精确）：5-12-13（bits 平方和 = 169·2^32）
    static_assert(math::mag(iq16(5), iq16(12)) == iq16(13));
    static_assert(math::inv_mag(iq16(5), iq16(12)).to_bits() == iq16(1.0/13).to_bits());
    // 三输入 mag 3-4-12 → 13
    static_assert(math::mag(iq16(3), iq16(4), iq16(12)) == iq16(13));
    static_assert(math::inv_mag(iq16(3), iq16(4), iq16(12)).to_bits() == iq16(1.0/13).to_bits());

    // ---- K. corner case：奇 Q 委托 up/down 切换（x = 2^31）----
    // x=2^31-1 走 up 委托（偶 Q+1，输入 2x），x=2^31 走 down 委托（偶 Q-1，输入 x/2）
    static_assert(fxmath::impl::inv_sqrt32u_nonzero<21>(uq_t<21>::from_bits(2147483647)).to_bits() == 0x00010000);
    static_assert(fxmath::impl::inv_sqrt32u_nonzero<21>(uq_t<21>::from_bits(2147483648)).to_bits() == 0x00010000); // 切换连续
    static_assert(fxmath::impl::inv_sqrt32u_nonzero<19>(uq_t<19>::from_bits(2147483647)).to_bits() == 0x00002000);
    static_assert(fxmath::impl::inv_sqrt32u_nonzero<19>(uq_t<19>::from_bits(2147483648)).to_bits() == 0x00002000);
    static_assert(fxmath::impl::inv_sqrt32u_nonzero<17>(uq_t<17>::from_bits(2147483647)).to_bits() == 0x00000400);
    static_assert(fxmath::impl::inv_sqrt32u_nonzero<17>(uq_t<17>::from_bits(2147483648)).to_bits() == 0x00000400);

    // ---- L. corner case：归一化切换（x = 2^30，invSqrtQK 的 if x<2^30 边界）----
    static_assert(fxmath::impl::inv_sqrt32u_nonzero<16>(uq_t<16>::from_bits(1073741823)).to_bits() == 0x00000200);
    static_assert(fxmath::impl::inv_sqrt32u_nonzero<16>(uq_t<16>::from_bits(1073741824)).to_bits() == 0x00000200);
    static_assert(fxmath::impl::inv_sqrt32u_nonzero<16>(uq_t<16>::from_bits(1073741825)).to_bits() == 0x00000200);
    static_assert(fxmath::impl::inv_sqrt32u_nonzero<20>(uq_t<20>::from_bits(1073741823)).to_bits() == 0x00008000);
    static_assert(fxmath::impl::inv_sqrt32u_nonzero<20>(uq_t<20>::from_bits(1073741824)).to_bits() == 0x00008000);
    static_assert(fxmath::impl::inv_sqrt32u_nonzero<8>(uq_t<8>::from_bits(1073741823)).to_bits() == 0x00000000); // Q=8 此处已入 mask 域
    static_assert(fxmath::impl::inv_sqrt32u_nonzero<8>(uq_t<8>::from_bits(1073741824)).to_bits() == 0x00000000);

    // ---- M. corner case：mask 边界（最后一个非 0 / 第一个 0）----
    static_assert(fxmath::impl::inv_sqrt32u_nonzero<8>(uq_t<8>::from_bits(67108863)).to_bits() == 0x00000001);  // 2^26-1: shift=31
    static_assert(fxmath::impl::inv_sqrt32u_nonzero<8>(uq_t<8>::from_bits(67108864)).to_bits() == 0x00000000);  // 2^26: shift=32
    static_assert(fxmath::impl::inv_sqrt32u_nonzero<6>(uq_t<6>::from_bits(1048575)).to_bits() == 0x00000001);
    static_assert(fxmath::impl::inv_sqrt32u_nonzero<6>(uq_t<6>::from_bits(1048576)).to_bits() == 0x00000000);
    static_assert(fxmath::impl::inv_sqrt32u_nonzero<4>(uq_t<4>::from_bits(16383)).to_bits() == 0x00000001);
    static_assert(fxmath::impl::inv_sqrt32u_nonzero<4>(uq_t<4>::from_bits(16384)).to_bits() == 0x00000000);
    static_assert(fxmath::impl::inv_sqrt32u_nonzero<9>(uq_t<9>::from_bits(536870911)).to_bits() == 0x00000001);  // 2^29-1: shift''=31
    static_assert(fxmath::impl::inv_sqrt32u_nonzero<9>(uq_t<9>::from_bits(536870912)).to_bits() == 0x00000000);  // 2^29: shift''=32

    // ---- N. corner case：饱和/灰色区边界 ----
    static_assert(fxmath::impl::inv_sqrt32u_nonzero<22>(uq_t<22>::from_bits(3)).to_bits() == 0xFFFFFFFF);  // 真值 > 2^32 → 真饱和
    static_assert(fxmath::impl::inv_sqrt32u_nonzero<22>(uq_t<22>::from_bits(4)).to_bits() == 0xFFFFFFFE);  // 真值 = 2^32 边界 → g<<1 = 2^32-2
    static_assert(fxmath::impl::inv_sqrt32u_nonzero<24>(uq_t<24>::from_bits(256)).to_bits() == 0xFFFFFFFE); // 真值 = 2^32 边界
    static_assert(fxmath::impl::inv_sqrt32u_nonzero<24>(uq_t<24>::from_bits(257)).to_bits() == 0xFF805FB0); // 灰色区
    static_assert(fxmath::impl::inv_sqrt32u_nonzero<24>(uq_t<24>::from_bits(511)).to_bits() == 0xB5324570); // 灰色区
    static_assert(fxmath::impl::inv_sqrt32u_nonzero<24>(uq_t<24>::from_bits(512)).to_bits() == 0xB504F334); // 出灰色区
    static_assert(fxmath::impl::inv_sqrt32u_nonzero<23>(uq_t<23>::from_bits(33)).to_bits() == 0xFC176442);  // 灰色区
    static_assert(fxmath::impl::inv_sqrt32u_nonzero<21>(uq_t<21>::from_bits(1)).to_bits() == 0xB504F334);  // 灰色区（重复，含注释）
    static_assert(fxmath::impl::inv_sqrt32u_nonzero<21>(uq_t<21>::from_bits(2)).to_bits() == 0x7FFFFFFF);  // exp''=0 → 返回 g

    // ---- O. corner case：完全平方 SQRT（x = k²·2^Q → k·2^(Q/2) 精确）----
    static_assert(fxmath::impl::sqrt32u_nonzero<16>(uq_t<16>::from_bits(589824)).to_bits() == 0x00030000);   // 9·2^16 → 3·2^16
    static_assert(fxmath::impl::sqrt32u_nonzero<16>(uq_t<16>::from_bits(1638400)).to_bits() == 0x00050000);  // 25·2^16 → 5·2^16
    static_assert(fxmath::impl::sqrt32u_nonzero<16>(uq_t<16>::from_bits(3211264)).to_bits() == 0x00070000);  // 49·2^16 → 7·2^16
    static_assert(fxmath::impl::sqrt32u_nonzero<16>(uq_t<16>::from_bits(5308416)).to_bits() == 0x00090000);  // 81·2^16 → 9·2^16
    static_assert(fxmath::impl::sqrt32u_nonzero<16>(uq_t<16>::from_bits(7929856)).to_bits() == 0x000B0000);  // 121·2^16 → 11·2^16
    static_assert(fxmath::impl::sqrt32u_nonzero<8>(uq_t<8>::from_bits(2304)).to_bits() == 0x00000300);       // 9·2^8 → 3·2^8
    static_assert(fxmath::impl::sqrt32u_nonzero<8>(uq_t<8>::from_bits(6400)).to_bits() == 0x00000500);       // 25·2^8 → 5·2^8
    static_assert(fxmath::impl::sqrt32u_nonzero<32>(uq_t<32>::from_bits(9)).to_bits() == 0x00030000);        // 9/2^32 → 3·2^16
    static_assert(fxmath::impl::sqrt32u_nonzero<32>(uq_t<32>::from_bits(25)).to_bits() == 0x00050000);       // 25/2^32 → 5·2^16

    // ---- P. corner case：u64 边界（sqrt64u<31> 域 [1, 2^33)，from_u64 归一化切换）----
    static_assert(fxmath::impl::sqrt64u_nonzero<31>(math::fixed<31, uint64_t>::from_bits(3ull)).to_bits() == 0x00013989);
    static_assert(fxmath::impl::sqrt64u_nonzero<31>(math::fixed<31, uint64_t>::from_bits(1073741823ull)).to_bits() == 0x5A827999); // 2^30-1
    static_assert(fxmath::impl::sqrt64u_nonzero<31>(math::fixed<31, uint64_t>::from_bits(1073741824ull)).to_bits() == 0x5A82799A); // 2^30
    static_assert(fxmath::impl::sqrt64u_nonzero<31>(math::fixed<31, uint64_t>::from_bits(1073741825ull)).to_bits() == 0x5A82799B); // 2^30+1
    // inv_sqrt64u<31>：x=2^30 灰色区（真值 2^31·√2 修复后返回真值）
    static_assert(fxmath::impl::inv_sqrt64u_nonzero<31>(math::fixed<31, uint64_t>::from_bits(1073741824ull)).to_bits() == 0xB504F334);
    static_assert(fxmath::impl::inv_sqrt64u_nonzero<31>(math::fixed<31, uint64_t>::from_bits(1073741823ull)).to_bits() == 0xB504F336);
    static_assert(fxmath::impl::inv_sqrt64u_nonzero<31>(math::fixed<31, uint64_t>::from_bits(8589934592ull)).to_bits() == 0x40000000); // 2^33
    // inv_sqrt64u<16>：u32 max 边界
    static_assert(fxmath::impl::inv_sqrt64u_nonzero<16>(math::fixed<16, uint64_t>::from_bits(4294967295ull)).to_bits() == 0x00000100);
    static_assert(fxmath::impl::inv_sqrt64u_nonzero<16>(math::fixed<16, uint64_t>::from_bits(4294967296ull)).to_bits() == 0x00000100);

    // ---- Q. corner case：ISQRT 大 x（u32 上界附近，非饱和域）----
    static_assert(fxmath::impl::inv_sqrt32u_nonzero<16>(uq_t<16>::from_bits(2147483647)).to_bits() == 0x0000016A);
    static_assert(fxmath::impl::inv_sqrt32u_nonzero<16>(uq_t<16>::from_bits(2147483648)).to_bits() == 0x0000016A);
    static_assert(fxmath::impl::inv_sqrt32u_nonzero<12>(uq_t<12>::from_bits(2147483647)).to_bits() == 0x00000006);
    static_assert(fxmath::impl::inv_sqrt32u_nonzero<12>(uq_t<12>::from_bits(2147483648)).to_bits() == 0x00000006);

    // ---- R. 单调性（防大回归；饱和段跳过）----
    static_assert(isqrt_mono_ok<8>(scan_pts));
    static_assert(isqrt_mono_ok<12>(scan_pts));
    static_assert(isqrt_mono_ok<16>(scan_pts));
    static_assert(isqrt_mono_ok<20>(scan_pts));
    static_assert(isqrt_mono_ok<21>(scan_pts));
    static_assert(isqrt_mono_ok<24>(scan_pts));
    static_assert(sqrt_mono_ok<16>(scan_pts));
    static_assert(sqrt_mono_ok<21>(scan_pts));
    static_assert(sqrt_mono_ok<32>(scan_pts));

    // ---- S. ISQRT·SQRT 互逆（(r1/2^Q)(r2/2^Q) ≈ 1；限定 x/2^Q ∈ [1/4,4]）----
    static_assert(isqrt_sqrt_inverse_ok<8>(scan_pts));
    static_assert(isqrt_sqrt_inverse_ok<12>(scan_pts));
    static_assert(isqrt_sqrt_inverse_ok<16>(scan_pts));
    static_assert(isqrt_sqrt_inverse_ok<20>(scan_pts));
    static_assert(isqrt_sqrt_inverse_ok<21>(scan_pts));
}

}

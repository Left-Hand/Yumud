#include "setup_test.hpp"
#include "core/math/fixed/fxmath/sin_cos.hpp"

namespace {

static constexpr uint32_t safe_abs_i32(int32_t x){
    const uint32_t u = std::bit_cast<uint32_t>(x);
    const uint32_t sign = u >> 31;
    return (u ^ -sign) + sign;   // 等价于 (x<0 ? -x : x)
};

static_assert(safe_abs_i32(0x7fff'ffff) == 0x7fff'ffffu);
static_assert(safe_abs_i32(0x8000'0000) == 0x8000'0000u);

// —— 整数比特误差比较（直接对比 Q31 位模式，避免浮点转换；
//    在 -fsingle-precision-constant 下同样稳健）——
static constexpr int64_t err_bits(const int32_t a, const int32_t b){
    const int64_t d = int64_t(a) - int64_t(b);
    return d < 0 ? -d : d;
}

// 精度声明（Lean 4 机器验证，见 sin_cos.hpp 注释）：
//   3 阶（sinpu/cospu/sincospu）：|sinpu(X) - sin(theta)| <= 2^-26 ≈ 32 Q31-bits
//   2 阶（*_approx）：截断误差 x^3/6 <= 2^-20.6 ≈ 1352 Q31-bits
// 阈值留余量以容纳固定点构造/舍入（-fsingle-precision-constant 等编译选项）。
static constexpr int64_t SINPU_ERR_3O = 128;   // 3 阶（证明界 32 bits）
static constexpr int64_t SINPU_ERR_2O = 4096;  // 2 阶（证明界 ~1352 bits）

// 精确期望 bits（Q31）：round(sin(2πx)·2^31)，仅用于精确 per-unit 输入（2 的幂/8 分母）
static constexpr int32_t SIN45_BITS = 1518500250;   // ±√2/2 · 2^31
static constexpr int32_t SIN90_BITS = std::numeric_limits<iq31>::max().to_bits(); // sin(90°) 饱和 2^31-1
static constexpr int32_t SIN270_BITS = -2147483647 - 1; // sin(270°) = -1 = INT32_MIN

[[maybe_unused]] static void test_sin(){
    // —— 精确特殊角（per-unit 输入，0.25 = 90°）——
    static_assert(math::sinpu(iq16(0)).to_bits() == 0);
    static_assert(math::sinpu(iq16(0.25)).to_bits() == std::numeric_limits<iq31>::max().to_bits());
    static_assert(math::sinpu(iq16(0.5)).to_bits() == iq16(0).to_bits());
    static_assert(math::sinpu(iq16(1.0)).to_bits() == iq16(0).to_bits());

    // —— 8 扇区边界（每 45°，折叠后 φ = 0 或 π/4 的 LUT 端点）——
    static_assert(math::sinpu(iq31(0)).to_bits() == 0);                                     // 0°
    static_assert(err_bits(math::sinpu(iq31(0.125)).to_bits(), SIN45_BITS) < SINPU_ERR_3O); // 45°
    static_assert(math::sinpu(iq31(0.25)).to_bits() == SIN90_BITS);                         // 90°
    static_assert(err_bits(math::sinpu(iq31(0.375)).to_bits(), SIN45_BITS) < SINPU_ERR_3O); // 135°
    static_assert(math::sinpu(iq31(0.5)).to_bits() == 0);                                   // 180°
    static_assert(err_bits(math::sinpu(iq31(0.625)).to_bits(), -SIN45_BITS) < SINPU_ERR_3O); // 225°
    static_assert(err_bits(math::sinpu(iq31(0.75)).to_bits(), SIN270_BITS) < SINPU_ERR_3O);  // 270°
    static_assert(err_bits(math::sinpu(iq31(0.875)).to_bits(), -SIN45_BITS) < SINPU_ERR_3O); // 315°

    // —— iq30 输入兼容性（原有测试保留）——
    static_assert(math::sinpu(iq30(0)).to_bits() == iq30(0).to_bits());
    static_assert(math::sinpu(iq30(0.25)).to_bits() == std::numeric_limits<iq31>::max().to_bits());
    static_assert(math::sinpu(iq30(0.5)).to_bits() == iq30(0).to_bits());
    static_assert(math::sinpu(iq30(1.0)).to_bits() == iq30(0).to_bits());
}

[[maybe_unused]] static void test_cos(){
    // —— 精确特殊角 ——
    static_assert(math::cospu(iq16(0)).to_bits() == std::numeric_limits<iq31>::max().to_bits()); // cos(0°) = 1（表项饱和）
    static_assert(math::cospu(iq16(0.25)).to_bits() == iq16(0).to_bits());                        // cos(90°) = 0
    static_assert(err_bits(math::cospu(iq16(0.5)).to_bits(), SIN270_BITS) < SINPU_ERR_3O);        // cos(180°) = -1
    static_assert(math::cospu(iq16(1.0)).to_bits() == std::numeric_limits<iq31>::max().to_bits()); // cos(360°) = 1

    // —— 8 扇区边界 ——
    static_assert(math::cospu(iq31(0)).to_bits() == std::numeric_limits<iq31>::max().to_bits()); // 0°
    static_assert(err_bits(math::cospu(iq31(0.125)).to_bits(), SIN45_BITS) < SINPU_ERR_3O);      // 45°
    static_assert(math::cospu(iq31(0.25)).to_bits() == 0);                                       // 90°
    static_assert(err_bits(math::cospu(iq31(0.375)).to_bits(), -SIN45_BITS) < SINPU_ERR_3O);     // 135°
    static_assert(err_bits(math::cospu(iq31(0.5)).to_bits(), SIN270_BITS) < SINPU_ERR_3O);       // 180°
    static_assert(err_bits(math::cospu(iq31(0.625)).to_bits(), -SIN45_BITS) < SINPU_ERR_3O);     // 225°
    static_assert(math::cospu(iq31(0.75)).to_bits() == 0);                                       // 270°
    static_assert(err_bits(math::cospu(iq31(0.875)).to_bits(), SIN45_BITS) < SINPU_ERR_3O);      // 315°
}

[[maybe_unused]] static void test_sincospu(){
    // sincospu 联合输出（std::array<iq31,2>：{sin, cos}）
    constexpr auto sc1 = math::sincospu(iq31(0.125)); // 45°
    static_assert(err_bits(sc1[0].to_bits(), SIN45_BITS) < SINPU_ERR_3O);
    static_assert(err_bits(sc1[1].to_bits(), SIN45_BITS) < SINPU_ERR_3O);

    constexpr auto sc2 = math::sincospu(iq31(0.375)); // 135°
    static_assert(err_bits(sc2[0].to_bits(), SIN45_BITS) < SINPU_ERR_3O);
    static_assert(err_bits(sc2[1].to_bits(), -SIN45_BITS) < SINPU_ERR_3O);
}

[[maybe_unused]] static void test_approx(){
    // —— 二阶泰勒变体（taylor_2o）：证明界 2^-20.6 ≈ 1352 Q31-bits ——
    static_assert(err_bits(math::sinpu_approx(iq31(0.125)).to_bits(), SIN45_BITS) < SINPU_ERR_2O);  // 45°
    static_assert(err_bits(math::sinpu_approx(iq31(0.375)).to_bits(), SIN45_BITS) < SINPU_ERR_2O);  // 135°
    static_assert(err_bits(math::sinpu_approx(iq31(0.625)).to_bits(), -SIN45_BITS) < SINPU_ERR_2O); // 225°
    static_assert(err_bits(math::sinpu_approx(iq31(0.875)).to_bits(), -SIN45_BITS) < SINPU_ERR_2O); // 315°
    static_assert(err_bits(math::cospu_approx(iq31(0.125)).to_bits(), SIN45_BITS) < SINPU_ERR_2O);  // 45°
    static_assert(err_bits(math::cospu_approx(iq31(0.375)).to_bits(), -SIN45_BITS) < SINPU_ERR_2O); // 135°
}


// —— 逐位访问 impl（纯函数 u32→i32）——
static constexpr int32_t sinpu_bits(uint32_t u){
    return fxmath::impl::make_sincospu_intermdeiate(u)
        .exact_sine_series(fxmath::impl::sincos_exact_laws::sine_poly_taylor_3o).to_bits();
}
static constexpr int32_t cospu_bits(uint32_t u){
    return fxmath::impl::make_sincospu_intermdeiate(u)
        .exact_cosine_series(fxmath::impl::sincos_exact_laws::sine_poly_taylor_3o).to_bits();
}
static constexpr int32_t sinpu_approx_bits(uint32_t u){
    return fxmath::impl::make_sincospu_intermdeiate(u)
        .exact_sine_series(fxmath::impl::sincos_exact_laws::sine_poly_taylor_2o).to_bits();
}
static constexpr int32_t cospu_approx_bits(uint32_t u){
    return fxmath::impl::make_sincospu_intermdeiate(u)
        .exact_cosine_series(fxmath::impl::sincos_exact_laws::sine_poly_taylor_2o).to_bits();
}

#if 1

// —— per-unit 单用例（corner：特殊值/扇区边界/最坏点）——
    static_assert(sinpu_bits(0x00000000u) == 0);
    static_assert(cospu_bits(0x00000000u) == 2147483647);
    static_assert(sinpu_bits(0x00000001u) == 2);
    static_assert(cospu_bits(0x00000001u) == 2147483646);
    static_assert(sinpu_bits(0x00000002u) == 5);
    static_assert(cospu_bits(0x00000002u) == 2147483646);
    static_assert(sinpu_bits(0x00000003u) == 8);
    static_assert(cospu_bits(0x00000003u) == 2147483646);
    static_assert(sinpu_bits(0x00000004u) == 12);
    static_assert(cospu_bits(0x00000004u) == 2147483646);
    static_assert(sinpu_bits(0x00000007u) == 21);
    static_assert(cospu_bits(0x00000007u) == 2147483646);
    static_assert(sinpu_bits(0x00000008u) == 24);
    static_assert(cospu_bits(0x00000008u) == 2147483646);
    static_assert(sinpu_bits(0x0000000Fu) == 46);
    static_assert(cospu_bits(0x0000000Fu) == 2147483646);
    static_assert(sinpu_bits(0x00000010u) == 49);
    static_assert(cospu_bits(0x00000010u) == 2147483646);
    static_assert(sinpu_bits(0x0000001Fu) == 96);
    static_assert(cospu_bits(0x0000001Fu) == 2147483646);
    static_assert(sinpu_bits(0x00000020u) == 100);
    static_assert(cospu_bits(0x00000020u) == 2147483646);
    static_assert(sinpu_bits(0x0000003Fu) == 197);
    static_assert(cospu_bits(0x0000003Fu) == 2147483646);
    static_assert(sinpu_bits(0x00000040u) == 200);
    static_assert(cospu_bits(0x00000040u) == 2147483646);
    static_assert(sinpu_bits(0x0000007Fu) == 398);
    static_assert(cospu_bits(0x0000007Fu) == 2147483646);
    static_assert(sinpu_bits(0x00000080u) == 401);
    static_assert(cospu_bits(0x00000080u) == 2147483646);
    static_assert(sinpu_bits(0x000000FFu) == 800);
    static_assert(cospu_bits(0x000000FFu) == 2147483646);
    static_assert(sinpu_bits(0x00000100u) == 803);
    static_assert(cospu_bits(0x00000100u) == 2147483646);
    static_assert(sinpu_bits(0x00000400u) == 3216);
    static_assert(cospu_bits(0x00000400u) == 2147483646);
    static_assert(sinpu_bits(0x00100001u) == 3294200);
    static_assert(cospu_bits(0x00100001u) == 2147481120);
    static_assert(sinpu_bits(0x01000000u) == 52701887);
    static_assert(cospu_bits(0x01000000u) == 2146836865);
    static_assert(sinpu_bits(0x01FFFFFFu) == 105372024);
    static_assert(cospu_bits(0x01FFFFFFu) == 2144896910);
    static_assert(sinpu_bits(0x04000000u) == 210490206);
    static_assert(cospu_bits(0x04000000u) == 2137142927);
    static_assert(sinpu_bits(0x08000001u) == 418953279);
    static_assert(cospu_bits(0x08000001u) == 2106220350);
    static_assert(sinpu_bits(0x0FFFFFFFu) == 821806410);
    static_assert(cospu_bits(0x0FFFFFFFu) == 1984016190);
    static_assert(sinpu_bits(0x1FFFFFFFu) == 1518500247);
    static_assert(cospu_bits(0x1FFFFFFFu) == 1518500252);
    static_assert(sinpu_bits(0x20000000u) == 1518500252);
    static_assert(cospu_bits(0x20000000u) == 1518500247);
    static_assert(sinpu_bits(0x20000001u) == 1518500254);
    static_assert(cospu_bits(0x20000001u) == 1518500245);
    static_assert(sinpu_bits(0x24A01C6Fu) == 1680743589);
    static_assert(cospu_bits(0x24A01C6Fu) == 1336707514);
    static_assert(sinpu_bits(0x3FFFFFFFu) == 2147483647);
    static_assert(cospu_bits(0x3FFFFFFFu) == 0);
    static_assert(sinpu_bits(0x40000000u) == 2147483647);
    static_assert(cospu_bits(0x40000000u) == 0);
    static_assert(sinpu_bits(0x40000001u) == 2147483646);
    static_assert(cospu_bits(0x40000001u) == -3);
    static_assert(sinpu_bits(0x5FFFFFFFu) == 1518500252);
    static_assert(cospu_bits(0x5FFFFFFFu) == -1518500248);
    static_assert(sinpu_bits(0x60000000u) == 1518500247);
    static_assert(cospu_bits(0x60000000u) == -1518500253);
    static_assert(sinpu_bits(0x60000001u) == 1518500245);
    static_assert(cospu_bits(0x60000001u) == -1518500255);
    static_assert(sinpu_bits(0x64A01C6Fu) == 1336707514);
    static_assert(cospu_bits(0x64A01C6Fu) == -1680743590);
    static_assert(sinpu_bits(0x7FFFFFFFu) == 0);
    static_assert(cospu_bits(0x7FFFFFFFu) == -2147483647);
    static_assert(sinpu_bits(0x80000000u) == 0);
    static_assert(cospu_bits(0x80000000u) == -2147483647);
    static_assert(sinpu_bits(0x80000001u) == -3);
    static_assert(cospu_bits(0x80000001u) == -2147483647);
    static_assert(sinpu_bits(0x9FFFFFFFu) == -1518500248);
    static_assert(cospu_bits(0x9FFFFFFFu) == -1518500253);
    static_assert(sinpu_bits(0xA0000000u) == -1518500253);
    static_assert(cospu_bits(0xA0000000u) == -1518500248);
    static_assert(sinpu_bits(0xA0000001u) == -1518500255);
    static_assert(cospu_bits(0xA0000001u) == -1518500246);
    static_assert(sinpu_bits(0xBFFFFFFFu) == -2147483647);
    static_assert(cospu_bits(0xBFFFFFFFu) == 0);
    static_assert(sinpu_bits(0xC0000000u) == -2147483647);
    static_assert(cospu_bits(0xC0000000u) == 0);
    static_assert(sinpu_bits(0xC0000001u) == -2147483647);
    static_assert(cospu_bits(0xC0000001u) == 2);
    static_assert(sinpu_bits(0xDFFFFFFFu) == -1518500253);
    static_assert(cospu_bits(0xDFFFFFFFu) == 1518500247);
    static_assert(sinpu_bits(0xE0000000u) == -1518500248);
    static_assert(cospu_bits(0xE0000000u) == 1518500252);
    static_assert(sinpu_bits(0xE0000001u) == -1518500246);
    static_assert(cospu_bits(0xE0000001u) == 1518500254);
    static_assert(sinpu_bits(0xFFFFFFFDu) == -6);
    static_assert(cospu_bits(0xFFFFFFFDu) == 2147483646);
    static_assert(sinpu_bits(0xFFFFFFFEu) == -3);
    static_assert(cospu_bits(0xFFFFFFFEu) == 2147483646);
    static_assert(sinpu_bits(0xFFFFFFFFu) == 0);
    static_assert(cospu_bits(0xFFFFFFFFu) == 2147483647);

// —— approx(2o) 单用例（最坏点 + 45°）——
    static_assert(sinpu_approx_bits(0x8145F22Du) == -67098624);
    static_assert(cospu_approx_bits(0x8145F22Du) == -2146435152);
    static_assert(sinpu_approx_bits(0x4145F22Du) == 2146435151);
    static_assert(cospu_approx_bits(0x4145F22Du) == -67098624);
    static_assert(sinpu_approx_bits(0x20000000u) == 1518500234);
    static_assert(cospu_approx_bits(0x20000000u) == 1518500265);

// —— rad_to_uq32 换算单用例（新 angleop 语义）——
    static_assert(math::rad_to_uq32(math::fixed<31, int32_t>::from_bits(0)).to_bits() == 0x00000000u);
    static_assert(math::rad_to_uq32(math::fixed<31, int32_t>::from_bits(1)).to_bits() == 0x00000000u);
    static_assert(math::rad_to_uq32(math::fixed<31, int32_t>::from_bits(-1)).to_bits() == 0xFFFFFFFFu);
    static_assert(math::rad_to_uq32(math::fixed<31, int32_t>::from_bits(2)).to_bits() == 0x00000000u);
    static_assert(math::rad_to_uq32(math::fixed<31, int32_t>::from_bits(-2)).to_bits() == 0xFFFFFFFFu);
    static_assert(math::rad_to_uq32(math::fixed<31, int32_t>::from_bits(3)).to_bits() == 0x00000000u);
    static_assert(math::rad_to_uq32(math::fixed<31, int32_t>::from_bits(-3)).to_bits() == 0xFFFFFFFFu);
    static_assert(math::rad_to_uq32(math::fixed<31, int32_t>::from_bits(1073741824)).to_bits() == 0x145F306Du);
    static_assert(math::rad_to_uq32(math::fixed<31, int32_t>::from_bits(-1073741824)).to_bits() == 0xEBA0CF92u);
    static_assert(math::rad_to_uq32(math::fixed<31, int32_t>::from_bits(536870912)).to_bits() == 0x0A2F9836u);
    static_assert(math::rad_to_uq32(math::fixed<31, int32_t>::from_bits(-536870912)).to_bits() == 0xF5D067C9u);
    static_assert(math::rad_to_uq32(math::fixed<31, int32_t>::from_bits(-2147483648)).to_bits() == 0xD7419F24u);
    static_assert(math::rad_to_uq32(math::fixed<31, int32_t>::from_bits(-2147483647)).to_bits() == 0xD7419F24u);
    static_assert(math::rad_to_uq32(math::fixed<31, int32_t>::from_bits(2147483647)).to_bits() == 0x28BE60DBu);
    static_assert(math::rad_to_uq32(math::fixed<31, int32_t>::from_bits(2147483646)).to_bits() == 0x28BE60DAu);
    static_assert(math::rad_to_uq32(math::fixed<31, int32_t>::from_bits(1644151505)).to_bits() == 0x1F31AEAEu);
    static_assert(math::rad_to_uq32(math::fixed<31, int32_t>::from_bits(33547199)).to_bits() == 0x00A2F085u);
    static_assert(math::rad_to_uq32(math::fixed<16, int32_t>::from_bits(0)).to_bits() == 0x00000000u);
    static_assert(math::rad_to_uq32(math::fixed<16, int32_t>::from_bits(1)).to_bits() == 0x000028BEu);
    static_assert(math::rad_to_uq32(math::fixed<16, int32_t>::from_bits(-1)).to_bits() == 0xFFFFD741u);
    static_assert(math::rad_to_uq32(math::fixed<16, int32_t>::from_bits(2147483647)).to_bits() == 0x306D9741u);

// —— 扇区边界轰炸（±4，共 72 点）——
static constexpr bool sincos_smoke_bomb() {
    struct C { uint32_t u; int32_t s, c; };
    constexpr C cs[] = {
        { 0xFFFFFFFCu, -9, 2147483646 },
        { 0xFFFFFFFDu, -6, 2147483646 },
        { 0xFFFFFFFEu, -3, 2147483646 },
        { 0xFFFFFFFFu, 0, 2147483647 },
        { 0x00000000u, 0, 2147483647 },
        { 0x00000001u, 2, 2147483646 },
        { 0x00000002u, 5, 2147483646 },
        { 0x00000003u, 8, 2147483646 },
        { 0x00000004u, 12, 2147483646 },
        { 0x1FFFFFFCu, 1518500240, 1518500258 },
        { 0x1FFFFFFDu, 1518500242, 1518500256 },
        { 0x1FFFFFFEu, 1518500245, 1518500254 },
        { 0x1FFFFFFFu, 1518500247, 1518500252 },
        { 0x20000000u, 1518500252, 1518500247 },
        { 0x20000001u, 1518500254, 1518500245 },
        { 0x20000002u, 1518500256, 1518500242 },
        { 0x20000003u, 1518500258, 1518500240 },
        { 0x20000004u, 1518500260, 1518500238 },
        { 0x3FFFFFFCu, 2147483646, 8 },
        { 0x3FFFFFFDu, 2147483646, 5 },
        { 0x3FFFFFFEu, 2147483646, 2 },
        { 0x3FFFFFFFu, 2147483647, 0 },
        { 0x40000000u, 2147483647, 0 },
        { 0x40000001u, 2147483646, -3 },
        { 0x40000002u, 2147483646, -6 },
        { 0x40000003u, 2147483646, -9 },
        { 0x40000004u, 2147483646, -13 },
        { 0x5FFFFFFCu, 1518500258, -1518500241 },
        { 0x5FFFFFFDu, 1518500256, -1518500243 },
        { 0x5FFFFFFEu, 1518500254, -1518500246 },
        { 0x5FFFFFFFu, 1518500252, -1518500248 },
        { 0x60000000u, 1518500247, -1518500253 },
        { 0x60000001u, 1518500245, -1518500255 },
        { 0x60000002u, 1518500242, -1518500257 },
        { 0x60000003u, 1518500240, -1518500259 },
        { 0x60000004u, 1518500238, -1518500261 },
        { 0x7FFFFFFCu, 8, -2147483647 },
        { 0x7FFFFFFDu, 5, -2147483647 },
        { 0x7FFFFFFEu, 2, -2147483647 },
        { 0x7FFFFFFFu, 0, -2147483647 },
        { 0x80000000u, 0, -2147483647 },
        { 0x80000001u, -3, -2147483647 },
        { 0x80000002u, -6, -2147483647 },
        { 0x80000003u, -9, -2147483647 },
        { 0x80000004u, -13, -2147483647 },
        { 0x9FFFFFFCu, -1518500241, -1518500259 },
        { 0x9FFFFFFDu, -1518500243, -1518500257 },
        { 0x9FFFFFFEu, -1518500246, -1518500255 },
        { 0x9FFFFFFFu, -1518500248, -1518500253 },
        { 0xA0000000u, -1518500253, -1518500248 },
        { 0xA0000001u, -1518500255, -1518500246 },
        { 0xA0000002u, -1518500257, -1518500243 },
        { 0xA0000003u, -1518500259, -1518500241 },
        { 0xA0000004u, -1518500261, -1518500239 },
        { 0xBFFFFFFCu, -2147483647, -9 },
        { 0xBFFFFFFDu, -2147483647, -6 },
        { 0xBFFFFFFEu, -2147483647, -3 },
        { 0xBFFFFFFFu, -2147483647, 0 },
        { 0xC0000000u, -2147483647, 0 },
        { 0xC0000001u, -2147483647, 2 },
        { 0xC0000002u, -2147483647, 5 },
        { 0xC0000003u, -2147483647, 8 },
        { 0xC0000004u, -2147483647, 12 },
        { 0xDFFFFFFCu, -1518500259, 1518500240 },
        { 0xDFFFFFFDu, -1518500257, 1518500242 },
        { 0xDFFFFFFEu, -1518500255, 1518500245 },
        { 0xDFFFFFFFu, -1518500253, 1518500247 },
        { 0xE0000000u, -1518500248, 1518500252 },
        { 0xE0000001u, -1518500246, 1518500254 },
        { 0xE0000002u, -1518500243, 1518500256 },
        { 0xE0000003u, -1518500241, 1518500258 },
        { 0xE0000004u, -1518500239, 1518500260 },
    };
    for (const auto& e : cs)
        if (sinpu_bits(e.u) != e.s || cospu_bits(e.u) != e.c) return false;
    return true;
}
static_assert(sincos_smoke_bomb());


#endif



// —— per-unit 单用例（全部 2^k 及 2^k±1）——
    static_assert(sinpu_bits(0x00000000u) == 0);
    static_assert(cospu_bits(0x00000000u) == 2147483647);
    static_assert(sinpu_bits(0x00000001u) == 2);
    static_assert(cospu_bits(0x00000001u) == 2147483646);
    static_assert(sinpu_bits(0x00000002u) == 5);
    static_assert(cospu_bits(0x00000002u) == 2147483646);
    static_assert(sinpu_bits(0x00000003u) == 8);
    static_assert(cospu_bits(0x00000003u) == 2147483646);
    static_assert(sinpu_bits(0x00000004u) == 12);
    static_assert(cospu_bits(0x00000004u) == 2147483646);
    static_assert(sinpu_bits(0x00000005u) == 15);
    static_assert(cospu_bits(0x00000005u) == 2147483646);
    static_assert(sinpu_bits(0x00000007u) == 21);
    static_assert(cospu_bits(0x00000007u) == 2147483646);
    static_assert(sinpu_bits(0x00000008u) == 24);
    static_assert(cospu_bits(0x00000008u) == 2147483646);
    static_assert(sinpu_bits(0x00000009u) == 27);
    static_assert(cospu_bits(0x00000009u) == 2147483646);
    static_assert(sinpu_bits(0x0000000Fu) == 46);
    static_assert(cospu_bits(0x0000000Fu) == 2147483646);
    static_assert(sinpu_bits(0x00000010u) == 49);
    static_assert(cospu_bits(0x00000010u) == 2147483646);
    static_assert(sinpu_bits(0x00000011u) == 52);
    static_assert(cospu_bits(0x00000011u) == 2147483646);
    static_assert(sinpu_bits(0x0000001Fu) == 96);
    static_assert(cospu_bits(0x0000001Fu) == 2147483646);
    static_assert(sinpu_bits(0x00000020u) == 100);
    static_assert(cospu_bits(0x00000020u) == 2147483646);
    static_assert(sinpu_bits(0x00000021u) == 103);
    static_assert(cospu_bits(0x00000021u) == 2147483646);
    static_assert(sinpu_bits(0x0000003Fu) == 197);
    static_assert(cospu_bits(0x0000003Fu) == 2147483646);
    static_assert(sinpu_bits(0x00000040u) == 200);
    static_assert(cospu_bits(0x00000040u) == 2147483646);
    static_assert(sinpu_bits(0x00000041u) == 203);
    static_assert(cospu_bits(0x00000041u) == 2147483646);
    static_assert(sinpu_bits(0x0000007Fu) == 398);
    static_assert(cospu_bits(0x0000007Fu) == 2147483646);
    static_assert(sinpu_bits(0x00000080u) == 401);
    static_assert(cospu_bits(0x00000080u) == 2147483646);
    static_assert(sinpu_bits(0x00000081u) == 404);
    static_assert(cospu_bits(0x00000081u) == 2147483646);
    static_assert(sinpu_bits(0x000000FFu) == 800);
    static_assert(cospu_bits(0x000000FFu) == 2147483646);
    static_assert(sinpu_bits(0x00000100u) == 803);
    static_assert(cospu_bits(0x00000100u) == 2147483646);
    static_assert(sinpu_bits(0x00000101u) == 806);
    static_assert(cospu_bits(0x00000101u) == 2147483646);
    static_assert(sinpu_bits(0x000001FFu) == 1604);
    static_assert(cospu_bits(0x000001FFu) == 2147483646);
    static_assert(sinpu_bits(0x00000200u) == 1607);
    static_assert(cospu_bits(0x00000200u) == 2147483646);
    static_assert(sinpu_bits(0x00000201u) == 1611);
    static_assert(cospu_bits(0x00000201u) == 2147483646);
    static_assert(sinpu_bits(0x000003FFu) == 3213);
    static_assert(cospu_bits(0x000003FFu) == 2147483646);
    static_assert(sinpu_bits(0x00000400u) == 3216);
    static_assert(cospu_bits(0x00000400u) == 2147483646);
    static_assert(sinpu_bits(0x00000401u) == 3219);
    static_assert(cospu_bits(0x00000401u) == 2147483646);
    static_assert(sinpu_bits(0x000007FFu) == 6430);
    static_assert(cospu_bits(0x000007FFu) == 2147483646);
    static_assert(sinpu_bits(0x00000800u) == 6433);
    static_assert(cospu_bits(0x00000800u) == 2147483646);
    static_assert(sinpu_bits(0x00000801u) == 6436);
    static_assert(cospu_bits(0x00000801u) == 2147483646);
    static_assert(sinpu_bits(0x00000FFFu) == 12864);
    static_assert(cospu_bits(0x00000FFFu) == 2147483646);
    static_assert(sinpu_bits(0x00001000u) == 12867);
    static_assert(cospu_bits(0x00001000u) == 2147483646);
    static_assert(sinpu_bits(0x00001001u) == 12870);
    static_assert(cospu_bits(0x00001001u) == 2147483646);
    static_assert(sinpu_bits(0x00001FFFu) == 25732);
    static_assert(cospu_bits(0x00001FFFu) == 2147483646);
    static_assert(sinpu_bits(0x00002000u) == 25735);
    static_assert(cospu_bits(0x00002000u) == 2147483646);
    static_assert(sinpu_bits(0x00002001u) == 25738);
    static_assert(cospu_bits(0x00002001u) == 2147483646);
    static_assert(sinpu_bits(0x00003FFFu) == 51468);
    static_assert(cospu_bits(0x00003FFFu) == 2147483646);
    static_assert(sinpu_bits(0x00004000u) == 51471);
    static_assert(cospu_bits(0x00004000u) == 2147483646);
    static_assert(sinpu_bits(0x00004001u) == 51474);
    static_assert(cospu_bits(0x00004001u) == 2147483646);
    static_assert(sinpu_bits(0x00007FFFu) == 102940);
    static_assert(cospu_bits(0x00007FFFu) == 2147483644);
    static_assert(sinpu_bits(0x00008000u) == 102943);
    static_assert(cospu_bits(0x00008000u) == 2147483644);
    static_assert(sinpu_bits(0x00008001u) == 102946);
    static_assert(cospu_bits(0x00008001u) == 2147483644);
    static_assert(sinpu_bits(0x0000FFFFu) == 205883);
    static_assert(cospu_bits(0x0000FFFFu) == 2147483637);
    static_assert(sinpu_bits(0x00010000u) == 205886);
    static_assert(cospu_bits(0x00010000u) == 2147483637);
    static_assert(sinpu_bits(0x00010001u) == 205890);
    static_assert(cospu_bits(0x00010001u) == 2147483637);
    static_assert(sinpu_bits(0x0001FFFFu) == 411771);
    static_assert(cospu_bits(0x0001FFFFu) == 2147483607);
    static_assert(sinpu_bits(0x00020000u) == 411774);
    static_assert(cospu_bits(0x00020000u) == 2147483607);
    static_assert(sinpu_bits(0x00020001u) == 411777);
    static_assert(cospu_bits(0x00020001u) == 2147483607);
    static_assert(sinpu_bits(0x0003FFFFu) == 823546);
    static_assert(cospu_bits(0x0003FFFFu) == 2147483489);
    static_assert(sinpu_bits(0x00040000u) == 823549);
    static_assert(cospu_bits(0x00040000u) == 2147483489);
    static_assert(sinpu_bits(0x00040001u) == 823552);
    static_assert(cospu_bits(0x00040001u) == 2147483489);
    static_assert(sinpu_bits(0x0007FFFFu) == 1647095);
    static_assert(cospu_bits(0x0007FFFFu) == 2147483015);
    static_assert(sinpu_bits(0x00080000u) == 1647098);
    static_assert(cospu_bits(0x00080000u) == 2147483015);
    static_assert(sinpu_bits(0x00080001u) == 1647101);
    static_assert(cospu_bits(0x00080001u) == 2147483015);
    static_assert(sinpu_bits(0x000FFFFFu) == 3294194);
    static_assert(cospu_bits(0x000FFFFFu) == 2147481120);
    static_assert(sinpu_bits(0x00100000u) == 3294197);
    static_assert(cospu_bits(0x00100000u) == 2147481120);
    static_assert(sinpu_bits(0x00100001u) == 3294200);
    static_assert(cospu_bits(0x00100001u) == 2147481120);
    static_assert(sinpu_bits(0x00200000u) == 6588386);
    static_assert(cospu_bits(0x00200000u) == 2147473540);
    static_assert(sinpu_bits(0x00400000u) == 13176711);
    static_assert(cospu_bits(0x00400000u) == 2147443221);
    static_assert(sinpu_bits(0x00800000u) == 26352927);
    static_assert(cospu_bits(0x00800000u) == 2147321943);
    static_assert(sinpu_bits(0x01000000u) == 52701887);
    static_assert(cospu_bits(0x01000000u) == 2146836865);
    static_assert(sinpu_bits(0x02000000u) == 105372028);
    static_assert(cospu_bits(0x02000000u) == 2144896909);
    static_assert(sinpu_bits(0x04000000u) == 210490206);
    static_assert(cospu_bits(0x04000000u) == 2137142927);
    static_assert(sinpu_bits(0x08000000u) == 418953276);
    static_assert(cospu_bits(0x08000000u) == 2106220350);
    static_assert(sinpu_bits(0x10000000u) == 821806413);
    static_assert(cospu_bits(0x10000000u) == 1984016189);
    static_assert(sinpu_bits(0x1FFFFFFFu) == 1518500247);
    static_assert(cospu_bits(0x1FFFFFFFu) == 1518500252);
    static_assert(sinpu_bits(0x20000000u) == 1518500252);
    static_assert(cospu_bits(0x20000000u) == 1518500247);
    static_assert(sinpu_bits(0x20000001u) == 1518500254);
    static_assert(cospu_bits(0x20000001u) == 1518500245);
    static_assert(sinpu_bits(0x24A01C6Fu) == 1680743589);
    static_assert(cospu_bits(0x24A01C6Fu) == 1336707514);
    static_assert(sinpu_bits(0x3FFFFFFFu) == 2147483647);
    static_assert(cospu_bits(0x3FFFFFFFu) == 0);
    static_assert(sinpu_bits(0x40000000u) == 2147483647);
    static_assert(cospu_bits(0x40000000u) == 0);
    static_assert(sinpu_bits(0x40000001u) == 2147483646);
    static_assert(cospu_bits(0x40000001u) == -3);
    static_assert(sinpu_bits(0x5FFFFFFFu) == 1518500252);
    static_assert(cospu_bits(0x5FFFFFFFu) == -1518500248);
    static_assert(sinpu_bits(0x60000000u) == 1518500247);
    static_assert(cospu_bits(0x60000000u) == -1518500253);
    static_assert(sinpu_bits(0x60000001u) == 1518500245);
    static_assert(cospu_bits(0x60000001u) == -1518500255);
    static_assert(sinpu_bits(0x64A01C6Fu) == 1336707514);
    static_assert(cospu_bits(0x64A01C6Fu) == -1680743590);
    static_assert(sinpu_bits(0x7FFFFFFFu) == 0);
    static_assert(cospu_bits(0x7FFFFFFFu) == -2147483647);
    static_assert(sinpu_bits(0x80000000u) == 0);
    static_assert(cospu_bits(0x80000000u) == -2147483647);
    static_assert(sinpu_bits(0x80000001u) == -3);
    static_assert(cospu_bits(0x80000001u) == -2147483647);
    static_assert(sinpu_bits(0x9FFFFFFFu) == -1518500248);
    static_assert(cospu_bits(0x9FFFFFFFu) == -1518500253);
    static_assert(sinpu_bits(0xA0000000u) == -1518500253);
    static_assert(cospu_bits(0xA0000000u) == -1518500248);
    static_assert(sinpu_bits(0xA0000001u) == -1518500255);
    static_assert(cospu_bits(0xA0000001u) == -1518500246);
    static_assert(sinpu_bits(0xBFFFFFFFu) == -2147483647);
    static_assert(cospu_bits(0xBFFFFFFFu) == 0);
    static_assert(sinpu_bits(0xC0000000u) == -2147483647);
    static_assert(cospu_bits(0xC0000000u) == 0);
    static_assert(sinpu_bits(0xC0000001u) == -2147483647);
    static_assert(cospu_bits(0xC0000001u) == 2);
    static_assert(sinpu_bits(0xDFFFFFFFu) == -1518500253);
    static_assert(cospu_bits(0xDFFFFFFFu) == 1518500247);
    static_assert(sinpu_bits(0xE0000000u) == -1518500248);
    static_assert(cospu_bits(0xE0000000u) == 1518500252);
    static_assert(sinpu_bits(0xE0000001u) == -1518500246);
    static_assert(cospu_bits(0xE0000001u) == 1518500254);
    static_assert(sinpu_bits(0xFFFFFFFDu) == -6);
    static_assert(cospu_bits(0xFFFFFFFDu) == 2147483646);
    static_assert(sinpu_bits(0xFFFFFFFEu) == -3);
    static_assert(cospu_bits(0xFFFFFFFEu) == 2147483646);
    static_assert(sinpu_bits(0xFFFFFFFFu) == 0);
    static_assert(cospu_bits(0xFFFFFFFFu) == 2147483647);

// —— approx(2o) 最坏点 ——
    static_assert(sinpu_approx_bits(0x8145F22Du) == -67098624);
    static_assert(cospu_approx_bits(0x8145F22Du) == -2146435152);
    static_assert(sinpu_approx_bits(0x4145F22Du) == 2146435151);
    static_assert(cospu_approx_bits(0x4145F22Du) == -67098624);

// —— rad_to_uq32 换算 corner ——
// 值构造（真实角度，|x|<2π 域内）：fixed<Q>(x) = ⌊x·2^Q⌋ 位型
    static_assert(math::rad_to_uq32(math::fixed<31, int32_t>(0)).to_bits() == 0x00000000u);
    static_assert(math::rad_to_uq32(math::fixed<31, int32_t>(0.1)).to_bits() == 0x041309B0u); // 浮点字面量精度按编译环境修正（68356528）
    static_assert(math::rad_to_uq32(math::fixed<31, int32_t>(0.25)).to_bits() == 0x0A2F9836u);
    static_assert(math::rad_to_uq32(math::fixed<31, int32_t>(0.5)).to_bits() == 0x145F306Du);
    static_assert(math::rad_to_uq32(math::fixed<31, int32_t>(0.75)).to_bits() == 0x1E8EC8A4u);
    static_assert(math::rad_to_uq32(math::fixed<31, int32_t>(-0.1)).to_bits() == 0xFBECF64Fu); // 浮点字面量精度修正（4226610767）
    static_assert(math::rad_to_uq32(math::fixed<31, int32_t>(-0.5)).to_bits() == 0xEBA0CF92u);
    static_assert(math::rad_to_uq32(math::fixed<31, int32_t>(-0.75)).to_bits() == 0xE171375Bu);
    static_assert(math::rad_to_uq32(math::fixed<31, int32_t>(-1)).to_bits() == 0xD7419F24u);
    static_assert(math::rad_to_uq32(math::fixed<16, int32_t>(0.25)).to_bits() == 0x0A2F9836u);
    static_assert(math::rad_to_uq32(math::fixed<16, int32_t>(0.5)).to_bits() == 0x145F306Du);
    static_assert(math::rad_to_uq32(math::fixed<16, int32_t>(1)).to_bits() == 0x28BE60DBu);
    static_assert(math::rad_to_uq32(math::fixed<16, int32_t>(1.5)).to_bits() == 0x3D1D9149u);
    static_assert(math::rad_to_uq32(math::fixed<16, int32_t>(-1.5)).to_bits() == 0xC2E26EB6u);
    static_assert(math::rad_to_uq32(math::fixed<16, int32_t>(2)).to_bits() == 0x517CC1B7u);
    static_assert(math::rad_to_uq32(math::fixed<16, int32_t>(-2)).to_bits() == 0xAE833E49u);
    static_assert(math::rad_to_uq32(math::fixed<16, int32_t>(3)).to_bits() == 0x7A3B2292u);
    static_assert(math::rad_to_uq32(math::fixed<16, int32_t>(-3)).to_bits() == 0x85C4DD6Du);
    static_assert(math::rad_to_uq32(math::fixed<16, int32_t>(5)).to_bits() == 0xCBB7E449u);
    static_assert(math::rad_to_uq32(math::fixed<16, int32_t>(-5)).to_bits() == 0x34481BB6u);
    static_assert(math::rad_to_uq32(math::fixed<16, int32_t>(6)).to_bits() == 0xF4764525u);
    static_assert(math::rad_to_uq32(math::fixed<16, int32_t>(6.28)).to_bits() == 0xFFDEC367u);
    static_assert(math::rad_to_uq32(math::fixed<16, int32_t>(-6.28)).to_bits() == 0x00213C98u);
// 位型边界（from_bits，直接测位型语义）
    static_assert(math::rad_to_uq32(math::fixed<31, int32_t>::from_bits(-2147483648)).to_bits() == 0xD7419F24u);
    static_assert(math::rad_to_uq32(math::fixed<31, int32_t>::from_bits(-2147483647)).to_bits() == 0xD7419F24u);
    static_assert(math::rad_to_uq32(math::fixed<31, int32_t>::from_bits(2147483647)).to_bits() == 0x28BE60DBu);
    static_assert(math::rad_to_uq32(math::fixed<31, int32_t>::from_bits(2147483646)).to_bits() == 0x28BE60DAu);
    static_assert(math::rad_to_uq32(math::fixed<31, int32_t>::from_bits(1073741824)).to_bits() == 0x145F306Du);
    static_assert(math::rad_to_uq32(math::fixed<31, int32_t>::from_bits(-1073741824)).to_bits() == 0xEBA0CF92u);
    static_assert(math::rad_to_uq32(math::fixed<31, int32_t>::from_bits(536870912)).to_bits() == 0x0A2F9836u);
    static_assert(math::rad_to_uq32(math::fixed<31, int32_t>::from_bits(-536870912)).to_bits() == 0xF5D067C9u);
    static_assert(math::rad_to_uq32(math::fixed<31, int32_t>::from_bits(1644151505)).to_bits() == 0x1F31AEAEu);
    static_assert(math::rad_to_uq32(math::fixed<31, int32_t>::from_bits(33547199)).to_bits() == 0x00A2F085u);

// —— deg_to_uq32 换算 corner ——
    static_assert(math::deg_to_uq32(math::fixed<31, int32_t>(0)).to_bits() == 0x00000000u);
    static_assert(math::deg_to_uq32(math::fixed<31, int32_t>(0.1)).to_bits() == 0x00123456u);
    static_assert(math::deg_to_uq32(math::fixed<31, int32_t>(0.25)).to_bits() == 0x002D82D8u);
    static_assert(math::deg_to_uq32(math::fixed<31, int32_t>(0.5)).to_bits() == 0x005B05B0u);
    static_assert(math::deg_to_uq32(math::fixed<31, int32_t>(0.75)).to_bits() == 0x00888888u);
    static_assert(math::deg_to_uq32(math::fixed<31, int32_t>(0.9)).to_bits() == 0x00A3D709u); // 浮点字面量精度修正（10737417）
    static_assert(math::deg_to_uq32(math::fixed<31, int32_t>(-0.1)).to_bits() == 0xFFEDCBA9u);
    static_assert(math::deg_to_uq32(math::fixed<31, int32_t>(-0.5)).to_bits() == 0xFFA4FA4Fu);
    static_assert(math::deg_to_uq32(math::fixed<31, int32_t>(-0.9)).to_bits() == 0xFF5C28F6u); // 浮点字面量精度修正（4284229878）
    static_assert(math::deg_to_uq32(math::fixed<31, int32_t>(0.99)).to_bits() == 0x00B43958u);
    static_assert(math::deg_to_uq32(math::fixed<16, int32_t>(0)).to_bits() == 0x00000000u);
    static_assert(math::deg_to_uq32(math::fixed<16, int32_t>(1)).to_bits() == 0x00B60B60u);
    static_assert(math::deg_to_uq32(math::fixed<16, int32_t>(-1)).to_bits() == 0xFF49F49Fu);
    static_assert(math::deg_to_uq32(math::fixed<16, int32_t>(45)).to_bits() == 0x1FFFFFFFu);
    static_assert(math::deg_to_uq32(math::fixed<16, int32_t>(-45)).to_bits() == 0xE0000000u);
    static_assert(math::deg_to_uq32(math::fixed<16, int32_t>(90)).to_bits() == 0x3FFFFFFFu);
    static_assert(math::deg_to_uq32(math::fixed<16, int32_t>(-90)).to_bits() == 0xC0000000u);
    static_assert(math::deg_to_uq32(math::fixed<16, int32_t>(180)).to_bits() == 0x7FFFFFFFu);
    static_assert(math::deg_to_uq32(math::fixed<16, int32_t>(-180)).to_bits() == 0x80000000u);
    static_assert(math::deg_to_uq32(math::fixed<16, int32_t>(270)).to_bits() == 0xBFFFFFFFu);
    static_assert(math::deg_to_uq32(math::fixed<16, int32_t>(359)).to_bits() == 0xFF49F49Fu);
    static_assert(math::deg_to_uq32(math::fixed<16, int32_t>(360)).to_bits() == 0xFFFFFFFFu);
    static_assert(math::deg_to_uq32(math::fixed<16, int32_t>(-360)).to_bits() == 0x00000000u);
    static_assert(math::deg_to_uq32(math::fixed<16, int32_t>(720)).to_bits() == 0xFFFFFFFFu);
    static_assert(math::deg_to_uq32(math::fixed<16, int32_t>(-720)).to_bits() == 0x00000000u);
// 位型边界（from_bits）
    static_assert(math::deg_to_uq32(math::fixed<31, int32_t>::from_bits(-2147483648)).to_bits() == 0xFF49F49Fu);
    static_assert(math::deg_to_uq32(math::fixed<31, int32_t>::from_bits(2147483647)).to_bits() == 0x00B60B60u);
    static_assert(math::deg_to_uq32(math::fixed<31, int32_t>::from_bits(1073741824)).to_bits() == 0x005B05B0u);
    static_assert(math::deg_to_uq32(math::fixed<31, int32_t>::from_bits(-1073741824)).to_bits() == 0xFFA4FA4Fu);

// —— LUT 单元边界轰炸（φ=k/64，k=1..50，±1，共 150 点）——
static constexpr bool sincos_corner_bomb_lut() {
    struct C { uint32_t u; int32_t s, c; };
    constexpr C cs[] = {
        { 0x00A2F982u, 33553062, 2147221503 },
        { 0x00A2F983u, 33553065, 2147221503 },
        { 0x00A2F984u, 33553068, 2147221508 },
        { 0x0145F306u, 67097939, 2146435151 },
        { 0x0145F307u, 67097942, 2146435157 },
        { 0x0145F308u, 67097945, 2146435156 },
        { 0x01E8EC89u, 100626431, 2145124778 },
        { 0x01E8EC8Au, 100626434, 2145124778 },
        { 0x01E8EC8Bu, 100626437, 2145124783 },
        { 0x028BE60Du, 134130360, 2143290704 },
        { 0x028BE60Eu, 134130364, 2143290708 },
        { 0x028BE60Fu, 134130367, 2143290708 },
        { 0x032EDF90u, 167601541, 2140933375 },
        { 0x032EDF91u, 167601544, 2140933375 },
        { 0x032EDF92u, 167601547, 2140933380 },
        { 0x03D1D914u, 201031806, 2138053369 },
        { 0x03D1D915u, 201031810, 2138053373 },
        { 0x03D1D916u, 201031813, 2138053373 },
        { 0x0474D297u, 234412991, 2134651387 },
        { 0x0474D298u, 234412994, 2134651386 },
        { 0x0474D299u, 234412997, 2134651391 },
        { 0x0517CC1Au, 267736945, 2130728261 },
        { 0x0517CC1Bu, 267736949, 2130728260 },
        { 0x0517CC1Cu, 267736952, 2130728265 },
        { 0x05BAC59Eu, 300995539, 2126284948 },
        { 0x05BAC59Fu, 300995544, 2126284953 },
        { 0x05BAC5A0u, 300995547, 2126284952 },
        { 0x065DBF21u, 334180647, 2121322533 },
        { 0x065DBF22u, 334180650, 2121322532 },
        { 0x065DBF23u, 334180653, 2121322537 },
        { 0x0700B8A5u, 367284171, 2115842227 },
        { 0x0700B8A6u, 367284176, 2115842231 },
        { 0x0700B8A7u, 367284179, 2115842231 },
        { 0x07A3B228u, 400298027, 2109845369 },
        { 0x07A3B229u, 400298030, 2109845368 },
        { 0x07A3B22Au, 400298034, 2109845373 },
        { 0x0846ABACu, 433214158, 2103333422 },
        { 0x0846ABADu, 433214161, 2103333427 },
        { 0x0846ABAEu, 433214164, 2103333427 },
        { 0x08E9A52Fu, 466024522, 2096307978 },
        { 0x08E9A530u, 466024525, 2096307977 },
        { 0x08E9A531u, 466024529, 2096307982 },
        { 0x098C9EB2u, 498721113, 2088770750 },
        { 0x098C9EB3u, 498721117, 2088770749 },
        { 0x098C9EB4u, 498721121, 2088770753 },
        { 0x0A2F9836u, 531295953, 2080723577 },
        { 0x0A2F9837u, 531295957, 2080723582 },
        { 0x0A2F9838u, 531295959, 2080723581 },
        { 0x0AD291B9u, 563741080, 2072168427 },
        { 0x0AD291BAu, 563741083, 2072168426 },
        { 0x0AD291BBu, 563741087, 2072168430 },
        { 0x0B758B3Du, 596048581, 2063107385 },
        { 0x0B758B3Eu, 596048586, 2063107389 },
        { 0x0B758B3Fu, 596048589, 2063107389 },
        { 0x0C1884C0u, 628210563, 2053542666 },
        { 0x0C1884C1u, 628210566, 2053542665 },
        { 0x0C1884C2u, 628210570, 2053542670 },
        { 0x0CBB7E44u, 660219178, 2043476604 },
        { 0x0CBB7E45u, 660219183, 2043476607 },
        { 0x0CBB7E46u, 660219186, 2043476606 },
        { 0x0D5E77C7u, 692066609, 2032911656 },
        { 0x0D5E77C8u, 692066612, 2032911655 },
        { 0x0D5E77C9u, 692066616, 2032911660 },
        { 0x0E01714Au, 723745080, 2021850403 },
        { 0x0E01714Bu, 723745083, 2021850402 },
        { 0x0E01714Cu, 723745088, 2021850406 },
        { 0x0EA46ACEu, 755246863, 2010295543 },
        { 0x0EA46ACFu, 755246868, 2010295547 },
        { 0x0EA46AD0u, 755246870, 2010295545 },
        { 0x0F476451u, 786564260, 1998249899 },
        { 0x0F476452u, 786564263, 1998249897 },
        { 0x0F476453u, 786564268, 1998249901 },
        { 0x0FEA5DD5u, 817689632, 1985716409 },
        { 0x0FEA5DD6u, 817689637, 1985716413 },
        { 0x0FEA5DD7u, 817689640, 1985716412 },
        { 0x108D5758u, 848615374, 1972698137 },
        { 0x108D5759u, 848615376, 1972698136 },
        { 0x108D575Au, 848615381, 1972698140 },
        { 0x113050DCu, 879333941, 1959198258 },
        { 0x113050DDu, 879333946, 1959198261 },
        { 0x113050DEu, 879333949, 1959198260 },
        { 0x11D34A5Fu, 909837829, 1945220069 },
        { 0x11D34A60u, 909837832, 1945220068 },
        { 0x11D34A61u, 909837836, 1945220071 },
        { 0x127643E2u, 940119592, 1930766983 },
        { 0x127643E3u, 940119594, 1930766982 },
        { 0x127643E4u, 940119600, 1930766986 },
        { 0x13193D66u, 970171842, 1915842527 },
        { 0x13193D67u, 970171848, 1915842531 },
        { 0x13193D68u, 970171850, 1915842529 },
        { 0x13BC36E9u, 999987236, 1900450347 },
        { 0x13BC36EAu, 999987238, 1900450345 },
        { 0x13BC36EBu, 999987243, 1900450349 },
        { 0x145F306Du, 1029558499, 1884594197 },
        { 0x145F306Eu, 1029558505, 1884594200 },
        { 0x145F306Fu, 1029558508, 1884594199 },
        { 0x150229F0u, 1058878409, 1868277952 },
        { 0x150229F1u, 1058878411, 1868277951 },
        { 0x150229F2u, 1058878416, 1868277955 },
        { 0x15A52374u, 1087939810, 1851505593 },
        { 0x15A52375u, 1087939815, 1851505596 },
        { 0x15A52376u, 1087939818, 1851505594 },
        { 0x16481CF7u, 1116735604, 1834281217 },
        { 0x16481CF8u, 1116735607, 1834281215 },
        { 0x16481CF9u, 1116735612, 1834281218 },
        { 0x16EB167Bu, 1145258765, 1816609025 },
        { 0x16EB167Cu, 1145258771, 1816609029 },
        { 0x16EB167Du, 1145258774, 1816609027 },
        { 0x178E0FFEu, 1173502327, 1798493337 },
        { 0x178E0FFFu, 1173502333, 1798493340 },
        { 0x178E1000u, 1173502335, 1798493338 },
        { 0x18310981u, 1201459394, 1779938572 },
        { 0x18310982u, 1201459396, 1779938570 },
        { 0x18310983u, 1201459402, 1779938573 },
        { 0x18D40305u, 1229123144, 1760949258 },
        { 0x18D40306u, 1229123150, 1760949260 },
        { 0x18D40307u, 1229123152, 1760949258 },
        { 0x1976FC88u, 1256486819, 1741530035 },
        { 0x1976FC89u, 1256486822, 1741530034 },
        { 0x1976FC8Au, 1256486827, 1741530036 },
        { 0x1A19F60Cu, 1283543743, 1721685642 },
        { 0x1A19F60Du, 1283543749, 1721685645 },
        { 0x1A19F60Eu, 1283543752, 1721685643 },
        { 0x1ABCEF8Fu, 1310287306, 1701420926 },
        { 0x1ABCEF90u, 1310287309, 1701420924 },
        { 0x1ABCEF91u, 1310287314, 1701420926 },
        { 0x1B5FE913u, 1336710984, 1680740830 },
        { 0x1B5FE914u, 1336710990, 1680740832 },
        { 0x1B5FE915u, 1336710993, 1680740830 },
        { 0x1C02E296u, 1362808321, 1659650407 },
        { 0x1C02E297u, 1362808327, 1659650409 },
        { 0x1C02E298u, 1362808329, 1659650407 },
        { 0x1CA5DC19u, 1388572947, 1638154804 },
        { 0x1CA5DC1Au, 1388572949, 1638154802 },
        { 0x1CA5DC1Bu, 1388572956, 1638154805 },
        { 0x1D48D59Du, 1413998576, 1616259268 },
        { 0x1D48D59Eu, 1413998582, 1616259269 },
        { 0x1D48D59Fu, 1413998584, 1616259267 },
        { 0x1DEBCF20u, 1439078995, 1593969146 },
        { 0x1DEBCF21u, 1439078997, 1593969144 },
        { 0x1DEBCF22u, 1439079003, 1593969146 },
        { 0x1E8EC8A4u, 1463808085, 1571289878 },
        { 0x1E8EC8A5u, 1463808091, 1571289880 },
        { 0x1E8EC8A6u, 1463808093, 1571289878 },
        { 0x1F31C227u, 1488179805, 1548227005 },
        { 0x1F31C228u, 1488179808, 1548227002 },
        { 0x1F31C229u, 1488179814, 1548227005 },
        { 0x1FD4BBABu, 1512188211, 1524786152 },
        { 0x1FD4BBACu, 1512188216, 1524786153 },
        { 0x1FD4BBADu, 1512188219, 1524786150 },
    };
    for (const auto& e : cs)
        if (sinpu_bits(e.u) != e.s || cospu_bits(e.u) != e.c) return false;
    return true;
}
static_assert(sincos_corner_bomb_lut());

// —— per-unit 随机轰炸（400 点）——
static constexpr bool sincos_bomb_rand() {
    struct C { uint32_t u; int32_t s, c; };
    constexpr C cs[] = {
        { 0xBF46BC00u, -2147144899, -38141853 },
        { 0x1A1A8D4Fu, 1283641276, 1721612933 },
        { 0x6D278932u, 958255256, -1921830607 },
        { 0x76846D19u, 495306829, -2089583009 },
        { 0x6A5B15B4u, 1087900175, -1851528884 },
        { 0xEAF29DF3u, -1060887366, 1867137921 },
        { 0xB2D7D206u, -2036486195, -681476334 },
        { 0x7E06665Du, 104055942, -2144961161 },
        { 0x7B70A2A8u, 239844234, -2134047976 },
        { 0x16AD70D7u, 1134502059, 1823346124 },
        { 0x8002001Au, -411857, -2147483608 },
        { 0x3CF06BE1u, 2141426603, 161177263 },
        { 0x892416DCu, -477763290, -2093663836 },
        { 0x9822A9FBu, -1199005487, -1781592503 },
        { 0x5AE9E76Eu, 1695756124, -1317610407 },
        { 0x575AC1A5u, 1804243907, -1164641550 },
        { 0x09756650u, 494069833, 2089875835 },
        { 0x2B5C2D5Fu, 1877778788, 1041937061 },
        { 0xED689C02u, -946246688, 1927771569 },
        { 0xFD59EBA9u, -139509707, 2142947283 },
        { 0x717BC504u, 749039763, -2012616567 },
        { 0x2C3A1F03u, 1899522990, 1001747686 },
        { 0x83C071D6u, -197464145, -2138385821 },
        { 0x6242ADEDu, 1431960361, -1600367313 },
        { 0xE859A6F8u, -1177686620, 1795756176 },
        { 0x1756E2E7u, 1163972023, 1804675911 },
        { 0xD0B0FCEAu, -1969786409, 855352281 },
        { 0x202E0C71u, 1525189386, 1511781510 },
        { 0x4170C02Cu, 2146141747, -75905309 },
        { 0x512B1D0Bu, 1959636604, -878356635 },
        { 0xCACB113Eu, -2072573354, 562250562 },
        { 0xCBBD4B35u, -2058958432, 610226347 },
        { 0x31D604A0u, 2019022190, 731597850 },
        { 0x1771B16Fu, 1168606309, 1801678468 },
        { 0xB704C2D2u, -2095518923, -469559863 },
        { 0x3C1DEE39u, 2137738141, 204356692 },
        { 0xF505A854u, -571638578, 2070003708 },
        { 0xC0CBC413u, -2147073870, 41950169 },
        { 0xB48D65A6u, -2063275368, -595466839 },
        { 0x4B4DB97Du, 2065367842, -588168076 },
        { 0xD4D71F48u, -1872631567, 1051159848 },
        { 0xAEA4B8F7u, -1955559772, -887396190 },
        { 0x5DE18DBAu, 1595383322, -1437511062 },
        { 0x129EB101u, 947595817, 1927108763 },
        { 0x48B11D7Cu, 2098802919, -454656264 },
        { 0x9556341Bu, -1073896981, -1859685805 },
        { 0x531F0F0Eu, 1915300988, -971240518 },
        { 0xE77B18C5u, -1215732113, 1770220734 },
        { 0x9FFD96F0u, -1518149293, -1518851126 },
        { 0xFE8C197Fu, -76553388, 2146118728 },
        { 0xC198FDA2u, -2145832937, 84184472 },
        { 0x9C6974C9u, -1379062970, -1646168685 },
        { 0x6BDDBFA4u, 1018530560, -1890577031 },
        { 0x29E88D23u, 1839471532, 1108165372 },
        { 0x3CABAD76u, 2140317828, 175287227 },
        { 0xCA50890Du, -2079035293, 537864546 },
        { 0x1C1E0B98u, 1367125346, 1656096103 },
        { 0xAFE7F307u, -1982115973, -826379025 },
        { 0x7BD0B28Au, 220180115, -2136166364 },
        { 0x25FB5991u, 1724304543, 1280023377 },
        { 0x836A2ECCu, -179772602, -2139945755 },
        { 0x8B04EF2Bu, -573740322, -2069422157 },
        { 0xD1F2E0DEu, -1942455761, 915724650 },
        { 0x25DD2A55u, 1720593066, 1285007983 },
        { 0x36C11D40u, 2092429517, 483140488 },
        { 0x6B1C658Fu, 1053399901, -1871372399 },
        { 0x72024C72u, 723019837, -2022109867 },
        { 0x7C157F59u, 206085017, -2137572218 },
        { 0xFC290AF4u, -202079093, 2137954643 },
        { 0x77117A33u, 467004736, -2096089835 },
        { 0xD4C84946u, -1874124822, 1048495191 },
        { 0x28B41C9Du, 1805902237, 1162068468 },
        { 0xBCA36BE8u, -2140178412, -176981322 },
        { 0xE0B19117u, -1492430512, 1544129913 },
        { 0xD3FB6B5Au, -1894355886, 1011484945 },
        { 0x283D0621u, 1792517017, 1182610993 },
        { 0xAD60F41Cu, -1927076510, -947661409 },
        { 0xEED84E3Bu, -877714223, 1959924422 },
        { 0x4E9386AEu, 2011515966, -751990372 },
        { 0x026C7FE5u, 127677716, 2143684773 },
        { 0xA4359790u, -1667005216, -1353801915 },
        { 0x61D3959Fu, 1448924478, -1585024881 },
        { 0x6A5DAF42u, 1087438639, -1851799991 },
        { 0xBD3B0DE9u, -2142525056, -145850627 },
        { 0xCB4C8A44u, -2065434622, 587933530 },
        { 0x56078B43u, 1841159170, -1105359183 },
        { 0xC6D03916u, -2117527120, 357442176 },
        { 0xF821742Du, -412195757, 2107553243 },
        { 0x281C4038u, 1788792316, 1188237378 },
        { 0x08D29327u, 461386667, 2097333628 },
        { 0x351EB82Au, 2071371251, 566663177 },
        { 0x339CB6B1u, 2048986766, 642914651 },
        { 0xA99A6D6Cu, -1831119818, -1121911864 },
        { 0x23B1514Bu, 1649703177, 1374832877 },
        { 0xC98E007Eu, -2088704657, 498997871 },
        { 0x88F21975u, -467723503, -2095929566 },
        { 0xB1B005E0u, -2016343782, -738947746 },
        { 0x71A2A9AFu, 741529844, -2015395621 },
        { 0x5A082612u, 1723875095, -1280601678 },
        { 0x56332079u, 1836524417, -1113042708 },
        { 0x4DED3D94u, 2023248392, -719827722 },
        { 0x22CBC053u, 1619046830, 1410805928 },
        { 0xBDF07CE6u, -2144737829, -108561810 },
        { 0xA2818FBDu, -1608971101, -1422286194 },
        { 0x937D8888u, -988548530, -1906425404 },
        { 0x025BF937u, 124281061, 2143884378 },
        { 0x633798FAu, 1393990463, -1633547247 },
        { 0x3E936B41u, 2146171920, 75047361 },
        { 0xD25B9ABCu, -1933163685, 935181359 },
        { 0x42B0F85Bu, 2142800448, -141747152 },
        { 0x0CAF4E4Eu, 657831034, 2044246641 },
        { 0xE576F705u, -1301804992, 1707919722 },
        { 0x93C56830u, -1001661753, -1899568307 },
        { 0xC3BAA1BFu, -2138495536, 196272391 },
        { 0xCD9EB0E2u, -2028611885, 704570678 },
        { 0xE196B709u, -1458149622, 1576542321 },
        { 0x97F024E4u, -1190362256, -1787379008 },
        { 0xF79F1963u, -438502229, 2102237335 },
        { 0x969614B6u, -1130415652, -1825882382 },
        { 0xF9FD6F4Du, -315623715, 2124162820 },
        { 0x46FC44D8u, 2115998815, -366380963 },
        { 0xC99EC347u, -2087900106, 502353626 },
        { 0xE7830DCAu, -1214381296, 1771147675 },
        { 0xABDA23D1u, -1890224528, -1019184600 },
        { 0x49297C0Cu, 2093416425, -478846204 },
        { 0x2B38436Bu, 1874180065, 1048396439 },
        { 0x7B04701Eu, 261968048, -2131445226 },
        { 0xF4441895u, -609951992, 2059039724 },
        { 0x3A4ABE80u, 2126443832, 299871013 },
        { 0x2B8C7DCFu, 1882584948, 1033227917 },
        { 0xFEFE4FB2u, -53049459, 2146828304 },
        { 0x2E3ED199u, 1946796803, 906459161 },
        { 0xAC7A4034u, -1905646147, -990049887 },
        { 0xBD029673u, -2141704075, -157447360 },
        { 0x2E6E0086u, 1950877370, 897643304 },
        { 0xC8FE12DDu, -2095391231, 470129354 },
        { 0xEE0D7528u, -915662069, 1942485262 },
        { 0x8D2BF157u, -682211029, -2036240194 },
        { 0xE07E169Au, -1500033259, 1536745341 },
        { 0xDA69E061u, -1711800969, 1296697136 },
        { 0x46C9115Cu, 2117771825, -355989481 },
        { 0x92E8327Bu, -961153044, -1920382994 },
        { 0xE0DA65EEu, -1486374342, 1549960424 },
        { 0xD1E27E25u, -1943891924, 912672014 },
        { 0xA05508D0u, -1530829337, -1506070237 },
        { 0x36C93DDFu, 2092805349, 481509905 },
        { 0xA5440282u, -1701539707, -1310133057 },
        { 0xCF447029u, -1998472564, 785998352 },
        { 0xCDF08F84u, -2023019164, 720471700 },
        { 0x39B73783u, 2121989902, 329916444 },
        { 0x34654056u, 2060968187, 603403803 },
        { 0x622C7A6Du, 1435363512, -1597315746 },
        { 0xE7661978u, -1219293257, 1767769773 },
        { 0xBDD48367u, -2144438949, -114313665 },
        { 0xD1E5B36Au, -1943611120, 913269856 },
        { 0xB57BA0F1u, -2076336599, -548190065 },
        { 0x6B3F5AACu, 1047122082, -1874892360 },
        { 0x15A1C58Bu, 1087342104, 1851856675 },
        { 0x43BE2FBEu, 2138428521, -197001180 },
        { 0x6B1B27B5u, 1053622657, -1871246992 },
        { 0x1C394720u, 1371444562, 1652521052 },
        { 0x3D61E1EFu, 2143053153, 137873852 },
        { 0xC4CCC952u, -2132598601, 252406859 },
        { 0xAC0092B9u, -1893967118, -1012212712 },
        { 0xCDF812D4u, -2022499687, 721928681 },
        { 0x22BDFC93u, 1617183623, 1412941304 },
        { 0xF8A8D426u, -384808074, 2112725434 },
        { 0x3071A5FDu, 1992852564, 800140407 },
        { 0x94FB31C8u, -1057629830, -1868985057 },
        { 0x1EA97977u, 1467824129, 1567538944 },
        { 0x74B6E43Au, 587253964, -2065627942 },
        { 0x44886581u, 2134207729, -238418512 },
        { 0x0DD157FCu, 714413820, 2025166390 },
        { 0x4585FC9Bu, 2127780971, -290231204 },
        { 0xB27CCD8Eu, -2030462045, -699220927 },
        { 0x0CF71545u, 671882941, 2039671377 },
        { 0xAF8C7970u, -1974792451, -843730281 },
        { 0x718769FFu, 746792416, -2013451539 },
        { 0x7F35A422u, 41660525, -2147079509 },
        { 0x900C3949u, -824130995, -1983051720 },
        { 0x5D75CA24u, 1610149910, -1420951542 },
        { 0x2B57E5A3u, 1877351060, 1042707539 },
        { 0x3CA5BBF6u, 2140217600, 176506778 },
        { 0x46F6958Du, 2116198186, -365227653 },
        { 0xAC01BE18u, -1894080592, -1012000360 },
        { 0xD4FBD387u, -1868920988, 1057743040 },
        { 0x872EA90Au, -376599492, -2114204068 },
        { 0x3B492E11u, 2133125440, 247915052 },
        { 0x8D04094Cu, -674415441, -2038835411 },
        { 0xBAF5D7ABu, -2131076559, -264950379 },
        { 0x15233F5Eu, 1064798992, 1864909950 },
        { 0xF4BF46D5u, -585593179, 2066099378 },
        { 0x57239FC0u, 1810374682, -1155088538 },
        { 0xEFAAD60Fu, -837978290, 1977240096 },
        { 0xE35B92F2u, -1388347751, 1638345664 },
        { 0xBB4063D9u, -2132915760, -249712598 },
        { 0x5C8EB574u, 1641232803, -1384933533 },
        { 0x1505F2B3u, 1059556168, 1867893665 },
        { 0x0308F7C6u, 159820006, 2141528327 },
        { 0xF124491Du, -765893886, 2006263336 },
        { 0x84EEBE68u, -259348445, -2131765559 },
        { 0x785C9197u, 400244494, -2109855526 },
        { 0x9CCA01DAu, -1394241785, -1633332749 },
        { 0x89B6FAA1u, -507199748, -2086728165 },
        { 0x9E9C6E9Cu, -1465862894, -1569373122 },
        { 0x249256BBu, 1678977139, 1338925608 },
        { 0xFCFE852Eu, -158282533, 2141642512 },
        { 0xDFFCBC65u, -1518975375, 1518024975 },
        { 0x5B13BA10u, 1690459271, -1324399285 },
        { 0xCE7D261Fu, -2013124648, 747673168 },
        { 0xBD5B95C2u, -2142969519, -139167741 },
        { 0x71B61269u, 737778268, -2016771987 },
        { 0x2AA7D4C4u, 1859483423, 1074247370 },
        { 0xBF8923C3u, -2147344212, -24471309 },
        { 0x5FBF8796u, 1527857060, -1509085422 },
        { 0x42A3C0ADu, 2142978351, -139031657 },
        { 0x6B7732B8u, 1037069005, -1880471722 },
        { 0x229CB3A7u, 1612666498, 1418094771 },
        { 0xEE45EEAAu, -905131232, 1947414558 },
        { 0xEC0ACB31u, -1010356354, 1894958061 },
        { 0x9F9F87ECu, -1504391115, -1532479492 },
        { 0x573C79CBu, 1807617397, -1159398708 },
        { 0x749B9EFEu, 592652579, -2064085494 },
        { 0x9C7875F5u, -1381429631, -1644183137 },
        { 0x9EB1C860u, -1469072276, -1566369263 },
        { 0x2EEF5A2Fu, 1961859013, 873381487 },
        { 0x6692AC92u, 1254873284, -1742693043 },
        { 0x8BC644F9u, -611997916, -2058432552 },
        { 0xF6662814u, -501368836, 2088136803 },
        { 0x38E278D3u, 2114819794, 373126324 },
        { 0x47F66B66u, 2106604278, -417018502 },
        { 0xA75DFC3Du, -1766820705, -1220668101 },
        { 0xEE901B08u, -891259859, 1953801904 },
        { 0x7FCD39B7u, 10453796, -2147458203 },
        { 0x299F6F7Au, 1831658279, 1121032543 },
        { 0x7ABD9FC1u, 276432706, -2129617566 },
        { 0xE452553Cu, -1349203350, 1670729283 },
        { 0x5E1540DBu, 1588238519, -1445401129 },
        { 0xCFC78CCEu, -1988434786, 811056786 },
        { 0x983B7385u, -1203235963, -1778738103 },
        { 0xF092CAB0u, -793803932, 1995385009 },
        { 0x4C32723Fu, 2051974730, -633313292 },
        { 0x959DD762u, -1086644222, -1852266271 },
        { 0x0609FB89u, 317134188, 2123937834 },
        { 0x0DAEAF64u, 707680567, 2027529095 },
        { 0xCD52F1E3u, -2033674981, 689820318 },
        { 0x621AA336u, 1438093545, -1594858286 },
        { 0x737BFBCDu, 649341099, -2046959246 },
        { 0x306E7758u, 1992608356, 800748369 },
        { 0xDE3F23C7u, -1582421273, 1451767520 },
        { 0x4213844Au, 2144695988, -109385256 },
        { 0x3A887851u, 2128181194, 287281773 },
        { 0x0839D68Cu, 430626094, 2103864816 },
        { 0x8A7DABEBu, -546856257, -2076688290 },
        { 0x7B8F4E9Eu, 233567794, -2134744033 },
        { 0x718EB515u, 745384354, -2013973232 },
        { 0x5A8BC100u, 1707580328, -1302250144 },
        { 0x8BB76E4Fu, -609068917, -2059301113 },
        { 0x2E5A1632u, 1949159890, 901366592 },
        { 0x915A3619u, -887196297, -1955650468 },
        { 0x2DA66AB4u, 1933344872, 934806723 },
        { 0x175B8EF3u, 1164780271, 1804154354 },
        { 0xD5D92F06u, -1846054002, 1097164819 },
        { 0x7366BF5Du, 653507327, -2045632955 },
        { 0x368747A8u, 2089718446, 494735102 },
        { 0x3E8371D7u, 2146054467, 78334164 },
        { 0x401F2D1Au, 2147474054, -6418773 },
        { 0xAC6454E1u, -1903561369, -994052376 },
        { 0x3E1B0BDCu, 2145162926, 99809886 },
        { 0x8416BAFBu, -215147070, -2136679143 },
        { 0xCE3FE46Eu, -2017480919, 735837455 },
        { 0x86FB3AA5u, -366170010, -2116035332 },
        { 0x71B1AB50u, 738629493, -2016460387 },
        { 0x8D2F4E5Fu, -682867604, -2036020100 },
        { 0x11E46902u, 913029348, 1943724112 },
        { 0x22CFF4A9u, 1619615388, 1410153183 },
        { 0xD2B25A04u, -1925319220, 951226535 },
        { 0x0FBD5003u, 809104736, 1989229885 },
        { 0x1C1F0ED6u, 1367286127, 1655963363 },
        { 0x7BC746EDu, 222109338, -2135966633 },
        { 0x398F8BF8u, 2120719782, 337984649 },
        { 0x636B23E7u, 1385901148, -1640415804 },
        { 0x117F69EAu, 894165927, 1952473639 },
        { 0x5D8A3571u, 1607365085, -1424100945 },
        { 0x9FFAF52Cu, -1517765993, -1519234153 },
        { 0x58C16E0Bu, 1763136173, -1225984029 },
        { 0xD7664E3Eu, -1802953233, 1166638613 },
        { 0x874A0435u, -382143189, -2113209077 },
        { 0xA65989A0u, -1735792871, -1264400700 },
        { 0x3A8B126Fu, 2128252795, 286750856 },
        { 0xEE99CFD2u, -889441322, 1954630439 },
        { 0x83C43739u, -198237253, -2138314289 },
        { 0x88777D54u, -443053947, -2101282756 },
        { 0x1D793513u, 1421479061, 1609684222 },
        { 0xCF1942A6u, -2001709167, 777718730 },
        { 0xF986927Du, -339809240, 2120428187 },
        { 0xF57C4448u, -548063050, 2076370128 },
        { 0xE20739F7u, -1441059117, 1592179211 },
        { 0x59313ABAu, 1749894255, -1244811678 },
        { 0x77731A01u, 447365991, -2100368941 },
        { 0x7F1E927Cu, 46409130, -2146982117 },
        { 0x8C9EC51Bu, -654589337, -2045286975 },
        { 0x2FCF8C0Eu, 1980177206, 831013988 },
        { 0x018411C5u, 79880176, 2145997477 },
        { 0x94185BF0u, -1016737065, -1891542164 },
        { 0xD7FBBA7Fu, -1786055842, 1192346655 },
        { 0x10174AA2u, 826234763, 1982176110 },
        { 0xE1CFFDC9u, -1449470411, 1584525654 },
        { 0x39DAD4A4u, 2123104009, 322669151 },
        { 0x25D03E23u, 1718999695, 1287138712 },
        { 0x7A34CA76u, 304345967, -2125807977 },
        { 0x81CDA20Du, -95013402, -2145380727 },
        { 0xF9827098u, -340649303, 2120293392 },
        { 0x31A8B407u, 2015824714, 740362571 },
        { 0x3F719F8Au, 2147283578, 29312677 },
        { 0x4FD80291u, 1987152394, -814193691 },
        { 0xB40AE3CCu, -2055663444, -621235719 },
        { 0x2A0FC02Bu, 1843623228, 1101244480 },
        { 0xC9889DDEu, -2088962009, 497919396 },
        { 0xF4F26355u, -575461811, 2068944108 },
        { 0x51C32240u, 1946627081, -906823582 },
        { 0x13F2468Fu, 1009823882, 1895241869 },
        { 0x2F39D972u, 1968046893, 859347102 },
        { 0x5ECC4859u, 1562631819, -1473047120 },
        { 0x81015FF4u, -52984860, -2146829900 },
        { 0x9C436B33u, -1373050575, -1651186888 },
        { 0x6A1EA646u, 1098609909, -1845194376 },
        { 0x6205759Du, 1441328825, -1591935061 },
        { 0xF81710E8u, -414294497, 2107141686 },
        { 0xBBE09217u, -2136498967, -216928984 },
        { 0x41BD985Au, 2145524284, -91714525 },
        { 0xF8B1EF21u, -382963585, 2113060554 },
        { 0xEE84E91Cu, -893356376, 1952844183 },
        { 0xD1B55F3Bu, -1947821848, 904254422 },
        { 0xBFDE83AEu, -2147472581, -6894254 },
        { 0x611DF8E5u, 1476301672, -1559557434 },
        { 0xC16EDC90u, -2146155461, 75516608 },
        { 0x171FB69Fu, 1154409693, 1810807631 },
        { 0x421E7C42u, 2144579772, -111640566 },
        { 0xA0D216E9u, -1548775911, -1487608543 },
        { 0xF7501F44u, -454407287, 2098856839 },
        { 0x9293BC43u, -945571069, -1928103051 },
        { 0x7CC3D616u, 170329388, -2140718085 },
        { 0x2FD70D2Du, 1980774586, 829589088 },
        { 0x16EF2538u, 1145965370, 1816163370 },
        { 0xEC7FD427u, -989030651, 1906175329 },
        { 0x02D2252Au, 148561849, 2142338767 },
        { 0xD039DFB1u, -1979425813, 832802180 },
        { 0x0591A26Cu, 292607138, 2127455539 },
        { 0xCA70A24Bu, -2077370218, 544260044 },
        { 0x275E3D7Eu, 1766850534, 1220624922 },
        { 0xD5CFD275u, -1847037998, 1095507486 },
        { 0xE0708AE0u, -1502027746, 1534795970 },
        { 0x94750AAFu, -1033504633, -1882433052 },
        { 0x4C223312u, 2052958715, -630116286 },
        { 0x623A6979u, 1433228404, -1599231800 },
        { 0x856C1294u, -284943864, -2128495481 },
        { 0xC8C23153u, -2098055705, 458091989 },
        { 0xF15159E6u, -757218489, 2009553726 },
        { 0x592B68BDu, 1750588601, -1243835024 },
        { 0x3EFFAD88u, 2146835236, 52768189 },
        { 0x41977A37u, 2145845128, -83873132 },
        { 0x1AAC45FAu, 1307567633, 1703511927 },
        { 0x10E8D441u, 865885628, 1965178896 },
        { 0x47760FBCu, 2111576538, -391063339 },
        { 0x1162895Bu, 888756957, 1954941710 },
        { 0xDDD4CB4Eu, -1597140635, 1435558358 },
        { 0x0310F005u, 161456272, 2141405585 },
        { 0x175D2D30u, 1165060144, 1803973634 },
        { 0xD92342BFu, -1751559775, 1242467051 },
        { 0x2DE1FDE2u, 1938652620, 923748900 },
        { 0x019E4009u, 85266470, 2145790214 },
        { 0xB33A39E4u, -2042824877, -662232998 },
        { 0xBD0FCA63u, -2141901658, -154736244 },
        { 0x383431B6u, 2108290437, 408408430 },
        { 0xB42B884Du, -2057597576, -614799346 },
        { 0x6C7DA9D8u, 989426336, -1905969974 },
        { 0x5B788447u, 1677582730, -1340672295 },
        { 0xE688FACAu, -1256492482, 1741525957 },
        { 0x6177CCD1u, 1462815970, -1572213547 },
        { 0xC9B7310Cu, -2086717828, 507242274 },
        { 0x69EC146Bu, 1107543043, -1839846304 },
        { 0x5A4F2D1Eu, 1715114710, -1292310934 },
        { 0x492A5195u, 2093378125, -479013614 },
        { 0x8A09C380u, -523745708, -2082636897 },
        { 0xDC9B5ECFu, -1639550409, 1386924820 },
        { 0x753ADCB2u, 561072255, -2072892648 },
        { 0x11D69A99u, 910455716, 1944930951 },
        { 0xF7DF9534u, -425497284, 2104908090 },
        { 0xBBFD8773u, -2137093004, -210996476 },
        { 0xC3195D86u, -2141274429, 163186476 },
        { 0x0F406BDDu, 785228674, 1998775106 },
        { 0xFEDE1A28u, -59678628, 2146654250 },
        { 0x0CB3F257u, 658740510, 2043953751 },
        { 0x58E5439Au, 1758913834, -1232034148 },
        { 0x64DFC961u, 1326422038, -1688872580 },
        { 0xB91A065Cu, -2116777083, -361857417 },
        { 0x6DAE437Bu, 933352001, -1934047583 },
        { 0x7D1A62EEu, 152560277, -2142057744 },
        { 0x48A4F725u, 2099331100, -452211177 },
    };
    for (const auto& e : cs)
        if (sinpu_bits(e.u) != e.s || cospu_bits(e.u) != e.c) return false;
    return true;
}
static_assert(sincos_bomb_rand());

// —— 8 扇区 × 24 分层轰炸（192 点）——
static constexpr bool sincos_bomb_layers() {
    struct C { uint32_t u; int32_t s, c; };
    constexpr C cs[] = {
        { 0x0147AE14u, 67454090, 2146423994 },
        { 0x028F5C28u, 134841611, 2143246079 },
        { 0x03D70A3Du, 202096062, 2137953039 },
        { 0x051EB851u, 269151066, 2130550098 },
        { 0x06666666u, 335940453, 2121044561 },
        { 0x07AE147Au, 402398306, 2109445808 },
        { 0x08F5C28Fu, 468459042, 2095765288 },
        { 0x0A3D70A3u, 534057463, 2080016500 },
        { 0x0B851EB8u, 599128837, 2062214987 },
        { 0x0CCCCCCCu, 663608939, 2042378317 },
        { 0x0E147AE1u, 727434143, 2020526066 },
        { 0x0F5C28F5u, 790541454, 1996679800 },
        { 0x10A3D70Au, 852868600, 1970863051 },
        { 0x11EB851Eu, 914354063, 1943101300 },
        { 0x13333333u, 974937174, 1913421941 },
        { 0x147AE147u, 1034558135, 1881854266 },
        { 0x15C28F5Cu, 1093158115, 1848429428 },
        { 0x170A3D70u, 1150679278, 1813180415 },
        { 0x1851EB85u, 1207064862, 1776142009 },
        { 0x19999999u, 1262259216, 1737350767 },
        { 0x1AE147AEu, 1316207874, 1696844968 },
        { 0x1C28F5C2u, 1368857593, 1654664590 },
        { 0x1D70A3D7u, 1420156416, 1610851256 },
        { 0x1EB851EBu, 1470053714, 1565448208 },
        { 0x2147AE14u, 1565448208, 1470053714 },
        { 0x228F5C28u, 1610851256, 1420156416 },
        { 0x23D70A3Du, 1654664590, 1368857593 },
        { 0x251EB851u, 1696844968, 1316207874 },
        { 0x26666666u, 1737350767, 1262259216 },
        { 0x27AE147Au, 1776142009, 1207064862 },
        { 0x28F5C28Fu, 1813180415, 1150679278 },
        { 0x2A3D70A3u, 1848429428, 1093158115 },
        { 0x2B851EB8u, 1881854266, 1034558135 },
        { 0x2CCCCCCCu, 1913421941, 974937174 },
        { 0x2E147AE1u, 1943101300, 914354063 },
        { 0x2F5C28F5u, 1970863051, 852868600 },
        { 0x30A3D70Au, 1996679800, 790541454 },
        { 0x31EB851Eu, 2020526066, 727434143 },
        { 0x33333333u, 2042378317, 663608939 },
        { 0x347AE147u, 2062214987, 599128837 },
        { 0x35C28F5Cu, 2080016500, 534057463 },
        { 0x370A3D70u, 2095765288, 468459042 },
        { 0x3851EB85u, 2109445808, 402398306 },
        { 0x39999999u, 2121044561, 335940453 },
        { 0x3AE147AEu, 2130550098, 269151066 },
        { 0x3C28F5C2u, 2137953039, 202096062 },
        { 0x3D70A3D7u, 2143246079, 134841611 },
        { 0x3EB851EBu, 2146423994, 67454090 },
        { 0x4147AE14u, 2146423994, -67454091 },
        { 0x428F5C28u, 2143246079, -134841612 },
        { 0x43D70A3Du, 2137953039, -202096063 },
        { 0x451EB851u, 2130550098, -269151067 },
        { 0x46666666u, 2121044561, -335940454 },
        { 0x47AE147Au, 2109445808, -402398307 },
        { 0x48F5C28Fu, 2095765288, -468459043 },
        { 0x4A3D70A3u, 2080016500, -534057464 },
        { 0x4B851EB8u, 2062214987, -599128838 },
        { 0x4CCCCCCCu, 2042378317, -663608940 },
        { 0x4E147AE1u, 2020526066, -727434144 },
        { 0x4F5C28F5u, 1996679800, -790541455 },
        { 0x50A3D70Au, 1970863051, -852868601 },
        { 0x51EB851Eu, 1943101300, -914354064 },
        { 0x53333333u, 1913421941, -974937175 },
        { 0x547AE147u, 1881854266, -1034558136 },
        { 0x55C28F5Cu, 1848429428, -1093158116 },
        { 0x570A3D70u, 1813180415, -1150679279 },
        { 0x5851EB85u, 1776142009, -1207064863 },
        { 0x59999999u, 1737350767, -1262259217 },
        { 0x5AE147AEu, 1696844968, -1316207875 },
        { 0x5C28F5C2u, 1654664590, -1368857594 },
        { 0x5D70A3D7u, 1610851256, -1420156417 },
        { 0x5EB851EBu, 1565448208, -1470053715 },
        { 0x6147AE14u, 1470053714, -1565448209 },
        { 0x628F5C28u, 1420156416, -1610851257 },
        { 0x63D70A3Du, 1368857593, -1654664591 },
        { 0x651EB851u, 1316207874, -1696844969 },
        { 0x66666666u, 1262259216, -1737350768 },
        { 0x67AE147Au, 1207064862, -1776142010 },
        { 0x68F5C28Fu, 1150679278, -1813180416 },
        { 0x6A3D70A3u, 1093158115, -1848429429 },
        { 0x6B851EB8u, 1034558135, -1881854267 },
        { 0x6CCCCCCCu, 974937174, -1913421942 },
        { 0x6E147AE1u, 914354063, -1943101301 },
        { 0x6F5C28F5u, 852868600, -1970863052 },
        { 0x70A3D70Au, 790541454, -1996679801 },
        { 0x71EB851Eu, 727434143, -2020526067 },
        { 0x73333333u, 663608939, -2042378318 },
        { 0x747AE147u, 599128837, -2062214988 },
        { 0x75C28F5Cu, 534057463, -2080016501 },
        { 0x770A3D70u, 468459042, -2095765289 },
        { 0x7851EB85u, 402398306, -2109445809 },
        { 0x79999999u, 335940453, -2121044562 },
        { 0x7AE147AEu, 269151066, -2130550099 },
        { 0x7C28F5C2u, 202096062, -2137953040 },
        { 0x7D70A3D7u, 134841611, -2143246080 },
        { 0x7EB851EBu, 67454090, -2146423995 },
        { 0x8147AE14u, -67454091, -2146423995 },
        { 0x828F5C28u, -134841612, -2143246080 },
        { 0x83D70A3Du, -202096063, -2137953040 },
        { 0x851EB851u, -269151067, -2130550099 },
        { 0x86666666u, -335940454, -2121044562 },
        { 0x87AE147Au, -402398307, -2109445809 },
        { 0x88F5C28Fu, -468459043, -2095765289 },
        { 0x8A3D70A3u, -534057464, -2080016501 },
        { 0x8B851EB8u, -599128838, -2062214988 },
        { 0x8CCCCCCCu, -663608940, -2042378318 },
        { 0x8E147AE1u, -727434144, -2020526067 },
        { 0x8F5C28F5u, -790541455, -1996679801 },
        { 0x90A3D70Au, -852868601, -1970863052 },
        { 0x91EB851Eu, -914354064, -1943101301 },
        { 0x93333333u, -974937175, -1913421942 },
        { 0x947AE147u, -1034558136, -1881854267 },
        { 0x95C28F5Cu, -1093158116, -1848429429 },
        { 0x970A3D70u, -1150679279, -1813180416 },
        { 0x9851EB85u, -1207064863, -1776142010 },
        { 0x99999999u, -1262259217, -1737350768 },
        { 0x9AE147AEu, -1316207875, -1696844969 },
        { 0x9C28F5C2u, -1368857594, -1654664591 },
        { 0x9D70A3D7u, -1420156417, -1610851257 },
        { 0x9EB851EBu, -1470053715, -1565448209 },
        { 0xA147AE14u, -1565448209, -1470053715 },
        { 0xA28F5C28u, -1610851257, -1420156417 },
        { 0xA3D70A3Du, -1654664591, -1368857594 },
        { 0xA51EB851u, -1696844969, -1316207875 },
        { 0xA6666666u, -1737350768, -1262259217 },
        { 0xA7AE147Au, -1776142010, -1207064863 },
        { 0xA8F5C28Fu, -1813180416, -1150679279 },
        { 0xAA3D70A3u, -1848429429, -1093158116 },
        { 0xAB851EB8u, -1881854267, -1034558136 },
        { 0xACCCCCCCu, -1913421942, -974937175 },
        { 0xAE147AE1u, -1943101301, -914354064 },
        { 0xAF5C28F5u, -1970863052, -852868601 },
        { 0xB0A3D70Au, -1996679801, -790541455 },
        { 0xB1EB851Eu, -2020526067, -727434144 },
        { 0xB3333333u, -2042378318, -663608940 },
        { 0xB47AE147u, -2062214988, -599128838 },
        { 0xB5C28F5Cu, -2080016501, -534057464 },
        { 0xB70A3D70u, -2095765289, -468459043 },
        { 0xB851EB85u, -2109445809, -402398307 },
        { 0xB9999999u, -2121044562, -335940454 },
        { 0xBAE147AEu, -2130550099, -269151067 },
        { 0xBC28F5C2u, -2137953040, -202096063 },
        { 0xBD70A3D7u, -2143246080, -134841612 },
        { 0xBEB851EBu, -2146423995, -67454091 },
        { 0xC147AE14u, -2146423995, 67454090 },
        { 0xC28F5C28u, -2143246080, 134841611 },
        { 0xC3D70A3Du, -2137953040, 202096062 },
        { 0xC51EB851u, -2130550099, 269151066 },
        { 0xC6666666u, -2121044562, 335940453 },
        { 0xC7AE147Au, -2109445809, 402398306 },
        { 0xC8F5C28Fu, -2095765289, 468459042 },
        { 0xCA3D70A3u, -2080016501, 534057463 },
        { 0xCB851EB8u, -2062214988, 599128837 },
        { 0xCCCCCCCCu, -2042378318, 663608939 },
        { 0xCE147AE1u, -2020526067, 727434143 },
        { 0xCF5C28F5u, -1996679801, 790541454 },
        { 0xD0A3D70Au, -1970863052, 852868600 },
        { 0xD1EB851Eu, -1943101301, 914354063 },
        { 0xD3333333u, -1913421942, 974937174 },
        { 0xD47AE147u, -1881854267, 1034558135 },
        { 0xD5C28F5Cu, -1848429429, 1093158115 },
        { 0xD70A3D70u, -1813180416, 1150679278 },
        { 0xD851EB85u, -1776142010, 1207064862 },
        { 0xD9999999u, -1737350768, 1262259216 },
        { 0xDAE147AEu, -1696844969, 1316207874 },
        { 0xDC28F5C2u, -1654664591, 1368857593 },
        { 0xDD70A3D7u, -1610851257, 1420156416 },
        { 0xDEB851EBu, -1565448209, 1470053714 },
        { 0xE147AE14u, -1470053715, 1565448208 },
        { 0xE28F5C28u, -1420156417, 1610851256 },
        { 0xE3D70A3Du, -1368857594, 1654664590 },
        { 0xE51EB851u, -1316207875, 1696844968 },
        { 0xE6666666u, -1262259217, 1737350767 },
        { 0xE7AE147Au, -1207064863, 1776142009 },
        { 0xE8F5C28Fu, -1150679279, 1813180415 },
        { 0xEA3D70A3u, -1093158116, 1848429428 },
        { 0xEB851EB8u, -1034558136, 1881854266 },
        { 0xECCCCCCCu, -974937175, 1913421941 },
        { 0xEE147AE1u, -914354064, 1943101300 },
        { 0xEF5C28F5u, -852868601, 1970863051 },
        { 0xF0A3D70Au, -790541455, 1996679800 },
        { 0xF1EB851Eu, -727434144, 2020526066 },
        { 0xF3333333u, -663608940, 2042378317 },
        { 0xF47AE147u, -599128838, 2062214987 },
        { 0xF5C28F5Cu, -534057464, 2080016500 },
        { 0xF70A3D70u, -468459043, 2095765288 },
        { 0xF851EB85u, -402398307, 2109445808 },
        { 0xF9999999u, -335940454, 2121044561 },
        { 0xFAE147AEu, -269151067, 2130550098 },
        { 0xFC28F5C2u, -202096063, 2137953039 },
        { 0xFD70A3D7u, -134841612, 2143246079 },
        { 0xFEB851EBu, -67454091, 2146423994 },
    };
    for (const auto& e : cs)
        if (sinpu_bits(e.u) != e.s || cospu_bits(e.u) != e.c) return false;
    return true;
}
static_assert(sincos_bomb_layers());

// —— approx(2o) 随机轰炸（100 点）——
static constexpr bool sincos_bomb_approx() {
    struct C { uint32_t u; int32_t s, c; };
    constexpr C cs[] = {
        { 0x1D3FBB66u, 1412588435, 1617491881 },
        { 0x13F10C3Du, 1009600818, 1895360705 },
        { 0x4959EB08u, 2091170241, -488562236 },
        { 0xA376C9B7u, -1641961945, -1384069009 },
        { 0x5CDDBF7Au, 1630691022, -1397330602 },
        { 0xF661AFC1u, -502263679, 2087921745 },
        { 0x5419253Cu, 1891465391, -1016879884 },
        { 0xB537D0DBu, -2072728417, -561678717 },
        { 0x164ADCCEu, 1117219071, 1833986794 },
        { 0xB2008385u, -2021985688, -723367102 },
        { 0x8B269AB0u, -580417742, -2067559254 },
        { 0xDC5E023Fu, -1647681075, 1377255641 },
        { 0x59B62762u, 1733888697, -1267010657 },
        { 0x1E000B89u, 1442168750, 1591174193 },
        { 0xA5DF7F64u, -1720880356, -1284623223 },
        { 0xD51781E3u, -1866107278, 1062699228 },
        { 0x1317F336u, 969936125, 1915961898 },
        { 0xCAB30BCDu, -2073862549, 557476614 },
        { 0x260C4758u, 1726379430, 1277223591 },
        { 0x652CB3C7u, 1313932018, -1698607862 },
        { 0xA445D44Au, -1669110546, -1351205392 },
        { 0x03108851u, 161373839, 2141411808 },
        { 0x1814A68Cu, 1196611446, 1783201361 },
        { 0xF1243BEBu, -765903850, 2006259532 },
        { 0xF8469E9Eu, -404683473, 2109008606 },
        { 0xDE77C515u, -1574515265, 1460338227 },
        { 0x6E739100u, 896602654, -1951355864 },
        { 0x1BA6FE4Fu, 1348134183, 1671592128 },
        { 0x23E66632u, 1656678498, 1366419543 },
        { 0xE6B44619u, -1249253435, 1746726049 },
        { 0x2C6B3AB4u, 1904218064, 992793837 },
        { 0x93241EF3u, -972169941, -1914829399 },
        { 0xE78A7F06u, -1213117315, 1772013657 },
        { 0x1641CF5Du, 1115627981, 1834955117 },
        { 0xD3F917A8u, -1894581460, 1011062368 },
        { 0x71B501D7u, 737984253, -2016696622 },
        { 0xA6457D1Au, -1733359221, -1267734922 },
        { 0x32D064E1u, 2036000320, 682926592 },
        { 0xCB09DBDCu, -2069151028, 574717360 },
        { 0xD3414AFBu, -1912102910, 977521601 },
        { 0xA62B346Eu, -1730159016, -1272098977 },
        { 0xC8084AA5u, -2105886581, 420627789 },
        { 0xABED7B50u, -1892111129, -1015677853 },
        { 0x85E2DE5Fu, -309167230, -2125112149 },
        { 0xADE4B902u, -1938894368, -923241384 },
        { 0x468E04A9u, 2119753239, -343994513 },
        { 0xB50B2A04u, -2070305207, -570545677 },
        { 0xF889E003u, -391076692, 2111574070 },
        { 0x53845ED6u, 1905776824, -989798327 },
        { 0x0B4656EDu, 586706060, 2065783636 },
        { 0xCBD55BF8u, -2057544932, 614975514 },
        { 0xCBE0B3E7u, -2056874872, 617212926 },
        { 0x9099B9EAu, -850957162, -1971689106 },
        { 0x52DA4571u, 1921664409, -958588506 },
        { 0xC6FDC52Cu, -2115945858, 366686799 },
        { 0xA96FFE0Bu, -1826540216, -1129352408 },
        { 0x6F859E3Eu, 845029065, -1974237053 },
        { 0x5D7B1435u, 1609429101, -1421767909 },
        { 0xF3E959A0u, -627843916, 2053654815 },
        { 0x4502A26Fu, 2131267005, -263414142 },
        { 0xE60E1FD2u, -1276918075, 1726605418 },
        { 0x46E64739u, 2116766442, -361919716 },
        { 0x0B644D54u, 592638311, 2064089604 },
        { 0xAC49C513u, -1901023217, -998897796 },
        { 0x313292A6u, 2007310546, 763145063 },
        { 0x56A9A27Du, 1823759832, -1133836892 },
        { 0x09961448u, 500615218, 2088317605 },
        { 0x48C0C9F7u, 2098117221, -457810187 },
        { 0x463F8ABAu, 2122281270, -328036978 },
        { 0xCCA72A01u, -2044759246, 656236000 },
        { 0x9D35627Cu, -1410982964, -1618892566 },
        { 0x37D1551Bu, 2104324637, 428373522 },
        { 0x2D22DC0Eu, 1921400640, 959117097 },
        { 0x6DD921C5u, 925395472, -1937867189 },
        { 0x21FC2BF0u, 1590650986, 1442745805 },
        { 0xDD374A7Fu, -1618634637, 1411278843 },
        { 0x57FF9AA2u, 1785612434, -1193010591 },
        { 0x55560DC9u, 1859701124, -1073870454 },
        { 0x5A5BA4A4u, 1713568800, -1294360069 },
        { 0xD3A4CE23u, -1902689482, 995720238 },
        { 0x4C021A76u, 2054887726, -623796835 },
        { 0xCD94B20Du, -2029286128, 702626383 },
        { 0x5C704098u, 1645269516, -1380135591 },
        { 0x9FA64407u, -1505380667, -1531507457 },
        { 0x2F73EF8Au, 1972801504, 848375100 },
        { 0x35F01291u, 2082326861, 524977035 },
        { 0x6635B3CCu, 1270356971, -1731438473 },
        { 0xC8C6502Bu, -2097874441, 458921426 },
        { 0x110FEDDEu, 873246979, 1961918897 },
        { 0x386B7355u, 2110424264, 397234802 },
        { 0x8CFAF240u, -672638426, -2039422362 },
        { 0x3CF1D68Fu, 2141448432, 160887095 },
        { 0xFC962972u, -179701944, 2139951689 },
        { 0xD3B65859u, -1901012208, 998918747 },
        { 0x7C162FF4u, 205943642, -2137585843 },
        { 0x221BFB33u, 1595042760, 1437888962 },
        { 0x309FF646u, 1996385739, 791283765 },
        { 0xFD70859Du, -134865873, 2143244553 },
        { 0xB6D8E0E8u, -2093524845, -478371977 },
        { 0x7A222217u, 308148104, -2125260165 },
    };
    for (const auto& e : cs)
        if (sinpu_approx_bits(e.u) != e.s || cospu_approx_bits(e.u) != e.c) return false;
    return true;
}
static_assert(sincos_bomb_approx());

// —— rad_to_uq32 Q31 位型随机轰炸（300 点，|x|≤1 rad 域内）——
static constexpr bool sincos_bomb_rad_q31() {
    struct C { int32_t x; uint32_t u; };
    constexpr C cs[] = {
        { -1578205117, 0xE20E9EECu },
        { 1257523734, 0x17DBD27Cu },
        { -68718291, 0xFEB23BD0u },
        { 1265416504, 0x18022857u },
        { -1761683417, 0xDE937660u },
        { 1377949994, 0x1A24BC41u },
        { 260604849, 0x04F1C38Bu },
        { -1648331156, 0xE0BA0459u },
        { 702015051, 0x0D51B41Au },
        { -1153355394, 0xEA1E2037u },
        { 1874900597, 0x23926FA3u },
        { 618962656, 0x0BBE50ECu },
        { -691499345, 0xF2E15F1Au },
        { 927754002, 0x119A1F76u },
        { -328102535, 0xF9C665F7u },
        { 536438420, 0x0A2D7E74u },
        { -196741805, 0xFC446BA2u },
        { 162975206, 0x0317930Bu },
        { 2072825021, 0x2753C278u },
        { -826654328, 0xF050EBAAu },
        { 953122359, 0x1215566Du },
        { -1384056326, 0xE5BD9B24u },
        { 697858113, 0x0D3D8360u },
        { 884073404, 0x10C5F718u },
        { -686633637, 0xF2F9011Du },
        { -1551057074, 0xE2927ABFu },
        { 175297541, 0x03536C9Cu },
        { -1481752272, 0xE3E31832u },
        { 340772543, 0x067723E5u },
        { 2117153250, 0x282B1019u },
        { -1370070007, 0xE60189B4u },
        { 1567919588, 0x1DBF6C11u },
        { 2096926307, 0x27C8D1F6u },
        { 2114889142, 0x282010EAu },
        { -551687091, 0xF5887160u },
        { 1823817176, 0x229A529Du },
        { 464095303, 0x08CE1F2Bu },
        { 1411559114, 0x1AC7F9C4u },
        { -1446481711, 0xE48E678Bu },
        { -180353780, 0xFC940478u },
        { 1445288043, 0x1B6BCC40u },
        { -585359074, 0xF4E4E5B3u },
        { -130206315, 0xFD8795BAu },
        { 1668798336, 0x1FA96480u },
        { 1424024271, 0x1B0484EBu },
        { -370208590, 0xF8F9E361u },
        { 1062190745, 0x142715D7u },
        { 50784564, 0x00F6A96Cu },
        { 412306291, 0x07D294D0u },
        { 1772671366, 0x21A1E804u },
        { 84135901, 0x0198A669u },
        { 1423093288, 0x1AFFFF56u },
        { -1575094697, 0xE21DBA6Au },
        { -2004617318, 0xD9F786D9u },
        { 1125215585, 0x155932CCu },
        { -600843684, 0xF499B02Bu },
        { -793737349, 0xF0F0CC92u },
        { -1740876050, 0xDEF88636u },
        { -374809819, 0xF8E38A39u },
        { 1465278928, 0x1BCCE4E0u },
        { -634592545, 0xF3F5C4E7u },
        { -710737022, 0xF283EF03u },
        { 108436777, 0x020EAE12u },
        { -1760200572, 0xDE9AAA24u },
        { -2117391229, 0xD7D3C7FEu },
        { 1601327446, 0x1E61AF55u },
        { 1407678317, 0x1AB52064u },
        { 1774686840, 0x21ABB20Du },
        { 1895680103, 0x23F75CD5u },
        { -228469654, 0xFBAA514Au },
        { 883715569, 0x10C43A2Au },
        { 1300652972, 0x18AD4D4Bu },
        { 1452628619, 0x1B8F7382u },
        { 1048207550, 0x13E32B29u },
        { 1602143413, 0x1E65A5E7u },
        { -576790496, 0xF50E83DAu },
        { -1339767057, 0xE694B854u },
        { -374732206, 0xF8E3EABAu },
        { -1088159815, 0xEB5AC845u },
        { 793066452, 0x0F0BF13Cu },
        { 1638216083, 0x1F14DA96u },
        { -1818745562, 0xDD7E4F6Bu },
        { 1253171965, 0x17C6AF81u },
        { -1853297976, 0xDCD67D04u },
        { 2136604279, 0x28898978u },
        { 1857635642, 0x233E946Du },
        { -636325247, 0xF3ED5A77u },
        { 1686675708, 0x20003930u },
        { -302722661, 0xFA41AB40u },
        { 1117994638, 0x15362049u },
        { 986182213, 0x12B5E8FBu },
        { -68791696, 0xFEB1E08Bu },
        { -1124495617, 0xEAAA4C68u },
        { -341760734, 0xF9840F63u },
        { 150005321, 0x02D89450u },
        { -1065667804, 0xEBC806CAu },
        { 1600281251, 0x1E5C9A7Eu },
        { -1417196298, 0xE51CA4F7u },
        { 277615245, 0x0544623Du },
        { 88848152, 0x01AF899Du },
        { 646158471, 0x0C426825u },
        { -540587510, 0xF5BE5A93u },
        { 989625105, 0x12C6A1DEu },
        { 1136366156, 0x158F5B65u },
        { -1557140309, 0xE274EEDDu },
        { -255594402, 0xFB26926Eu },
        { 1288528853, 0x18726A30u },
        { -1291732800, 0xE77E0607u },
        { -786679025, 0xF11314E1u },
        { -1905961998, 0xDBD6B2ADu },
        { -139046695, 0xFD5CA59Eu },
        { 1859935860, 0x2349C083u },
        { 813934515, 0x0F714C8Au },
        { -1913861946, 0xDBB053E5u },
        { 81724957, 0x018CF0A5u },
        { -1585121432, 0xE1ED0731u },
        { 839620247, 0x0FEE0E21u },
        { -49749286, 0xFF0E5DD6u },
        { -1687976031, 0xDFF975FDu },
        { 1692678044, 0x201D607Bu },
        { -1729647685, 0xDF2F0F8Au },
        { 1042904622, 0x13C96983u },
        { -417851035, 0xF8127CDCu },
        { 1325798160, 0x19276EC5u },
        { -1220687073, 0xE8D71824u },
        { 1108580034, 0x15086630u },
        { -1551024279, 0xE292A386u },
        { -573719100, 0xF51D6ED2u },
        { -1463150397, 0xE43D71BBu },
        { 850761878, 0x10242B9Cu },
        { 1330888109, 0x1940279Au },
        { 904506296, 0x11293550u },
        { -272435033, 0xFAD4C6D3u },
        { 591073194, 0x0B36DB39u },
        { 192976945, 0x03A94B25u },
        { -385380116, 0xF8B03323u },
        { 402460363, 0x07A2C268u },
        { -1721708546, 0xDF559F0Cu },
        { 1802572533, 0x22332311u },
        { -1219993248, 0xE8DA76D8u },
        { 1146044207, 0x15BE5D11u },
        { 67693970, 0x0148CA8Bu },
        { -1194413575, 0xE956B48Eu },
        { 2146717972, 0x28BAA8D1u },
        { -902386221, 0xEEE116C8u },
        { 1930345574, 0x249FBBCFu },
        { 1876113725, 0x2398540Au },
        { -714157048, 0xF273528Fu },
        { 1069203127, 0x14492505u },
        { 609931386, 0x0B927376u },
        { -137581375, 0xFD63C398u },
        { -395665860, 0xF87E3DDDu },
        { -1617881637, 0xE14DE938u },
        { -1170801202, 0xE9C96422u },
        { -605990779, 0xF480B048u },
        { -1101159504, 0xEB1BA47Bu },
        { 1736546111, 0x20F271F2u },
        { 786585698, 0x0EEC7713u },
        { 135506057, 0x029227F5u },
        { -415950748, 0xF81BB7ACu },
        { -720738589, 0xF2535B15u },
        { -647678922, 0xF3B63554u },
        { -830048051, 0xF0406FEBu },
        { 642347096, 0x0C2FE516u },
        { -1539053369, 0xE2CCC821u },
        { 396698954, 0x0786C6AEu },
        { -1191131823, 0xE966A515u },
        { -1030594676, 0xEC7260A6u },
        { -184237845, 0xFC812708u },
        { 1907949470, 0x2432F48Au },
        { 1790038549, 0x21F64256u },
        { 1914362368, 0x24521A53u },
        { 977654607, 0x128C7DC6u },
        { 1249695538, 0x17B5CCECu },
        { 372581145, 0x0711A2A5u },
        { 347411380, 0x0697629Cu },
        { 1472611315, 0x1BF081F4u },
        { 1902510086, 0x24188938u },
        { 1272347741, 0x1823D2A0u },
        { -1309769560, 0xE7266B28u },
        { 1374648023, 0x1A14B297u },
        { 697765402, 0x0D3D1019u },
        { 605413857, 0x0B7C825Fu },
        { 1849939164, 0x231932A4u },
        { 871960571, 0x108B2206u },
        { 2050217326, 0x26E5F41Bu },
        { 174823333, 0x03511EFBu },
        { 1804928080, 0x223E93F3u },
        { 273478495, 0x05304A9Cu },
        { -604673534, 0xF4871624u },
        { -1404296791, 0xE55B4C30u },
        { -925285628, 0xEE71DDB5u },
        { 1059800323, 0x141B7998u },
        { -1744953386, 0xDEE4B876u },
        { -798211091, 0xF0DB11EEu },
        { 890438904, 0x10E4E1F2u },
        { 1066297575, 0x143B0843u },
        { 1810729706, 0x225AC1AEu },
        { 440730225, 0x085CA313u },
        { -914096596, 0xEEA83620u },
        { -565247221, 0xF54694BDu },
        { 1194622782, 0x16AA4F91u },
        { -36200139, 0xFF502CD1u },
        { 522265248, 0x09E8A78Fu },
        { -2021132433, 0xD9A74FFDu },
        { 900272338, 0x1114A4D1u },
        { 1739695161, 0x2101BD78u },
        { -750344620, 0xF1C38F01u },
        { -432379373, 0xF7CBEC5Bu },
        { -883256410, 0xEF3E00C0u },
        { -584003715, 0xF4EB7AF3u },
        { -273941176, 0xFACD7617u },
        { 909229815, 0x11402686u },
        { -1515873350, 0xE33D5E1Eu },
        { 419899137, 0x07F775BEu },
        { -375923844, 0xF8DE210Cu },
        { -332948965, 0xF9AEDBECu },
        { -712508146, 0xF27B54CDu },
        { 1744760517, 0x211A57B9u },
        { 743716080, 0x0E1C3F14u },
        { -1742217345, 0xDEF20273u },
        { 1194642338, 0x16AA67E2u },
        { 1241426633, 0x178DA362u },
        { 1658994084, 0x1F79C5E9u },
        { 640987939, 0x0C294B1Du },
        { 2062048118, 0x271F6A7Du },
        { 458039053, 0x08B0B4D6u },
        { -185701992, 0xFC7A0A84u },
        { -517310201, 0xF62F6988u },
        { 586956938, 0x0B22DD14u },
        { -904573039, 0xEED677B2u },
        { 1795452108, 0x22108D8Cu },
        { -605825749, 0xF4817D7Au },
        { 2067484382, 0x2739D1EEu },
        { -601194411, 0xF497FC13u },
        { -1375519936, 0xE5E71145u },
        { -1533170801, 0xE2E95A80u },
        { 1836423794, 0x22D78DA8u },
        { 1225536857, 0x17407611u },
        { 1439762676, 0x1B50F605u },
        { 1721442355, 0x20A915F8u },
        { -682330298, 0xF30DE7E0u },
        { -332778851, 0xF9AFAF71u },
        { 2068793832, 0x27402E19u },
        { -569796841, 0xF5307BC0u },
        { -2056357542, 0xD8FC3928u },
        { -1821869023, 0xDD6F23B6u },
        { -1047612900, 0xEC1FB839u },
        { -1037781957, 0xEC4F77FFu },
        { -1214548818, 0xE8F4E870u },
        { -303868443, 0xFA3C1A96u },
        { -1975306864, 0xDA85E369u },
        { -1986372705, 0xDA50242Au },
        { 1116241218, 0x152D9C17u },
        { -554482711, 0xF57ADD4Fu },
        { -1988622268, 0xDA453710u },
        { -1389448893, 0xE5A36A09u },
        { -1567889642, 0xE240B92Au },
        { -110032339, 0xFDE99202u },
        { 746823224, 0x0E2B567Fu },
        { -861923033, 0xEFA59EA1u },
        { -1816574422, 0xDD88DB02u },
        { 658091185, 0x0C7C5D42u },
        { -2009355412, 0xD9E08383u },
        { 1506490187, 0x1C950EDFu },
        { 53833342, 0x01057844u },
        { -1057853579, 0xEBEDFAFBu },
        { -1033296928, 0xEC6540ACu },
        { -1374752849, 0xE5EACB11u },
        { 1841984530, 0x22F28FDEu },
        { -1710434695, 0xDF8C60EEu },
        { 712784788, 0x0D86032Cu },
        { -1376754093, 0xE5E112B9u },
        { -4478234, 0xFFEA3FC5u },
        { -989157955, 0xED3BA2FBu },
        { 1971349128, 0x2566E38Cu },
        { 1593769783, 0x1E3CFA26u },
        { 165259002, 0x0322AAB6u },
        { 335667521, 0x065E5852u },
        { -783263556, 0xF123ABAAu },
        { 335044187, 0x065B5145u },
        { -1613349810, 0xE163EC15u },
        { -1721709307, 0xDF559E1Au },
        { -1022753232, 0xEC9876AFu },
        { 321677247, 0x061A64D7u },
        { 1943568098, 0x24DFF4ABu },
        { -1393431287, 0xE5901255u },
        { 79864548, 0x0183E76Bu },
        { -618578077, 0xF4438D42u },
        { 1129366198, 0x156D5BA9u },
        { 958399821, 0x122EF869u },
        { -696605992, 0xF2C89181u },
        { 1769425223, 0x219223C5u },
        { 1762433994, 0x21702EE3u },
        { 1417288145, 0x1AE3CD3Cu },
        { 1985067532, 0x25A984FCu },
        { 671951211, 0x0CBFAEC9u },
        { 1753931294, 0x2146E2A6u },
        { 1802989205, 0x22352928u },
        { -1275405184, 0xE7CD53C1u },
    };
    for (const auto& e : cs)
        if (math::rad_to_uq32(math::fixed<31, int32_t>::from_bits(e.x)).to_bits() != e.u) return false;
    return true;
}
static_assert(sincos_bomb_rad_q31());

// —— deg_to_uq32 Q31 位型随机轰炸（300 点，|x|≤1° 域内）——
static constexpr bool sincos_bomb_deg_q31() {
    struct C { int32_t x; uint32_t u; };
    constexpr C cs[] = {
        { 2716383, 0x00003AF3u },
        { -1636281470, 0xFF754A6Bu },
        { -1230656215, 0xFF97AD0Du },
        { 944457860, 0x0050100Cu },
        { -1703887741, 0xFF6F8F44u },
        { -1493393066, 0xFF81674Bu },
        { 350717805, 0x001DBB10u },
        { -1363516808, 0xFF8C69CAu },
        { 349984871, 0x001DAB28u },
        { -101637014, 0xFFF76255u },
        { 831356401, 0x00467996u },
        { -1207553108, 0xFF99A26Bu },
        { -2026050933, 0xFF543FE1u },
        { -1134645058, 0xFF9FD0A0u },
        { 1414583477, 0x0077EA6Du },
        { 1820045344, 0x009A4983u },
        { 1747277551, 0x00941E59u },
        { 1496537682, 0x007EDCF2u },
        { 150409145, 0x000CC016u },
        { 776932308, 0x0041DC82u },
        { 613335443, 0x0033FE3Bu },
        { -2062125786, 0xFF513101u },
        { -141167875, 0xFFF40876u },
        { 1771027144, 0x009621BFu },
        { -373518729, 0xFFE0561Fu },
        { -679701190, 0xFFC6618Au },
        { -1189641599, 0xFF9B2720u },
        { 1801220348, 0x0098B0FBu },
        { 1163944347, 0x0062AB35u },
        { -855929202, 0xFFB77125u },
        { -335674811, 0xFFE38B63u },
        { 1146561136, 0x006131F8u },
        { 2147360511, 0x00B608B4u },
        { 1188984098, 0x0064CA9Bu },
        { 224917065, 0x00131103u },
        { -363265244, 0xFFE134A3u },
        { -711988573, 0xFFC3A4DBu },
        { -604398346, 0xFFCCC3B7u },
        { -632020339, 0xFFCA6C47u },
        { 224823064, 0x00130EF9u },
        { -261478265, 0xFFE9D58Eu },
        { -1900111350, 0xFF5EECF1u },
        { 1025870609, 0x0056F6D1u },
        { 1407410764, 0x00774EC4u },
        { 1247771819, 0x0069C661u },
        { -1131397026, 0xFFA0171Cu },
        { 191329237, 0x0010381Cu },
        { -234452800, 0xFFEC200Cu },
        { 1478806287, 0x007D5C26u },
        { 1515627506, 0x00807B38u },
        { 399597785, 0x0021DFD3u },
        { -795988364, 0xFFBC85F2u },
        { -1560987725, 0xFF7BAC65u },
        { -766306106, 0xFFBF0A17u },
        { 1552619037, 0x00839DFDu },
        { -1229731992, 0xFF97C11Bu },
        { 880158359, 0x004A9CA8u },
        { 389296858, 0x00210048u },
        { 1102092193, 0x005D6CEEu },
        { 727713692, 0x003DB065u },
        { -119850053, 0xFFF5D716u },
        { -1066809810, 0xFFA590BEu },
        { 1142303077, 0x0060D590u },
        { 27190032, 0x00024E0Fu },
        { -79013089, 0xFFF94D4Eu },
        { 1136191170, 0x006050EDu },
        { -2142482583, 0xFF4A6126u },
        { -1001157180, 0xFFAB217Fu },
        { -1602246461, 0xFF782D06u },
        { -1609570154, 0xFF778E17u },
        { -438055507, 0xFFDADD96u },
        { 1965849528, 0x00A6A5AAu },
        { 1135708327, 0x00604672u },
        { 228220842, 0x001358B5u },
        { 384935985, 0x0020A1A5u },
        { 1389846764, 0x0075D19Au },
        { -642474293, 0xFFC9896Au },
        { -2028658690, 0xFF540749u },
        { 936583925, 0x004F652Cu },
        { -1703595680, 0xFF6F959Bu },
        { 2120208175, 0x00B3BB76u },
        { 1080180114, 0x005B9168u },
        { 858898937, 0x0048CF4Cu },
        { 2018386196, 0x00AB19C8u },
        { 271597011, 0x00170608u },
        { 1583156326, 0x008634B0u },
        { 910641469, 0x004D322Fu },
        { -1681546232, 0xFF71741Cu },
        { 1043156663, 0x00586DF2u },
        { -2081546118, 0xFF4F8B8Eu },
        { 1768012993, 0x0095E056u },
        { 579759676, 0x00312597u },
        { -1408457253, 0xFF889A85u },
        { 140463566, 0x000BE841u },
        { 682057861, 0x0039D19Au },
        { -820087888, 0xFFBA7AF4u },
        { 278275903, 0x001796F9u },
        { -353392542, 0xFFE20AE4u },
        { 1092270217, 0x005C97C7u },
        { -1100814236, 0xFFA2AECDu },
        { 1917318883, 0x00A2887Bu },
        { -676887498, 0xFFC69E99u },
        { -169965363, 0xFFF19783u },
        { 280248408, 0x0017C1C7u },
        { -432375609, 0xFFDB58D9u },
        { -781421238, 0xFFBDC212u },
        { -776350383, 0xFFBE301Eu },
        { 973746060, 0x00528BA4u },
        { 1967411435, 0x00A6C78Fu },
        { 1431654302, 0x00795CE3u },
        { -1998855659, 0xFF568E0Eu },
        { -311449088, 0xFFE5991Fu },
        { 190735183, 0x00102B37u },
        { 188622642, 0x000FFD5Fu },
        { 1860186905, 0x009DB0A3u },
        { -675880012, 0xFFC6B477u },
        { -1790454797, 0xFF6838A4u },
        { 1469861894, 0x007C9A0Bu },
        { 1158843485, 0x00623C83u },
        { -1653780312, 0xFF73CEABu },
        { -1335228713, 0xFF8ECFAEu },
        { 1653759514, 0x008C30E0u },
        { 1693643233, 0x008F9269u },
        { -804281124, 0xFFBBD1FBu },
        { -1862492165, 0xFF621D55u },
        { 1749296494, 0x00944A29u },
        { -1963350107, 0xFF599093u },
        { -830614448, 0xFFB99683u },
        { 40469343, 0x00036E3Du },
        { 1718270466, 0x0091A8DBu },
        { -979684951, 0xFFACF379u },
        { -995159292, 0xFFABA3A9u },
        { -1510943485, 0xFF7FEA6Du },
        { 2066247638, 0x00AF2871u },
        { 1284264941, 0x006CDE55u },
        { 1051055352, 0x0059195Cu },
        { -745735961, 0xFFC0C87Eu },
        { -1994597654, 0xFF56EA75u },
        { 1145442929, 0x006119B3u },
        { 44289580, 0x0003C125u },
        { -1055485173, 0xFFA68681u },
        { -189214914, 0xFFEFF5C6u },
        { -1312181963, 0xFF90C3D4u },
        { 647885472, 0x0036EC03u },
        { -743930001, 0xFFC0EFAFu },
        { -1898815278, 0xFF5F0912u },
        { 581219385, 0x00314544u },
        { -1796180396, 0xFF67BC64u },
        { 1061419539, 0x0059FA47u },
        { 7922598, 0x0000ABEEu },
        { -852172931, 0xFFB7C2A9u },
        { 1951583560, 0x00A57012u },
        { 1488211703, 0x007E2842u },
        { 1275653050, 0x006C2371u },
        { 757872385, 0x00403EE2u },
        { 655076220, 0x00378810u },
        { 1035151899, 0x0057C03Bu },
        { 931155214, 0x004EEF5Cu },
        { 1616182981, 0x0089016Au },
        { -714799888, 0xFFC367D9u },
        { -1219727489, 0xFF989A38u },
        { -1273881694, 0xFF9402FFu },
        { -946488631, 0xFFAFC3E1u },
        { -1218441820, 0xFF98B61Eu },
        { 2055357219, 0x00AE3C1Bu },
        { -1761957002, 0xFF6AA315u },
        { -1338691827, 0xFF8E8487u },
        { -1851180648, 0xFF6312CFu },
        { 724633863, 0x003D6D8Fu },
        { 932417674, 0x004F0AC2u },
        { 157179793, 0x000D5305u },
        { 432815308, 0x0024B0B1u },
        { -986487509, 0xFFAC5FD9u },
        { -962093346, 0xFFAE713Cu },
        { 1776586837, 0x00969A66u },
        { 900205376, 0x004C4FB4u },
        { 1338391439, 0x007174F3u },
        { 1929833074, 0x00A3980Eu },
        { -364427943, 0xFFE11B68u },
        { 1243797748, 0x00697023u },
        { -13848525, 0xFFFED377u },
        { -1353005242, 0xFF8D4DE8u },
        { -1762245987, 0xFF6A9CD0u },
        { 220076520, 0x0012A7F7u },
        { 680797975, 0x0039B642u },
        { 758761818, 0x0040522Fu },
        { 2127924257, 0x00B462E9u },
        { -1901428196, 0xFF5ED05Eu },
        { -1405598661, 0xFF88D88Eu },
        { 1635501230, 0x008AA4A5u },
        { -1576966683, 0xFF7A51A1u },
        { 1836844432, 0x009BB613u },
        { -1178145889, 0xFF9C2099u },
        { -1513239230, 0xFF7FB89Bu },
        { 1154634729, 0x0061E12Du },
        { 1788729412, 0x0097A1E9u },
        { 319045955, 0x001B0BBDu },
        { 1267087126, 0x006B698Cu },
        { 1797331501, 0x00985C97u },
        { -798593480, 0xFFBC4D69u },
        { 816752935, 0x00453CACu },
        { 867735082, 0x00498F0Eu },
        { 2143993009, 0x00B5BFA0u },
        { 1621850988, 0x00897C6Bu },
        { -308099253, 0xFFE5E1D1u },
        { -1064714626, 0xFFA5BE36u },
        { 1819574133, 0x009A3F49u },
        { -1103760416, 0xFFA26EDDu },
        { -1673560145, 0xFF72216Bu },
        { 868467730, 0x00499EF4u },
        { -1517296007, 0xFF7F6091u },
        { -2055861356, 0xFF51B8F4u },
        { -1442187693, 0xFF85BE86u },
        { -827720986, 0xFFB9D54Eu },
        { -291588675, 0xFFE7481Eu },
        { -2005453176, 0xFF55FEE1u },
        { 898731831, 0x004C2FBAu },
        { 1192031994, 0x00650CBFu },
        { -625544895, 0xFFCAF8CEu },
        { -501995332, 0xFFD57201u },
        { 982773339, 0x00534F8Bu },
        { 1704889422, 0x00908677u },
        { 1296489733, 0x006DE7A0u },
        { -731195856, 0xFFC20408u },
        { 945878975, 0x00502EE3u },
        { -511324446, 0xFFD4A78Cu },
        { 2132344073, 0x00B4C2D3u },
        { -1500482844, 0xFF80CD70u },
        { 1988022115, 0x00A886D7u },
        { -852290890, 0xFFB7C01Au },
        { 1268258125, 0x006B82F6u },
        { -175803688, 0xFFF118D0u },
        { 1267587399, 0x006B7468u },
        { 678685642, 0x0039886Bu },
        { -900519471, 0xFFB3A97Au },
        { 745114124, 0x003F2A02u },
        { 174897515, 0x000ED384u },
        { 1808215582, 0x009948CAu },
        { 2025946773, 0x00ABBDDBu },
        { 401583232, 0x00220AE9u },
        { 2040288207, 0x00ACF516u },
        { 552660402, 0x002ED97Fu },
        { 2017892249, 0x00AB0F10u },
        { -921563596, 0xFFB1E0CAu },
        { -119288717, 0xFFF5E344u },
        { -590446970, 0xFFCDF27Bu },
        { -1535756067, 0xFF7DCFF5u },
        { 990257960, 0x0053F1F9u },
        { -1187739817, 0xFF9B5065u },
        { 778728602, 0x0042037Eu },
        { -2053609887, 0xFF51E9D0u },
        { 1886429020, 0x009FEA21u },
        { -1429329797, 0xFF86D58Eu },
        { 1464902638, 0x007C2E6Bu },
        { 1668113445, 0x008D6860u },
        { -69634352, 0xFFFA18D6u },
        { 94540767, 0x000803AAu },
        { -517857150, 0xFFD419C7u },
        { -63850967, 0xFFFA9658u },
        { 660594052, 0x0037FFCEu },
        { -1879446141, 0xFF60AD68u },
        { 1684618838, 0x008ECE91u },
        { -1545461651, 0xFF7CFD55u },
        { 799950712, 0x0043D00Au },
        { 123115879, 0x000A6FC9u },
        { 346919274, 0x001D68A1u },
        { -809523471, 0xFFBB6037u },
        { 1177446572, 0x0063D039u },
        { 1335442315, 0x007134F3u },
        { -439882306, 0xFFDAB5F1u },
        { 1377013173, 0x0074BB19u },
        { 1316828448, 0x006FA101u },
        { 1281669103, 0x006CA5FFu },
        { 1584818002, 0x008658C0u },
        { -902604615, 0xFFB37C39u },
        { -1960910636, 0xFF59C584u },
        { -2000538989, 0xFF566986u },
        { 1815106086, 0x0099DE52u },
        { 214223869, 0x001228F4u },
        { -1384980536, 0xFF8A97FFu },
        { 285544311, 0x001834B5u },
        { -868597190, 0xFFB65E3Cu },
        { -2008945791, 0xFF55B316u },
        { -51911172, 0xFFFB9974u },
        { 586085019, 0x0031AEDBu },
        { -570815602, 0xFFCF9C82u },
        { -373490875, 0xFFE056BAu },
        { -1989154960, 0xFF576093u },
        { -1743536129, 0xFF6C32D8u },
        { -225787358, 0xFFECDC19u },
        { -2048622775, 0xFF52560Au },
        { -1657530332, 0xFF737D4Au },
        { 779983779, 0x00421EBBu },
        { 1838201334, 0x009BD385u },
        { 1246182285, 0x0069A3E2u },
        { -511120360, 0xFFD4ABFAu },
        { 328264071, 0x001BD3C9u },
        { 1263372042, 0x006B18EDu },
        { 987247633, 0x0053B0A5u },
        { -350087348, 0xFFE2529Eu },
    };
    for (const auto& e : cs)
        if (math::deg_to_uq32(math::fixed<31, int32_t>::from_bits(e.x)).to_bits() != e.u) return false;
    return true;
}
static_assert(sincos_bomb_deg_q31());

}


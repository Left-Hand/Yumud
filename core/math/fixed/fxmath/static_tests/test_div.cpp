#include "setup_test.hpp"
#include "core/math/fixed/fxmath/div.hpp"




namespace {


[[maybe_unused]] static void test_div32u(){
    static_assert(div32u_nonzero<1>(65536 << 1, 1 << 1) == 65536 << 1);
    static_assert(div32u_nonzero<10>(65536 << 10, 1 << 10) == 65536 << 10);
    static_assert(div32u_nonzero<10>(32768 << 10, 1 << 10) == 32768 << 10);
    static_assert(div32u_nonzero<16>(32768 << 16, 1 << 16) == 32768u << 16);
    static_assert(div32u_nonzero<16>(20000u << 16, 1u << 16) == 20000u << 16);
    static_assert(div32u_nonzero<5>(32768 << 5, 1 << 5) == 32768 << 5);

    // static_assert((iq16(-1919) / iq16(2)).to_bits()  == iq16(-1919.0/2).to_bits());
    static_assert(div32u_nonzero<0>(32768 << 0, 1 << 0) == 32768 << 0);

    static_assert(abs_err(0.25f, (float)(uq32::from_bits(1000 * 8) / uq32::from_bits(32000))) <= 1e-4);
    static_assert(abs_err(0.5f, (float)(uq32::from_bits(1000 * 16) / uq32::from_bits(32000))) <= 1e-4);
    static_assert(abs_err(0.75f, (float)(uq32::from_bits(1000 * 24) / uq32::from_bits(32000))) <= 1e-4);
    // static_assert(div32u_nonzero<32>(
    //     std::numeric_limits<uint32_t>::max(), 
    //     std::numeric_limits<uint32_t>::max()) 
    //     == std::numeric_limits<uint32_t>::max());

    static_assert(div32u_nonzero<8>(2147483649u, 129u) == 0xFE03F810u);
    static_assert(div32u_nonzero<8>(268435457u, 16u) == 0xFFFFFFFFu);
    static_assert(div32u_nonzero<16>(2147483649u, 32768u) == 0xFFFFFFFFu);
    static_assert(div32u_nonzero<31>(2147483649u, 1073741824u) == 0xFFFFFFFFu);
}

[[maybe_unused]] static void test_div32i(){
    static_assert(div32i_nonzero<1>(65536 << 1, -1 << 1) == -65536 << 1);
    static_assert(div32i_nonzero<10>(65536 << 10, -1 << 10) == -65536 << 10);
    static_assert(div32i_nonzero<10>(32768 << 10, -1 << 10) == -32768 << 10);
    static_assert(div32i_nonzero<16>(20000 << 16, -1 << 16) == -20000 << 16);
    static_assert(div32i_nonzero<5>(32768 << 5, -1 << 5) == -32768 << 5);
    static_assert(div32i_nonzero<16>(-1919 << 16, 2 << 16) == -62881792);
    static_assert(div32i_nonzero<0>(32768 << 0, -1 << 0) == -32768 << 0);
    static_assert(div32i_nonzero<31>(
        std::numeric_limits<int32_t>::max(), 
        std::numeric_limits<int32_t>::min()) 
        == std::numeric_limits<int32_t>::min() + 1);

    /* 中间溢出域回归（修复版饱和/正确，原版截断错误） */
    static_assert(div32i_nonzero<16>(1 << 30, -1) == INT32_MIN);      // 原版 -1 错误
    static_assert(div32i_nonzero<8>(268435457, -16) == INT32_MIN);    // 原版 -16 错误
}

/* ============ div Q=8（N=2，容差 70 ulp） ============ */
    static_assert(div32u_nonzero<8>(0u, 1u) == 0x00000001u);
    static_assert(div32u_nonzero<8>(0u, 2u) == 0x00000001u);
    static_assert(div32u_nonzero<8>(0u, 3u) == 0x00000001u);
    static_assert(div32u_nonzero<8>(0u, 4294967295u) == 0x00000001u);
    static_assert(div32u_nonzero<8>(0u, 4294967294u) == 0x00000001u);
    static_assert(div32u_nonzero<8>(0u, 1u) == 0x00000001u);
    static_assert(div32u_nonzero<8>(0u, 2u) == 0x00000001u);
    static_assert(div32u_nonzero<8>(0u, 2u) == 0x00000001u);
    static_assert(div32u_nonzero<8>(0u, 1u) == 0x00000001u);
    static_assert(div32u_nonzero<8>(0u, 3u) == 0x00000001u);
    static_assert(div32u_nonzero<8>(0u, 4u) == 0x00000001u);
    static_assert(div32u_nonzero<8>(0u, 3u) == 0x00000001u);
    static_assert(div32u_nonzero<8>(0u, 5u) == 0x00000001u);
    static_assert(div32u_nonzero<8>(0u, 8u) == 0x00000001u);
    static_assert(div32u_nonzero<8>(0u, 7u) == 0x00000001u);
    static_assert(div32u_nonzero<8>(0u, 9u) == 0x00000001u);
    static_assert(div32u_nonzero<8>(0u, 16u) == 0x00000001u);
    static_assert(div32u_nonzero<8>(0u, 15u) == 0x00000001u);
    static_assert(div32u_nonzero<8>(0u, 17u) == 0x00000001u);
    static_assert(div32u_nonzero<8>(0u, 32u) == 0x00000001u);
    static_assert(div32u_nonzero<8>(0u, 31u) == 0x00000001u);
    static_assert(div32u_nonzero<8>(0u, 33u) == 0x00000001u);
    static_assert(div32u_nonzero<8>(0u, 64u) == 0x00000001u);
    static_assert(div32u_nonzero<8>(0u, 63u) == 0x00000001u);
    static_assert(div32u_nonzero<8>(0u, 65u) == 0x00000001u);
    static_assert(div32u_nonzero<8>(0u, 128u) == 0x00000001u);
    static_assert(div32u_nonzero<8>(0u, 127u) == 0x00000001u);
    static_assert(div32u_nonzero<8>(0u, 129u) == 0x00000001u);
    static_assert(div32u_nonzero<8>(0u, 256u) == 0x00000001u);
    static_assert(div32u_nonzero<8>(0u, 255u) == 0x00000001u);
    static_assert(div32u_nonzero<8>(0u, 257u) == 0x00000001u);
    static_assert(div32u_nonzero<8>(0u, 512u) == 0x00000001u);
    static_assert(div32u_nonzero<8>(0u, 511u) == 0x00000001u);
    static_assert(div32u_nonzero<8>(0u, 513u) == 0x00000001u);
    static_assert(div32u_nonzero<8>(0u, 1024u) == 0x00000001u);
    static_assert(div32u_nonzero<8>(0u, 1023u) == 0x00000001u);
    static_assert(div32u_nonzero<8>(0u, 1025u) == 0x00000001u);
    static_assert(div32u_nonzero<8>(0u, 2048u) == 0x00000001u);
    static_assert(div32u_nonzero<8>(0u, 2047u) == 0x00000001u);
    static_assert(div32u_nonzero<8>(0u, 2049u) == 0x00000001u);
    static_assert(div32u_nonzero<8>(0u, 4096u) == 0x00000001u);
    static_assert(div32u_nonzero<8>(0u, 4095u) == 0x00000001u);
    static_assert(div32u_nonzero<8>(0u, 4097u) == 0x00000001u);
    static_assert(div32u_nonzero<8>(0u, 8192u) == 0x00000001u);
    static_assert(div32u_nonzero<8>(0u, 8191u) == 0x00000001u);
    static_assert(div32u_nonzero<8>(16777217u, 1u) == 0xFFFFFFFFu);
    static_assert(div32u_nonzero<8>(16777218u, 1u) == 0xFFFFFFFFu);
    static_assert(div32u_nonzero<8>(16777219u, 1u) == 0xFFFFFFFFu);
    static_assert(div32u_nonzero<8>(33554433u, 2u) == 0xFFFFFFFFu);
    static_assert(div32u_nonzero<8>(33554434u, 2u) == 0xFFFFFFFFu);
    static_assert(div32i_nonzero<8>(0, 1) == 1);
    static_assert(div32i_nonzero<8>(0, 2) == 1);
    static_assert(div32i_nonzero<8>(0, 3) == 1);
    static_assert(div32i_nonzero<8>(0, -1) == -1);
    static_assert(div32i_nonzero<8>(0, -2) == -1);
    static_assert(div32i_nonzero<8>(0, 1) == 1);
    static_assert(div32i_nonzero<8>(0, 2) == 1);
    static_assert(div32i_nonzero<8>(0, 2) == 1);
    static_assert(div32i_nonzero<8>(0, 1) == 1);
    static_assert(div32i_nonzero<8>(0, 3) == 1);
    static_assert(div32i_nonzero<8>(0, 4) == 1);
    static_assert(div32i_nonzero<8>(0, 3) == 1);
    static_assert(div32i_nonzero<8>(0, 5) == 1);
    static_assert(div32i_nonzero<8>(0, 8) == 1);
    static_assert(div32i_nonzero<8>(0, 7) == 1);
    static_assert(div32i_nonzero<8>(0, 9) == 1);
    static_assert(div32i_nonzero<8>(0, 16) == 1);
    static_assert(div32i_nonzero<8>(0, 15) == 1);
    static_assert(div32i_nonzero<8>(0, 17) == 1);
    static_assert(div32i_nonzero<8>(0, 32) == 1);
static constexpr bool div_u_bomb_q8() {
    struct C { uint32_t a, b, r; };
    constexpr C cs[] = {
        { 0u, 1u, 0x00000001u },
        { 0u, 2u, 0x00000001u },
        { 0u, 3u, 0x00000001u },
        { 0u, 4294967295u, 0x00000001u },
        { 0u, 4294967294u, 0x00000001u },
        { 0u, 1u, 0x00000001u },
        { 0u, 2u, 0x00000001u },
        { 0u, 2u, 0x00000001u },
        { 0u, 1u, 0x00000001u },
        { 0u, 3u, 0x00000001u },
        { 0u, 4u, 0x00000001u },
        { 0u, 3u, 0x00000001u },
        { 0u, 5u, 0x00000001u },
        { 0u, 8u, 0x00000001u },
        { 0u, 7u, 0x00000001u },
        { 0u, 9u, 0x00000001u },
        { 0u, 16u, 0x00000001u },
        { 0u, 15u, 0x00000001u },
        { 0u, 17u, 0x00000001u },
        { 0u, 32u, 0x00000001u },
        { 0u, 31u, 0x00000001u },
        { 0u, 33u, 0x00000001u },
        { 0u, 64u, 0x00000001u },
        { 0u, 63u, 0x00000001u },
        { 0u, 65u, 0x00000001u },
        { 0u, 128u, 0x00000001u },
        { 0u, 127u, 0x00000001u },
        { 0u, 129u, 0x00000001u },
        { 0u, 256u, 0x00000001u },
        { 0u, 255u, 0x00000001u },
        { 0u, 257u, 0x00000001u },
        { 0u, 512u, 0x00000001u },
        { 0u, 511u, 0x00000001u },
        { 0u, 513u, 0x00000001u },
        { 0u, 1024u, 0x00000001u },
        { 0u, 1023u, 0x00000001u },
        { 0u, 1025u, 0x00000001u },
        { 0u, 2048u, 0x00000001u },
        { 0u, 2047u, 0x00000001u },
        { 0u, 2049u, 0x00000001u },
        { 0u, 4096u, 0x00000001u },
        { 0u, 4095u, 0x00000001u },
        { 0u, 4097u, 0x00000001u },
        { 0u, 8192u, 0x00000001u },
        { 0u, 8191u, 0x00000001u },
        { 0u, 8193u, 0x00000001u },
        { 0u, 16384u, 0x00000001u },
        { 0u, 16383u, 0x00000001u },
        { 0u, 16385u, 0x00000001u },
        { 0u, 32768u, 0x00000001u },
        { 0u, 32767u, 0x00000001u },
        { 0u, 32769u, 0x00000001u },
        { 0u, 65536u, 0x00000001u },
        { 0u, 65535u, 0x00000001u },
        { 0u, 65537u, 0x00000001u },
        { 0u, 131072u, 0x00000001u },
        { 0u, 131071u, 0x00000001u },
        { 0u, 131073u, 0x00000001u },
        { 0u, 262144u, 0x00000001u },
        { 0u, 262143u, 0x00000001u },
        { 16777214u, 1u, 0xFFFFFDF1u },
        { 16777218u, 1u, 0xFFFFFFFFu },
        { 16777213u, 1u, 0xFFFFFCF1u },
        { 16777219u, 1u, 0xFFFFFFFFu },
        { 33554430u, 2u, 0xFFFFFEF1u },
        { 33554434u, 2u, 0xFFFFFFFFu },
        { 33554429u, 2u, 0xFFFFFE71u },
        { 33554435u, 2u, 0xFFFFFFFFu },
        { 50331648u, 3u, 0xFFFFFFFFu },
        { 50331647u, 3u, 0xFFFFFFAAu },
        { 50331649u, 3u, 0xFFFFFFFFu },
        { 50331646u, 3u, 0xFFFFFF55u },
        { 50331650u, 3u, 0xFFFFFFFFu },
        { 50331645u, 3u, 0xFFFFFF00u },
        { 50331651u, 3u, 0xFFFFFFFFu },
        { 67108862u, 4u, 0xFFFFFF71u },
        { 67108866u, 4u, 0xFFFFFFFFu },
        { 67108861u, 4u, 0xFFFFFF31u },
        { 67108867u, 4u, 0xFFFFFFFFu },
        { 83886080u, 5u, 0xFFFFFFFFu },
        { 83886079u, 5u, 0xFFFFFFCCu },
        { 83886081u, 5u, 0xFFFFFFFFu },
        { 83886078u, 5u, 0xFFFFFF99u },
        { 83886082u, 5u, 0xFFFFFFFFu },
        { 83886077u, 5u, 0xFFFFFF66u },
        { 83886083u, 5u, 0xFFFFFFFFu },
        { 134217726u, 8u, 0xFFFFFFB1u },
        { 134217730u, 8u, 0xFFFFFFFFu },
        { 134217725u, 8u, 0xFFFFFF91u },
        { 134217731u, 8u, 0xFFFFFFFFu },
        { 117440512u, 7u, 0xFFFFFFFFu },
        { 117440511u, 7u, 0xFFFFFFDBu },
        { 117440513u, 7u, 0xFFFFFFFFu },
        { 117440510u, 7u, 0xFFFFFFB7u },
        { 117440514u, 7u, 0xFFFFFFFFu },
        { 117440509u, 7u, 0xFFFFFF92u },
        { 117440515u, 7u, 0xFFFFFFFFu },
        { 150994944u, 9u, 0xFFFFFFF6u },
        { 150994943u, 9u, 0xFFFFFFD9u },
        { 150994945u, 9u, 0xFFFFFFFFu },
        { 150994942u, 9u, 0xFFFFFFBDu },
        { 150994946u, 9u, 0xFFFFFFFFu },
        { 150994941u, 9u, 0xFFFFFFA0u },
        { 150994947u, 9u, 0xFFFFFFFFu },
        { 268435454u, 16u, 0xFFFFFFD1u },
        { 268435458u, 16u, 0xFFFFFFFFu },
        { 268435453u, 16u, 0xFFFFFFC1u },
        { 268435459u, 16u, 0xFFFFFFFFu },
        { 251658240u, 15u, 0xFFFFFFFFu },
        { 251658239u, 15u, 0xFFFFFFEEu },
        { 251658241u, 15u, 0xFFFFFFFFu },
        { 251658238u, 15u, 0xFFFFFFDDu },
        { 251658242u, 15u, 0xFFFFFFFFu },
        { 251658237u, 15u, 0xFFFFFFCCu },
        { 251658243u, 15u, 0xFFFFFFFFu },
        { 285212672u, 17u, 0xFFFFFFFFu },
        { 285212671u, 17u, 0xFFFFFFF0u },
        { 285212673u, 17u, 0xFFFFFFFFu },
        { 285212670u, 17u, 0xFFFFFFE1u },
        { 285212674u, 17u, 0xFFFFFFFFu },
        { 285212669u, 17u, 0xFFFFFFD2u },
        { 285212675u, 17u, 0xFFFFFFFFu },
        { 536870910u, 32u, 0xFFFFFFE1u },
        { 536870914u, 32u, 0xFFFFFFFFu },
        { 536870909u, 32u, 0xFFFFFFD9u },
        { 536870915u, 32u, 0xFFFFFFFFu },
        { 520093696u, 31u, 0xFFFFFFFFu },
        { 520093695u, 31u, 0xFFFFFFF8u },
        { 520093697u, 31u, 0xFFFFFFFFu },
        { 520093694u, 31u, 0xFFFFFFF0u },
        { 520093698u, 31u, 0xFFFFFFFFu },
        { 520093693u, 31u, 0xFFFFFFE8u },
        { 520093699u, 31u, 0xFFFFFFFFu },
        { 553648128u, 33u, 0xFFFFFFE4u },
        { 553648127u, 33u, 0xFFFFFFDCu },
        { 553648129u, 33u, 0xFFFFFFECu },
        { 553648126u, 33u, 0xFFFFFFD4u },
        { 553648130u, 33u, 0xFFFFFFF3u },
        { 553648125u, 33u, 0xFFFFFFCCu },
        { 553648131u, 33u, 0xFFFFFFFBu },
        { 1073741822u, 64u, 0xFFFFFFE9u },
        { 1073741826u, 64u, 0xFFFFFFF8u },
        { 1073741821u, 64u, 0xFFFFFFE5u },
        { 1073741827u, 64u, 0xFFFFFFFCu },
        { 1056964608u, 63u, 0xFFFFFFFFu },
        { 1056964607u, 63u, 0xFFFFFFFCu },
        { 1056964609u, 63u, 0xFFFFFFFFu },
        { 1056964606u, 63u, 0xFFFFFFF8u },
        { 1056964610u, 63u, 0xFFFFFFFFu },
        { 1056964605u, 63u, 0xFFFFFFF4u },
        { 1056964611u, 63u, 0xFFFFFFFFu },
        { 1090519040u, 65u, 0xFFFFFFECu },
        { 1090519039u, 65u, 0xFFFFFFE8u },
        { 1090519041u, 65u, 0xFFFFFFF0u },
        { 1090519038u, 65u, 0xFFFFFFE4u },
        { 1090519042u, 65u, 0xFFFFFFF4u },
        { 1090519037u, 65u, 0xFFFFFFE0u },
        { 1090519043u, 65u, 0xFFFFFFF8u },
        { 2147483646u, 128u, 0xFFFFFFEDu },
        { 2147483650u, 128u, 0xFFFFFFF4u },
        { 2147483645u, 128u, 0xFFFFFFEBu },
        { 2147483651u, 128u, 0xFFFFFFF6u },
        { 2130706432u, 127u, 0xFFFFFFF1u },
        { 2130706431u, 127u, 0xFFFFFFEEu },
        { 2130706433u, 127u, 0xFFFFFFF3u },
        { 2130706430u, 127u, 0xFFFFFFECu },
        { 2130706434u, 127u, 0xFFFFFFF5u },
        { 2130706429u, 127u, 0xFFFFFFEAu },
        { 2130706435u, 127u, 0xFFFFFFF7u },
        { 2164260864u, 129u, 0xFFFFFFFFu },
        { 2164260863u, 129u, 0xFFFFFFFDu },
        { 2164260865u, 129u, 0xFFFFFFFFu },
        { 2164260862u, 129u, 0xFFFFFFFBu },
        { 2164260866u, 129u, 0xFFFFFFFFu },
        { 2164260861u, 129u, 0xFFFFFFF9u },
        { 2164260867u, 129u, 0xFFFFFFFFu },
        { 4294967293u, 256u, 0xFFFFFFEEu },
        { 4278190080u, 255u, 0xFFFFFFFFu },
        { 4278190079u, 255u, 0xFFFFFFFEu },
        { 4278190081u, 255u, 0xFFFFFFFFu },
        { 4278190078u, 255u, 0xFFFFFFFDu },
        { 4278190082u, 255u, 0xFFFFFFFFu },
        { 4278190077u, 255u, 0xFFFFFFFCu },
        { 4278190083u, 255u, 0xFFFFFFFFu },
        { 573586360u, 1234847911u, 0x00000077u },
        { 1321476010u, 25716785u, 0x00003363u },
        { 412557548u, 2091474635u, 0x00000033u },
        { 1465573374u, 777380597u, 0x000001E3u },
        { 2360406368u, 1998622511u, 0x0000012Eu },
        { 1501822354u, 476086777u, 0x00000328u },
        { 1724244244u, 595394003u, 0x000002E6u },
        { 2518338662u, 3840018749u, 0x000000A8u },
        { 3526976520u, 4240838327u, 0x000000D5u },
        { 2349326458u, 1546157249u, 0x00000185u },
        { 683552316u, 850486747u, 0x000000CEu },
        { 781520334u, 1247420549u, 0x000000A1u },
        { 684340144u, 3355895615u, 0x00000034u },
        { 3640748130u, 2826533001u, 0x0000014Au },
        { 2873796708u, 3477386979u, 0x000000D4u },
        { 1398096950u, 2779334861u, 0x00000081u },
        { 1285029976u, 696465607u, 0x000001D8u },
        { 2088121674u, 2024838481u, 0x00000108u },
        { 3165253516u, 1805193451u, 0x000001C1u },
        { 1836781470u, 1103012373u, 0x000001AAu },
        { 2861263360u, 3447661391u, 0x000000D5u },
        { 708831026u, 2154754841u, 0x00000054u },
        { 2131665844u, 1207210995u, 0x000001C4u },
        { 859443206u, 3792522333u, 0x0000003Au },
        { 1522602152u, 1147324119u, 0x00000154u },
        { 2357992986u, 1813623265u, 0x0000014Du },
        { 186606812u, 2197905403u, 0x00000016u },
        { 240772462u, 1191995301u, 0x00000034u },
        { 3943273552u, 456803167u, 0x000008A2u },
        { 308050434u, 2908352937u, 0x0000001Bu },
        { 3799438084u, 3125646595u, 0x00000137u },
        { 3535155158u, 3266778093u, 0x00000115u },
        { 4184446200u, 2218113255u, 0x000001E3u },
        { 235313898u, 1469895281u, 0x00000029u },
        { 841190956u, 986403595u, 0x000000DBu },
        { 3300822846u, 3708580149u, 0x000000E4u },
        { 2660872864u, 2401847151u, 0x0000011Cu },
        { 599007442u, 210990137u, 0x000002D7u },
        { 3844617812u, 3243293203u, 0x00000130u },
        { 4025918374u, 143630205u, 0x00001C07u },
        { 2827390280u, 4060942071u, 0x000000B3u },
        { 132295610u, 4172478209u, 0x00000008u },
        { 2264623996u, 3407342107u, 0x000000AAu },
        { 3447065870u, 1724366533u, 0x00000200u },
        { 2765145328u, 1635594111u, 0x000001B1u },
        { 2380520354u, 3753147081u, 0x000000A2u },
        { 4127706532u, 1983841059u, 0x00000215u },
        { 979921782u, 2629824269u, 0x0000005Fu },
        { 3142384024u, 2033830151u, 0x0000018Cu },
        { 106778762u, 957685649u, 0x0000001Du },
        { 3861642444u, 4064814379u, 0x000000F4u },
        { 3196935902u, 3079098453u, 0x0000010Au },
        { 1485032256u, 883358607u, 0x000001AFu },
        { 3989351026u, 1553335641u, 0x00000292u },
        { 859478260u, 2157539379u, 0x00000066u },
        { 582518598u, 548471453u, 0x00000110u },
        { 2821839336u, 4149012247u, 0x000000AEu },
        { 3941828954u, 3200011297u, 0x0000013Bu },
        { 58343964u, 83690555u, 0x000000B3u },
        { 1464960174u, 2731812325u, 0x00000089u },
    };
    for (const auto& c : cs)
        if (div32u_nonzero<8>(c.a, c.b) != c.r) return false;
    return true;
}
static_assert(div_u_bomb_q8());

static constexpr bool div_i_bomb_q8() {
    struct C { int32_t a, b, r; };
    constexpr C cs[] = {
        { 0, 1, 1 },
        { 0, 2, 1 },
        { 0, 3, 1 },
        { 0, -1, -1 },
        { 0, -2, -1 },
        { 0, 1, 1 },
        { 0, 2, 1 },
        { 0, 2, 1 },
        { 0, 1, 1 },
        { 0, 3, 1 },
        { 0, 4, 1 },
        { 0, 3, 1 },
        { 0, 5, 1 },
        { 0, 8, 1 },
        { 0, 7, 1 },
        { 0, 9, 1 },
        { 0, 16, 1 },
        { 0, 15, 1 },
        { 0, 17, 1 },
        { 0, 32, 1 },
        { 0, 31, 1 },
        { 0, 33, 1 },
        { 0, 64, 1 },
        { 0, 63, 1 },
        { 0, 65, 1 },
        { 0, 128, 1 },
        { 0, 127, 1 },
        { 0, 129, 1 },
        { 0, 256, 1 },
        { 0, 255, 1 },
        { 0, 257, 1 },
        { 0, 512, 1 },
        { 0, 511, 1 },
        { 0, 513, 1 },
        { 0, 1024, 1 },
        { 0, 1023, 1 },
        { 0, 1025, 1 },
        { 0, 2048, 1 },
        { 0, 2047, 1 },
        { 0, 2049, 1 },
        { -1587801378, -450300843, 903 },
        { 38379328, -1801896049, -6 },
        { -1894080910, 1678371161, -289 },
        { -1263162124, -165153741, 1958 },
        { 1413593926, 714811037, 507 },
        { -2110378520, 1404807959, -385 },
        { 833092954, 906014753, 236 },
        { 471586332, -1513093061, -80 },
        { -1620756306, -661206555, 627 },
        { 1448778128, 944959391, 393 },
        { -1369013950, 1291188201, -272 },
        { -79844284, 759727427, -27 },
        { 1531063062, 1899429421, 207 },
        { 1918599736, -508613337, -966 },
        { 1716242986, -1367940943, -322 },
        { -288764052, -660370613, 112 },
        { -2065157506, 1352328053, -391 },
        { 412190688, 281314223, 376 },
        { 2193426, -766211463, -1 },
        { 1700978580, -405325229, -1075 },
        { 343600870, -513435203, -171 },
        { -1802941816, -257223881, 1794 },
        { -1492833542, 522458433, -732 },
        { 35617980, 1597878875, 6 },
        { 598868046, -516013819, -298 },
        { -981243344, -283182145, 887 },
        { -1729592606, 1992204553, -223 },
        { -821410076, 1746211683, -120 },
        { 1683556022, -1253050035, -344 },
        { 2029291224, 620780871, 837 },
        { 85008330, -759083567, -29 },
        { 1067572748, 1090485611, 251 },
        { -422600162, -825630059, 131 },
        { -1794817920, 1322473423, -347 },
        { 983081394, -250791015, -1004 },
        { 56156724, -1098706829, -13 },
        { 814314118, 526327005, 396 },
        { 319960872, 1430260567, 58 },
        { 653043866, 273123937, 612 },
        { -1474956452, 1535765627, -246 },
    };
    for (const auto& c : cs)
        if (div32i_nonzero<8>(c.a, c.b) != c.r) return false;
    return true;
}
static_assert(div_i_bomb_q8());

/* ============ div Q=12（N=2，容差 70 ulp） ============ */
    static_assert(div32u_nonzero<12>(0u, 1u) == 0x00000001u);
    static_assert(div32u_nonzero<12>(0u, 2u) == 0x00000001u);
    static_assert(div32u_nonzero<12>(0u, 3u) == 0x00000001u);
    static_assert(div32u_nonzero<12>(0u, 4294967295u) == 0x00000001u);
    static_assert(div32u_nonzero<12>(0u, 4294967294u) == 0x00000001u);
    static_assert(div32u_nonzero<12>(0u, 1u) == 0x00000001u);
    static_assert(div32u_nonzero<12>(0u, 2u) == 0x00000001u);
    static_assert(div32u_nonzero<12>(0u, 2u) == 0x00000001u);
    static_assert(div32u_nonzero<12>(0u, 1u) == 0x00000001u);
    static_assert(div32u_nonzero<12>(0u, 3u) == 0x00000001u);
    static_assert(div32u_nonzero<12>(0u, 4u) == 0x00000001u);
    static_assert(div32u_nonzero<12>(0u, 3u) == 0x00000001u);
    static_assert(div32u_nonzero<12>(0u, 5u) == 0x00000001u);
    static_assert(div32u_nonzero<12>(0u, 8u) == 0x00000001u);
    static_assert(div32u_nonzero<12>(0u, 7u) == 0x00000001u);
    static_assert(div32u_nonzero<12>(0u, 9u) == 0x00000001u);
    static_assert(div32u_nonzero<12>(0u, 16u) == 0x00000001u);
    static_assert(div32u_nonzero<12>(0u, 15u) == 0x00000001u);
    static_assert(div32u_nonzero<12>(0u, 17u) == 0x00000001u);
    static_assert(div32u_nonzero<12>(0u, 32u) == 0x00000001u);
    static_assert(div32u_nonzero<12>(0u, 31u) == 0x00000001u);
    static_assert(div32u_nonzero<12>(0u, 33u) == 0x00000001u);
    static_assert(div32u_nonzero<12>(0u, 64u) == 0x00000001u);
    static_assert(div32u_nonzero<12>(0u, 63u) == 0x00000001u);
    static_assert(div32u_nonzero<12>(0u, 65u) == 0x00000001u);
    static_assert(div32u_nonzero<12>(0u, 128u) == 0x00000001u);
    static_assert(div32u_nonzero<12>(0u, 127u) == 0x00000001u);
    static_assert(div32u_nonzero<12>(0u, 129u) == 0x00000001u);
    static_assert(div32u_nonzero<12>(0u, 256u) == 0x00000001u);
    static_assert(div32u_nonzero<12>(0u, 255u) == 0x00000001u);
    static_assert(div32u_nonzero<12>(0u, 257u) == 0x00000001u);
    static_assert(div32u_nonzero<12>(0u, 512u) == 0x00000001u);
    static_assert(div32u_nonzero<12>(0u, 511u) == 0x00000001u);
    static_assert(div32u_nonzero<12>(0u, 513u) == 0x00000001u);
    static_assert(div32u_nonzero<12>(0u, 1024u) == 0x00000001u);
    static_assert(div32u_nonzero<12>(0u, 1023u) == 0x00000001u);
    static_assert(div32u_nonzero<12>(0u, 1025u) == 0x00000001u);
    static_assert(div32u_nonzero<12>(0u, 2048u) == 0x00000001u);
    static_assert(div32u_nonzero<12>(0u, 2047u) == 0x00000001u);
    static_assert(div32u_nonzero<12>(0u, 2049u) == 0x00000001u);
    static_assert(div32u_nonzero<12>(0u, 4096u) == 0x00000001u);
    static_assert(div32u_nonzero<12>(0u, 4095u) == 0x00000001u);
    static_assert(div32u_nonzero<12>(0u, 4097u) == 0x00000001u);
    static_assert(div32u_nonzero<12>(0u, 8192u) == 0x00000001u);
    static_assert(div32u_nonzero<12>(0u, 8191u) == 0x00000001u);
    static_assert(div32u_nonzero<12>(1048577u, 1u) == 0xFFFFFFFFu);
    static_assert(div32u_nonzero<12>(1048578u, 1u) == 0xFFFFFFFFu);
    static_assert(div32u_nonzero<12>(1048579u, 1u) == 0xFFFFFFFFu);
    static_assert(div32u_nonzero<12>(2097153u, 2u) == 0xFFFFFFFFu);
    static_assert(div32u_nonzero<12>(2097154u, 2u) == 0xFFFFFFFFu);
    static_assert(div32i_nonzero<12>(0, 1) == 1);
    static_assert(div32i_nonzero<12>(0, 2) == 1);
    static_assert(div32i_nonzero<12>(0, 3) == 1);
    static_assert(div32i_nonzero<12>(0, -1) == -1);
    static_assert(div32i_nonzero<12>(0, -2) == -1);
    static_assert(div32i_nonzero<12>(0, 1) == 1);
    static_assert(div32i_nonzero<12>(0, 2) == 1);
    static_assert(div32i_nonzero<12>(0, 2) == 1);
    static_assert(div32i_nonzero<12>(0, 1) == 1);
    static_assert(div32i_nonzero<12>(0, 3) == 1);
    static_assert(div32i_nonzero<12>(0, 4) == 1);
    static_assert(div32i_nonzero<12>(0, 3) == 1);
    static_assert(div32i_nonzero<12>(0, 5) == 1);
    static_assert(div32i_nonzero<12>(0, 8) == 1);
    static_assert(div32i_nonzero<12>(0, 7) == 1);
    static_assert(div32i_nonzero<12>(0, 9) == 1);
    static_assert(div32i_nonzero<12>(0, 16) == 1);
    static_assert(div32i_nonzero<12>(0, 15) == 1);
    static_assert(div32i_nonzero<12>(0, 17) == 1);
    static_assert(div32i_nonzero<12>(0, 32) == 1);
static constexpr bool div_u_bomb_q12() {
    struct C { uint32_t a, b, r; };
    constexpr C cs[] = {
        { 0u, 1u, 0x00000001u },
        { 0u, 2u, 0x00000001u },
        { 0u, 3u, 0x00000001u },
        { 0u, 4294967295u, 0x00000001u },
        { 0u, 4294967294u, 0x00000001u },
        { 0u, 1u, 0x00000001u },
        { 0u, 2u, 0x00000001u },
        { 0u, 2u, 0x00000001u },
        { 0u, 1u, 0x00000001u },
        { 0u, 3u, 0x00000001u },
        { 0u, 4u, 0x00000001u },
        { 0u, 3u, 0x00000001u },
        { 0u, 5u, 0x00000001u },
        { 0u, 8u, 0x00000001u },
        { 0u, 7u, 0x00000001u },
        { 0u, 9u, 0x00000001u },
        { 0u, 16u, 0x00000001u },
        { 0u, 15u, 0x00000001u },
        { 0u, 17u, 0x00000001u },
        { 0u, 32u, 0x00000001u },
        { 0u, 31u, 0x00000001u },
        { 0u, 33u, 0x00000001u },
        { 0u, 64u, 0x00000001u },
        { 0u, 63u, 0x00000001u },
        { 0u, 65u, 0x00000001u },
        { 0u, 128u, 0x00000001u },
        { 0u, 127u, 0x00000001u },
        { 0u, 129u, 0x00000001u },
        { 0u, 256u, 0x00000001u },
        { 0u, 255u, 0x00000001u },
        { 0u, 257u, 0x00000001u },
        { 0u, 512u, 0x00000001u },
        { 0u, 511u, 0x00000001u },
        { 0u, 513u, 0x00000001u },
        { 0u, 1024u, 0x00000001u },
        { 0u, 1023u, 0x00000001u },
        { 0u, 1025u, 0x00000001u },
        { 0u, 2048u, 0x00000001u },
        { 0u, 2047u, 0x00000001u },
        { 0u, 2049u, 0x00000001u },
        { 0u, 4096u, 0x00000001u },
        { 0u, 4095u, 0x00000001u },
        { 0u, 4097u, 0x00000001u },
        { 0u, 8192u, 0x00000001u },
        { 0u, 8191u, 0x00000001u },
        { 0u, 8193u, 0x00000001u },
        { 0u, 16384u, 0x00000001u },
        { 0u, 16383u, 0x00000001u },
        { 0u, 16385u, 0x00000001u },
        { 0u, 32768u, 0x00000001u },
        { 0u, 32767u, 0x00000001u },
        { 0u, 32769u, 0x00000001u },
        { 0u, 65536u, 0x00000001u },
        { 0u, 65535u, 0x00000001u },
        { 0u, 65537u, 0x00000001u },
        { 0u, 131072u, 0x00000001u },
        { 0u, 131071u, 0x00000001u },
        { 0u, 131073u, 0x00000001u },
        { 0u, 262144u, 0x00000001u },
        { 0u, 262143u, 0x00000001u },
        { 1048574u, 1u, 0xFFFFDFF1u },
        { 1048578u, 1u, 0xFFFFFFFFu },
        { 1048573u, 1u, 0xFFFFCFF1u },
        { 1048579u, 1u, 0xFFFFFFFFu },
        { 2097150u, 2u, 0xFFFFEFF1u },
        { 2097154u, 2u, 0xFFFFFFFFu },
        { 2097149u, 2u, 0xFFFFE7F1u },
        { 2097155u, 2u, 0xFFFFFFFFu },
        { 3145728u, 3u, 0xFFFFFFFFu },
        { 3145727u, 3u, 0xFFFFFAAAu },
        { 3145729u, 3u, 0xFFFFFFFFu },
        { 3145726u, 3u, 0xFFFFF555u },
        { 3145730u, 3u, 0xFFFFFFFFu },
        { 3145725u, 3u, 0xFFFFF000u },
        { 3145731u, 3u, 0xFFFFFFFFu },
        { 4194302u, 4u, 0xFFFFF7F1u },
        { 4194306u, 4u, 0xFFFFFFFFu },
        { 4194301u, 4u, 0xFFFFF3F1u },
        { 4194307u, 4u, 0xFFFFFFFFu },
        { 5242880u, 5u, 0xFFFFFFFFu },
        { 5242879u, 5u, 0xFFFFFCCCu },
        { 5242881u, 5u, 0xFFFFFFFFu },
        { 5242878u, 5u, 0xFFFFF999u },
        { 5242882u, 5u, 0xFFFFFFFFu },
        { 5242877u, 5u, 0xFFFFF666u },
        { 5242883u, 5u, 0xFFFFFFFFu },
        { 8388606u, 8u, 0xFFFFFBF1u },
        { 8388610u, 8u, 0xFFFFFFFFu },
        { 8388605u, 8u, 0xFFFFF9F1u },
        { 8388611u, 8u, 0xFFFFFFFFu },
        { 7340032u, 7u, 0xFFFFFFFFu },
        { 7340031u, 7u, 0xFFFFFDB7u },
        { 7340033u, 7u, 0xFFFFFFFFu },
        { 7340030u, 7u, 0xFFFFFB6Eu },
        { 7340034u, 7u, 0xFFFFFFFFu },
        { 7340029u, 7u, 0xFFFFF925u },
        { 7340035u, 7u, 0xFFFFFFFFu },
        { 9437184u, 9u, 0xFFFFFFF6u },
        { 9437183u, 9u, 0xFFFFFE2Fu },
        { 9437185u, 9u, 0xFFFFFFFFu },
        { 9437182u, 9u, 0xFFFFFC68u },
        { 9437186u, 9u, 0xFFFFFFFFu },
        { 9437181u, 9u, 0xFFFFFAA0u },
        { 9437187u, 9u, 0xFFFFFFFFu },
        { 16777214u, 16u, 0xFFFFFDF1u },
        { 16777218u, 16u, 0xFFFFFFFFu },
        { 16777213u, 16u, 0xFFFFFCF1u },
        { 16777219u, 16u, 0xFFFFFFFFu },
        { 15728640u, 15u, 0xFFFFFFFFu },
        { 15728639u, 15u, 0xFFFFFEEEu },
        { 15728641u, 15u, 0xFFFFFFFFu },
        { 15728638u, 15u, 0xFFFFFDDDu },
        { 15728642u, 15u, 0xFFFFFFFFu },
        { 15728637u, 15u, 0xFFFFFCCCu },
        { 15728643u, 15u, 0xFFFFFFFFu },
        { 17825792u, 17u, 0xFFFFFFFFu },
        { 17825791u, 17u, 0xFFFFFF0Fu },
        { 17825793u, 17u, 0xFFFFFFFFu },
        { 17825790u, 17u, 0xFFFFFE1Eu },
        { 17825794u, 17u, 0xFFFFFFFFu },
        { 17825789u, 17u, 0xFFFFFD2Du },
        { 17825795u, 17u, 0xFFFFFFFFu },
        { 33554430u, 32u, 0xFFFFFEF1u },
        { 33554434u, 32u, 0xFFFFFFFFu },
        { 33554429u, 32u, 0xFFFFFE71u },
        { 33554435u, 32u, 0xFFFFFFFFu },
        { 32505856u, 31u, 0xFFFFFFFFu },
        { 32505855u, 31u, 0xFFFFFF7Cu },
        { 32505857u, 31u, 0xFFFFFFFFu },
        { 32505854u, 31u, 0xFFFFFEF8u },
        { 32505858u, 31u, 0xFFFFFFFFu },
        { 32505853u, 31u, 0xFFFFFE74u },
        { 32505859u, 31u, 0xFFFFFFFFu },
        { 34603008u, 33u, 0xFFFFFFE4u },
        { 34603007u, 33u, 0xFFFFFF68u },
        { 34603009u, 33u, 0xFFFFFFFFu },
        { 34603006u, 33u, 0xFFFFFEECu },
        { 34603010u, 33u, 0xFFFFFFFFu },
        { 34603005u, 33u, 0xFFFFFE6Fu },
        { 34603011u, 33u, 0xFFFFFFFFu },
        { 67108862u, 64u, 0xFFFFFF71u },
        { 67108866u, 64u, 0xFFFFFFFFu },
        { 67108861u, 64u, 0xFFFFFF31u },
        { 67108867u, 64u, 0xFFFFFFFFu },
        { 66060288u, 63u, 0xFFFFFFFFu },
        { 66060287u, 63u, 0xFFFFFFBFu },
        { 66060289u, 63u, 0xFFFFFFFFu },
        { 66060286u, 63u, 0xFFFFFF7Eu },
        { 66060290u, 63u, 0xFFFFFFFFu },
        { 66060285u, 63u, 0xFFFFFF3Du },
        { 66060291u, 63u, 0xFFFFFFFFu },
        { 68157440u, 65u, 0xFFFFFFECu },
        { 68157439u, 65u, 0xFFFFFFADu },
        { 68157441u, 65u, 0xFFFFFFFFu },
        { 68157438u, 65u, 0xFFFFFF6Eu },
        { 68157442u, 65u, 0xFFFFFFFFu },
        { 68157437u, 65u, 0xFFFFFF2Fu },
        { 68157443u, 65u, 0xFFFFFFFFu },
        { 134217726u, 128u, 0xFFFFFFB1u },
        { 134217730u, 128u, 0xFFFFFFFFu },
        { 134217725u, 128u, 0xFFFFFF91u },
        { 134217731u, 128u, 0xFFFFFFFFu },
        { 133169152u, 127u, 0xFFFFFFF1u },
        { 133169151u, 127u, 0xFFFFFFD0u },
        { 133169153u, 127u, 0xFFFFFFFFu },
        { 133169150u, 127u, 0xFFFFFFB0u },
        { 133169154u, 127u, 0xFFFFFFFFu },
        { 133169149u, 127u, 0xFFFFFF90u },
        { 133169155u, 127u, 0xFFFFFFFFu },
        { 135266304u, 129u, 0xFFFFFFFFu },
        { 135266303u, 129u, 0xFFFFFFDFu },
        { 135266305u, 129u, 0xFFFFFFFFu },
        { 135266302u, 129u, 0xFFFFFFBFu },
        { 135266306u, 129u, 0xFFFFFFFFu },
        { 135266301u, 129u, 0xFFFFFF9Fu },
        { 135266307u, 129u, 0xFFFFFFFFu },
        { 268435454u, 256u, 0xFFFFFFD1u },
        { 268435458u, 256u, 0xFFFFFFFFu },
        { 268435453u, 256u, 0xFFFFFFC1u },
        { 268435459u, 256u, 0xFFFFFFFFu },
        { 267386880u, 255u, 0xFFFFFFFFu },
        { 267386879u, 255u, 0xFFFFFFEFu },
        { 267386881u, 255u, 0xFFFFFFFFu },
        { 267386878u, 255u, 0xFFFFFFDFu },
        { 267386882u, 255u, 0xFFFFFFFFu },
        { 267386877u, 255u, 0xFFFFFFCFu },
        { 267386883u, 255u, 0xFFFFFFFFu },
        { 269484032u, 257u, 0xFFFFFFFDu },
        { 269484031u, 257u, 0xFFFFFFEEu },
        { 269484033u, 257u, 0xFFFFFFFFu },
        { 269484030u, 257u, 0xFFFFFFDEu },
        { 269484034u, 257u, 0xFFFFFFFFu },
        { 269484029u, 257u, 0xFFFFFFCEu },
        { 269484035u, 257u, 0xFFFFFFFFu },
        { 536870910u, 512u, 0xFFFFFFE1u },
        { 536870914u, 512u, 0xFFFFFFFFu },
        { 536870909u, 512u, 0xFFFFFFD9u },
        { 536870915u, 512u, 0xFFFFFFFFu },
        { 535822336u, 511u, 0xFFFFFFFFu },
        { 535822335u, 511u, 0xFFFFFFF8u },
        { 535822337u, 511u, 0xFFFFFFFFu },
        { 535822334u, 511u, 0xFFFFFFF0u },
        { 535822338u, 511u, 0xFFFFFFFFu },
        { 535822333u, 511u, 0xFFFFFFE8u },
        { 535822339u, 511u, 0xFFFFFFFFu },
        { 537919488u, 513u, 0xFFFFFFFAu },
        { 537919487u, 513u, 0xFFFFFFF2u },
        { 537919489u, 513u, 0xFFFFFFFFu },
        { 537919486u, 513u, 0xFFFFFFEAu },
        { 537919490u, 513u, 0xFFFFFFFFu },
        { 537919485u, 513u, 0xFFFFFFE2u },
        { 537919491u, 513u, 0xFFFFFFFFu },
        { 1073741822u, 1024u, 0xFFFFFFE9u },
        { 1073741826u, 1024u, 0xFFFFFFF8u },
        { 1073741821u, 1024u, 0xFFFFFFE5u },
        { 1073741827u, 1024u, 0xFFFFFFFCu },
        { 1072693248u, 1023u, 0xFFFFFFFFu },
        { 1072693247u, 1023u, 0xFFFFFFFCu },
        { 1072693249u, 1023u, 0xFFFFFFFFu },
        { 1072693246u, 1023u, 0xFFFFFFF8u },
        { 1072693250u, 1023u, 0xFFFFFFFFu },
        { 1072693245u, 1023u, 0xFFFFFFF4u },
        { 1072693251u, 1023u, 0xFFFFFFFFu },
        { 1074790400u, 1025u, 0xFFFFFFF8u },
        { 1074790399u, 1025u, 0xFFFFFFF4u },
        { 1074790401u, 1025u, 0xFFFFFFFCu },
        { 1074790398u, 1025u, 0xFFFFFFF0u },
        { 1074790402u, 1025u, 0xFFFFFFFFu },
        { 1074790397u, 1025u, 0xFFFFFFECu },
        { 1074790403u, 1025u, 0xFFFFFFFFu },
        { 2147483646u, 2048u, 0xFFFFFFEDu },
        { 2147483650u, 2048u, 0xFFFFFFF4u },
        { 2147483645u, 2048u, 0xFFFFFFEBu },
        { 2147483651u, 2048u, 0xFFFFFFF6u },
        { 2146435072u, 2047u, 0xFFFFFFFFu },
        { 2146435071u, 2047u, 0xFFFFFFFEu },
        { 2146435073u, 2047u, 0xFFFFFFFFu },
        { 2146435070u, 2047u, 0xFFFFFFFCu },
        { 2146435074u, 2047u, 0xFFFFFFFFu },
        { 2146435069u, 2047u, 0xFFFFFFFAu },
        { 2146435075u, 2047u, 0xFFFFFFFFu },
        { 2148532224u, 2049u, 0xFFFFFFF5u },
        { 2148532223u, 2049u, 0xFFFFFFF3u },
        { 2148532225u, 2049u, 0xFFFFFFF7u },
        { 2148532222u, 2049u, 0xFFFFFFF1u },
        { 2148532226u, 2049u, 0xFFFFFFF9u },
        { 2148532221u, 2049u, 0xFFFFFFEFu },
        { 2148532227u, 2049u, 0xFFFFFFFBu },
        { 4294967293u, 4096u, 0xFFFFFFEEu },
        { 4293918720u, 4095u, 0xFFFFFFFFu },
        { 4293918719u, 4095u, 0xFFFFFFFFu },
        { 4293918721u, 4095u, 0xFFFFFFFFu },
        { 4293918718u, 4095u, 0xFFFFFFFEu },
        { 4293918722u, 4095u, 0xFFFFFFFFu },
        { 4293918717u, 4095u, 0xFFFFFFFDu },
        { 4293918723u, 4095u, 0xFFFFFFFFu },
        { 4214453500u, 2368214427u, 0x00001C79u },
        { 1096954510u, 3244611141u, 0x00000569u },
        { 781608560u, 2748912383u, 0x0000048Du },
        { 929519906u, 4069788233u, 0x000003A8u },
        { 3036972836u, 1613897379u, 0x00001E1Cu },
        { 4131963126u, 2971235981u, 0x00001641u },
        { 2529315608u, 2949094535u, 0x00000DB9u },
        { 314048010u, 1553473297u, 0x0000033Cu },
        { 3597887052u, 61616299u, 0x0003A645u },
        { 542631006u, 333137877u, 0x00001A10u },
        { 1217318080u, 3151281935u, 0x0000062Eu },
        { 777029618u, 114980057u, 0x00006C21u },
        { 4195529332u, 2159831987u, 0x00001F15u },
        { 3844291782u, 3774704157u, 0x0000104Cu },
        { 2591591272u, 4014512791u, 0x00000A55u },
        { 3653146330u, 1335896993u, 0x00002BC1u },
        { 2632518556u, 988606395u, 0x00002A9Bu },
        { 3922881070u, 3906403685u, 0x00001012u },
        { 78653200u, 2853130015u, 0x00000071u },
        { 3043216066u, 4134691689u, 0x00000BC7u },
        { 284234180u, 279698627u, 0x00001043u },
        { 2309033110u, 3913490861u, 0x00000971u },
        { 999964600u, 2906193063u, 0x00000582u },
        { 1358283690u, 2023636017u, 0x00000ABEu },
        { 1067017452u, 197874379u, 0x00005647u },
        { 1549714430u, 2988504821u, 0x0000084Cu },
        { 441415008u, 3547972399u, 0x000001FEu },
        { 436085138u, 2109003257u, 0x0000034Fu },
        { 1011131668u, 2718003667u, 0x000005F4u },
        { 217002086u, 1507040573u, 0x0000024Eu },
        { 1562142728u, 1504297655u, 0x0000109Eu },
        { 2589623418u, 1410027713u, 0x00001D63u },
        { 2798219836u, 2238208475u, 0x00001401u },
        { 2143941070u, 2176988293u, 0x00000FC2u },
        { 738310064u, 3074759487u, 0x000003D8u },
        { 113020002u, 2101005449u, 0x000000DDu },
        { 3723652196u, 83765987u, 0x0002C740u },
        { 1232775222u, 2866273485u, 0x000006E2u },
        { 1966343256u, 116124871u, 0x00010EEEu },
        { 489281866u, 1252026705u, 0x00000641u },
        { 33436556u, 4247061739u, 0x00000020u },
        { 1965093790u, 2583934485u, 0x00000C2Bu },
        { 396094976u, 4276246351u, 0x0000017Cu },
        { 1400638258u, 2312980249u, 0x000009B0u },
        { 3340724148u, 1478690803u, 0x00002426u },
        { 2599449606u, 3434668125u, 0x00000C1Cu },
        { 3713406120u, 2039511767u, 0x00001D22u },
        { 1440793114u, 1096189409u, 0x00001508u },
        { 402434268u, 513954811u, 0x00000C87u },
        { 1185991022u, 4251876261u, 0x00000477u },
        { 1177753680u, 2382526303u, 0x000007E9u },
        { 3579420162u, 2092254633u, 0x00001B60u },
        { 2284885764u, 405866755u, 0x00005A13u },
        { 2923271126u, 3089082349u, 0x00000F24u },
        { 574068984u, 946367719u, 0x000009B5u },
        { 2788966122u, 694593137u, 0x0000403Fu },
        { 2529808940u, 4223747851u, 0x00000996u },
        { 3087430462u, 4274750773u, 0x00000B8Eu },
        { 4229707424u, 2459335535u, 0x00001B85u },
        { 783434962u, 52152377u, 0x0000F05Bu },
    };
    for (const auto& c : cs)
        if (div32u_nonzero<12>(c.a, c.b) != c.r) return false;
    return true;
}
static_assert(div_u_bomb_q12());

static constexpr bool div_i_bomb_q12() {
    struct C { int32_t a, b, r; };
    constexpr C cs[] = {
        { 0, 1, 1 },
        { 0, 2, 1 },
        { 0, 3, 1 },
        { 0, -1, -1 },
        { 0, -2, -1 },
        { 0, 1, 1 },
        { 0, 2, 1 },
        { 0, 2, 1 },
        { 0, 1, 1 },
        { 0, 3, 1 },
        { 0, 4, 1 },
        { 0, 3, 1 },
        { 0, 5, 1 },
        { 0, 8, 1 },
        { 0, 7, 1 },
        { 0, 9, 1 },
        { 0, 16, 1 },
        { 0, 15, 1 },
        { 0, 17, 1 },
        { 0, 32, 1 },
        { 0, 31, 1 },
        { 0, 33, 1 },
        { 0, 64, 1 },
        { 0, 63, 1 },
        { 0, 65, 1 },
        { 0, 128, 1 },
        { 0, 127, 1 },
        { 0, 129, 1 },
        { 0, 256, 1 },
        { 0, 255, 1 },
        { 0, 257, 1 },
        { 0, 512, 1 },
        { 0, 511, 1 },
        { 0, 513, 1 },
        { 0, 1024, 1 },
        { 0, 1023, 1 },
        { 0, 1025, 1 },
        { 0, 2048, 1 },
        { 0, 2047, 1 },
        { 0, 2049, 1 },
        { 470717226, 1080767921, 1784 },
        { 1172815980, 1215686731, 3951 },
        { -1442477186, 854231157, -6917 },
        { 1819052256, 146976943, 50694 },
        { -517840622, 1880391545, -1128 },
        { -206835564, 253638483, -3341 },
        { 1954047974, -319103299, -25082 },
        { -738104440, -433594313, 6973 },
        { 145241082, 1732487745, 344 },
        { 328707516, -1767026853, -762 },
        { -1573676722, 1978476037, -3258 },
        { -186864848, 1578002623, -485 },
        { 1360112610, 508679689, 10952 },
        { 607492068, 48320611, 51495 },
        { 1837285302, -1318289843, -5708 },
        { 1492314072, 735472199, 8311 },
        { -98277174, -178511151, 2255 },
        { 495210252, 1557944939, 1302 },
        { -12223714, -551024747, 91 },
        { -1293106816, 2122581199, -2495 },
        { -210105678, 1623437465, -530 },
        { 1131836212, 329551219, 14068 },
        { -2056295546, 257090013, -32762 },
        { -660154328, -2126555049, 1272 },
        { 1526739354, -1515348127, -4127 },
        { -932010916, 212076923, -18001 },
        { -1719127826, -1490801371, 4723 },
        { -1917727792, 1943307487, -4042 },
        { 1266187650, -1501360343, -3455 },
        { 1070826116, 1143533187, 3835 },
        { -148149418, -178845331, 3393 },
        { 500317304, 1395894887, 1468 },
        { -84373910, -1083105295, 319 },
        { -530076244, -35300213, 61506 },
        { -2104968514, -693463371, 12433 },
        { -947860960, 301000943, -12899 },
        { 694813778, -1293356615, -2201 },
        { -1762540076, -2056293485, 3511 },
        { -1629241562, 1784804605, -3739 },
        { -160820024, 1623482487, -406 },
    };
    for (const auto& c : cs)
        if (div32i_nonzero<12>(c.a, c.b) != c.r) return false;
    return true;
}
static_assert(div_i_bomb_q12());

/* ============ div Q=16（N=3，容差 4 ulp） ============ */
    static_assert(div32u_nonzero<16>(0u, 1u) == 0x00000001u);
    static_assert(div32u_nonzero<16>(0u, 2u) == 0x00000001u);
    static_assert(div32u_nonzero<16>(0u, 3u) == 0x00000001u);
    static_assert(div32u_nonzero<16>(0u, 4294967295u) == 0x00000001u);
    static_assert(div32u_nonzero<16>(0u, 4294967294u) == 0x00000001u);
    static_assert(div32u_nonzero<16>(0u, 1u) == 0x00000001u);
    static_assert(div32u_nonzero<16>(0u, 2u) == 0x00000001u);
    static_assert(div32u_nonzero<16>(0u, 2u) == 0x00000001u);
    static_assert(div32u_nonzero<16>(0u, 1u) == 0x00000001u);
    static_assert(div32u_nonzero<16>(0u, 3u) == 0x00000001u);
    static_assert(div32u_nonzero<16>(0u, 4u) == 0x00000001u);
    static_assert(div32u_nonzero<16>(0u, 3u) == 0x00000001u);
    static_assert(div32u_nonzero<16>(0u, 5u) == 0x00000001u);
    static_assert(div32u_nonzero<16>(0u, 8u) == 0x00000001u);
    static_assert(div32u_nonzero<16>(0u, 7u) == 0x00000001u);
    static_assert(div32u_nonzero<16>(0u, 9u) == 0x00000001u);
    static_assert(div32u_nonzero<16>(0u, 16u) == 0x00000001u);
    static_assert(div32u_nonzero<16>(0u, 15u) == 0x00000001u);
    static_assert(div32u_nonzero<16>(0u, 17u) == 0x00000001u);
    static_assert(div32u_nonzero<16>(0u, 32u) == 0x00000001u);
    static_assert(div32u_nonzero<16>(0u, 31u) == 0x00000001u);
    static_assert(div32u_nonzero<16>(0u, 33u) == 0x00000001u);
    static_assert(div32u_nonzero<16>(0u, 64u) == 0x00000001u);
    static_assert(div32u_nonzero<16>(0u, 63u) == 0x00000001u);
    static_assert(div32u_nonzero<16>(0u, 65u) == 0x00000001u);
    static_assert(div32u_nonzero<16>(0u, 128u) == 0x00000001u);
    static_assert(div32u_nonzero<16>(0u, 127u) == 0x00000001u);
    static_assert(div32u_nonzero<16>(0u, 129u) == 0x00000001u);
    static_assert(div32u_nonzero<16>(0u, 256u) == 0x00000001u);
    static_assert(div32u_nonzero<16>(0u, 255u) == 0x00000001u);
    static_assert(div32u_nonzero<16>(0u, 257u) == 0x00000001u);
    static_assert(div32u_nonzero<16>(0u, 512u) == 0x00000001u);
    static_assert(div32u_nonzero<16>(0u, 511u) == 0x00000001u);
    static_assert(div32u_nonzero<16>(0u, 513u) == 0x00000001u);
    static_assert(div32u_nonzero<16>(0u, 1024u) == 0x00000001u);
    static_assert(div32u_nonzero<16>(0u, 1023u) == 0x00000001u);
    static_assert(div32u_nonzero<16>(0u, 1025u) == 0x00000001u);
    static_assert(div32u_nonzero<16>(0u, 2048u) == 0x00000001u);
    static_assert(div32u_nonzero<16>(0u, 2047u) == 0x00000001u);
    static_assert(div32u_nonzero<16>(0u, 2049u) == 0x00000001u);
    static_assert(div32u_nonzero<16>(0u, 4096u) == 0x00000001u);
    static_assert(div32u_nonzero<16>(0u, 4095u) == 0x00000001u);
    static_assert(div32u_nonzero<16>(0u, 4097u) == 0x00000001u);
    static_assert(div32u_nonzero<16>(0u, 8192u) == 0x00000001u);
    static_assert(div32u_nonzero<16>(0u, 8191u) == 0x00000001u);
    static_assert(div32u_nonzero<16>(65536u, 1u) == 0xFFFFFFFFu);
    static_assert(div32u_nonzero<16>(65536u, 1u) == 0xFFFFFFFFu);
    static_assert(div32u_nonzero<16>(65537u, 1u) == 0xFFFFFFFFu);
    static_assert(div32u_nonzero<16>(65538u, 1u) == 0xFFFFFFFFu);
    static_assert(div32u_nonzero<16>(65539u, 1u) == 0xFFFFFFFFu);
    static_assert(div32i_nonzero<16>(0, 1) == 1);
    static_assert(div32i_nonzero<16>(0, 2) == 1);
    static_assert(div32i_nonzero<16>(0, 3) == 1);
    static_assert(div32i_nonzero<16>(0, -1) == -1);
    static_assert(div32i_nonzero<16>(0, -2) == -1);
    static_assert(div32i_nonzero<16>(0, 1) == 1);
    static_assert(div32i_nonzero<16>(0, 2) == 1);
    static_assert(div32i_nonzero<16>(0, 2) == 1);
    static_assert(div32i_nonzero<16>(0, 1) == 1);
    static_assert(div32i_nonzero<16>(0, 3) == 1);
    static_assert(div32i_nonzero<16>(0, 4) == 1);
    static_assert(div32i_nonzero<16>(0, 3) == 1);
    static_assert(div32i_nonzero<16>(0, 5) == 1);
    static_assert(div32i_nonzero<16>(0, 8) == 1);
    static_assert(div32i_nonzero<16>(0, 7) == 1);
    static_assert(div32i_nonzero<16>(0, 9) == 1);
    static_assert(div32i_nonzero<16>(0, 16) == 1);
    static_assert(div32i_nonzero<16>(0, 15) == 1);
    static_assert(div32i_nonzero<16>(0, 17) == 1);
    static_assert(div32i_nonzero<16>(0, 32) == 1);
static constexpr bool div_u_bomb_q16() {
    struct C { uint32_t a, b, r; };
    constexpr C cs[] = {
        { 0u, 1u, 0x00000001u },
        { 0u, 2u, 0x00000001u },
        { 0u, 3u, 0x00000001u },
        { 0u, 4294967295u, 0x00000001u },
        { 0u, 4294967294u, 0x00000001u },
        { 0u, 1u, 0x00000001u },
        { 0u, 2u, 0x00000001u },
        { 0u, 2u, 0x00000001u },
        { 0u, 1u, 0x00000001u },
        { 0u, 3u, 0x00000001u },
        { 0u, 4u, 0x00000001u },
        { 0u, 3u, 0x00000001u },
        { 0u, 5u, 0x00000001u },
        { 0u, 8u, 0x00000001u },
        { 0u, 7u, 0x00000001u },
        { 0u, 9u, 0x00000001u },
        { 0u, 16u, 0x00000001u },
        { 0u, 15u, 0x00000001u },
        { 0u, 17u, 0x00000001u },
        { 0u, 32u, 0x00000001u },
        { 0u, 31u, 0x00000001u },
        { 0u, 33u, 0x00000001u },
        { 0u, 64u, 0x00000001u },
        { 0u, 63u, 0x00000001u },
        { 0u, 65u, 0x00000001u },
        { 0u, 128u, 0x00000001u },
        { 0u, 127u, 0x00000001u },
        { 0u, 129u, 0x00000001u },
        { 0u, 256u, 0x00000001u },
        { 0u, 255u, 0x00000001u },
        { 0u, 257u, 0x00000001u },
        { 0u, 512u, 0x00000001u },
        { 0u, 511u, 0x00000001u },
        { 0u, 513u, 0x00000001u },
        { 0u, 1024u, 0x00000001u },
        { 0u, 1023u, 0x00000001u },
        { 0u, 1025u, 0x00000001u },
        { 0u, 2048u, 0x00000001u },
        { 0u, 2047u, 0x00000001u },
        { 0u, 2049u, 0x00000001u },
        { 0u, 4096u, 0x00000001u },
        { 0u, 4095u, 0x00000001u },
        { 0u, 4097u, 0x00000001u },
        { 0u, 8192u, 0x00000001u },
        { 0u, 8191u, 0x00000001u },
        { 0u, 8193u, 0x00000001u },
        { 0u, 16384u, 0x00000001u },
        { 0u, 16383u, 0x00000001u },
        { 0u, 16385u, 0x00000001u },
        { 0u, 32768u, 0x00000001u },
        { 0u, 32767u, 0x00000001u },
        { 0u, 32769u, 0x00000001u },
        { 0u, 65536u, 0x00000001u },
        { 0u, 65535u, 0x00000001u },
        { 0u, 65537u, 0x00000001u },
        { 0u, 131072u, 0x00000001u },
        { 0u, 131071u, 0x00000001u },
        { 0u, 131073u, 0x00000001u },
        { 0u, 262144u, 0x00000001u },
        { 0u, 262143u, 0x00000001u },
        { 65534u, 1u, 0xFFFDFFFFu },
        { 65538u, 1u, 0xFFFFFFFFu },
        { 65533u, 1u, 0xFFFCFFFFu },
        { 65539u, 1u, 0xFFFFFFFFu },
        { 131070u, 2u, 0xFFFEFFFFu },
        { 131074u, 2u, 0xFFFFFFFFu },
        { 131069u, 2u, 0xFFFE7FFFu },
        { 131075u, 2u, 0xFFFFFFFFu },
        { 196608u, 3u, 0xFFFFFFFFu },
        { 196607u, 3u, 0xFFFFAAAAu },
        { 196609u, 3u, 0xFFFFFFFFu },
        { 196606u, 3u, 0xFFFF5555u },
        { 196610u, 3u, 0xFFFFFFFFu },
        { 196605u, 3u, 0xFFFF0000u },
        { 196611u, 3u, 0xFFFFFFFFu },
        { 262142u, 4u, 0xFFFF7FFFu },
        { 262146u, 4u, 0xFFFFFFFFu },
        { 262141u, 4u, 0xFFFF3FFFu },
        { 262147u, 4u, 0xFFFFFFFFu },
        { 327680u, 5u, 0xFFFFFFFFu },
        { 327679u, 5u, 0xFFFFCCCCu },
        { 327681u, 5u, 0xFFFFFFFFu },
        { 327678u, 5u, 0xFFFF9999u },
        { 327682u, 5u, 0xFFFFFFFFu },
        { 327677u, 5u, 0xFFFF6666u },
        { 327683u, 5u, 0xFFFFFFFFu },
        { 524286u, 8u, 0xFFFFBFFFu },
        { 524290u, 8u, 0xFFFFFFFFu },
        { 524285u, 8u, 0xFFFF9FFFu },
        { 524291u, 8u, 0xFFFFFFFFu },
        { 458752u, 7u, 0xFFFFFFFFu },
        { 458751u, 7u, 0xFFFFDB6Eu },
        { 458753u, 7u, 0xFFFFFFFFu },
        { 458750u, 7u, 0xFFFFB6DBu },
        { 458754u, 7u, 0xFFFFFFFFu },
        { 458749u, 7u, 0xFFFF9249u },
        { 458755u, 7u, 0xFFFFFFFFu },
        { 589824u, 9u, 0xFFFFFFFFu },
        { 589823u, 9u, 0xFFFFE38Fu },
        { 589825u, 9u, 0xFFFFFFFFu },
        { 589822u, 9u, 0xFFFFC71Du },
        { 589826u, 9u, 0xFFFFFFFFu },
        { 589821u, 9u, 0xFFFFAAACu },
        { 589827u, 9u, 0xFFFFFFFFu },
        { 1048574u, 16u, 0xFFFFDFFFu },
        { 1048578u, 16u, 0xFFFFFFFFu },
        { 1048573u, 16u, 0xFFFFCFFFu },
        { 1048579u, 16u, 0xFFFFFFFFu },
        { 983040u, 15u, 0xFFFFFFFFu },
        { 983039u, 15u, 0xFFFFEEEEu },
        { 983041u, 15u, 0xFFFFFFFFu },
        { 983038u, 15u, 0xFFFFDDDDu },
        { 983042u, 15u, 0xFFFFFFFFu },
        { 983037u, 15u, 0xFFFFCCCCu },
        { 983043u, 15u, 0xFFFFFFFFu },
        { 1114112u, 17u, 0xFFFFFFFFu },
        { 1114111u, 17u, 0xFFFFF0F0u },
        { 1114113u, 17u, 0xFFFFFFFFu },
        { 1114110u, 17u, 0xFFFFE1E1u },
        { 1114114u, 17u, 0xFFFFFFFFu },
        { 1114109u, 17u, 0xFFFFD2D2u },
        { 1114115u, 17u, 0xFFFFFFFFu },
        { 2097150u, 32u, 0xFFFFEFFFu },
        { 2097154u, 32u, 0xFFFFFFFFu },
        { 2097149u, 32u, 0xFFFFE7FFu },
        { 2097155u, 32u, 0xFFFFFFFFu },
        { 2031616u, 31u, 0xFFFFFFFFu },
        { 2031615u, 31u, 0xFFFFF7BEu },
        { 2031617u, 31u, 0xFFFFFFFFu },
        { 2031614u, 31u, 0xFFFFEF7Cu },
        { 2031618u, 31u, 0xFFFFFFFFu },
        { 2031613u, 31u, 0xFFFFE73Au },
        { 2031619u, 31u, 0xFFFFFFFFu },
        { 2162688u, 33u, 0xFFFFFFFFu },
        { 2162687u, 33u, 0xFFFFF83Fu },
        { 2162689u, 33u, 0xFFFFFFFFu },
        { 2162686u, 33u, 0xFFFFF07Du },
        { 2162690u, 33u, 0xFFFFFFFFu },
        { 2162685u, 33u, 0xFFFFE8BBu },
        { 2162691u, 33u, 0xFFFFFFFFu },
        { 4194302u, 64u, 0xFFFFF7FFu },
        { 4194306u, 64u, 0xFFFFFFFFu },
        { 4194301u, 64u, 0xFFFFF3FFu },
        { 4194307u, 64u, 0xFFFFFFFFu },
        { 4128768u, 63u, 0xFFFFFFFFu },
        { 4128767u, 63u, 0xFFFFFBF0u },
        { 4128769u, 63u, 0xFFFFFFFFu },
        { 4128766u, 63u, 0xFFFFF7E0u },
        { 4128770u, 63u, 0xFFFFFFFFu },
        { 4128765u, 63u, 0xFFFFF3D0u },
        { 4128771u, 63u, 0xFFFFFFFFu },
        { 4259840u, 65u, 0xFFFFFFFFu },
        { 4259839u, 65u, 0xFFFFFC10u },
        { 4259841u, 65u, 0xFFFFFFFFu },
        { 4259838u, 65u, 0xFFFFF820u },
        { 4259842u, 65u, 0xFFFFFFFFu },
        { 4259837u, 65u, 0xFFFFF430u },
        { 4259843u, 65u, 0xFFFFFFFFu },
        { 8388606u, 128u, 0xFFFFFBFFu },
        { 8388610u, 128u, 0xFFFFFFFFu },
        { 8388605u, 128u, 0xFFFFF9FFu },
        { 8388611u, 128u, 0xFFFFFFFFu },
        { 8323072u, 127u, 0xFFFFFFFFu },
        { 8323071u, 127u, 0xFFFFFDFCu },
        { 8323073u, 127u, 0xFFFFFFFFu },
        { 8323070u, 127u, 0xFFFFFBF8u },
        { 8323074u, 127u, 0xFFFFFFFFu },
        { 8323069u, 127u, 0xFFFFF9F4u },
        { 8323075u, 127u, 0xFFFFFFFFu },
        { 8454144u, 129u, 0xFFFFFFFFu },
        { 8454143u, 129u, 0xFFFFFE03u },
        { 8454145u, 129u, 0xFFFFFFFFu },
        { 8454142u, 129u, 0xFFFFFC07u },
        { 8454146u, 129u, 0xFFFFFFFFu },
        { 8454141u, 129u, 0xFFFFFA0Bu },
        { 8454147u, 129u, 0xFFFFFFFFu },
        { 16777214u, 256u, 0xFFFFFDFFu },
        { 16777218u, 256u, 0xFFFFFFFFu },
        { 16777213u, 256u, 0xFFFFFCFFu },
        { 16777219u, 256u, 0xFFFFFFFFu },
        { 16711680u, 255u, 0xFFFFFFFFu },
        { 16711679u, 255u, 0xFFFFFEFEu },
        { 16711681u, 255u, 0xFFFFFFFFu },
        { 16711678u, 255u, 0xFFFFFDFDu },
        { 16711682u, 255u, 0xFFFFFFFFu },
        { 16711677u, 255u, 0xFFFFFCFCu },
        { 16711683u, 255u, 0xFFFFFFFFu },
        { 16842752u, 257u, 0xFFFFFFFFu },
        { 16842751u, 257u, 0xFFFFFF00u },
        { 16842753u, 257u, 0xFFFFFFFFu },
        { 16842750u, 257u, 0xFFFFFE01u },
        { 16842754u, 257u, 0xFFFFFFFFu },
        { 16842749u, 257u, 0xFFFFFD02u },
        { 16842755u, 257u, 0xFFFFFFFFu },
        { 33554430u, 512u, 0xFFFFFEFFu },
        { 33554434u, 512u, 0xFFFFFFFFu },
        { 33554429u, 512u, 0xFFFFFE7Fu },
        { 33554435u, 512u, 0xFFFFFFFFu },
        { 33488896u, 511u, 0xFFFFFFFFu },
        { 33488895u, 511u, 0xFFFFFF80u },
        { 33488897u, 511u, 0xFFFFFFFFu },
        { 33488894u, 511u, 0xFFFFFF00u },
        { 33488898u, 511u, 0xFFFFFFFFu },
        { 33488893u, 511u, 0xFFFFFE80u },
        { 33488899u, 511u, 0xFFFFFFFFu },
        { 33619968u, 513u, 0xFFFFFFFFu },
        { 33619967u, 513u, 0xFFFFFF81u },
        { 33619969u, 513u, 0xFFFFFFFFu },
        { 33619966u, 513u, 0xFFFFFF01u },
        { 33619970u, 513u, 0xFFFFFFFFu },
        { 33619965u, 513u, 0xFFFFFE81u },
        { 33619971u, 513u, 0xFFFFFFFFu },
        { 67108862u, 1024u, 0xFFFFFF7Fu },
        { 67108866u, 1024u, 0xFFFFFFFFu },
        { 67108861u, 1024u, 0xFFFFFF3Fu },
        { 67108867u, 1024u, 0xFFFFFFFFu },
        { 67043328u, 1023u, 0xFFFFFFFFu },
        { 67043327u, 1023u, 0xFFFFFFC0u },
        { 67043329u, 1023u, 0xFFFFFFFFu },
        { 67043326u, 1023u, 0xFFFFFF80u },
        { 67043330u, 1023u, 0xFFFFFFFFu },
        { 67043325u, 1023u, 0xFFFFFF40u },
        { 67043331u, 1023u, 0xFFFFFFFFu },
        { 67174400u, 1025u, 0xFFFFFFFFu },
        { 67174399u, 1025u, 0xFFFFFFC1u },
        { 67174401u, 1025u, 0xFFFFFFFFu },
        { 67174398u, 1025u, 0xFFFFFF81u },
        { 67174402u, 1025u, 0xFFFFFFFFu },
        { 67174397u, 1025u, 0xFFFFFF41u },
        { 67174403u, 1025u, 0xFFFFFFFFu },
        { 134217726u, 2048u, 0xFFFFFFBFu },
        { 134217730u, 2048u, 0xFFFFFFFFu },
        { 134217725u, 2048u, 0xFFFFFF9Fu },
        { 134217731u, 2048u, 0xFFFFFFFFu },
        { 134152192u, 2047u, 0xFFFFFFFFu },
        { 134152191u, 2047u, 0xFFFFFFE0u },
        { 134152193u, 2047u, 0xFFFFFFFFu },
        { 134152190u, 2047u, 0xFFFFFFC0u },
        { 134152194u, 2047u, 0xFFFFFFFFu },
        { 134152189u, 2047u, 0xFFFFFFA0u },
        { 134152195u, 2047u, 0xFFFFFFFFu },
        { 134283264u, 2049u, 0xFFFFFFFFu },
        { 134283263u, 2049u, 0xFFFFFFDFu },
        { 134283265u, 2049u, 0xFFFFFFFFu },
        { 134283262u, 2049u, 0xFFFFFFBFu },
        { 134283266u, 2049u, 0xFFFFFFFFu },
        { 134283261u, 2049u, 0xFFFFFF9Fu },
        { 134283267u, 2049u, 0xFFFFFFFFu },
        { 268435454u, 4096u, 0xFFFFFFDFu },
        { 268435458u, 4096u, 0xFFFFFFFFu },
        { 268435453u, 4096u, 0xFFFFFFCFu },
        { 268435459u, 4096u, 0xFFFFFFFFu },
        { 268369920u, 4095u, 0xFFFFFFFFu },
        { 268369919u, 4095u, 0xFFFFFFF0u },
        { 268369921u, 4095u, 0xFFFFFFFFu },
        { 268369918u, 4095u, 0xFFFFFFE0u },
        { 268369922u, 4095u, 0xFFFFFFFFu },
        { 268369917u, 4095u, 0xFFFFFFD0u },
        { 268369923u, 4095u, 0xFFFFFFFFu },
        { 268500992u, 4097u, 0xFFFFFFFFu },
        { 268500991u, 4097u, 0xFFFFFFEFu },
        { 268500993u, 4097u, 0xFFFFFFFFu },
        { 268500990u, 4097u, 0xFFFFFFDFu },
        { 268500994u, 4097u, 0xFFFFFFFFu },
        { 268500989u, 4097u, 0xFFFFFFCFu },
        { 268500995u, 4097u, 0xFFFFFFFFu },
        { 536870910u, 8192u, 0xFFFFFFEFu },
        { 536870914u, 8192u, 0xFFFFFFFFu },
        { 536870909u, 8192u, 0xFFFFFFE7u },
        { 536870915u, 8192u, 0xFFFFFFFFu },
        { 536805376u, 8191u, 0xFFFFFFFFu },
        { 536805375u, 8191u, 0xFFFFFFF8u },
        { 536805377u, 8191u, 0xFFFFFFFFu },
        { 536805374u, 8191u, 0xFFFFFFF0u },
        { 536805378u, 8191u, 0xFFFFFFFFu },
        { 536805373u, 8191u, 0xFFFFFFE8u },
        { 536805379u, 8191u, 0xFFFFFFFFu },
        { 536936448u, 8193u, 0xFFFFFFFFu },
        { 536936447u, 8193u, 0xFFFFFFF7u },
        { 536936449u, 8193u, 0xFFFFFFFFu },
        { 536936446u, 8193u, 0xFFFFFFEFu },
        { 536936450u, 8193u, 0xFFFFFFFFu },
        { 536936445u, 8193u, 0xFFFFFFE7u },
        { 536936451u, 8193u, 0xFFFFFFFFu },
        { 1073741822u, 16384u, 0xFFFFFFF7u },
        { 1073741826u, 16384u, 0xFFFFFFFFu },
        { 1073741821u, 16384u, 0xFFFFFFF3u },
        { 1073741827u, 16384u, 0xFFFFFFFFu },
        { 1073676288u, 16383u, 0xFFFFFFFFu },
        { 1073676287u, 16383u, 0xFFFFFFFCu },
        { 1073676289u, 16383u, 0xFFFFFFFFu },
        { 1073676286u, 16383u, 0xFFFFFFF8u },
        { 1073676290u, 16383u, 0xFFFFFFFFu },
        { 1073676285u, 16383u, 0xFFFFFFF4u },
        { 1073676291u, 16383u, 0xFFFFFFFFu },
        { 1073807360u, 16385u, 0xFFFFFFFFu },
        { 1073807359u, 16385u, 0xFFFFFFFBu },
        { 1073807361u, 16385u, 0xFFFFFFFFu },
        { 1073807358u, 16385u, 0xFFFFFFF7u },
        { 1073807362u, 16385u, 0xFFFFFFFFu },
        { 1073807357u, 16385u, 0xFFFFFFF3u },
        { 1073807363u, 16385u, 0xFFFFFFFFu },
        { 2147483646u, 32768u, 0xFFFFFFFBu },
        { 2147483650u, 32768u, 0xFFFFFFFFu },
        { 2147483645u, 32768u, 0xFFFFFFF9u },
        { 2147483651u, 32768u, 0xFFFFFFFFu },
        { 2147418112u, 32767u, 0xFFFFFFFFu },
        { 2147418111u, 32767u, 0xFFFFFFFEu },
        { 2147418113u, 32767u, 0xFFFFFFFFu },
        { 2147418110u, 32767u, 0xFFFFFFFCu },
        { 2147418114u, 32767u, 0xFFFFFFFFu },
        { 2147418109u, 32767u, 0xFFFFFFFAu },
        { 2147418115u, 32767u, 0xFFFFFFFFu },
        { 2147549184u, 32769u, 0xFFFFFFFFu },
        { 2147549183u, 32769u, 0xFFFFFFFFu },
        { 2147549185u, 32769u, 0xFFFFFFFFu },
        { 2147549182u, 32769u, 0xFFFFFFFDu },
        { 2147549186u, 32769u, 0xFFFFFFFFu },
        { 2147549181u, 32769u, 0xFFFFFFFBu },
        { 2147549187u, 32769u, 0xFFFFFFFFu },
        { 4294967293u, 65536u, 0xFFFFFFFCu },
        { 4294901760u, 65535u, 0xFFFFFFFFu },
        { 4294901759u, 65535u, 0xFFFFFFFEu },
        { 4294901761u, 65535u, 0xFFFFFFFFu },
        { 4294901758u, 65535u, 0xFFFFFFFDu },
        { 4294901762u, 65535u, 0xFFFFFFFFu },
        { 4294901757u, 65535u, 0xFFFFFFFCu },
        { 4294901763u, 65535u, 0xFFFFFFFFu },
        { 2753995024u, 2053685535u, 0x0001574Cu },
        { 246076610u, 3085247849u, 0x0000146Bu },
        { 3931843524u, 221802179u, 0x0011BA10u },
        { 2764355222u, 1373504429u, 0x0002033Cu },
        { 4277270968u, 3404377767u, 0x000141A4u },
        { 1249906090u, 44252721u, 0x001C3EA6u },
        { 679001836u, 716448971u, 0x0000F29Eu },
        { 2239344126u, 2012354805u, 0x00011CE0u },
        { 1777364832u, 818656559u, 0x00022BCCu },
        { 41134994u, 4224980985u, 0x0000027Eu },
        { 1400979220u, 1779336147u, 0x0000C990u },
        { 757684838u, 1357053757u, 0x00008EEFu },
        { 1986961928u, 1508111543u, 0x00015149u },
        { 2640531066u, 3402420929u, 0x0000C6ADu },
        { 810241084u, 4267813851u, 0x0000309Au },
        { 759913422u, 3877099141u, 0x0000322Du },
        { 3245158832u, 1320127807u, 0x0002754Du },
        { 3439367778u, 3928395401u, 0x0000E022u },
        { 3802236516u, 3618356451u, 0x00010D03u },
        { 1735086646u, 1148960461u, 0x00018299u },
        { 1310768728u, 3670974151u, 0x00005B69u },
        { 1817256778u, 3292425041u, 0x00008D4Du },
        { 4022504844u, 2471417579u, 0x0001A0ABu },
        { 3551059358u, 3606960149u, 0x0000FC08u },
        { 2960254976u, 2240104783u, 0x0001524Cu },
        { 2922288434u, 1605732633u, 0x0001D1E6u },
        { 283181492u, 4237367795u, 0x0000111Cu },
        { 2537004550u, 3843113565u, 0x0000A900u },
        { 125652648u, 440118487u, 0x00004916u },
        { 2613480474u, 468781025u, 0x00059337u },
        { 3584262876u, 488416763u, 0x000756ABu },
        { 1793012590u, 304946597u, 0x0005E138u },
        { 3356725840u, 3237865823u, 0x00010966u },
        { 3810174978u, 2107246505u, 0x0001CEE2u },
        { 379891972u, 3716127491u, 0x00001A2Cu },
        { 1367031254u, 4081879533u, 0x000055BCu },
        { 1463374584u, 2801540839u, 0x000085B8u },
        { 4118841578u, 186493041u, 0x001615F5u },
        { 938683436u, 900471051u, 0x00010ADDu },
        { 2658884926u, 3010373429u, 0x0000E21Cu },
        { 1957114016u, 923430255u, 0x00021E91u },
        { 1981927122u, 959253049u, 0x000210EDu },
        { 999396436u, 3984080915u, 0x00004038u },
        { 1281569190u, 3356923261u, 0x000061BCu },
        { 1967770440u, 3793810679u, 0x000084C8u },
        { 4168882618u, 1732070657u, 0x00026829u },
        { 2750843260u, 3978178587u, 0x0000B105u },
        { 2739559182u, 3050009797u, 0x0000E5F1u },
        { 1304543984u, 2010895743u, 0x0000A614u },
        { 249629090u, 3959918793u, 0x00001024u },
        { 646753188u, 498862371u, 0x00014BE5u },
        { 794589558u, 3835192589u, 0x0000350Au },
        { 1826863000u, 251342599u, 0x000744B7u },
        { 2834710154u, 839447953u, 0x0003607Bu },
        { 775068364u, 3654544171u, 0x0000364Bu },
        { 123284702u, 2223801941u, 0x00000E31u },
        { 1714964800u, 2112037263u, 0x0000CFDFu },
        { 3258275954u, 3825376089u, 0x0000DA0Du },
        { 767227636u, 3989567027u, 0x0000313Bu },
        { 1662260550u, 2184902813u, 0x0000C2C4u },
    };
    for (const auto& c : cs)
        if (div32u_nonzero<16>(c.a, c.b) != c.r) return false;
    return true;
}
static_assert(div_u_bomb_q16());

static constexpr bool div_i_bomb_q16() {
    struct C { int32_t a, b, r; };
    constexpr C cs[] = {
        { 0, 1, 1 },
        { 0, 2, 1 },
        { 0, 3, 1 },
        { 0, -1, -1 },
        { 0, -2, -1 },
        { 0, 1, 1 },
        { 0, 2, 1 },
        { 0, 2, 1 },
        { 0, 1, 1 },
        { 0, 3, 1 },
        { 0, 4, 1 },
        { 0, 3, 1 },
        { 0, 5, 1 },
        { 0, 8, 1 },
        { 0, 7, 1 },
        { 0, 9, 1 },
        { 0, 16, 1 },
        { 0, 15, 1 },
        { 0, 17, 1 },
        { 0, 32, 1 },
        { 0, 31, 1 },
        { 0, 33, 1 },
        { 0, 64, 1 },
        { 0, 63, 1 },
        { 0, 65, 1 },
        { 0, 128, 1 },
        { 0, 127, 1 },
        { 0, 129, 1 },
        { 0, 256, 1 },
        { 0, 255, 1 },
        { 0, 257, 1 },
        { 0, 512, 1 },
        { 0, 511, 1 },
        { 0, 513, 1 },
        { 0, 1024, 1 },
        { 0, 1023, 1 },
        { 0, 1025, 1 },
        { 0, 2048, 1 },
        { 0, 2047, 1 },
        { 0, 2049, 1 },
        { -1738075274, 1071347469, -106321 },
        { 932962712, -2144300793, -28514 },
        { 351697034, 215558033, 106927 },
        { 127493324, -1592038101, -5248 },
        { 845743838, -713303979, -77704 },
        { 335000384, -1340161137, -16382 },
        { 1980682866, 1724058969, 75291 },
        { -65208076, -1442990029, 2961 },
        { 286338886, -912356707, -20568 },
        { 1483391464, 879079191, 110588 },
        { 1535553882, -781036511, -128847 },
        { 1131522588, -2012066757, -36856 },
        { -658035538, -1965380123, 21943 },
        { 241544592, -1255050337, -12613 },
        { -654330558, 246422505, -174019 },
        { 1423048772, 1711753539, 54483 },
        { 201760534, 2102092333, 6290 },
        { -477293000, -2083376857, 15014 },
        { -1720746454, 638158001, -176713 },
        { 653042540, 1643040587, 26048 },
        { -1847646594, 521127797, -232357 },
        { 339319776, 1396443055, 15925 },
        { -845173742, -783307143, 70712 },
        { -1033620588, -843121069, 80344 },
        { -1938529562, 1019936189, -124560 },
        { 637001352, -2138630345, -19520 },
        { 1789779706, -115885759, -1012161 },
        { -1538305860, -3017125, 33414066 },
        { 2138960974, 908338437, 154325 },
        { 1913159216, -345014337, -363407 },
        { -1198803230, 1094370569, -71790 },
        { -256337180, -1285171357, 13072 },
        { -960005450, 1380343117, -45580 },
        { 2145393368, 1591042375, 88370 },
        { 813618122, -1521094191, -35055 },
        { 1964945932, -115555989, -1114392 },
        { 1555076638, 610322069, 166983 },
        { 799495296, -1992500273, -26297 },
        { -1415522894, 625631129, -148279 },
        { 2062825012, -1216555917, -111124 },
    };
    for (const auto& c : cs)
        if (div32i_nonzero<16>(c.a, c.b) != c.r) return false;
    return true;
}
static_assert(div_i_bomb_q16());

/* ============ div Q=20（N=3，容差 4 ulp） ============ */
    static_assert(div32u_nonzero<20>(0u, 1u) == 0x00000001u);
    static_assert(div32u_nonzero<20>(0u, 2u) == 0x00000001u);
    static_assert(div32u_nonzero<20>(0u, 3u) == 0x00000001u);
    static_assert(div32u_nonzero<20>(0u, 4294967295u) == 0x00000001u);
    static_assert(div32u_nonzero<20>(0u, 4294967294u) == 0x00000001u);
    static_assert(div32u_nonzero<20>(0u, 1u) == 0x00000001u);
    static_assert(div32u_nonzero<20>(0u, 2u) == 0x00000001u);
    static_assert(div32u_nonzero<20>(0u, 2u) == 0x00000001u);
    static_assert(div32u_nonzero<20>(0u, 1u) == 0x00000001u);
    static_assert(div32u_nonzero<20>(0u, 3u) == 0x00000001u);
    static_assert(div32u_nonzero<20>(0u, 4u) == 0x00000001u);
    static_assert(div32u_nonzero<20>(0u, 3u) == 0x00000001u);
    static_assert(div32u_nonzero<20>(0u, 5u) == 0x00000001u);
    static_assert(div32u_nonzero<20>(0u, 8u) == 0x00000001u);
    static_assert(div32u_nonzero<20>(0u, 7u) == 0x00000001u);
    static_assert(div32u_nonzero<20>(0u, 9u) == 0x00000001u);
    static_assert(div32u_nonzero<20>(0u, 16u) == 0x00000001u);
    static_assert(div32u_nonzero<20>(0u, 15u) == 0x00000001u);
    static_assert(div32u_nonzero<20>(0u, 17u) == 0x00000001u);
    static_assert(div32u_nonzero<20>(0u, 32u) == 0x00000001u);
    static_assert(div32u_nonzero<20>(0u, 31u) == 0x00000001u);
    static_assert(div32u_nonzero<20>(0u, 33u) == 0x00000001u);
    static_assert(div32u_nonzero<20>(0u, 64u) == 0x00000001u);
    static_assert(div32u_nonzero<20>(0u, 63u) == 0x00000001u);
    static_assert(div32u_nonzero<20>(0u, 65u) == 0x00000001u);
    static_assert(div32u_nonzero<20>(0u, 128u) == 0x00000001u);
    static_assert(div32u_nonzero<20>(0u, 127u) == 0x00000001u);
    static_assert(div32u_nonzero<20>(0u, 129u) == 0x00000001u);
    static_assert(div32u_nonzero<20>(0u, 256u) == 0x00000001u);
    static_assert(div32u_nonzero<20>(0u, 255u) == 0x00000001u);
    static_assert(div32u_nonzero<20>(0u, 257u) == 0x00000001u);
    static_assert(div32u_nonzero<20>(0u, 512u) == 0x00000001u);
    static_assert(div32u_nonzero<20>(0u, 511u) == 0x00000001u);
    static_assert(div32u_nonzero<20>(0u, 513u) == 0x00000001u);
    static_assert(div32u_nonzero<20>(0u, 1024u) == 0x00000001u);
    static_assert(div32u_nonzero<20>(0u, 1023u) == 0x00000001u);
    static_assert(div32u_nonzero<20>(0u, 1025u) == 0x00000001u);
    static_assert(div32u_nonzero<20>(0u, 2048u) == 0x00000001u);
    static_assert(div32u_nonzero<20>(0u, 2047u) == 0x00000001u);
    static_assert(div32u_nonzero<20>(0u, 2049u) == 0x00000001u);
    static_assert(div32u_nonzero<20>(0u, 4096u) == 0x00000001u);
    static_assert(div32u_nonzero<20>(0u, 4095u) == 0x00000001u);
    static_assert(div32u_nonzero<20>(0u, 4097u) == 0x00000001u);
    static_assert(div32u_nonzero<20>(0u, 8192u) == 0x00000001u);
    static_assert(div32u_nonzero<20>(0u, 8191u) == 0x00000001u);
    static_assert(div32u_nonzero<20>(4096u, 1u) == 0xFFFFFFFFu);
    static_assert(div32u_nonzero<20>(4096u, 1u) == 0xFFFFFFFFu);
    static_assert(div32u_nonzero<20>(4097u, 1u) == 0xFFFFFFFFu);
    static_assert(div32u_nonzero<20>(4098u, 1u) == 0xFFFFFFFFu);
    static_assert(div32u_nonzero<20>(4099u, 1u) == 0xFFFFFFFFu);
    static_assert(div32i_nonzero<20>(0, 1) == 1);
    static_assert(div32i_nonzero<20>(0, 2) == 1);
    static_assert(div32i_nonzero<20>(0, 3) == 1);
    static_assert(div32i_nonzero<20>(0, -1) == -1);
    static_assert(div32i_nonzero<20>(0, -2) == -1);
    static_assert(div32i_nonzero<20>(0, 1) == 1);
    static_assert(div32i_nonzero<20>(0, 2) == 1);
    static_assert(div32i_nonzero<20>(0, 2) == 1);
    static_assert(div32i_nonzero<20>(0, 1) == 1);
    static_assert(div32i_nonzero<20>(0, 3) == 1);
    static_assert(div32i_nonzero<20>(0, 4) == 1);
    static_assert(div32i_nonzero<20>(0, 3) == 1);
    static_assert(div32i_nonzero<20>(0, 5) == 1);
    static_assert(div32i_nonzero<20>(0, 8) == 1);
    static_assert(div32i_nonzero<20>(0, 7) == 1);
    static_assert(div32i_nonzero<20>(0, 9) == 1);
    static_assert(div32i_nonzero<20>(0, 16) == 1);
    static_assert(div32i_nonzero<20>(0, 15) == 1);
    static_assert(div32i_nonzero<20>(0, 17) == 1);
    static_assert(div32i_nonzero<20>(0, 32) == 1);
static constexpr bool div_u_bomb_q20() {
    struct C { uint32_t a, b, r; };
    constexpr C cs[] = {
        { 0u, 1u, 0x00000001u },
        { 0u, 2u, 0x00000001u },
        { 0u, 3u, 0x00000001u },
        { 0u, 4294967295u, 0x00000001u },
        { 0u, 4294967294u, 0x00000001u },
        { 0u, 1u, 0x00000001u },
        { 0u, 2u, 0x00000001u },
        { 0u, 2u, 0x00000001u },
        { 0u, 1u, 0x00000001u },
        { 0u, 3u, 0x00000001u },
        { 0u, 4u, 0x00000001u },
        { 0u, 3u, 0x00000001u },
        { 0u, 5u, 0x00000001u },
        { 0u, 8u, 0x00000001u },
        { 0u, 7u, 0x00000001u },
        { 0u, 9u, 0x00000001u },
        { 0u, 16u, 0x00000001u },
        { 0u, 15u, 0x00000001u },
        { 0u, 17u, 0x00000001u },
        { 0u, 32u, 0x00000001u },
        { 0u, 31u, 0x00000001u },
        { 0u, 33u, 0x00000001u },
        { 0u, 64u, 0x00000001u },
        { 0u, 63u, 0x00000001u },
        { 0u, 65u, 0x00000001u },
        { 0u, 128u, 0x00000001u },
        { 0u, 127u, 0x00000001u },
        { 0u, 129u, 0x00000001u },
        { 0u, 256u, 0x00000001u },
        { 0u, 255u, 0x00000001u },
        { 0u, 257u, 0x00000001u },
        { 0u, 512u, 0x00000001u },
        { 0u, 511u, 0x00000001u },
        { 0u, 513u, 0x00000001u },
        { 0u, 1024u, 0x00000001u },
        { 0u, 1023u, 0x00000001u },
        { 0u, 1025u, 0x00000001u },
        { 0u, 2048u, 0x00000001u },
        { 0u, 2047u, 0x00000001u },
        { 0u, 2049u, 0x00000001u },
        { 0u, 4096u, 0x00000001u },
        { 0u, 4095u, 0x00000001u },
        { 0u, 4097u, 0x00000001u },
        { 0u, 8192u, 0x00000001u },
        { 0u, 8191u, 0x00000001u },
        { 0u, 8193u, 0x00000001u },
        { 0u, 16384u, 0x00000001u },
        { 0u, 16383u, 0x00000001u },
        { 0u, 16385u, 0x00000001u },
        { 0u, 32768u, 0x00000001u },
        { 0u, 32767u, 0x00000001u },
        { 0u, 32769u, 0x00000001u },
        { 0u, 65536u, 0x00000001u },
        { 0u, 65535u, 0x00000001u },
        { 0u, 65537u, 0x00000001u },
        { 0u, 131072u, 0x00000001u },
        { 0u, 131071u, 0x00000001u },
        { 0u, 131073u, 0x00000001u },
        { 0u, 262144u, 0x00000001u },
        { 0u, 262143u, 0x00000001u },
        { 4094u, 1u, 0xFFDFFFFFu },
        { 4098u, 1u, 0xFFFFFFFFu },
        { 4093u, 1u, 0xFFCFFFFFu },
        { 4099u, 1u, 0xFFFFFFFFu },
        { 8190u, 2u, 0xFFEFFFFFu },
        { 8194u, 2u, 0xFFFFFFFFu },
        { 8189u, 2u, 0xFFE7FFFFu },
        { 8195u, 2u, 0xFFFFFFFFu },
        { 12288u, 3u, 0xFFFFFFFFu },
        { 12287u, 3u, 0xFFFAAAAAu },
        { 12289u, 3u, 0xFFFFFFFFu },
        { 12286u, 3u, 0xFFF55555u },
        { 12290u, 3u, 0xFFFFFFFFu },
        { 12285u, 3u, 0xFFF00000u },
        { 12291u, 3u, 0xFFFFFFFFu },
        { 16382u, 4u, 0xFFF7FFFFu },
        { 16386u, 4u, 0xFFFFFFFFu },
        { 16381u, 4u, 0xFFF3FFFFu },
        { 16387u, 4u, 0xFFFFFFFFu },
        { 20480u, 5u, 0xFFFFFFFFu },
        { 20479u, 5u, 0xFFFCCCCCu },
        { 20481u, 5u, 0xFFFFFFFFu },
        { 20478u, 5u, 0xFFF99999u },
        { 20482u, 5u, 0xFFFFFFFFu },
        { 20477u, 5u, 0xFFF66666u },
        { 20483u, 5u, 0xFFFFFFFFu },
        { 32766u, 8u, 0xFFFBFFFFu },
        { 32770u, 8u, 0xFFFFFFFFu },
        { 32765u, 8u, 0xFFF9FFFFu },
        { 32771u, 8u, 0xFFFFFFFFu },
        { 28672u, 7u, 0xFFFFFFFFu },
        { 28671u, 7u, 0xFFFDB6DBu },
        { 28673u, 7u, 0xFFFFFFFFu },
        { 28670u, 7u, 0xFFFB6DB7u },
        { 28674u, 7u, 0xFFFFFFFFu },
        { 28669u, 7u, 0xFFF92492u },
        { 28675u, 7u, 0xFFFFFFFFu },
        { 36864u, 9u, 0xFFFFFFFFu },
        { 36863u, 9u, 0xFFFE38E5u },
        { 36865u, 9u, 0xFFFFFFFFu },
        { 36862u, 9u, 0xFFFC71C8u },
        { 36866u, 9u, 0xFFFFFFFFu },
        { 36861u, 9u, 0xFFFAAAACu },
        { 36867u, 9u, 0xFFFFFFFFu },
        { 65534u, 16u, 0xFFFDFFFFu },
        { 65538u, 16u, 0xFFFFFFFFu },
        { 65533u, 16u, 0xFFFCFFFFu },
        { 65539u, 16u, 0xFFFFFFFFu },
        { 61440u, 15u, 0xFFFFFFFFu },
        { 61439u, 15u, 0xFFFEEEEEu },
        { 61441u, 15u, 0xFFFFFFFFu },
        { 61438u, 15u, 0xFFFDDDDDu },
        { 61442u, 15u, 0xFFFFFFFFu },
        { 61437u, 15u, 0xFFFCCCCCu },
        { 61443u, 15u, 0xFFFFFFFFu },
        { 69632u, 17u, 0xFFFFFFFFu },
        { 69631u, 17u, 0xFFFF0F0Fu },
        { 69633u, 17u, 0xFFFFFFFFu },
        { 69630u, 17u, 0xFFFE1E1Eu },
        { 69634u, 17u, 0xFFFFFFFFu },
        { 69629u, 17u, 0xFFFD2D2Du },
        { 69635u, 17u, 0xFFFFFFFFu },
        { 131070u, 32u, 0xFFFEFFFFu },
        { 131074u, 32u, 0xFFFFFFFFu },
        { 131069u, 32u, 0xFFFE7FFFu },
        { 131075u, 32u, 0xFFFFFFFFu },
        { 126976u, 31u, 0xFFFFFFFFu },
        { 126975u, 31u, 0xFFFF7BDFu },
        { 126977u, 31u, 0xFFFFFFFFu },
        { 126974u, 31u, 0xFFFEF7BEu },
        { 126978u, 31u, 0xFFFFFFFFu },
        { 126973u, 31u, 0xFFFE739Du },
        { 126979u, 31u, 0xFFFFFFFFu },
        { 135168u, 33u, 0xFFFFFFFFu },
        { 135167u, 33u, 0xFFFF83E2u },
        { 135169u, 33u, 0xFFFFFFFFu },
        { 135166u, 33u, 0xFFFF07C3u },
        { 135170u, 33u, 0xFFFFFFFFu },
        { 135165u, 33u, 0xFFFE8BA4u },
        { 135171u, 33u, 0xFFFFFFFFu },
        { 262142u, 64u, 0xFFFF7FFFu },
        { 262146u, 64u, 0xFFFFFFFFu },
        { 262141u, 64u, 0xFFFF3FFFu },
        { 262147u, 64u, 0xFFFFFFFFu },
        { 258048u, 63u, 0xFFFFFFFFu },
        { 258047u, 63u, 0xFFFFBEFCu },
        { 258049u, 63u, 0xFFFFFFFFu },
        { 258046u, 63u, 0xFFFF7DF8u },
        { 258050u, 63u, 0xFFFFFFFFu },
        { 258045u, 63u, 0xFFFF3CF4u },
        { 258051u, 63u, 0xFFFFFFFFu },
        { 266240u, 65u, 0xFFFFFFFFu },
        { 266239u, 65u, 0xFFFFC0FCu },
        { 266241u, 65u, 0xFFFFFFFFu },
        { 266238u, 65u, 0xFFFF81F9u },
        { 266242u, 65u, 0xFFFFFFFFu },
        { 266237u, 65u, 0xFFFF42F5u },
        { 266243u, 65u, 0xFFFFFFFFu },
        { 524286u, 128u, 0xFFFFBFFFu },
        { 524290u, 128u, 0xFFFFFFFFu },
        { 524285u, 128u, 0xFFFF9FFFu },
        { 524291u, 128u, 0xFFFFFFFFu },
        { 520192u, 127u, 0xFFFFFFFFu },
        { 520191u, 127u, 0xFFFFDFC0u },
        { 520193u, 127u, 0xFFFFFFFFu },
        { 520190u, 127u, 0xFFFFBF7Fu },
        { 520194u, 127u, 0xFFFFFFFFu },
        { 520189u, 127u, 0xFFFF9F3Fu },
        { 520195u, 127u, 0xFFFFFFFFu },
        { 528384u, 129u, 0xFFFFFFFFu },
        { 528383u, 129u, 0xFFFFE03Eu },
        { 528385u, 129u, 0xFFFFFFFFu },
        { 528382u, 129u, 0xFFFFC07Eu },
        { 528386u, 129u, 0xFFFFFFFFu },
        { 528381u, 129u, 0xFFFFA0BDu },
        { 528387u, 129u, 0xFFFFFFFFu },
        { 1048574u, 256u, 0xFFFFDFFFu },
        { 1048578u, 256u, 0xFFFFFFFFu },
        { 1048573u, 256u, 0xFFFFCFFFu },
        { 1048579u, 256u, 0xFFFFFFFFu },
        { 1044480u, 255u, 0xFFFFFFFFu },
        { 1044479u, 255u, 0xFFFFEFEFu },
        { 1044481u, 255u, 0xFFFFFFFFu },
        { 1044478u, 255u, 0xFFFFDFDFu },
        { 1044482u, 255u, 0xFFFFFFFFu },
        { 1044477u, 255u, 0xFFFFCFCFu },
        { 1044483u, 255u, 0xFFFFFFFFu },
        { 1052672u, 257u, 0xFFFFFFFFu },
        { 1052671u, 257u, 0xFFFFF00Fu },
        { 1052673u, 257u, 0xFFFFFFFFu },
        { 1052670u, 257u, 0xFFFFE01Fu },
        { 1052674u, 257u, 0xFFFFFFFFu },
        { 1052669u, 257u, 0xFFFFD02Fu },
        { 1052675u, 257u, 0xFFFFFFFFu },
        { 2097150u, 512u, 0xFFFFEFFFu },
        { 2097154u, 512u, 0xFFFFFFFFu },
        { 2097149u, 512u, 0xFFFFE7FFu },
        { 2097155u, 512u, 0xFFFFFFFFu },
        { 2093056u, 511u, 0xFFFFFFFFu },
        { 2093055u, 511u, 0xFFFFF7FCu },
        { 2093057u, 511u, 0xFFFFFFFFu },
        { 2093054u, 511u, 0xFFFFEFF8u },
        { 2093058u, 511u, 0xFFFFFFFFu },
        { 2093053u, 511u, 0xFFFFE7F4u },
        { 2093059u, 511u, 0xFFFFFFFFu },
        { 2101248u, 513u, 0xFFFFFFFFu },
        { 2101247u, 513u, 0xFFFFF804u },
        { 2101249u, 513u, 0xFFFFFFFFu },
        { 2101246u, 513u, 0xFFFFF008u },
        { 2101250u, 513u, 0xFFFFFFFFu },
        { 2101245u, 513u, 0xFFFFE80Cu },
        { 2101251u, 513u, 0xFFFFFFFFu },
        { 4194302u, 1024u, 0xFFFFF7FFu },
        { 4194306u, 1024u, 0xFFFFFFFFu },
        { 4194301u, 1024u, 0xFFFFF3FFu },
        { 4194307u, 1024u, 0xFFFFFFFFu },
        { 4190208u, 1023u, 0xFFFFFFFFu },
        { 4190207u, 1023u, 0xFFFFFBFFu },
        { 4190209u, 1023u, 0xFFFFFFFFu },
        { 4190206u, 1023u, 0xFFFFF7FEu },
        { 4190210u, 1023u, 0xFFFFFFFFu },
        { 4190205u, 1023u, 0xFFFFF3FDu },
        { 4190211u, 1023u, 0xFFFFFFFFu },
        { 4198400u, 1025u, 0xFFFFFFFFu },
        { 4198399u, 1025u, 0xFFFFFC01u },
        { 4198401u, 1025u, 0xFFFFFFFFu },
        { 4198398u, 1025u, 0xFFFFF802u },
        { 4198402u, 1025u, 0xFFFFFFFFu },
        { 4198397u, 1025u, 0xFFFFF403u },
        { 4198403u, 1025u, 0xFFFFFFFFu },
        { 8388606u, 2048u, 0xFFFFFBFFu },
        { 8388610u, 2048u, 0xFFFFFFFFu },
        { 8388605u, 2048u, 0xFFFFF9FFu },
        { 8388611u, 2048u, 0xFFFFFFFFu },
        { 8384512u, 2047u, 0xFFFFFFFFu },
        { 8384511u, 2047u, 0xFFFFFE00u },
        { 8384513u, 2047u, 0xFFFFFFFFu },
        { 8384510u, 2047u, 0xFFFFFBFFu },
        { 8384514u, 2047u, 0xFFFFFFFFu },
        { 8384509u, 2047u, 0xFFFFF9FFu },
        { 8384515u, 2047u, 0xFFFFFFFFu },
        { 8392704u, 2049u, 0xFFFFFFFFu },
        { 8392703u, 2049u, 0xFFFFFDFFu },
        { 8392705u, 2049u, 0xFFFFFFFFu },
        { 8392702u, 2049u, 0xFFFFFBFFu },
        { 8392706u, 2049u, 0xFFFFFFFFu },
        { 8392701u, 2049u, 0xFFFFFA00u },
        { 8392707u, 2049u, 0xFFFFFFFFu },
        { 16777214u, 4096u, 0xFFFFFDFFu },
        { 16777218u, 4096u, 0xFFFFFFFFu },
        { 16777213u, 4096u, 0xFFFFFCFFu },
        { 16777219u, 4096u, 0xFFFFFFFFu },
        { 16773120u, 4095u, 0xFFFFFFFFu },
        { 16773119u, 4095u, 0xFFFFFF00u },
        { 16773121u, 4095u, 0xFFFFFFFFu },
        { 16773118u, 4095u, 0xFFFFFE00u },
        { 16773122u, 4095u, 0xFFFFFFFFu },
        { 16773117u, 4095u, 0xFFFFFD00u },
        { 16773123u, 4095u, 0xFFFFFFFFu },
        { 16781312u, 4097u, 0xFFFFFFFFu },
        { 16781311u, 4097u, 0xFFFFFEFFu },
        { 16781313u, 4097u, 0xFFFFFFFFu },
        { 16781310u, 4097u, 0xFFFFFDFFu },
        { 16781314u, 4097u, 0xFFFFFFFFu },
        { 16781309u, 4097u, 0xFFFFFCFFu },
        { 16781315u, 4097u, 0xFFFFFFFFu },
        { 33554430u, 8192u, 0xFFFFFEFFu },
        { 33554434u, 8192u, 0xFFFFFFFFu },
        { 33554429u, 8192u, 0xFFFFFE7Fu },
        { 33554435u, 8192u, 0xFFFFFFFFu },
        { 33550336u, 8191u, 0xFFFFFFFFu },
        { 33550335u, 8191u, 0xFFFFFF80u },
        { 33550337u, 8191u, 0xFFFFFFFFu },
        { 33550334u, 8191u, 0xFFFFFF00u },
        { 33550338u, 8191u, 0xFFFFFFFFu },
        { 33550333u, 8191u, 0xFFFFFE80u },
        { 33550339u, 8191u, 0xFFFFFFFFu },
        { 33558528u, 8193u, 0xFFFFFFFFu },
        { 33558527u, 8193u, 0xFFFFFF7Fu },
        { 33558529u, 8193u, 0xFFFFFFFFu },
        { 33558526u, 8193u, 0xFFFFFEFFu },
        { 33558530u, 8193u, 0xFFFFFFFFu },
        { 33558525u, 8193u, 0xFFFFFE7Fu },
        { 33558531u, 8193u, 0xFFFFFFFFu },
        { 67108862u, 16384u, 0xFFFFFF7Fu },
        { 67108866u, 16384u, 0xFFFFFFFFu },
        { 67108861u, 16384u, 0xFFFFFF3Fu },
        { 67108867u, 16384u, 0xFFFFFFFFu },
        { 67104768u, 16383u, 0xFFFFFFFFu },
        { 67104767u, 16383u, 0xFFFFFFC0u },
        { 67104769u, 16383u, 0xFFFFFFFFu },
        { 67104766u, 16383u, 0xFFFFFF80u },
        { 67104770u, 16383u, 0xFFFFFFFFu },
        { 67104765u, 16383u, 0xFFFFFF40u },
        { 67104771u, 16383u, 0xFFFFFFFFu },
        { 67112960u, 16385u, 0xFFFFFFFFu },
        { 67112959u, 16385u, 0xFFFFFFBFu },
        { 67112961u, 16385u, 0xFFFFFFFFu },
        { 67112958u, 16385u, 0xFFFFFF7Fu },
        { 67112962u, 16385u, 0xFFFFFFFFu },
        { 67112957u, 16385u, 0xFFFFFF3Fu },
        { 67112963u, 16385u, 0xFFFFFFFFu },
        { 134217726u, 32768u, 0xFFFFFFBFu },
        { 134217730u, 32768u, 0xFFFFFFFFu },
        { 134217725u, 32768u, 0xFFFFFF9Fu },
        { 134217731u, 32768u, 0xFFFFFFFFu },
        { 134213632u, 32767u, 0xFFFFFFFFu },
        { 134213631u, 32767u, 0xFFFFFFE0u },
        { 134213633u, 32767u, 0xFFFFFFFFu },
        { 134213630u, 32767u, 0xFFFFFFC0u },
        { 134213634u, 32767u, 0xFFFFFFFFu },
        { 134213629u, 32767u, 0xFFFFFFA0u },
        { 134213635u, 32767u, 0xFFFFFFFFu },
        { 134221824u, 32769u, 0xFFFFFFFFu },
        { 134221823u, 32769u, 0xFFFFFFE1u },
        { 134221825u, 32769u, 0xFFFFFFFFu },
        { 134221822u, 32769u, 0xFFFFFFC1u },
        { 134221826u, 32769u, 0xFFFFFFFFu },
        { 134221821u, 32769u, 0xFFFFFFA1u },
        { 134221827u, 32769u, 0xFFFFFFFFu },
        { 268435454u, 65536u, 0xFFFFFFDFu },
        { 268435458u, 65536u, 0xFFFFFFFFu },
        { 268435453u, 65536u, 0xFFFFFFCFu },
        { 268435459u, 65536u, 0xFFFFFFFFu },
        { 268431360u, 65535u, 0xFFFFFFFFu },
        { 268431359u, 65535u, 0xFFFFFFEFu },
        { 268431361u, 65535u, 0xFFFFFFFFu },
        { 268431358u, 65535u, 0xFFFFFFDFu },
        { 268431362u, 65535u, 0xFFFFFFFFu },
        { 268431357u, 65535u, 0xFFFFFFCFu },
        { 268431363u, 65535u, 0xFFFFFFFFu },
        { 268439552u, 65537u, 0xFFFFFFFFu },
        { 268439551u, 65537u, 0xFFFFFFF0u },
        { 268439553u, 65537u, 0xFFFFFFFFu },
        { 268439550u, 65537u, 0xFFFFFFE0u },
        { 268439554u, 65537u, 0xFFFFFFFFu },
        { 268439549u, 65537u, 0xFFFFFFD0u },
        { 268439555u, 65537u, 0xFFFFFFFFu },
        { 536870910u, 131072u, 0xFFFFFFEFu },
        { 536870914u, 131072u, 0xFFFFFFFFu },
        { 536870909u, 131072u, 0xFFFFFFE7u },
        { 536870915u, 131072u, 0xFFFFFFFFu },
        { 536866816u, 131071u, 0xFFFFFFFFu },
        { 536866815u, 131071u, 0xFFFFFFF8u },
        { 536866817u, 131071u, 0xFFFFFFFFu },
        { 536866814u, 131071u, 0xFFFFFFF0u },
        { 536866818u, 131071u, 0xFFFFFFFFu },
        { 536866813u, 131071u, 0xFFFFFFE8u },
        { 536866819u, 131071u, 0xFFFFFFFFu },
        { 536875008u, 131073u, 0xFFFFFFFFu },
        { 536875007u, 131073u, 0xFFFFFFF8u },
        { 536875009u, 131073u, 0xFFFFFFFFu },
        { 536875006u, 131073u, 0xFFFFFFF0u },
        { 536875010u, 131073u, 0xFFFFFFFFu },
        { 536875005u, 131073u, 0xFFFFFFE8u },
        { 536875011u, 131073u, 0xFFFFFFFFu },
        { 1073741822u, 262144u, 0xFFFFFFF7u },
        { 1073741826u, 262144u, 0xFFFFFFFFu },
        { 1073741821u, 262144u, 0xFFFFFFF3u },
        { 1073741827u, 262144u, 0xFFFFFFFFu },
        { 1073737728u, 262143u, 0xFFFFFFFFu },
        { 1073737727u, 262143u, 0xFFFFFFFCu },
        { 1073737729u, 262143u, 0xFFFFFFFFu },
        { 1073737726u, 262143u, 0xFFFFFFF8u },
        { 1073737730u, 262143u, 0xFFFFFFFFu },
        { 1073737725u, 262143u, 0xFFFFFFF4u },
        { 1073737731u, 262143u, 0xFFFFFFFFu },
        { 1073745920u, 262145u, 0xFFFFFFFFu },
        { 1073745919u, 262145u, 0xFFFFFFFCu },
        { 1073745921u, 262145u, 0xFFFFFFFFu },
        { 1073745918u, 262145u, 0xFFFFFFF8u },
        { 1073745922u, 262145u, 0xFFFFFFFFu },
        { 1073745917u, 262145u, 0xFFFFFFF4u },
        { 1073745923u, 262145u, 0xFFFFFFFFu },
        { 2147483646u, 524288u, 0xFFFFFFFBu },
        { 2147483650u, 524288u, 0xFFFFFFFFu },
        { 2147483645u, 524288u, 0xFFFFFFF9u },
        { 2147483651u, 524288u, 0xFFFFFFFFu },
        { 2147479552u, 524287u, 0xFFFFFFFFu },
        { 2147479551u, 524287u, 0xFFFFFFFEu },
        { 2147479553u, 524287u, 0xFFFFFFFFu },
        { 2147479550u, 524287u, 0xFFFFFFFCu },
        { 2147479554u, 524287u, 0xFFFFFFFFu },
        { 2147479549u, 524287u, 0xFFFFFFFAu },
        { 2147479555u, 524287u, 0xFFFFFFFFu },
        { 2147487744u, 524289u, 0xFFFFFFFFu },
        { 2147487743u, 524289u, 0xFFFFFFFEu },
        { 2147487745u, 524289u, 0xFFFFFFFFu },
        { 2147487742u, 524289u, 0xFFFFFFFCu },
        { 2147487746u, 524289u, 0xFFFFFFFFu },
        { 2147487741u, 524289u, 0xFFFFFFFAu },
        { 2147487747u, 524289u, 0xFFFFFFFFu },
        { 4294967293u, 1048576u, 0xFFFFFFFCu },
        { 4294963200u, 1048575u, 0xFFFFFFFFu },
        { 4294963199u, 1048575u, 0xFFFFFFFFu },
        { 4294963201u, 1048575u, 0xFFFFFFFFu },
        { 4294963198u, 1048575u, 0xFFFFFFFEu },
        { 4294963202u, 1048575u, 0xFFFFFFFFu },
        { 4294963197u, 1048575u, 0xFFFFFFFDu },
        { 4294963203u, 1048575u, 0xFFFFFFFFu },
        { 1620334580u, 706806579u, 0x0024ADF7u },
        { 3229244998u, 678219165u, 0x004C2E87u },
        { 1424591080u, 1315416599u, 0x001153F4u },
        { 6606938u, 148817697u, 0x0000B5D9u },
        { 3180257564u, 2155738939u, 0x00179AA2u },
        { 1955150766u, 3966259429u, 0x0007E31Bu },
        { 1462260880u, 1128386207u, 0x0014BBF4u },
        { 3859067970u, 1041362665u, 0x003B4AE7u },
        { 4289795908u, 2124895299u, 0x00204D1Eu },
        { 748523030u, 862217517u, 0x000DE3E4u },
        { 225418552u, 3567053863u, 0x000102D8u },
        { 920083754u, 602716081u, 0x00186CCDu },
        { 757701228u, 2083469899u, 0x0005D19Bu },
        { 1799812478u, 1358965365u, 0x001530BDu },
        { 3147301600u, 2263687855u, 0x00163ED8u },
        { 1999006482u, 2713731449u, 0x000BC939u },
        { 3457878676u, 3029059923u, 0x001243DDu },
        { 3727233510u, 392085693u, 0x00981946u },
        { 1588471176u, 952799799u, 0x001AACB2u },
        { 3750723066u, 4255231041u, 0x000E1A5Fu },
        { 1327237052u, 395780443u, 0x0035A7CEu },
        { 2222687054u, 463947781u, 0x004CA72Cu },
        { 930260272u, 4218510015u, 0x0003873Fu },
        { 3951310306u, 1760172041u, 0x0023EAE1u },
        { 867643876u, 2853134947u, 0x0004DD9Au },
        { 629795254u, 176480333u, 0x00391929u },
        { 618275288u, 2067897415u, 0x0004C8A7u },
        { 935998154u, 2629215441u, 0x0005B22Cu },
        { 418064652u, 1981197419u, 0x00036053u },
        { 389276958u, 212248981u, 0x001D584Eu },
        { 3465362304u, 4164908751u, 0x000D5007u },
        { 2969244850u, 2254992025u, 0x00151161u },
        { 2276101428u, 196288371u, 0x00B987FFu },
        { 1416435078u, 994034653u, 0x0016CC89u },
        { 2674430504u, 3465742935u, 0x000C58C9u },
        { 302283674u, 69509473u, 0x004594BDu },
        { 2539388508u, 2437864315u, 0x0010AA93u },
        { 3820821230u, 612847397u, 0x0063C0ACu },
        { 2415707600u, 2399696607u, 0x00101B54u },
        { 2997356418u, 2975093033u, 0x00101EA7u },
        { 1616518276u, 1681391747u, 0x000F61F7u },
        { 2378143062u, 1614310253u, 0x00179214u },
        { 3238950520u, 2811223143u, 0x00126F35u },
        { 2784712810u, 3273957873u, 0x000D9BEAu },
        { 1047758764u, 1226878603u, 0x000DA9FFu },
        { 3819185342u, 873609397u, 0x0045F29Du },
        { 3860218912u, 2612878063u, 0x0017A35Bu },
        { 686296658u, 4110857145u, 0x0002ABD1u },
        { 3815432148u, 748619155u, 0x00518BC8u },
        { 2511235366u, 1213716221u, 0x00211AD1u },
        { 2143342280u, 3444118135u, 0x0009F505u },
        { 1621870906u, 2234492545u, 0x000B9D05u },
        { 964084988u, 1940727195u, 0x0007F2C0u },
        { 431358606u, 1817208389u, 0x0003CC49u },
        { 3866015344u, 3566150399u, 0x0011586Bu },
        { 1767385378u, 1092131401u, 0x0019E484u },
        { 365025060u, 3693686435u, 0x000194C9u },
        { 2712047862u, 1791428237u, 0x001838F2u },
        { 615815960u, 1762634887u, 0x00059708u },
        { 3025325578u, 2717822737u, 0x0011CF6Fu },
    };
    for (const auto& c : cs)
        if (div32u_nonzero<20>(c.a, c.b) != c.r) return false;
    return true;
}
static_assert(div_u_bomb_q20());

static constexpr bool div_i_bomb_q20() {
    struct C { int32_t a, b, r; };
    constexpr C cs[] = {
        { 0, 1, 1 },
        { 0, 2, 1 },
        { 0, 3, 1 },
        { 0, -1, -1 },
        { 0, -2, -1 },
        { 0, 1, 1 },
        { 0, 2, 1 },
        { 0, 2, 1 },
        { 0, 1, 1 },
        { 0, 3, 1 },
        { 0, 4, 1 },
        { 0, 3, 1 },
        { 0, 5, 1 },
        { 0, 8, 1 },
        { 0, 7, 1 },
        { 0, 9, 1 },
        { 0, 16, 1 },
        { 0, 15, 1 },
        { 0, 17, 1 },
        { 0, 32, 1 },
        { 0, 31, 1 },
        { 0, 33, 1 },
        { 0, 64, 1 },
        { 0, 63, 1 },
        { 0, 65, 1 },
        { 0, 128, 1 },
        { 0, 127, 1 },
        { 0, 129, 1 },
        { 0, 256, 1 },
        { 0, 255, 1 },
        { 0, 257, 1 },
        { 0, 512, 1 },
        { 0, 511, 1 },
        { 0, 513, 1 },
        { 0, 1024, 1 },
        { 0, 1023, 1 },
        { 0, 1025, 1 },
        { 0, 2048, 1 },
        { 0, 2047, 1 },
        { 0, 2049, 1 },
        { -1513522846, -854362743, 1857576 },
        { -1075895964, -2107311133, 535355 },
        { -79928010, 128521677, -652113 },
        { -1102968488, -1143091769, 1011770 },
        { -548575670, 517157457, -1112279 },
        { 2107803788, -1204619797, -1834764 },
        { -2044505954, -460255467, 4657891 },
        { 513512192, 363681871, 1480571 },
        { -1616234446, 122564633, -13827355 },
        { 1955552436, -128182029, -15997136 },
        { -110661370, -1339664035, 86616 },
        { -1818535512, 167287767, -11398757 },
        { -1785884902, 2104069857, -890007 },
        { 1439448540, -1341487877, -1125147 },
        { 189818478, 492836005, 403865 },
        { -879624880, 1548466271, -595656 },
        { 1148783362, 223243945, 5395832 },
        { -881603580, 457988611, -2018453 },
        { -331755306, 1085890797, -320355 },
        { 352591352, -984166937, -375667 },
        { 591547370, -1259737231, -492390 },
        { -1156274388, 1972615179, -614637 },
        { 1293111358, 884039221, 1533785 },
        { -919970912, 728628335, -1323939 },
        { 177402322, -798150343, -233064 },
        { 1479634772, -1170817261, -1325151 },
        { -1243577178, -833934211, 1563655 },
        { -2039392696, 1795777527, -1190826 },
        { -211247942, 382555137, -579027 },
        { 113296508, -185626853, -639993 },
        { 741936654, 1636690885, 475335 },
        { 989441520, -1354423169, -766012 },
        { 93645986, -1505527863, -65223 },
        { 229459620, 576473123, 417376 },
        { 701009014, -1778074611, -413403 },
        { -15203688, 1516330503, -10514 },
        { -163741302, 550288529, -312010 },
        { 425039308, -1602287061, -278156 },
        { -489775138, 1262402901, -406817 },
        { -1076562880, 2118267023, -532916 },
    };
    for (const auto& c : cs)
        if (div32i_nonzero<20>(c.a, c.b) != c.r) return false;
    return true;
}
static_assert(div_i_bomb_q20());

/* ============ div Q=24（N=3，容差 4 ulp） ============ */
    static_assert(div32u_nonzero<24>(0u, 1u) == 0x00000001u);
    static_assert(div32u_nonzero<24>(0u, 2u) == 0x00000001u);
    static_assert(div32u_nonzero<24>(0u, 3u) == 0x00000001u);
    static_assert(div32u_nonzero<24>(0u, 4294967295u) == 0x00000001u);
    static_assert(div32u_nonzero<24>(0u, 4294967294u) == 0x00000001u);
    static_assert(div32u_nonzero<24>(0u, 1u) == 0x00000001u);
    static_assert(div32u_nonzero<24>(0u, 2u) == 0x00000001u);
    static_assert(div32u_nonzero<24>(0u, 2u) == 0x00000001u);
    static_assert(div32u_nonzero<24>(0u, 1u) == 0x00000001u);
    static_assert(div32u_nonzero<24>(0u, 3u) == 0x00000001u);
    static_assert(div32u_nonzero<24>(0u, 4u) == 0x00000001u);
    static_assert(div32u_nonzero<24>(0u, 3u) == 0x00000001u);
    static_assert(div32u_nonzero<24>(0u, 5u) == 0x00000001u);
    static_assert(div32u_nonzero<24>(0u, 8u) == 0x00000001u);
    static_assert(div32u_nonzero<24>(0u, 7u) == 0x00000001u);
    static_assert(div32u_nonzero<24>(0u, 9u) == 0x00000001u);
    static_assert(div32u_nonzero<24>(0u, 16u) == 0x00000001u);
    static_assert(div32u_nonzero<24>(0u, 15u) == 0x00000001u);
    static_assert(div32u_nonzero<24>(0u, 17u) == 0x00000001u);
    static_assert(div32u_nonzero<24>(0u, 32u) == 0x00000001u);
    static_assert(div32u_nonzero<24>(0u, 31u) == 0x00000001u);
    static_assert(div32u_nonzero<24>(0u, 33u) == 0x00000001u);
    static_assert(div32u_nonzero<24>(0u, 64u) == 0x00000001u);
    static_assert(div32u_nonzero<24>(0u, 63u) == 0x00000001u);
    static_assert(div32u_nonzero<24>(0u, 65u) == 0x00000001u);
    static_assert(div32u_nonzero<24>(0u, 128u) == 0x00000001u);
    static_assert(div32u_nonzero<24>(0u, 127u) == 0x00000001u);
    static_assert(div32u_nonzero<24>(0u, 129u) == 0x00000001u);
    static_assert(div32u_nonzero<24>(0u, 256u) == 0x00000001u);
    static_assert(div32u_nonzero<24>(0u, 255u) == 0x00000001u);
    static_assert(div32u_nonzero<24>(0u, 257u) == 0x00000001u);
    static_assert(div32u_nonzero<24>(0u, 512u) == 0x00000001u);
    static_assert(div32u_nonzero<24>(0u, 511u) == 0x00000001u);
    static_assert(div32u_nonzero<24>(0u, 513u) == 0x00000001u);
    static_assert(div32u_nonzero<24>(0u, 1024u) == 0x00000001u);
    static_assert(div32u_nonzero<24>(0u, 1023u) == 0x00000001u);
    static_assert(div32u_nonzero<24>(0u, 1025u) == 0x00000001u);
    static_assert(div32u_nonzero<24>(0u, 2048u) == 0x00000001u);
    static_assert(div32u_nonzero<24>(0u, 2047u) == 0x00000001u);
    static_assert(div32u_nonzero<24>(0u, 2049u) == 0x00000001u);
    static_assert(div32u_nonzero<24>(0u, 4096u) == 0x00000001u);
    static_assert(div32u_nonzero<24>(0u, 4095u) == 0x00000001u);
    static_assert(div32u_nonzero<24>(0u, 4097u) == 0x00000001u);
    static_assert(div32u_nonzero<24>(0u, 8192u) == 0x00000001u);
    static_assert(div32u_nonzero<24>(0u, 8191u) == 0x00000001u);
    static_assert(div32u_nonzero<24>(256u, 1u) == 0xFFFFFFFFu);
    static_assert(div32u_nonzero<24>(256u, 1u) == 0xFFFFFFFFu);
    static_assert(div32u_nonzero<24>(257u, 1u) == 0xFFFFFFFFu);
    static_assert(div32u_nonzero<24>(258u, 1u) == 0xFFFFFFFFu);
    static_assert(div32u_nonzero<24>(259u, 1u) == 0xFFFFFFFFu);
    static_assert(div32i_nonzero<24>(0, 1) == 1);
    static_assert(div32i_nonzero<24>(0, 2) == 1);
    static_assert(div32i_nonzero<24>(0, 3) == 1);
    static_assert(div32i_nonzero<24>(0, -1) == -1);
    static_assert(div32i_nonzero<24>(0, -2) == -1);
    static_assert(div32i_nonzero<24>(0, 1) == 1);
    static_assert(div32i_nonzero<24>(0, 2) == 1);
    static_assert(div32i_nonzero<24>(0, 2) == 1);
    static_assert(div32i_nonzero<24>(0, 1) == 1);
    static_assert(div32i_nonzero<24>(0, 3) == 1);
    static_assert(div32i_nonzero<24>(0, 4) == 1);
    static_assert(div32i_nonzero<24>(0, 3) == 1);
    static_assert(div32i_nonzero<24>(0, 5) == 1);
    static_assert(div32i_nonzero<24>(0, 8) == 1);
    static_assert(div32i_nonzero<24>(0, 7) == 1);
    static_assert(div32i_nonzero<24>(0, 9) == 1);
    static_assert(div32i_nonzero<24>(0, 16) == 1);
    static_assert(div32i_nonzero<24>(0, 15) == 1);
    static_assert(div32i_nonzero<24>(0, 17) == 1);
    static_assert(div32i_nonzero<24>(0, 32) == 1);
static constexpr bool div_u_bomb_q24() {
    struct C { uint32_t a, b, r; };
    constexpr C cs[] = {
        { 0u, 1u, 0x00000001u },
        { 0u, 2u, 0x00000001u },
        { 0u, 3u, 0x00000001u },
        { 0u, 4294967295u, 0x00000001u },
        { 0u, 4294967294u, 0x00000001u },
        { 0u, 1u, 0x00000001u },
        { 0u, 2u, 0x00000001u },
        { 0u, 2u, 0x00000001u },
        { 0u, 1u, 0x00000001u },
        { 0u, 3u, 0x00000001u },
        { 0u, 4u, 0x00000001u },
        { 0u, 3u, 0x00000001u },
        { 0u, 5u, 0x00000001u },
        { 0u, 8u, 0x00000001u },
        { 0u, 7u, 0x00000001u },
        { 0u, 9u, 0x00000001u },
        { 0u, 16u, 0x00000001u },
        { 0u, 15u, 0x00000001u },
        { 0u, 17u, 0x00000001u },
        { 0u, 32u, 0x00000001u },
        { 0u, 31u, 0x00000001u },
        { 0u, 33u, 0x00000001u },
        { 0u, 64u, 0x00000001u },
        { 0u, 63u, 0x00000001u },
        { 0u, 65u, 0x00000001u },
        { 0u, 128u, 0x00000001u },
        { 0u, 127u, 0x00000001u },
        { 0u, 129u, 0x00000001u },
        { 0u, 256u, 0x00000001u },
        { 0u, 255u, 0x00000001u },
        { 0u, 257u, 0x00000001u },
        { 0u, 512u, 0x00000001u },
        { 0u, 511u, 0x00000001u },
        { 0u, 513u, 0x00000001u },
        { 0u, 1024u, 0x00000001u },
        { 0u, 1023u, 0x00000001u },
        { 0u, 1025u, 0x00000001u },
        { 0u, 2048u, 0x00000001u },
        { 0u, 2047u, 0x00000001u },
        { 0u, 2049u, 0x00000001u },
        { 0u, 4096u, 0x00000001u },
        { 0u, 4095u, 0x00000001u },
        { 0u, 4097u, 0x00000001u },
        { 0u, 8192u, 0x00000001u },
        { 0u, 8191u, 0x00000001u },
        { 0u, 8193u, 0x00000001u },
        { 0u, 16384u, 0x00000001u },
        { 0u, 16383u, 0x00000001u },
        { 0u, 16385u, 0x00000001u },
        { 0u, 32768u, 0x00000001u },
        { 0u, 32767u, 0x00000001u },
        { 0u, 32769u, 0x00000001u },
        { 0u, 65536u, 0x00000001u },
        { 0u, 65535u, 0x00000001u },
        { 0u, 65537u, 0x00000001u },
        { 0u, 131072u, 0x00000001u },
        { 0u, 131071u, 0x00000001u },
        { 0u, 131073u, 0x00000001u },
        { 0u, 262144u, 0x00000001u },
        { 0u, 262143u, 0x00000001u },
        { 254u, 1u, 0xFDFFFFFFu },
        { 258u, 1u, 0xFFFFFFFFu },
        { 253u, 1u, 0xFCFFFFFFu },
        { 259u, 1u, 0xFFFFFFFFu },
        { 510u, 2u, 0xFEFFFFFFu },
        { 514u, 2u, 0xFFFFFFFFu },
        { 509u, 2u, 0xFE7FFFFFu },
        { 515u, 2u, 0xFFFFFFFFu },
        { 768u, 3u, 0xFFFFFFFFu },
        { 767u, 3u, 0xFFAAAAAAu },
        { 769u, 3u, 0xFFFFFFFFu },
        { 766u, 3u, 0xFF555555u },
        { 770u, 3u, 0xFFFFFFFFu },
        { 765u, 3u, 0xFF000000u },
        { 771u, 3u, 0xFFFFFFFFu },
        { 1022u, 4u, 0xFF7FFFFFu },
        { 1026u, 4u, 0xFFFFFFFFu },
        { 1021u, 4u, 0xFF3FFFFFu },
        { 1027u, 4u, 0xFFFFFFFFu },
        { 1280u, 5u, 0xFFFFFFFFu },
        { 1279u, 5u, 0xFFCCCCCCu },
        { 1281u, 5u, 0xFFFFFFFFu },
        { 1278u, 5u, 0xFF999999u },
        { 1282u, 5u, 0xFFFFFFFFu },
        { 1277u, 5u, 0xFF666666u },
        { 1283u, 5u, 0xFFFFFFFFu },
        { 2046u, 8u, 0xFFBFFFFFu },
        { 2050u, 8u, 0xFFFFFFFFu },
        { 2045u, 8u, 0xFF9FFFFFu },
        { 2051u, 8u, 0xFFFFFFFFu },
        { 1792u, 7u, 0xFFFFFFFFu },
        { 1791u, 7u, 0xFFDB6DB7u },
        { 1793u, 7u, 0xFFFFFFFFu },
        { 1790u, 7u, 0xFFB6DB6Eu },
        { 1794u, 7u, 0xFFFFFFFFu },
        { 1789u, 7u, 0xFF924925u },
        { 1795u, 7u, 0xFFFFFFFFu },
        { 2304u, 9u, 0xFFFFFFFFu },
        { 2303u, 9u, 0xFFE38E3Au },
        { 2305u, 9u, 0xFFFFFFFFu },
        { 2302u, 9u, 0xFFC71C73u },
        { 2306u, 9u, 0xFFFFFFFFu },
        { 2301u, 9u, 0xFFAAAAACu },
        { 2307u, 9u, 0xFFFFFFFFu },
        { 4094u, 16u, 0xFFDFFFFFu },
        { 4098u, 16u, 0xFFFFFFFFu },
        { 4093u, 16u, 0xFFCFFFFFu },
        { 4099u, 16u, 0xFFFFFFFFu },
        { 3840u, 15u, 0xFFFFFFFFu },
        { 3839u, 15u, 0xFFEEEEEEu },
        { 3841u, 15u, 0xFFFFFFFFu },
        { 3838u, 15u, 0xFFDDDDDDu },
        { 3842u, 15u, 0xFFFFFFFFu },
        { 3837u, 15u, 0xFFCCCCCCu },
        { 3843u, 15u, 0xFFFFFFFFu },
        { 4352u, 17u, 0xFFFFFFFFu },
        { 4351u, 17u, 0xFFF0F0F0u },
        { 4353u, 17u, 0xFFFFFFFFu },
        { 4350u, 17u, 0xFFE1E1E1u },
        { 4354u, 17u, 0xFFFFFFFFu },
        { 4349u, 17u, 0xFFD2D2D2u },
        { 4355u, 17u, 0xFFFFFFFFu },
        { 8190u, 32u, 0xFFEFFFFFu },
        { 8194u, 32u, 0xFFFFFFFFu },
        { 8189u, 32u, 0xFFE7FFFFu },
        { 8195u, 32u, 0xFFFFFFFFu },
        { 7936u, 31u, 0xFFFFFFFFu },
        { 7935u, 31u, 0xFFF7BDF0u },
        { 7937u, 31u, 0xFFFFFFFFu },
        { 7934u, 31u, 0xFFEF7BDFu },
        { 7938u, 31u, 0xFFFFFFFFu },
        { 7933u, 31u, 0xFFE739CFu },
        { 7939u, 31u, 0xFFFFFFFFu },
        { 8448u, 33u, 0xFFFFFFFFu },
        { 8447u, 33u, 0xFFF83E10u },
        { 8449u, 33u, 0xFFFFFFFFu },
        { 8446u, 33u, 0xFFF07C20u },
        { 8450u, 33u, 0xFFFFFFFFu },
        { 8445u, 33u, 0xFFE8BA2Fu },
        { 8451u, 33u, 0xFFFFFFFFu },
        { 16382u, 64u, 0xFFF7FFFFu },
        { 16386u, 64u, 0xFFFFFFFFu },
        { 16381u, 64u, 0xFFF3FFFFu },
        { 16387u, 64u, 0xFFFFFFFFu },
        { 16128u, 63u, 0xFFFFFFFFu },
        { 16127u, 63u, 0xFFFBEFBFu },
        { 16129u, 63u, 0xFFFFFFFFu },
        { 16126u, 63u, 0xFFF7DF7Eu },
        { 16130u, 63u, 0xFFFFFFFFu },
        { 16125u, 63u, 0xFFF3CF3Du },
        { 16131u, 63u, 0xFFFFFFFFu },
        { 16640u, 65u, 0xFFFFFFFFu },
        { 16639u, 65u, 0xFFFC0FC1u },
        { 16641u, 65u, 0xFFFFFFFFu },
        { 16638u, 65u, 0xFFF81F82u },
        { 16642u, 65u, 0xFFFFFFFFu },
        { 16637u, 65u, 0xFFF42F43u },
        { 16643u, 65u, 0xFFFFFFFFu },
        { 32766u, 128u, 0xFFFBFFFFu },
        { 32770u, 128u, 0xFFFFFFFFu },
        { 32765u, 128u, 0xFFF9FFFFu },
        { 32771u, 128u, 0xFFFFFFFFu },
        { 32512u, 127u, 0xFFFFFFFFu },
        { 32511u, 127u, 0xFFFDFBF8u },
        { 32513u, 127u, 0xFFFFFFFFu },
        { 32510u, 127u, 0xFFFBF7F0u },
        { 32514u, 127u, 0xFFFFFFFFu },
        { 32509u, 127u, 0xFFF9F3E8u },
        { 32515u, 127u, 0xFFFFFFFFu },
        { 33024u, 129u, 0xFFFFFFFFu },
        { 33023u, 129u, 0xFFFE03F7u },
        { 33025u, 129u, 0xFFFFFFFFu },
        { 33022u, 129u, 0xFFFC07EFu },
        { 33026u, 129u, 0xFFFFFFFFu },
        { 33021u, 129u, 0xFFFA0BE7u },
        { 33027u, 129u, 0xFFFFFFFFu },
        { 65534u, 256u, 0xFFFDFFFFu },
        { 65538u, 256u, 0xFFFFFFFFu },
        { 65533u, 256u, 0xFFFCFFFFu },
        { 65539u, 256u, 0xFFFFFFFFu },
        { 65280u, 255u, 0xFFFFFFFFu },
        { 65279u, 255u, 0xFFFEFEFEu },
        { 65281u, 255u, 0xFFFFFFFFu },
        { 65278u, 255u, 0xFFFDFDFDu },
        { 65282u, 255u, 0xFFFFFFFFu },
        { 65277u, 255u, 0xFFFCFCFCu },
        { 65283u, 255u, 0xFFFFFFFFu },
        { 65792u, 257u, 0xFFFFFFFFu },
        { 65791u, 257u, 0xFFFF00FFu },
        { 65793u, 257u, 0xFFFFFFFFu },
        { 65790u, 257u, 0xFFFE01FEu },
        { 65794u, 257u, 0xFFFFFFFFu },
        { 65789u, 257u, 0xFFFD02FDu },
        { 65795u, 257u, 0xFFFFFFFFu },
        { 131070u, 512u, 0xFFFEFFFFu },
        { 131074u, 512u, 0xFFFFFFFFu },
        { 131069u, 512u, 0xFFFE7FFFu },
        { 131075u, 512u, 0xFFFFFFFFu },
        { 130816u, 511u, 0xFFFFFFFFu },
        { 130815u, 511u, 0xFFFF7FC0u },
        { 130817u, 511u, 0xFFFFFFFFu },
        { 130814u, 511u, 0xFFFEFF80u },
        { 130818u, 511u, 0xFFFFFFFFu },
        { 130813u, 511u, 0xFFFE7F40u },
        { 130819u, 511u, 0xFFFFFFFFu },
        { 131328u, 513u, 0xFFFFFFFFu },
        { 131327u, 513u, 0xFFFF8040u },
        { 131329u, 513u, 0xFFFFFFFFu },
        { 131326u, 513u, 0xFFFF0080u },
        { 131330u, 513u, 0xFFFFFFFFu },
        { 131325u, 513u, 0xFFFE80C0u },
        { 131331u, 513u, 0xFFFFFFFFu },
        { 262142u, 1024u, 0xFFFF7FFFu },
        { 262146u, 1024u, 0xFFFFFFFFu },
        { 262141u, 1024u, 0xFFFF3FFFu },
        { 262147u, 1024u, 0xFFFFFFFFu },
        { 261888u, 1023u, 0xFFFFFFFFu },
        { 261887u, 1023u, 0xFFFFBFF0u },
        { 261889u, 1023u, 0xFFFFFFFFu },
        { 261886u, 1023u, 0xFFFF7FE0u },
        { 261890u, 1023u, 0xFFFFFFFFu },
        { 261885u, 1023u, 0xFFFF3FD0u },
        { 261891u, 1023u, 0xFFFFFFFFu },
        { 262400u, 1025u, 0xFFFFFFFFu },
        { 262399u, 1025u, 0xFFFFC010u },
        { 262401u, 1025u, 0xFFFFFFFFu },
        { 262398u, 1025u, 0xFFFF8020u },
        { 262402u, 1025u, 0xFFFFFFFFu },
        { 262397u, 1025u, 0xFFFF4030u },
        { 262403u, 1025u, 0xFFFFFFFFu },
        { 524286u, 2048u, 0xFFFFBFFFu },
        { 524290u, 2048u, 0xFFFFFFFFu },
        { 524285u, 2048u, 0xFFFF9FFFu },
        { 524291u, 2048u, 0xFFFFFFFFu },
        { 524032u, 2047u, 0xFFFFFFFFu },
        { 524031u, 2047u, 0xFFFFDFFCu },
        { 524033u, 2047u, 0xFFFFFFFFu },
        { 524030u, 2047u, 0xFFFFBFF8u },
        { 524034u, 2047u, 0xFFFFFFFFu },
        { 524029u, 2047u, 0xFFFF9FF4u },
        { 524035u, 2047u, 0xFFFFFFFFu },
        { 524544u, 2049u, 0xFFFFFFFFu },
        { 524543u, 2049u, 0xFFFFE003u },
        { 524545u, 2049u, 0xFFFFFFFFu },
        { 524542u, 2049u, 0xFFFFC007u },
        { 524546u, 2049u, 0xFFFFFFFFu },
        { 524541u, 2049u, 0xFFFFA00Bu },
        { 524547u, 2049u, 0xFFFFFFFFu },
        { 1048574u, 4096u, 0xFFFFDFFFu },
        { 1048578u, 4096u, 0xFFFFFFFFu },
        { 1048573u, 4096u, 0xFFFFCFFFu },
        { 1048579u, 4096u, 0xFFFFFFFFu },
        { 1048320u, 4095u, 0xFFFFFFFFu },
        { 1048319u, 4095u, 0xFFFFEFFFu },
        { 1048321u, 4095u, 0xFFFFFFFFu },
        { 1048318u, 4095u, 0xFFFFDFFEu },
        { 1048322u, 4095u, 0xFFFFFFFFu },
        { 1048317u, 4095u, 0xFFFFCFFDu },
        { 1048323u, 4095u, 0xFFFFFFFFu },
        { 1048832u, 4097u, 0xFFFFFFFFu },
        { 1048831u, 4097u, 0xFFFFF000u },
        { 1048833u, 4097u, 0xFFFFFFFFu },
        { 1048830u, 4097u, 0xFFFFE001u },
        { 1048834u, 4097u, 0xFFFFFFFFu },
        { 1048829u, 4097u, 0xFFFFD002u },
        { 1048835u, 4097u, 0xFFFFFFFFu },
        { 2097150u, 8192u, 0xFFFFEFFFu },
        { 2097154u, 8192u, 0xFFFFFFFFu },
        { 2097149u, 8192u, 0xFFFFE7FFu },
        { 2097155u, 8192u, 0xFFFFFFFFu },
        { 2096896u, 8191u, 0xFFFFFFFFu },
        { 2096895u, 8191u, 0xFFFFF800u },
        { 2096897u, 8191u, 0xFFFFFFFFu },
        { 2096894u, 8191u, 0xFFFFF000u },
        { 2096898u, 8191u, 0xFFFFFFFFu },
        { 2096893u, 8191u, 0xFFFFE800u },
        { 2096899u, 8191u, 0xFFFFFFFFu },
        { 2097408u, 8193u, 0xFFFFFFFFu },
        { 2097407u, 8193u, 0xFFFFF7FFu },
        { 2097409u, 8193u, 0xFFFFFFFFu },
        { 2097406u, 8193u, 0xFFFFEFFFu },
        { 2097410u, 8193u, 0xFFFFFFFFu },
        { 2097405u, 8193u, 0xFFFFE7FFu },
        { 2097411u, 8193u, 0xFFFFFFFFu },
        { 4194302u, 16384u, 0xFFFFF7FFu },
        { 4194306u, 16384u, 0xFFFFFFFFu },
        { 4194301u, 16384u, 0xFFFFF3FFu },
        { 4194307u, 16384u, 0xFFFFFFFFu },
        { 4194048u, 16383u, 0xFFFFFFFFu },
        { 4194047u, 16383u, 0xFFFFFC00u },
        { 4194049u, 16383u, 0xFFFFFFFFu },
        { 4194046u, 16383u, 0xFFFFF800u },
        { 4194050u, 16383u, 0xFFFFFFFFu },
        { 4194045u, 16383u, 0xFFFFF400u },
        { 4194051u, 16383u, 0xFFFFFFFFu },
        { 4194560u, 16385u, 0xFFFFFFFFu },
        { 4194559u, 16385u, 0xFFFFFBFFu },
        { 4194561u, 16385u, 0xFFFFFFFFu },
        { 4194558u, 16385u, 0xFFFFF7FFu },
        { 4194562u, 16385u, 0xFFFFFFFFu },
        { 4194557u, 16385u, 0xFFFFF3FFu },
        { 4194563u, 16385u, 0xFFFFFFFFu },
        { 8388606u, 32768u, 0xFFFFFBFFu },
        { 8388610u, 32768u, 0xFFFFFFFFu },
        { 8388605u, 32768u, 0xFFFFF9FFu },
        { 8388611u, 32768u, 0xFFFFFFFFu },
        { 8388352u, 32767u, 0xFFFFFFFFu },
        { 8388351u, 32767u, 0xFFFFFE00u },
        { 8388353u, 32767u, 0xFFFFFFFFu },
        { 8388350u, 32767u, 0xFFFFFC00u },
        { 8388354u, 32767u, 0xFFFFFFFFu },
        { 8388349u, 32767u, 0xFFFFFA00u },
        { 8388355u, 32767u, 0xFFFFFFFFu },
        { 8388864u, 32769u, 0xFFFFFFFFu },
        { 8388863u, 32769u, 0xFFFFFE01u },
        { 8388865u, 32769u, 0xFFFFFFFFu },
        { 8388862u, 32769u, 0xFFFFFC01u },
        { 8388866u, 32769u, 0xFFFFFFFFu },
        { 8388861u, 32769u, 0xFFFFFA01u },
        { 8388867u, 32769u, 0xFFFFFFFFu },
        { 16777214u, 65536u, 0xFFFFFDFFu },
        { 16777218u, 65536u, 0xFFFFFFFFu },
        { 16777213u, 65536u, 0xFFFFFCFFu },
        { 16777219u, 65536u, 0xFFFFFFFFu },
        { 16776960u, 65535u, 0xFFFFFFFFu },
        { 16776959u, 65535u, 0xFFFFFEFFu },
        { 16776961u, 65535u, 0xFFFFFFFFu },
        { 16776958u, 65535u, 0xFFFFFDFFu },
        { 16776962u, 65535u, 0xFFFFFFFFu },
        { 16776957u, 65535u, 0xFFFFFCFFu },
        { 16776963u, 65535u, 0xFFFFFFFFu },
        { 16777472u, 65537u, 0xFFFFFFFFu },
        { 16777471u, 65537u, 0xFFFFFF00u },
        { 16777473u, 65537u, 0xFFFFFFFFu },
        { 16777470u, 65537u, 0xFFFFFE00u },
        { 16777474u, 65537u, 0xFFFFFFFFu },
        { 16777469u, 65537u, 0xFFFFFD00u },
        { 16777475u, 65537u, 0xFFFFFFFFu },
        { 33554430u, 131072u, 0xFFFFFEFFu },
        { 33554434u, 131072u, 0xFFFFFFFFu },
        { 33554429u, 131072u, 0xFFFFFE7Fu },
        { 33554435u, 131072u, 0xFFFFFFFFu },
        { 33554176u, 131071u, 0xFFFFFFFFu },
        { 33554175u, 131071u, 0xFFFFFF80u },
        { 33554177u, 131071u, 0xFFFFFFFFu },
        { 33554174u, 131071u, 0xFFFFFF00u },
        { 33554178u, 131071u, 0xFFFFFFFFu },
        { 33554173u, 131071u, 0xFFFFFE80u },
        { 33554179u, 131071u, 0xFFFFFFFFu },
        { 33554688u, 131073u, 0xFFFFFFFFu },
        { 33554687u, 131073u, 0xFFFFFF80u },
        { 33554689u, 131073u, 0xFFFFFFFFu },
        { 33554686u, 131073u, 0xFFFFFF00u },
        { 33554690u, 131073u, 0xFFFFFFFFu },
        { 33554685u, 131073u, 0xFFFFFE80u },
        { 33554691u, 131073u, 0xFFFFFFFFu },
        { 67108862u, 262144u, 0xFFFFFF7Fu },
        { 67108866u, 262144u, 0xFFFFFFFFu },
        { 67108861u, 262144u, 0xFFFFFF3Fu },
        { 67108867u, 262144u, 0xFFFFFFFFu },
        { 67108608u, 262143u, 0xFFFFFFFFu },
        { 67108607u, 262143u, 0xFFFFFFC0u },
        { 67108609u, 262143u, 0xFFFFFFFFu },
        { 67108606u, 262143u, 0xFFFFFF80u },
        { 67108610u, 262143u, 0xFFFFFFFFu },
        { 67108605u, 262143u, 0xFFFFFF40u },
        { 67108611u, 262143u, 0xFFFFFFFFu },
        { 67109120u, 262145u, 0xFFFFFFFFu },
        { 67109119u, 262145u, 0xFFFFFFC0u },
        { 67109121u, 262145u, 0xFFFFFFFFu },
        { 67109118u, 262145u, 0xFFFFFF80u },
        { 67109122u, 262145u, 0xFFFFFFFFu },
        { 67109117u, 262145u, 0xFFFFFF40u },
        { 67109123u, 262145u, 0xFFFFFFFFu },
        { 134217726u, 524288u, 0xFFFFFFBFu },
        { 134217730u, 524288u, 0xFFFFFFFFu },
        { 134217725u, 524288u, 0xFFFFFF9Fu },
        { 134217731u, 524288u, 0xFFFFFFFFu },
        { 134217472u, 524287u, 0xFFFFFFFFu },
        { 134217471u, 524287u, 0xFFFFFFE0u },
        { 134217473u, 524287u, 0xFFFFFFFFu },
        { 134217470u, 524287u, 0xFFFFFFC0u },
        { 134217474u, 524287u, 0xFFFFFFFFu },
        { 134217469u, 524287u, 0xFFFFFFA0u },
        { 134217475u, 524287u, 0xFFFFFFFFu },
        { 134217984u, 524289u, 0xFFFFFFFFu },
        { 134217983u, 524289u, 0xFFFFFFE0u },
        { 134217985u, 524289u, 0xFFFFFFFFu },
        { 134217982u, 524289u, 0xFFFFFFC0u },
        { 134217986u, 524289u, 0xFFFFFFFFu },
        { 134217981u, 524289u, 0xFFFFFFA0u },
        { 134217987u, 524289u, 0xFFFFFFFFu },
        { 268435454u, 1048576u, 0xFFFFFFDFu },
        { 268435458u, 1048576u, 0xFFFFFFFFu },
        { 268435453u, 1048576u, 0xFFFFFFCFu },
        { 268435459u, 1048576u, 0xFFFFFFFFu },
        { 268435200u, 1048575u, 0xFFFFFFFFu },
        { 268435199u, 1048575u, 0xFFFFFFF0u },
        { 268435201u, 1048575u, 0xFFFFFFFFu },
        { 268435198u, 1048575u, 0xFFFFFFE0u },
        { 268435202u, 1048575u, 0xFFFFFFFFu },
        { 268435197u, 1048575u, 0xFFFFFFD0u },
        { 268435203u, 1048575u, 0xFFFFFFFFu },
        { 268435712u, 1048577u, 0xFFFFFFFFu },
        { 268435711u, 1048577u, 0xFFFFFFF0u },
        { 268435713u, 1048577u, 0xFFFFFFFFu },
        { 268435710u, 1048577u, 0xFFFFFFE0u },
        { 268435714u, 1048577u, 0xFFFFFFFFu },
        { 268435709u, 1048577u, 0xFFFFFFD0u },
        { 268435715u, 1048577u, 0xFFFFFFFFu },
        { 536870910u, 2097152u, 0xFFFFFFEFu },
        { 536870914u, 2097152u, 0xFFFFFFFFu },
        { 536870909u, 2097152u, 0xFFFFFFE7u },
        { 536870915u, 2097152u, 0xFFFFFFFFu },
        { 536870656u, 2097151u, 0xFFFFFFFFu },
        { 536870655u, 2097151u, 0xFFFFFFF8u },
        { 536870657u, 2097151u, 0xFFFFFFFFu },
        { 536870654u, 2097151u, 0xFFFFFFF0u },
        { 536870658u, 2097151u, 0xFFFFFFFFu },
        { 536870653u, 2097151u, 0xFFFFFFE8u },
        { 536870659u, 2097151u, 0xFFFFFFFFu },
        { 536871168u, 2097153u, 0xFFFFFFFFu },
        { 536871167u, 2097153u, 0xFFFFFFF8u },
        { 536871169u, 2097153u, 0xFFFFFFFFu },
        { 536871166u, 2097153u, 0xFFFFFFF0u },
        { 536871170u, 2097153u, 0xFFFFFFFFu },
        { 536871165u, 2097153u, 0xFFFFFFE8u },
        { 536871171u, 2097153u, 0xFFFFFFFFu },
        { 1073741822u, 4194304u, 0xFFFFFFF7u },
        { 1073741826u, 4194304u, 0xFFFFFFFFu },
        { 1073741821u, 4194304u, 0xFFFFFFF3u },
        { 1073741827u, 4194304u, 0xFFFFFFFFu },
        { 1073741568u, 4194303u, 0xFFFFFFFFu },
        { 1073741567u, 4194303u, 0xFFFFFFFCu },
        { 1073741569u, 4194303u, 0xFFFFFFFFu },
        { 1073741566u, 4194303u, 0xFFFFFFF8u },
        { 1073741570u, 4194303u, 0xFFFFFFFFu },
        { 1073741565u, 4194303u, 0xFFFFFFF4u },
        { 1073741571u, 4194303u, 0xFFFFFFFFu },
        { 1073742080u, 4194305u, 0xFFFFFFFFu },
        { 1073742079u, 4194305u, 0xFFFFFFFCu },
        { 1073742081u, 4194305u, 0xFFFFFFFFu },
        { 1073742078u, 4194305u, 0xFFFFFFF8u },
        { 1073742082u, 4194305u, 0xFFFFFFFFu },
        { 1073742077u, 4194305u, 0xFFFFFFF4u },
        { 1073742083u, 4194305u, 0xFFFFFFFFu },
        { 2147483646u, 8388608u, 0xFFFFFFFBu },
        { 2147483650u, 8388608u, 0xFFFFFFFFu },
        { 2147483645u, 8388608u, 0xFFFFFFF9u },
        { 2147483651u, 8388608u, 0xFFFFFFFFu },
        { 2147483392u, 8388607u, 0xFFFFFFFFu },
        { 2147483391u, 8388607u, 0xFFFFFFFEu },
        { 2147483393u, 8388607u, 0xFFFFFFFFu },
        { 2147483390u, 8388607u, 0xFFFFFFFCu },
        { 2147483394u, 8388607u, 0xFFFFFFFFu },
        { 2147483389u, 8388607u, 0xFFFFFFFAu },
        { 2147483395u, 8388607u, 0xFFFFFFFFu },
        { 2147483904u, 8388609u, 0xFFFFFFFFu },
        { 2147483903u, 8388609u, 0xFFFFFFFEu },
        { 2147483905u, 8388609u, 0xFFFFFFFFu },
        { 2147483902u, 8388609u, 0xFFFFFFFCu },
        { 2147483906u, 8388609u, 0xFFFFFFFFu },
        { 2147483901u, 8388609u, 0xFFFFFFFAu },
        { 2147483907u, 8388609u, 0xFFFFFFFFu },
        { 4294967293u, 16777216u, 0xFFFFFFFCu },
        { 4294967040u, 16777215u, 0xFFFFFFFFu },
        { 4294967039u, 16777215u, 0xFFFFFFFFu },
        { 4294967041u, 16777215u, 0xFFFFFFFFu },
        { 4294967038u, 16777215u, 0xFFFFFFFEu },
        { 4294967042u, 16777215u, 0xFFFFFFFFu },
        { 4294967037u, 16777215u, 0xFFFFFFFDu },
        { 4294967043u, 16777215u, 0xFFFFFFFFu },
        { 49251336u, 2259267255u, 0x000594ABu },
        { 3580559482u, 259333313u, 0x0DCE8983u },
        { 3499511356u, 2341406171u, 0x017E9F63u },
        { 3756666318u, 1362149509u, 0x02C20575u },
        { 4125381552u, 1803454271u, 0x024998DFu },
        { 224954466u, 2809796745u, 0x00147EDDu },
        { 3989227620u, 3002488547u, 0x015421C7u },
        { 2548982838u, 1265887437u, 0x02037ADEu },
        { 378937432u, 1561254087u, 0x003E2279u },
        { 4032910666u, 501560657u, 0x080A6CDFu },
        { 38408076u, 3097407723u, 0x00032CA7u },
        { 3789041566u, 2298298901u, 0x01A60C88u },
        { 1642957312u, 1470022479u, 0x011E1DB8u },
        { 1110378290u, 4132934425u, 0x0044C749u },
        { 3226649524u, 751711219u, 0x044ADB1Au },
        { 2212179974u, 2638212189u, 0x00D6A8E8u },
        { 2147954856u, 999712471u, 0x022608DCu },
        { 3170844186u, 2906018273u, 0x0117544Fu },
        { 3498542300u, 2117009403u, 0x01A70FF2u },
        { 4156491118u, 414386085u, 0x0A07CD81u },
        { 2394141776u, 3858883423u, 0x009ED412u },
        { 3755186690u, 2217382313u, 0x01B18AB0u },
        { 1149432580u, 2588882179u, 0x0071A933u },
        { 559894486u, 491893741u, 0x012363E1u },
        { 3153573112u, 3641792743u, 0x00DDAE3Au },
        { 218217194u, 1587638897u, 0x00232FC5u },
        { 3646139948u, 505475851u, 0x073699A9u },
        { 1428926270u, 52105525u, 0x1B6C7796u },
        { 2961953440u, 1956177775u, 0x01839F91u },
        { 4172497106u, 2924221497u, 0x016D47A6u },
        { 167532116u, 377117203u, 0x0071B9FDu },
        { 2930230182u, 210911101u, 0x0DE4A8C7u },
        { 3395071304u, 3197153015u, 0x010FD8FAu },
        { 1734724538u, 1872729857u, 0x00ED2284u },
        { 4059270012u, 1351977499u, 0x0300A1C8u },
        { 3068865806u, 725507781u, 0x043ADE61u },
        { 655025392u, 3147091839u, 0x00354873u },
        { 1013644194u, 911547081u, 0x011CAC4Fu },
        { 4288933284u, 982557475u, 0x045D754Eu },
        { 1528925046u, 3559558925u, 0x006DF574u },
        { 2120948120u, 1466263815u, 0x01724DB7u },
        { 3630723210u, 1240055697u, 0x02ED88F6u },
        { 1995185356u, 1408091435u, 0x016ABCC8u },
        { 856325854u, 3831885909u, 0x00393593u },
        { 3439717184u, 3714489231u, 0x00ED101Bu },
        { 3352808050u, 3525223769u, 0x00F37AB0u },
        { 3281959156u, 773001267u, 0x043EE88Bu },
        { 393848646u, 2508432029u, 0x002831CDu },
        { 3466066408u, 18908951u, 0xB74D8DD1u },
        { 3246827866u, 326691873u, 0x09F041ACu },
        { 2617401884u, 4241138747u, 0x009DFD48u },
        { 148284590u, 2182792677u, 0x00116416u },
        { 1217521040u, 1992248223u, 0x009C72F7u },
        { 4111904066u, 3150033897u, 0x014E2B92u },
        { 4082219076u, 3066208579u, 0x0154D3D5u },
        { 1704793878u, 3125180973u, 0x008BA60Du },
        { 613961272u, 462620967u, 0x0153BF3Cu },
        { 2843571754u, 1048976561u, 0x02B5F75Fu },
        { 3158006636u, 3322750795u, 0x00F34EAFu },
        { 1893506686u, 3894796149u, 0x007C7532u },
    };
    for (const auto& c : cs)
        if (div32u_nonzero<24>(c.a, c.b) != c.r) return false;
    return true;
}
static_assert(div_u_bomb_q24());

static constexpr bool div_i_bomb_q24() {
    struct C { int32_t a, b, r; };
    constexpr C cs[] = {
        { 0, 1, 1 },
        { 0, 2, 1 },
        { 0, 3, 1 },
        { 0, -1, -1 },
        { 0, -2, -1 },
        { 0, 1, 1 },
        { 0, 2, 1 },
        { 0, 2, 1 },
        { 0, 1, 1 },
        { 0, 3, 1 },
        { 0, 4, 1 },
        { 0, 3, 1 },
        { 0, 5, 1 },
        { 0, 8, 1 },
        { 0, 7, 1 },
        { 0, 9, 1 },
        { 0, 16, 1 },
        { 0, 15, 1 },
        { 0, 17, 1 },
        { 0, 32, 1 },
        { 0, 31, 1 },
        { 0, 33, 1 },
        { 0, 64, 1 },
        { 0, 63, 1 },
        { 0, 65, 1 },
        { 0, 128, 1 },
        { 0, 127, 1 },
        { 0, 129, 1 },
        { 0, 256, 1 },
        { 0, 255, 1 },
        { 0, 257, 1 },
        { 0, 512, 1 },
        { 0, 511, 1 },
        { 0, 513, 1 },
        { 0, 1024, 1 },
        { 0, 1023, 1 },
        { 0, 1025, 1 },
        { 0, 2048, 1 },
        { 0, 2047, 1 },
        { 0, 2049, 1 },
        { 572651950, -863783195, -11122589 },
        { -1315749232, -1172331361, 18829667 },
        { 1714246210, -510151447, -56375963 },
        { 1500439876, 1412860483, 17817191 },
        { 815008790, -2076538067, -6584796 },
        { -1645327560, 1496547879, -18445128 },
        { -2017871062, 1582906801, -21387399 },
        { 1186408556, -645713845, -30825780 },
        { -1475136642, 1772687477, -13961111 },
        { -1184730912, -1777043281, 11185145 },
        { -1296398062, 195790713, -111087753 },
        { -500148076, 872185683, -9620764 },
        { 490934246, -369989955, -22261442 },
        { 1073501064, 1650108471, 10914652 },
        { 1993169914, 2057548353, 16252275 },
        { -948890180, -1770219685, 8993085 },
        { 1448821070, -1791119867, -13570942 },
        { -1854106832, 1111634111, -27982904 },
        { -2040278046, -2019893751, 16946528 },
        { -1996226588, -1463707549, 22881022 },
        { -1045993546, 1932920397, -9078936 },
        { -1948790824, -1255460281, 26042468 },
        { -1790734134, -156357935, 192145882 },
        { -1293437172, 2012062315, -10785091 },
        { 1007100702, 1737133973, 9726565 },
        { -1246320256, 773442767, -27034689 },
        { -2029636942, 540981401, -62944229 },
        { -1659970764, -150547085, 184989886 },
        { 661525382, -1502713379, -7385676 },
        { 955629608, -1674174377, -9576544 },
        { -308717158, -1385060511, 3739486 },
        { 232787036, 259477883, 15051450 },
        { -781985554, 957920549, -13695855 },
        { -1390038064, -2092151585, 11146883 },
        { -675371646, 1689261865, -6707578 },
        { -1397364092, 1099773571, -21317005 },
        { 696521558, -1841000083, -6347470 },
        { -1307892616, -1538493849, 14262519 },
        { -276056470, 103229425, -44865687 },
        { 1147082156, -721771381, -26663353 },
    };
    for (const auto& c : cs)
        if (div32i_nonzero<24>(c.a, c.b) != c.r) return false;
    return true;
}
static_assert(div_i_bomb_q24());

/* ============ div Q=28（N=3，容差 4 ulp） ============ */
    static_assert(div32u_nonzero<28>(0u, 1u) == 0x00000001u);
    static_assert(div32u_nonzero<28>(0u, 2u) == 0x00000001u);
    static_assert(div32u_nonzero<28>(0u, 3u) == 0x00000001u);
    static_assert(div32u_nonzero<28>(0u, 4294967295u) == 0x00000001u);
    static_assert(div32u_nonzero<28>(0u, 4294967294u) == 0x00000001u);
    static_assert(div32u_nonzero<28>(0u, 1u) == 0x00000001u);
    static_assert(div32u_nonzero<28>(0u, 2u) == 0x00000001u);
    static_assert(div32u_nonzero<28>(0u, 2u) == 0x00000001u);
    static_assert(div32u_nonzero<28>(0u, 1u) == 0x00000001u);
    static_assert(div32u_nonzero<28>(0u, 3u) == 0x00000001u);
    static_assert(div32u_nonzero<28>(0u, 4u) == 0x00000001u);
    static_assert(div32u_nonzero<28>(0u, 3u) == 0x00000001u);
    static_assert(div32u_nonzero<28>(0u, 5u) == 0x00000001u);
    static_assert(div32u_nonzero<28>(0u, 8u) == 0x00000001u);
    static_assert(div32u_nonzero<28>(0u, 7u) == 0x00000001u);
    static_assert(div32u_nonzero<28>(0u, 9u) == 0x00000001u);
    static_assert(div32u_nonzero<28>(0u, 16u) == 0x00000001u);
    static_assert(div32u_nonzero<28>(0u, 15u) == 0x00000001u);
    static_assert(div32u_nonzero<28>(0u, 17u) == 0x00000001u);
    static_assert(div32u_nonzero<28>(0u, 32u) == 0x00000001u);
    static_assert(div32u_nonzero<28>(0u, 31u) == 0x00000001u);
    static_assert(div32u_nonzero<28>(0u, 33u) == 0x00000001u);
    static_assert(div32u_nonzero<28>(0u, 64u) == 0x00000001u);
    static_assert(div32u_nonzero<28>(0u, 63u) == 0x00000001u);
    static_assert(div32u_nonzero<28>(0u, 65u) == 0x00000001u);
    static_assert(div32u_nonzero<28>(0u, 128u) == 0x00000001u);
    static_assert(div32u_nonzero<28>(0u, 127u) == 0x00000001u);
    static_assert(div32u_nonzero<28>(0u, 129u) == 0x00000001u);
    static_assert(div32u_nonzero<28>(0u, 256u) == 0x00000001u);
    static_assert(div32u_nonzero<28>(0u, 255u) == 0x00000001u);
    static_assert(div32u_nonzero<28>(0u, 257u) == 0x00000001u);
    static_assert(div32u_nonzero<28>(0u, 512u) == 0x00000001u);
    static_assert(div32u_nonzero<28>(0u, 511u) == 0x00000001u);
    static_assert(div32u_nonzero<28>(0u, 513u) == 0x00000001u);
    static_assert(div32u_nonzero<28>(0u, 1024u) == 0x00000001u);
    static_assert(div32u_nonzero<28>(0u, 1023u) == 0x00000001u);
    static_assert(div32u_nonzero<28>(0u, 1025u) == 0x00000001u);
    static_assert(div32u_nonzero<28>(0u, 2048u) == 0x00000001u);
    static_assert(div32u_nonzero<28>(0u, 2047u) == 0x00000001u);
    static_assert(div32u_nonzero<28>(0u, 2049u) == 0x00000001u);
    static_assert(div32u_nonzero<28>(0u, 4096u) == 0x00000001u);
    static_assert(div32u_nonzero<28>(0u, 4095u) == 0x00000001u);
    static_assert(div32u_nonzero<28>(0u, 4097u) == 0x00000001u);
    static_assert(div32u_nonzero<28>(0u, 8192u) == 0x00000001u);
    static_assert(div32u_nonzero<28>(0u, 8191u) == 0x00000001u);
    static_assert(div32u_nonzero<28>(16u, 1u) == 0xFFFFFFFFu);
    static_assert(div32u_nonzero<28>(16u, 1u) == 0xFFFFFFFFu);
    static_assert(div32u_nonzero<28>(17u, 1u) == 0xFFFFFFFFu);
    static_assert(div32u_nonzero<28>(18u, 1u) == 0xFFFFFFFFu);
    static_assert(div32u_nonzero<28>(19u, 1u) == 0xFFFFFFFFu);
    static_assert(div32i_nonzero<28>(0, 1) == 1);
    static_assert(div32i_nonzero<28>(0, 2) == 1);
    static_assert(div32i_nonzero<28>(0, 3) == 1);
    static_assert(div32i_nonzero<28>(0, -1) == -1);
    static_assert(div32i_nonzero<28>(0, -2) == -1);
    static_assert(div32i_nonzero<28>(0, 1) == 1);
    static_assert(div32i_nonzero<28>(0, 2) == 1);
    static_assert(div32i_nonzero<28>(0, 2) == 1);
    static_assert(div32i_nonzero<28>(0, 1) == 1);
    static_assert(div32i_nonzero<28>(0, 3) == 1);
    static_assert(div32i_nonzero<28>(0, 4) == 1);
    static_assert(div32i_nonzero<28>(0, 3) == 1);
    static_assert(div32i_nonzero<28>(0, 5) == 1);
    static_assert(div32i_nonzero<28>(0, 8) == 1);
    static_assert(div32i_nonzero<28>(0, 7) == 1);
    static_assert(div32i_nonzero<28>(0, 9) == 1);
    static_assert(div32i_nonzero<28>(0, 16) == 1);
    static_assert(div32i_nonzero<28>(0, 15) == 1);
    static_assert(div32i_nonzero<28>(0, 17) == 1);
    static_assert(div32i_nonzero<28>(0, 32) == 1);
static constexpr bool div_u_bomb_q28() {
    struct C { uint32_t a, b, r; };
    constexpr C cs[] = {
        { 0u, 1u, 0x00000001u },
        { 0u, 2u, 0x00000001u },
        { 0u, 3u, 0x00000001u },
        { 0u, 4294967295u, 0x00000001u },
        { 0u, 4294967294u, 0x00000001u },
        { 0u, 1u, 0x00000001u },
        { 0u, 2u, 0x00000001u },
        { 0u, 2u, 0x00000001u },
        { 0u, 1u, 0x00000001u },
        { 0u, 3u, 0x00000001u },
        { 0u, 4u, 0x00000001u },
        { 0u, 3u, 0x00000001u },
        { 0u, 5u, 0x00000001u },
        { 0u, 8u, 0x00000001u },
        { 0u, 7u, 0x00000001u },
        { 0u, 9u, 0x00000001u },
        { 0u, 16u, 0x00000001u },
        { 0u, 15u, 0x00000001u },
        { 0u, 17u, 0x00000001u },
        { 0u, 32u, 0x00000001u },
        { 0u, 31u, 0x00000001u },
        { 0u, 33u, 0x00000001u },
        { 0u, 64u, 0x00000001u },
        { 0u, 63u, 0x00000001u },
        { 0u, 65u, 0x00000001u },
        { 0u, 128u, 0x00000001u },
        { 0u, 127u, 0x00000001u },
        { 0u, 129u, 0x00000001u },
        { 0u, 256u, 0x00000001u },
        { 0u, 255u, 0x00000001u },
        { 0u, 257u, 0x00000001u },
        { 0u, 512u, 0x00000001u },
        { 0u, 511u, 0x00000001u },
        { 0u, 513u, 0x00000001u },
        { 0u, 1024u, 0x00000001u },
        { 0u, 1023u, 0x00000001u },
        { 0u, 1025u, 0x00000001u },
        { 0u, 2048u, 0x00000001u },
        { 0u, 2047u, 0x00000001u },
        { 0u, 2049u, 0x00000001u },
        { 0u, 4096u, 0x00000001u },
        { 0u, 4095u, 0x00000001u },
        { 0u, 4097u, 0x00000001u },
        { 0u, 8192u, 0x00000001u },
        { 0u, 8191u, 0x00000001u },
        { 0u, 8193u, 0x00000001u },
        { 0u, 16384u, 0x00000001u },
        { 0u, 16383u, 0x00000001u },
        { 0u, 16385u, 0x00000001u },
        { 0u, 32768u, 0x00000001u },
        { 0u, 32767u, 0x00000001u },
        { 0u, 32769u, 0x00000001u },
        { 0u, 65536u, 0x00000001u },
        { 0u, 65535u, 0x00000001u },
        { 0u, 65537u, 0x00000001u },
        { 0u, 131072u, 0x00000001u },
        { 0u, 131071u, 0x00000001u },
        { 0u, 131073u, 0x00000001u },
        { 0u, 262144u, 0x00000001u },
        { 0u, 262143u, 0x00000001u },
        { 14u, 1u, 0xDFFFFFFFu },
        { 18u, 1u, 0xFFFFFFFFu },
        { 13u, 1u, 0xCFFFFFFFu },
        { 19u, 1u, 0xFFFFFFFFu },
        { 30u, 2u, 0xEFFFFFFFu },
        { 34u, 2u, 0xFFFFFFFFu },
        { 29u, 2u, 0xE7FFFFFFu },
        { 35u, 2u, 0xFFFFFFFFu },
        { 48u, 3u, 0xFFFFFFFFu },
        { 47u, 3u, 0xFAAAAAAAu },
        { 49u, 3u, 0xFFFFFFFFu },
        { 46u, 3u, 0xF5555555u },
        { 50u, 3u, 0xFFFFFFFFu },
        { 45u, 3u, 0xF0000000u },
        { 51u, 3u, 0xFFFFFFFFu },
        { 62u, 4u, 0xF7FFFFFFu },
        { 66u, 4u, 0xFFFFFFFFu },
        { 61u, 4u, 0xF3FFFFFFu },
        { 67u, 4u, 0xFFFFFFFFu },
        { 80u, 5u, 0xFFFFFFFFu },
        { 79u, 5u, 0xFCCCCCCCu },
        { 81u, 5u, 0xFFFFFFFFu },
        { 78u, 5u, 0xF9999999u },
        { 82u, 5u, 0xFFFFFFFFu },
        { 77u, 5u, 0xF6666666u },
        { 83u, 5u, 0xFFFFFFFFu },
        { 126u, 8u, 0xFBFFFFFFu },
        { 130u, 8u, 0xFFFFFFFFu },
        { 125u, 8u, 0xF9FFFFFFu },
        { 131u, 8u, 0xFFFFFFFFu },
        { 112u, 7u, 0xFFFFFFFFu },
        { 111u, 7u, 0xFDB6DB6Eu },
        { 113u, 7u, 0xFFFFFFFFu },
        { 110u, 7u, 0xFB6DB6DBu },
        { 114u, 7u, 0xFFFFFFFFu },
        { 109u, 7u, 0xF9249249u },
        { 115u, 7u, 0xFFFFFFFFu },
        { 144u, 9u, 0xFFFFFFFFu },
        { 143u, 9u, 0xFE38E38Fu },
        { 145u, 9u, 0xFFFFFFFFu },
        { 142u, 9u, 0xFC71C71Du },
        { 146u, 9u, 0xFFFFFFFFu },
        { 141u, 9u, 0xFAAAAAACu },
        { 147u, 9u, 0xFFFFFFFFu },
        { 254u, 16u, 0xFDFFFFFFu },
        { 258u, 16u, 0xFFFFFFFFu },
        { 253u, 16u, 0xFCFFFFFFu },
        { 259u, 16u, 0xFFFFFFFFu },
        { 240u, 15u, 0xFFFFFFFFu },
        { 239u, 15u, 0xFEEEEEEEu },
        { 241u, 15u, 0xFFFFFFFFu },
        { 238u, 15u, 0xFDDDDDDDu },
        { 242u, 15u, 0xFFFFFFFFu },
        { 237u, 15u, 0xFCCCCCCCu },
        { 243u, 15u, 0xFFFFFFFFu },
        { 272u, 17u, 0xFFFFFFFFu },
        { 271u, 17u, 0xFF0F0F0Fu },
        { 273u, 17u, 0xFFFFFFFFu },
        { 270u, 17u, 0xFE1E1E1Eu },
        { 274u, 17u, 0xFFFFFFFFu },
        { 269u, 17u, 0xFD2D2D2Du },
        { 275u, 17u, 0xFFFFFFFFu },
        { 510u, 32u, 0xFEFFFFFFu },
        { 514u, 32u, 0xFFFFFFFFu },
        { 509u, 32u, 0xFE7FFFFFu },
        { 515u, 32u, 0xFFFFFFFFu },
        { 496u, 31u, 0xFFFFFFFFu },
        { 495u, 31u, 0xFF7BDEF8u },
        { 497u, 31u, 0xFFFFFFFFu },
        { 494u, 31u, 0xFEF7BDF0u },
        { 498u, 31u, 0xFFFFFFFFu },
        { 493u, 31u, 0xFE739CE8u },
        { 499u, 31u, 0xFFFFFFFFu },
        { 528u, 33u, 0xFFFFFFFFu },
        { 527u, 33u, 0xFF83E0F9u },
        { 529u, 33u, 0xFFFFFFFFu },
        { 526u, 33u, 0xFF07C1F1u },
        { 530u, 33u, 0xFFFFFFFFu },
        { 525u, 33u, 0xFE8BA2E9u },
        { 531u, 33u, 0xFFFFFFFFu },
        { 1022u, 64u, 0xFF7FFFFFu },
        { 1026u, 64u, 0xFFFFFFFFu },
        { 1021u, 64u, 0xFF3FFFFFu },
        { 1027u, 64u, 0xFFFFFFFFu },
        { 1008u, 63u, 0xFFFFFFFFu },
        { 1007u, 63u, 0xFFBEFBF0u },
        { 1009u, 63u, 0xFFFFFFFFu },
        { 1006u, 63u, 0xFF7DF7E0u },
        { 1010u, 63u, 0xFFFFFFFFu },
        { 1005u, 63u, 0xFF3CF3D0u },
        { 1011u, 63u, 0xFFFFFFFFu },
        { 1040u, 65u, 0xFFFFFFFFu },
        { 1039u, 65u, 0xFFC0FC10u },
        { 1041u, 65u, 0xFFFFFFFFu },
        { 1038u, 65u, 0xFF81F820u },
        { 1042u, 65u, 0xFFFFFFFFu },
        { 1037u, 65u, 0xFF42F430u },
        { 1043u, 65u, 0xFFFFFFFFu },
        { 2046u, 128u, 0xFFBFFFFFu },
        { 2050u, 128u, 0xFFFFFFFFu },
        { 2045u, 128u, 0xFF9FFFFFu },
        { 2051u, 128u, 0xFFFFFFFFu },
        { 2032u, 127u, 0xFFFFFFFFu },
        { 2031u, 127u, 0xFFDFBF7Fu },
        { 2033u, 127u, 0xFFFFFFFFu },
        { 2030u, 127u, 0xFFBF7EFEu },
        { 2034u, 127u, 0xFFFFFFFFu },
        { 2029u, 127u, 0xFF9F3E7Du },
        { 2035u, 127u, 0xFFFFFFFFu },
        { 2064u, 129u, 0xFFFFFFFFu },
        { 2063u, 129u, 0xFFE03F80u },
        { 2065u, 129u, 0xFFFFFFFFu },
        { 2062u, 129u, 0xFFC07F01u },
        { 2066u, 129u, 0xFFFFFFFFu },
        { 2061u, 129u, 0xFFA0BE82u },
        { 2067u, 129u, 0xFFFFFFFFu },
        { 4094u, 256u, 0xFFDFFFFFu },
        { 4098u, 256u, 0xFFFFFFFFu },
        { 4093u, 256u, 0xFFCFFFFFu },
        { 4099u, 256u, 0xFFFFFFFFu },
        { 4080u, 255u, 0xFFFFFFFFu },
        { 4079u, 255u, 0xFFEFEFEFu },
        { 4081u, 255u, 0xFFFFFFFFu },
        { 4078u, 255u, 0xFFDFDFDFu },
        { 4082u, 255u, 0xFFFFFFFFu },
        { 4077u, 255u, 0xFFCFCFCFu },
        { 4083u, 255u, 0xFFFFFFFFu },
        { 4112u, 257u, 0xFFFFFFFFu },
        { 4111u, 257u, 0xFFF00FF0u },
        { 4113u, 257u, 0xFFFFFFFFu },
        { 4110u, 257u, 0xFFE01FE0u },
        { 4114u, 257u, 0xFFFFFFFFu },
        { 4109u, 257u, 0xFFD02FD0u },
        { 4115u, 257u, 0xFFFFFFFFu },
        { 8190u, 512u, 0xFFEFFFFFu },
        { 8194u, 512u, 0xFFFFFFFFu },
        { 8189u, 512u, 0xFFE7FFFFu },
        { 8195u, 512u, 0xFFFFFFFFu },
        { 8176u, 511u, 0xFFFFFFFFu },
        { 8175u, 511u, 0xFFF7FBFEu },
        { 8177u, 511u, 0xFFFFFFFFu },
        { 8174u, 511u, 0xFFEFF7FCu },
        { 8178u, 511u, 0xFFFFFFFFu },
        { 8173u, 511u, 0xFFE7F3FAu },
        { 8179u, 511u, 0xFFFFFFFFu },
        { 8208u, 513u, 0xFFFFFFFFu },
        { 8207u, 513u, 0xFFF803FEu },
        { 8209u, 513u, 0xFFFFFFFFu },
        { 8206u, 513u, 0xFFF007FCu },
        { 8210u, 513u, 0xFFFFFFFFu },
        { 8205u, 513u, 0xFFE80BFAu },
        { 8211u, 513u, 0xFFFFFFFFu },
        { 16382u, 1024u, 0xFFF7FFFFu },
        { 16386u, 1024u, 0xFFFFFFFFu },
        { 16381u, 1024u, 0xFFF3FFFFu },
        { 16387u, 1024u, 0xFFFFFFFFu },
        { 16368u, 1023u, 0xFFFFFFFFu },
        { 16367u, 1023u, 0xFFFBFF00u },
        { 16369u, 1023u, 0xFFFFFFFFu },
        { 16366u, 1023u, 0xFFF7FE00u },
        { 16370u, 1023u, 0xFFFFFFFFu },
        { 16365u, 1023u, 0xFFF3FD00u },
        { 16371u, 1023u, 0xFFFFFFFFu },
        { 16400u, 1025u, 0xFFFFFFFFu },
        { 16399u, 1025u, 0xFFFC0100u },
        { 16401u, 1025u, 0xFFFFFFFFu },
        { 16398u, 1025u, 0xFFF80200u },
        { 16402u, 1025u, 0xFFFFFFFFu },
        { 16397u, 1025u, 0xFFF40300u },
        { 16403u, 1025u, 0xFFFFFFFFu },
        { 32766u, 2048u, 0xFFFBFFFFu },
        { 32770u, 2048u, 0xFFFFFFFFu },
        { 32765u, 2048u, 0xFFF9FFFFu },
        { 32771u, 2048u, 0xFFFFFFFFu },
        { 32752u, 2047u, 0xFFFFFFFFu },
        { 32751u, 2047u, 0xFFFDFFC0u },
        { 32753u, 2047u, 0xFFFFFFFFu },
        { 32750u, 2047u, 0xFFFBFF80u },
        { 32754u, 2047u, 0xFFFFFFFFu },
        { 32749u, 2047u, 0xFFF9FF40u },
        { 32755u, 2047u, 0xFFFFFFFFu },
        { 32784u, 2049u, 0xFFFFFFFFu },
        { 32783u, 2049u, 0xFFFE003Fu },
        { 32785u, 2049u, 0xFFFFFFFFu },
        { 32782u, 2049u, 0xFFFC007Fu },
        { 32786u, 2049u, 0xFFFFFFFFu },
        { 32781u, 2049u, 0xFFFA00BFu },
        { 32787u, 2049u, 0xFFFFFFFFu },
        { 65534u, 4096u, 0xFFFDFFFFu },
        { 65538u, 4096u, 0xFFFFFFFFu },
        { 65533u, 4096u, 0xFFFCFFFFu },
        { 65539u, 4096u, 0xFFFFFFFFu },
        { 65520u, 4095u, 0xFFFFFFFFu },
        { 65519u, 4095u, 0xFFFEFFF0u },
        { 65521u, 4095u, 0xFFFFFFFFu },
        { 65518u, 4095u, 0xFFFDFFE0u },
        { 65522u, 4095u, 0xFFFFFFFFu },
        { 65517u, 4095u, 0xFFFCFFD0u },
        { 65523u, 4095u, 0xFFFFFFFFu },
        { 65552u, 4097u, 0xFFFFFFFFu },
        { 65551u, 4097u, 0xFFFF000Fu },
        { 65553u, 4097u, 0xFFFFFFFFu },
        { 65550u, 4097u, 0xFFFE001Fu },
        { 65554u, 4097u, 0xFFFFFFFFu },
        { 65549u, 4097u, 0xFFFD002Fu },
        { 65555u, 4097u, 0xFFFFFFFFu },
        { 131070u, 8192u, 0xFFFEFFFFu },
        { 131074u, 8192u, 0xFFFFFFFFu },
        { 131069u, 8192u, 0xFFFE7FFFu },
        { 131075u, 8192u, 0xFFFFFFFFu },
        { 131056u, 8191u, 0xFFFFFFFFu },
        { 131055u, 8191u, 0xFFFF7FFCu },
        { 131057u, 8191u, 0xFFFFFFFFu },
        { 131054u, 8191u, 0xFFFEFFF8u },
        { 131058u, 8191u, 0xFFFFFFFFu },
        { 131053u, 8191u, 0xFFFE7FF4u },
        { 131059u, 8191u, 0xFFFFFFFFu },
        { 131088u, 8193u, 0xFFFFFFFFu },
        { 131087u, 8193u, 0xFFFF8003u },
        { 131089u, 8193u, 0xFFFFFFFFu },
        { 131086u, 8193u, 0xFFFF0007u },
        { 131090u, 8193u, 0xFFFFFFFFu },
        { 131085u, 8193u, 0xFFFE800Bu },
        { 131091u, 8193u, 0xFFFFFFFFu },
        { 262142u, 16384u, 0xFFFF7FFFu },
        { 262146u, 16384u, 0xFFFFFFFFu },
        { 262141u, 16384u, 0xFFFF3FFFu },
        { 262147u, 16384u, 0xFFFFFFFFu },
        { 262128u, 16383u, 0xFFFFFFFFu },
        { 262127u, 16383u, 0xFFFFBFFFu },
        { 262129u, 16383u, 0xFFFFFFFFu },
        { 262126u, 16383u, 0xFFFF7FFEu },
        { 262130u, 16383u, 0xFFFFFFFFu },
        { 262125u, 16383u, 0xFFFF3FFDu },
        { 262131u, 16383u, 0xFFFFFFFFu },
        { 262160u, 16385u, 0xFFFFFFFFu },
        { 262159u, 16385u, 0xFFFFC000u },
        { 262161u, 16385u, 0xFFFFFFFFu },
        { 262158u, 16385u, 0xFFFF8001u },
        { 262162u, 16385u, 0xFFFFFFFFu },
        { 262157u, 16385u, 0xFFFF4002u },
        { 262163u, 16385u, 0xFFFFFFFFu },
        { 524286u, 32768u, 0xFFFFBFFFu },
        { 524290u, 32768u, 0xFFFFFFFFu },
        { 524285u, 32768u, 0xFFFF9FFFu },
        { 524291u, 32768u, 0xFFFFFFFFu },
        { 524272u, 32767u, 0xFFFFFFFFu },
        { 524271u, 32767u, 0xFFFFE000u },
        { 524273u, 32767u, 0xFFFFFFFFu },
        { 524270u, 32767u, 0xFFFFC000u },
        { 524274u, 32767u, 0xFFFFFFFFu },
        { 524269u, 32767u, 0xFFFFA000u },
        { 524275u, 32767u, 0xFFFFFFFFu },
        { 524304u, 32769u, 0xFFFFFFFFu },
        { 524303u, 32769u, 0xFFFFE001u },
        { 524305u, 32769u, 0xFFFFFFFFu },
        { 524302u, 32769u, 0xFFFFC001u },
        { 524306u, 32769u, 0xFFFFFFFFu },
        { 524301u, 32769u, 0xFFFFA001u },
        { 524307u, 32769u, 0xFFFFFFFFu },
        { 1048574u, 65536u, 0xFFFFDFFFu },
        { 1048578u, 65536u, 0xFFFFFFFFu },
        { 1048573u, 65536u, 0xFFFFCFFFu },
        { 1048579u, 65536u, 0xFFFFFFFFu },
        { 1048560u, 65535u, 0xFFFFFFFFu },
        { 1048559u, 65535u, 0xFFFFEFFFu },
        { 1048561u, 65535u, 0xFFFFFFFFu },
        { 1048558u, 65535u, 0xFFFFDFFFu },
        { 1048562u, 65535u, 0xFFFFFFFFu },
        { 1048557u, 65535u, 0xFFFFCFFFu },
        { 1048563u, 65535u, 0xFFFFFFFFu },
        { 1048592u, 65537u, 0xFFFFFFFFu },
        { 1048591u, 65537u, 0xFFFFF000u },
        { 1048593u, 65537u, 0xFFFFFFFFu },
        { 1048590u, 65537u, 0xFFFFE000u },
        { 1048594u, 65537u, 0xFFFFFFFFu },
        { 1048589u, 65537u, 0xFFFFD000u },
        { 1048595u, 65537u, 0xFFFFFFFFu },
        { 2097150u, 131072u, 0xFFFFEFFFu },
        { 2097154u, 131072u, 0xFFFFFFFFu },
        { 2097149u, 131072u, 0xFFFFE7FFu },
        { 2097155u, 131072u, 0xFFFFFFFFu },
        { 2097136u, 131071u, 0xFFFFFFFFu },
        { 2097135u, 131071u, 0xFFFFF800u },
        { 2097137u, 131071u, 0xFFFFFFFFu },
        { 2097134u, 131071u, 0xFFFFF000u },
        { 2097138u, 131071u, 0xFFFFFFFFu },
        { 2097133u, 131071u, 0xFFFFE800u },
        { 2097139u, 131071u, 0xFFFFFFFFu },
        { 2097168u, 131073u, 0xFFFFFFFFu },
        { 2097167u, 131073u, 0xFFFFF800u },
        { 2097169u, 131073u, 0xFFFFFFFFu },
        { 2097166u, 131073u, 0xFFFFF000u },
        { 2097170u, 131073u, 0xFFFFFFFFu },
        { 2097165u, 131073u, 0xFFFFE800u },
        { 2097171u, 131073u, 0xFFFFFFFFu },
        { 4194302u, 262144u, 0xFFFFF7FFu },
        { 4194306u, 262144u, 0xFFFFFFFFu },
        { 4194301u, 262144u, 0xFFFFF3FFu },
        { 4194307u, 262144u, 0xFFFFFFFFu },
        { 4194288u, 262143u, 0xFFFFFFFFu },
        { 4194287u, 262143u, 0xFFFFFC00u },
        { 4194289u, 262143u, 0xFFFFFFFFu },
        { 4194286u, 262143u, 0xFFFFF800u },
        { 4194290u, 262143u, 0xFFFFFFFFu },
        { 4194285u, 262143u, 0xFFFFF400u },
        { 4194291u, 262143u, 0xFFFFFFFFu },
        { 4194320u, 262145u, 0xFFFFFFFFu },
        { 4194319u, 262145u, 0xFFFFFC00u },
        { 4194321u, 262145u, 0xFFFFFFFFu },
        { 4194318u, 262145u, 0xFFFFF800u },
        { 4194322u, 262145u, 0xFFFFFFFFu },
        { 4194317u, 262145u, 0xFFFFF400u },
        { 4194323u, 262145u, 0xFFFFFFFFu },
        { 8388606u, 524288u, 0xFFFFFBFFu },
        { 8388610u, 524288u, 0xFFFFFFFFu },
        { 8388605u, 524288u, 0xFFFFF9FFu },
        { 8388611u, 524288u, 0xFFFFFFFFu },
        { 8388592u, 524287u, 0xFFFFFFFFu },
        { 8388591u, 524287u, 0xFFFFFE00u },
        { 8388593u, 524287u, 0xFFFFFFFFu },
        { 8388590u, 524287u, 0xFFFFFC00u },
        { 8388594u, 524287u, 0xFFFFFFFFu },
        { 8388589u, 524287u, 0xFFFFFA00u },
        { 8388595u, 524287u, 0xFFFFFFFFu },
        { 8388624u, 524289u, 0xFFFFFFFFu },
        { 8388623u, 524289u, 0xFFFFFE00u },
        { 8388625u, 524289u, 0xFFFFFFFFu },
        { 8388622u, 524289u, 0xFFFFFC00u },
        { 8388626u, 524289u, 0xFFFFFFFFu },
        { 8388621u, 524289u, 0xFFFFFA00u },
        { 8388627u, 524289u, 0xFFFFFFFFu },
        { 16777214u, 1048576u, 0xFFFFFDFFu },
        { 16777218u, 1048576u, 0xFFFFFFFFu },
        { 16777213u, 1048576u, 0xFFFFFCFFu },
        { 16777219u, 1048576u, 0xFFFFFFFFu },
        { 16777200u, 1048575u, 0xFFFFFFFFu },
        { 16777199u, 1048575u, 0xFFFFFF00u },
        { 16777201u, 1048575u, 0xFFFFFFFFu },
        { 16777198u, 1048575u, 0xFFFFFE00u },
        { 16777202u, 1048575u, 0xFFFFFFFFu },
        { 16777197u, 1048575u, 0xFFFFFD00u },
        { 16777203u, 1048575u, 0xFFFFFFFFu },
        { 16777232u, 1048577u, 0xFFFFFFFFu },
        { 16777231u, 1048577u, 0xFFFFFF00u },
        { 16777233u, 1048577u, 0xFFFFFFFFu },
        { 16777230u, 1048577u, 0xFFFFFE00u },
        { 16777234u, 1048577u, 0xFFFFFFFFu },
        { 16777229u, 1048577u, 0xFFFFFD00u },
        { 16777235u, 1048577u, 0xFFFFFFFFu },
        { 33554430u, 2097152u, 0xFFFFFEFFu },
        { 33554434u, 2097152u, 0xFFFFFFFFu },
        { 33554429u, 2097152u, 0xFFFFFE7Fu },
        { 33554435u, 2097152u, 0xFFFFFFFFu },
        { 33554416u, 2097151u, 0xFFFFFFFFu },
        { 33554415u, 2097151u, 0xFFFFFF80u },
        { 33554417u, 2097151u, 0xFFFFFFFFu },
        { 33554414u, 2097151u, 0xFFFFFF00u },
        { 33554418u, 2097151u, 0xFFFFFFFFu },
        { 33554413u, 2097151u, 0xFFFFFE80u },
        { 33554419u, 2097151u, 0xFFFFFFFFu },
        { 33554448u, 2097153u, 0xFFFFFFFFu },
        { 33554447u, 2097153u, 0xFFFFFF80u },
        { 33554449u, 2097153u, 0xFFFFFFFFu },
        { 33554446u, 2097153u, 0xFFFFFF00u },
        { 33554450u, 2097153u, 0xFFFFFFFFu },
        { 33554445u, 2097153u, 0xFFFFFE80u },
        { 33554451u, 2097153u, 0xFFFFFFFFu },
        { 67108862u, 4194304u, 0xFFFFFF7Fu },
        { 67108866u, 4194304u, 0xFFFFFFFFu },
        { 67108861u, 4194304u, 0xFFFFFF3Fu },
        { 67108867u, 4194304u, 0xFFFFFFFFu },
        { 67108848u, 4194303u, 0xFFFFFFFFu },
        { 67108847u, 4194303u, 0xFFFFFFC0u },
        { 67108849u, 4194303u, 0xFFFFFFFFu },
        { 67108846u, 4194303u, 0xFFFFFF80u },
        { 67108850u, 4194303u, 0xFFFFFFFFu },
        { 67108845u, 4194303u, 0xFFFFFF40u },
        { 67108851u, 4194303u, 0xFFFFFFFFu },
        { 67108880u, 4194305u, 0xFFFFFFFFu },
        { 67108879u, 4194305u, 0xFFFFFFC0u },
        { 67108881u, 4194305u, 0xFFFFFFFFu },
        { 67108878u, 4194305u, 0xFFFFFF80u },
        { 67108882u, 4194305u, 0xFFFFFFFFu },
        { 67108877u, 4194305u, 0xFFFFFF40u },
        { 67108883u, 4194305u, 0xFFFFFFFFu },
        { 134217726u, 8388608u, 0xFFFFFFBFu },
        { 134217730u, 8388608u, 0xFFFFFFFFu },
        { 134217725u, 8388608u, 0xFFFFFF9Fu },
        { 134217731u, 8388608u, 0xFFFFFFFFu },
        { 134217712u, 8388607u, 0xFFFFFFFFu },
        { 134217711u, 8388607u, 0xFFFFFFE0u },
        { 134217713u, 8388607u, 0xFFFFFFFFu },
        { 134217710u, 8388607u, 0xFFFFFFC0u },
        { 134217714u, 8388607u, 0xFFFFFFFFu },
        { 134217709u, 8388607u, 0xFFFFFFA0u },
        { 134217715u, 8388607u, 0xFFFFFFFFu },
        { 134217744u, 8388609u, 0xFFFFFFFFu },
        { 134217743u, 8388609u, 0xFFFFFFE0u },
        { 134217745u, 8388609u, 0xFFFFFFFFu },
        { 134217742u, 8388609u, 0xFFFFFFC0u },
        { 134217746u, 8388609u, 0xFFFFFFFFu },
        { 134217741u, 8388609u, 0xFFFFFFA0u },
        { 134217747u, 8388609u, 0xFFFFFFFFu },
        { 268435454u, 16777216u, 0xFFFFFFDFu },
        { 268435458u, 16777216u, 0xFFFFFFFFu },
        { 268435453u, 16777216u, 0xFFFFFFCFu },
        { 268435459u, 16777216u, 0xFFFFFFFFu },
        { 268435440u, 16777215u, 0xFFFFFFFFu },
        { 268435439u, 16777215u, 0xFFFFFFF0u },
        { 268435441u, 16777215u, 0xFFFFFFFFu },
        { 268435438u, 16777215u, 0xFFFFFFE0u },
        { 268435442u, 16777215u, 0xFFFFFFFFu },
        { 268435437u, 16777215u, 0xFFFFFFD0u },
        { 268435443u, 16777215u, 0xFFFFFFFFu },
        { 268435472u, 16777217u, 0xFFFFFFFFu },
        { 268435471u, 16777217u, 0xFFFFFFF0u },
        { 268435473u, 16777217u, 0xFFFFFFFFu },
        { 268435470u, 16777217u, 0xFFFFFFE0u },
        { 268435474u, 16777217u, 0xFFFFFFFFu },
        { 268435469u, 16777217u, 0xFFFFFFD0u },
        { 268435475u, 16777217u, 0xFFFFFFFFu },
        { 536870910u, 33554432u, 0xFFFFFFEFu },
        { 536870914u, 33554432u, 0xFFFFFFFFu },
        { 536870909u, 33554432u, 0xFFFFFFE7u },
        { 536870915u, 33554432u, 0xFFFFFFFFu },
        { 536870896u, 33554431u, 0xFFFFFFFFu },
        { 536870895u, 33554431u, 0xFFFFFFF8u },
        { 536870897u, 33554431u, 0xFFFFFFFFu },
        { 536870894u, 33554431u, 0xFFFFFFF0u },
        { 536870898u, 33554431u, 0xFFFFFFFFu },
        { 536870893u, 33554431u, 0xFFFFFFE8u },
        { 536870899u, 33554431u, 0xFFFFFFFFu },
        { 536870928u, 33554433u, 0xFFFFFFFFu },
        { 536870927u, 33554433u, 0xFFFFFFF8u },
        { 536870929u, 33554433u, 0xFFFFFFFFu },
        { 536870926u, 33554433u, 0xFFFFFFF0u },
        { 536870930u, 33554433u, 0xFFFFFFFFu },
        { 536870925u, 33554433u, 0xFFFFFFE8u },
        { 536870931u, 33554433u, 0xFFFFFFFFu },
        { 1073741822u, 67108864u, 0xFFFFFFF7u },
        { 1073741826u, 67108864u, 0xFFFFFFFFu },
        { 1073741821u, 67108864u, 0xFFFFFFF3u },
        { 1073741827u, 67108864u, 0xFFFFFFFFu },
        { 1073741808u, 67108863u, 0xFFFFFFFFu },
        { 1073741807u, 67108863u, 0xFFFFFFFCu },
        { 1073741809u, 67108863u, 0xFFFFFFFFu },
        { 1073741806u, 67108863u, 0xFFFFFFF8u },
        { 1073741810u, 67108863u, 0xFFFFFFFFu },
        { 1073741805u, 67108863u, 0xFFFFFFF4u },
        { 1073741811u, 67108863u, 0xFFFFFFFFu },
        { 1073741840u, 67108865u, 0xFFFFFFFFu },
        { 1073741839u, 67108865u, 0xFFFFFFFCu },
        { 1073741841u, 67108865u, 0xFFFFFFFFu },
        { 1073741838u, 67108865u, 0xFFFFFFF8u },
        { 1073741842u, 67108865u, 0xFFFFFFFFu },
        { 1073741837u, 67108865u, 0xFFFFFFF4u },
        { 1073741843u, 67108865u, 0xFFFFFFFFu },
        { 2147483646u, 134217728u, 0xFFFFFFFBu },
        { 2147483650u, 134217728u, 0xFFFFFFFFu },
        { 2147483645u, 134217728u, 0xFFFFFFF9u },
        { 2147483651u, 134217728u, 0xFFFFFFFFu },
        { 2147483632u, 134217727u, 0xFFFFFFFFu },
        { 2147483631u, 134217727u, 0xFFFFFFFEu },
        { 2147483633u, 134217727u, 0xFFFFFFFFu },
        { 2147483630u, 134217727u, 0xFFFFFFFCu },
        { 2147483634u, 134217727u, 0xFFFFFFFFu },
        { 2147483629u, 134217727u, 0xFFFFFFFAu },
        { 2147483635u, 134217727u, 0xFFFFFFFFu },
        { 2147483664u, 134217729u, 0xFFFFFFFFu },
        { 2147483663u, 134217729u, 0xFFFFFFFEu },
        { 2147483665u, 134217729u, 0xFFFFFFFFu },
        { 2147483662u, 134217729u, 0xFFFFFFFCu },
        { 2147483666u, 134217729u, 0xFFFFFFFFu },
        { 2147483661u, 134217729u, 0xFFFFFFFAu },
        { 2147483667u, 134217729u, 0xFFFFFFFFu },
        { 4294967293u, 268435456u, 0xFFFFFFFCu },
        { 4294967280u, 268435455u, 0xFFFFFFFFu },
        { 4294967279u, 268435455u, 0xFFFFFFFFu },
        { 4294967281u, 268435455u, 0xFFFFFFFFu },
        { 4294967278u, 268435455u, 0xFFFFFFFEu },
        { 4294967282u, 268435455u, 0xFFFFFFFFu },
        { 4294967277u, 268435455u, 0xFFFFFFFDu },
        { 4294967283u, 268435455u, 0xFFFFFFFFu },
        { 3358244172u, 403667883u, 0x851BF42Bu },
        { 2667647838u, 2699659989u, 0x0FCF6E26u },
        { 642618304u, 773241359u, 0x0D4C10E2u },
        { 376350450u, 3498502105u, 0x01B8A04Au },
        { 3916425588u, 3580368563u, 0x11807468u },
        { 2015710150u, 2026573085u, 0x0FEA0B60u },
        { 746271336u, 496563607u, 0x180BC314u },
        { 3523450330u, 2571239073u, 0x15ECE0E7u },
        { 2768773788u, 2009922235u, 0x160A74B2u },
        { 698964270u, 3710910565u, 0x03037F52u },
        { 3755126288u, 3810134559u, 0x0FC4DD56u },
        { 3859524034u, 2526385769u, 0x187166D2u },
        { 1550715076u, 388777923u, 0x3FD1ADDBu },
        { 2856901526u, 1634960557u, 0x1BF54764u },
        { 4231571128u, 287971239u, 0xEB1C5B0Au },
        { 901546666u, 1934544689u, 0x0774D6E4u },
        { 2022718444u, 2799181259u, 0x0B8FD048u },
        { 492008190u, 3673471477u, 0x02249989u },
        { 3561340000u, 66928175u, 0xFFFFFFFFu },
        { 1914683538u, 880724217u, 0x22C8A73Du },
        { 4233190420u, 906403027u, 0x4AB99F6Cu },
        { 2838282086u, 2509684797u, 0x12184BD6u },
        { 197562120u, 703307191u, 0x047E95ABu },
        { 1486029690u, 3053102017u, 0x07C9A31Du },
        { 3876063548u, 3226592475u, 0x133878B4u },
        { 2647417038u, 2554378117u, 0x1095309Du },
        { 574340784u, 3690026559u, 0x027D877Du },
        { 1095232354u, 920354697u, 0x130A4923u },
        { 1727980388u, 2386040291u, 0x0B965723u },
        { 3946706742u, 4183670733u, 0x0F18006Fu },
        { 3445222232u, 3324938183u, 0x10942DA1u },
        { 4257486922u, 4127095889u, 0x1081689Au },
        { 3690236556u, 630935531u, 0x5D94D1EBu },
        { 3894485662u, 1130166549u, 0x3722918Fu },
        { 596227328u, 3764867663u, 0x0288AADFu },
        { 123808306u, 3733240345u, 0x0087D6BBu },
        { 2845548212u, 3393303283u, 0x0D6AD060u },
        { 1747550982u, 3912336221u, 0x072596E2u },
        { 2523380648u, 4135835095u, 0x09C31384u },
        { 4258054426u, 1146312929u, 0x3B6EDC34u },
        { 3659186140u, 2387959547u, 0x18847FD2u },
        { 580827246u, 3402792613u, 0x02BB26D9u },
        { 3175391056u, 3239064159u, 0x0FAF7B3Bu },
        { 1971879170u, 2962454697u, 0x0AA664B9u },
        { 2425130500u, 4075058179u, 0x098597E3u },
        { 1759273686u, 3384478445u, 0x0851208Eu },
        { 4020568056u, 2377943015u, 0x1B0D6ABBu },
        { 376045034u, 3190962545u, 0x01E2B36Eu },
        { 1266657580u, 409014795u, 0x318CB2E0u },
        { 751968830u, 1835681845u, 0x068DE2BEu },
        { 2948693408u, 2010969711u, 0x1775FB6Fu },
        { 169534418u, 107002681u, 0x1959ADA5u },
        { 4151750996u, 2132891923u, 0x1F2502FAu },
        { 1468241574u, 2548258429u, 0x093802C6u },
        { 3842422856u, 820616695u, 0x4AEAF269u },
        { 3130576570u, 487857665u, 0x66ABFB27u },
        { 3513271932u, 1474259227u, 0x26211469u },
        { 1871208462u, 1244485061u, 0x180EBF7Cu },
        { 3868545008u, 1493081727u, 0x2974A787u },
        { 3769982626u, 2642772425u, 0x16D30C8Du },
    };
    for (const auto& c : cs)
        if (div32u_nonzero<28>(c.a, c.b) != c.r) return false;
    return true;
}
static_assert(div_u_bomb_q28());

static constexpr bool div_i_bomb_q28() {
    struct C { int32_t a, b, r; };
    constexpr C cs[] = {
        { 0, 1, 1 },
        { 0, 2, 1 },
        { 0, 3, 1 },
        { 0, -1, -1 },
        { 0, -2, -1 },
        { 0, 1, 1 },
        { 0, 2, 1 },
        { 0, 2, 1 },
        { 0, 1, 1 },
        { 0, 3, 1 },
        { 0, 4, 1 },
        { 0, 3, 1 },
        { 0, 5, 1 },
        { 0, 8, 1 },
        { 0, 7, 1 },
        { 0, 9, 1 },
        { 0, 16, 1 },
        { 0, 15, 1 },
        { 0, 17, 1 },
        { 0, 32, 1 },
        { 0, 31, 1 },
        { 0, 33, 1 },
        { 0, 64, 1 },
        { 0, 63, 1 },
        { 0, 65, 1 },
        { 0, 128, 1 },
        { 0, 127, 1 },
        { 0, 129, 1 },
        { 0, 256, 1 },
        { 0, 255, 1 },
        { 0, 257, 1 },
        { 0, 512, 1 },
        { 0, 511, 1 },
        { 0, 513, 1 },
        { 0, 1024, 1 },
        { 0, 1023, 1 },
        { 0, 1025, 1 },
        { 0, 2048, 1 },
        { 0, 2047, 1 },
        { 0, 2049, 1 },
        { -1663796742, 667285569, -669311698 },
        { -181312580, 1845251419, -26376203 },
        { -2129117362, -1334291451, 428340142 },
        { 287686960, 1724991167, 44768566 },
        { -1116425758, -910957559, 328981581 },
        { 258215396, 345378403, 200690510 },
        { -896916042, 357788749, -672922409 },
        { -23282216, 433784903, -14407538 },
        { 290860746, -128585519, -607201632 },
        { 1990165772, -194062229, -2147483648 },
        { -1501060834, 883078549, -456287779 },
        { -607168640, 1690460879, -96414885 },
        { 319983794, -1760739687, -48783472 },
        { -237606604, -2087924877, 30548052 },
        { 2114212230, 2107199453, 269328812 },
        { 832187944, -374376873, -596694845 },
        { -879265894, 973008225, -242573635 },
        { -1771087268, -1906702469, 249342846 },
        { -2054695186, -1804707035, 305619155 },
        { -695344688, 1064198879, -175395006 },
        { -1599700094, -225174231, 1907039817 },
        { 985987204, -668685181, -395812458 },
        { 1940771158, -421726355, -1235331358 },
        { -1989209480, -1712371609, 311833221 },
        { 1934972010, 737799665, 704005598 },
        { -1197087828, 1268701835, -253283166 },
        { -2019172162, 1352942773, -400621084 },
        { 1538678816, 46548719, 2147483647 },
        { 244157010, -1751023687, -37429761 },
        { -2835500, -1151422061, 661052 },
        { -541874906, -804822275, 180733613 },
        { -334468408, 564887159, -158940026 },
        { -443759302, 700445313, -170064284 },
        { -125296388, 845042075, -39801561 },
        { 531545742, 1246589509, 114460873 },
        { 1893585520, -1795485953, -283101905 },
        { 577021218, 634283593, 244201420 },
        { 904573732, -730080605, -332592951 },
        { 1736625398, 1614910093, 288667359 },
        { -1833748712, -634054521, 776342027 },
    };
    for (const auto& c : cs)
        if (div32i_nonzero<28>(c.a, c.b) != c.r) return false;
    return true;
}
static_assert(div_i_bomb_q28());

/* ============ div Q=31（N=3，容差 4 ulp） ============ */
    static_assert(div32u_nonzero<31>(0u, 1u) == 0x00000001u);
    static_assert(div32u_nonzero<31>(0u, 2u) == 0x00000001u);
    static_assert(div32u_nonzero<31>(0u, 3u) == 0x00000001u);
    static_assert(div32u_nonzero<31>(0u, 4294967295u) == 0x00000001u);
    static_assert(div32u_nonzero<31>(0u, 4294967294u) == 0x00000001u);
    static_assert(div32u_nonzero<31>(0u, 1u) == 0x00000001u);
    static_assert(div32u_nonzero<31>(0u, 2u) == 0x00000001u);
    static_assert(div32u_nonzero<31>(0u, 2u) == 0x00000001u);
    static_assert(div32u_nonzero<31>(0u, 1u) == 0x00000001u);
    static_assert(div32u_nonzero<31>(0u, 3u) == 0x00000001u);
    static_assert(div32u_nonzero<31>(0u, 4u) == 0x00000001u);
    static_assert(div32u_nonzero<31>(0u, 3u) == 0x00000001u);
    static_assert(div32u_nonzero<31>(0u, 5u) == 0x00000001u);
    static_assert(div32u_nonzero<31>(0u, 8u) == 0x00000001u);
    static_assert(div32u_nonzero<31>(0u, 7u) == 0x00000001u);
    static_assert(div32u_nonzero<31>(0u, 9u) == 0x00000001u);
    static_assert(div32u_nonzero<31>(0u, 16u) == 0x00000001u);
    static_assert(div32u_nonzero<31>(0u, 15u) == 0x00000001u);
    static_assert(div32u_nonzero<31>(0u, 17u) == 0x00000001u);
    static_assert(div32u_nonzero<31>(0u, 32u) == 0x00000001u);
    static_assert(div32u_nonzero<31>(0u, 31u) == 0x00000001u);
    static_assert(div32u_nonzero<31>(0u, 33u) == 0x00000001u);
    static_assert(div32u_nonzero<31>(0u, 64u) == 0x00000001u);
    static_assert(div32u_nonzero<31>(0u, 63u) == 0x00000001u);
    static_assert(div32u_nonzero<31>(0u, 65u) == 0x00000001u);
    static_assert(div32u_nonzero<31>(0u, 128u) == 0x00000001u);
    static_assert(div32u_nonzero<31>(0u, 127u) == 0x00000001u);
    static_assert(div32u_nonzero<31>(0u, 129u) == 0x00000001u);
    static_assert(div32u_nonzero<31>(0u, 256u) == 0x00000001u);
    static_assert(div32u_nonzero<31>(0u, 255u) == 0x00000001u);
    static_assert(div32u_nonzero<31>(0u, 257u) == 0x00000001u);
    static_assert(div32u_nonzero<31>(0u, 512u) == 0x00000001u);
    static_assert(div32u_nonzero<31>(0u, 511u) == 0x00000001u);
    static_assert(div32u_nonzero<31>(0u, 513u) == 0x00000001u);
    static_assert(div32u_nonzero<31>(0u, 1024u) == 0x00000001u);
    static_assert(div32u_nonzero<31>(0u, 1023u) == 0x00000001u);
    static_assert(div32u_nonzero<31>(0u, 1025u) == 0x00000001u);
    static_assert(div32u_nonzero<31>(0u, 2048u) == 0x00000001u);
    static_assert(div32u_nonzero<31>(0u, 2047u) == 0x00000001u);
    static_assert(div32u_nonzero<31>(0u, 2049u) == 0x00000001u);
    static_assert(div32u_nonzero<31>(0u, 4096u) == 0x00000001u);
    static_assert(div32u_nonzero<31>(0u, 4095u) == 0x00000001u);
    static_assert(div32u_nonzero<31>(0u, 4097u) == 0x00000001u);
    static_assert(div32u_nonzero<31>(0u, 8192u) == 0x00000001u);
    static_assert(div32u_nonzero<31>(0u, 8191u) == 0x00000001u);
    static_assert(div32u_nonzero<31>(2u, 1u) == 0xFFFFFFFFu);
    static_assert(div32u_nonzero<31>(2u, 1u) == 0xFFFFFFFFu);
    static_assert(div32u_nonzero<31>(3u, 1u) == 0xFFFFFFFFu);
    static_assert(div32u_nonzero<31>(4u, 1u) == 0xFFFFFFFFu);
    static_assert(div32u_nonzero<31>(5u, 1u) == 0xFFFFFFFFu);
    static_assert(div32i_nonzero<31>(0, 1) == 1);
    static_assert(div32i_nonzero<31>(0, 2) == 1);
    static_assert(div32i_nonzero<31>(0, 3) == 1);
    static_assert(div32i_nonzero<31>(0, -1) == -1);
    static_assert(div32i_nonzero<31>(0, -2) == -1);
    static_assert(div32i_nonzero<31>(0, 1) == 1);
    static_assert(div32i_nonzero<31>(0, 2) == 1);
    static_assert(div32i_nonzero<31>(0, 2) == 1);
    static_assert(div32i_nonzero<31>(0, 1) == 1);
    static_assert(div32i_nonzero<31>(0, 3) == 1);
    static_assert(div32i_nonzero<31>(0, 4) == 1);
    static_assert(div32i_nonzero<31>(0, 3) == 1);
    static_assert(div32i_nonzero<31>(0, 5) == 1);
    static_assert(div32i_nonzero<31>(0, 8) == 1);
    static_assert(div32i_nonzero<31>(0, 7) == 1);
    static_assert(div32i_nonzero<31>(0, 9) == 1);
    static_assert(div32i_nonzero<31>(0, 16) == 1);
    static_assert(div32i_nonzero<31>(0, 15) == 1);
    static_assert(div32i_nonzero<31>(0, 17) == 1);
    static_assert(div32i_nonzero<31>(0, 32) == 1);
static constexpr bool div_u_bomb_q31() {
    struct C { uint32_t a, b, r; };
    constexpr C cs[] = {
        { 0u, 1u, 0x00000001u },
        { 0u, 2u, 0x00000001u },
        { 0u, 3u, 0x00000001u },
        { 0u, 4294967295u, 0x00000001u },
        { 0u, 4294967294u, 0x00000001u },
        { 0u, 1u, 0x00000001u },
        { 0u, 2u, 0x00000001u },
        { 0u, 2u, 0x00000001u },
        { 0u, 1u, 0x00000001u },
        { 0u, 3u, 0x00000001u },
        { 0u, 4u, 0x00000001u },
        { 0u, 3u, 0x00000001u },
        { 0u, 5u, 0x00000001u },
        { 0u, 8u, 0x00000001u },
        { 0u, 7u, 0x00000001u },
        { 0u, 9u, 0x00000001u },
        { 0u, 16u, 0x00000001u },
        { 0u, 15u, 0x00000001u },
        { 0u, 17u, 0x00000001u },
        { 0u, 32u, 0x00000001u },
        { 0u, 31u, 0x00000001u },
        { 0u, 33u, 0x00000001u },
        { 0u, 64u, 0x00000001u },
        { 0u, 63u, 0x00000001u },
        { 0u, 65u, 0x00000001u },
        { 0u, 128u, 0x00000001u },
        { 0u, 127u, 0x00000001u },
        { 0u, 129u, 0x00000001u },
        { 0u, 256u, 0x00000001u },
        { 0u, 255u, 0x00000001u },
        { 0u, 257u, 0x00000001u },
        { 0u, 512u, 0x00000001u },
        { 0u, 511u, 0x00000001u },
        { 0u, 513u, 0x00000001u },
        { 0u, 1024u, 0x00000001u },
        { 0u, 1023u, 0x00000001u },
        { 0u, 1025u, 0x00000001u },
        { 0u, 2048u, 0x00000001u },
        { 0u, 2047u, 0x00000001u },
        { 0u, 2049u, 0x00000001u },
        { 0u, 4096u, 0x00000001u },
        { 0u, 4095u, 0x00000001u },
        { 0u, 4097u, 0x00000001u },
        { 0u, 8192u, 0x00000001u },
        { 0u, 8191u, 0x00000001u },
        { 0u, 8193u, 0x00000001u },
        { 0u, 16384u, 0x00000001u },
        { 0u, 16383u, 0x00000001u },
        { 0u, 16385u, 0x00000001u },
        { 0u, 32768u, 0x00000001u },
        { 0u, 32767u, 0x00000001u },
        { 0u, 32769u, 0x00000001u },
        { 0u, 65536u, 0x00000001u },
        { 0u, 65535u, 0x00000001u },
        { 0u, 65537u, 0x00000001u },
        { 0u, 131072u, 0x00000001u },
        { 0u, 131071u, 0x00000001u },
        { 0u, 131073u, 0x00000001u },
        { 0u, 262144u, 0x00000001u },
        { 0u, 262143u, 0x00000001u },
        { 6u, 2u, 0xFFFFFFFFu },
        { 6u, 3u, 0xFFFFFFFFu },
        { 6u, 4u, 0xBFFFFFFFu },
        { 10u, 4u, 0xFFFFFFFFu },
        { 11u, 4u, 0xFFFFFFFFu },
        { 10u, 5u, 0xFFFFFFFFu },
        { 11u, 5u, 0xFFFFFFFFu },
        { 12u, 5u, 0xFFFFFFFFu },
        { 13u, 5u, 0xFFFFFFFFu },
        { 14u, 8u, 0xDFFFFFFFu },
        { 18u, 8u, 0xFFFFFFFFu },
        { 13u, 8u, 0xCFFFFFFFu },
        { 19u, 8u, 0xFFFFFFFFu },
        { 14u, 7u, 0xFFFFFFFFu },
        { 13u, 7u, 0xEDB6DB6Eu },
        { 12u, 7u, 0xDB6DB6DCu },
        { 11u, 7u, 0xC9249249u },
        { 18u, 9u, 0xFFFFFFFFu },
        { 19u, 9u, 0xFFFFFFFFu },
        { 20u, 9u, 0xFFFFFFFFu },
        { 21u, 9u, 0xFFFFFFFFu },
        { 30u, 16u, 0xEFFFFFFFu },
        { 34u, 16u, 0xFFFFFFFFu },
        { 29u, 16u, 0xE7FFFFFFu },
        { 35u, 16u, 0xFFFFFFFFu },
        { 30u, 15u, 0xFFFFFFFFu },
        { 29u, 15u, 0xF7777777u },
        { 28u, 15u, 0xEEEEEEEFu },
        { 27u, 15u, 0xE6666666u },
        { 34u, 17u, 0xFFFFFFFFu },
        { 35u, 17u, 0xFFFFFFFFu },
        { 36u, 17u, 0xFFFFFFFFu },
        { 37u, 17u, 0xFFFFFFFFu },
        { 62u, 32u, 0xF7FFFFFFu },
        { 66u, 32u, 0xFFFFFFFFu },
        { 61u, 32u, 0xF3FFFFFFu },
        { 67u, 32u, 0xFFFFFFFFu },
        { 62u, 31u, 0xFFFFFFFFu },
        { 61u, 31u, 0xFBDEF7BEu },
        { 60u, 31u, 0xF7BDEF7Cu },
        { 59u, 31u, 0xF39CE73Au },
        { 66u, 33u, 0xFFFFFFFFu },
        { 67u, 33u, 0xFFFFFFFFu },
        { 68u, 33u, 0xFFFFFFFFu },
        { 69u, 33u, 0xFFFFFFFFu },
        { 126u, 64u, 0xFBFFFFFFu },
        { 130u, 64u, 0xFFFFFFFFu },
        { 125u, 64u, 0xF9FFFFFFu },
        { 131u, 64u, 0xFFFFFFFFu },
        { 126u, 63u, 0xFFFFFFFFu },
        { 125u, 63u, 0xFDF7DF7Eu },
        { 124u, 63u, 0xFBEFBEFCu },
        { 123u, 63u, 0xF9E79E7Au },
        { 130u, 65u, 0xFFFFFFFFu },
        { 131u, 65u, 0xFFFFFFFFu },
        { 132u, 65u, 0xFFFFFFFFu },
        { 133u, 65u, 0xFFFFFFFFu },
        { 254u, 128u, 0xFDFFFFFFu },
        { 258u, 128u, 0xFFFFFFFFu },
        { 253u, 128u, 0xFCFFFFFFu },
        { 259u, 128u, 0xFFFFFFFFu },
        { 254u, 127u, 0xFFFFFFFFu },
        { 253u, 127u, 0xFEFDFBF8u },
        { 252u, 127u, 0xFDFBF7F0u },
        { 251u, 127u, 0xFCF9F3E8u },
        { 258u, 129u, 0xFFFFFFFFu },
        { 259u, 129u, 0xFFFFFFFFu },
        { 260u, 129u, 0xFFFFFFFFu },
        { 261u, 129u, 0xFFFFFFFFu },
        { 510u, 256u, 0xFEFFFFFFu },
        { 514u, 256u, 0xFFFFFFFFu },
        { 509u, 256u, 0xFE7FFFFFu },
        { 515u, 256u, 0xFFFFFFFFu },
        { 510u, 255u, 0xFFFFFFFFu },
        { 509u, 255u, 0xFF7F7F7Fu },
        { 508u, 255u, 0xFEFEFEFFu },
        { 507u, 255u, 0xFE7E7E7Eu },
        { 514u, 257u, 0xFFFFFFFFu },
        { 515u, 257u, 0xFFFFFFFFu },
        { 516u, 257u, 0xFFFFFFFFu },
        { 517u, 257u, 0xFFFFFFFFu },
        { 1022u, 512u, 0xFF7FFFFFu },
        { 1026u, 512u, 0xFFFFFFFFu },
        { 1021u, 512u, 0xFF3FFFFFu },
        { 1027u, 512u, 0xFFFFFFFFu },
        { 1022u, 511u, 0xFFFFFFFFu },
        { 1021u, 511u, 0xFFBFDFF0u },
        { 1020u, 511u, 0xFF7FBFE0u },
        { 1019u, 511u, 0xFF3F9FD0u },
        { 1026u, 513u, 0xFFFFFFFFu },
        { 1027u, 513u, 0xFFFFFFFFu },
        { 1028u, 513u, 0xFFFFFFFFu },
        { 1029u, 513u, 0xFFFFFFFFu },
        { 2046u, 1024u, 0xFFBFFFFFu },
        { 2050u, 1024u, 0xFFFFFFFFu },
        { 2045u, 1024u, 0xFF9FFFFFu },
        { 2051u, 1024u, 0xFFFFFFFFu },
        { 2046u, 1023u, 0xFFFFFFFFu },
        { 2045u, 1023u, 0xFFDFF7FEu },
        { 2044u, 1023u, 0xFFBFEFFCu },
        { 2043u, 1023u, 0xFF9FE7FAu },
        { 2050u, 1025u, 0xFFFFFFFFu },
        { 2051u, 1025u, 0xFFFFFFFFu },
        { 2052u, 1025u, 0xFFFFFFFFu },
        { 2053u, 1025u, 0xFFFFFFFFu },
        { 4094u, 2048u, 0xFFDFFFFFu },
        { 4098u, 2048u, 0xFFFFFFFFu },
        { 4093u, 2048u, 0xFFCFFFFFu },
        { 4099u, 2048u, 0xFFFFFFFFu },
        { 4094u, 2047u, 0xFFFFFFFFu },
        { 4093u, 2047u, 0xFFEFFE00u },
        { 4092u, 2047u, 0xFFDFFC00u },
        { 4091u, 2047u, 0xFFCFF9FFu },
        { 4098u, 2049u, 0xFFFFFFFFu },
        { 4099u, 2049u, 0xFFFFFFFFu },
        { 4100u, 2049u, 0xFFFFFFFFu },
        { 4101u, 2049u, 0xFFFFFFFFu },
        { 8190u, 4096u, 0xFFEFFFFFu },
        { 8194u, 4096u, 0xFFFFFFFFu },
        { 8189u, 4096u, 0xFFE7FFFFu },
        { 8195u, 4096u, 0xFFFFFFFFu },
        { 8190u, 4095u, 0xFFFFFFFFu },
        { 8189u, 4095u, 0xFFF7FF80u },
        { 8188u, 4095u, 0xFFEFFF00u },
        { 8187u, 4095u, 0xFFE7FE80u },
        { 8194u, 4097u, 0xFFFFFFFFu },
        { 8195u, 4097u, 0xFFFFFFFFu },
        { 8196u, 4097u, 0xFFFFFFFFu },
        { 8197u, 4097u, 0xFFFFFFFFu },
        { 16382u, 8192u, 0xFFF7FFFFu },
        { 16386u, 8192u, 0xFFFFFFFFu },
        { 16381u, 8192u, 0xFFF3FFFFu },
        { 16387u, 8192u, 0xFFFFFFFFu },
        { 16382u, 8191u, 0xFFFFFFFFu },
        { 16381u, 8191u, 0xFFFBFFE0u },
        { 16380u, 8191u, 0xFFF7FFC0u },
        { 16379u, 8191u, 0xFFF3FFA0u },
        { 16386u, 8193u, 0xFFFFFFFFu },
        { 16387u, 8193u, 0xFFFFFFFFu },
        { 16388u, 8193u, 0xFFFFFFFFu },
        { 16389u, 8193u, 0xFFFFFFFFu },
        { 32766u, 16384u, 0xFFFBFFFFu },
        { 32770u, 16384u, 0xFFFFFFFFu },
        { 32765u, 16384u, 0xFFF9FFFFu },
        { 32771u, 16384u, 0xFFFFFFFFu },
        { 32766u, 16383u, 0xFFFFFFFFu },
        { 32765u, 16383u, 0xFFFDFFF8u },
        { 32764u, 16383u, 0xFFFBFFF0u },
        { 32763u, 16383u, 0xFFF9FFE8u },
        { 32770u, 16385u, 0xFFFFFFFFu },
        { 32771u, 16385u, 0xFFFFFFFFu },
        { 32772u, 16385u, 0xFFFFFFFFu },
        { 32773u, 16385u, 0xFFFFFFFFu },
        { 65534u, 32768u, 0xFFFDFFFFu },
        { 65538u, 32768u, 0xFFFFFFFFu },
        { 65533u, 32768u, 0xFFFCFFFFu },
        { 65539u, 32768u, 0xFFFFFFFFu },
        { 65534u, 32767u, 0xFFFFFFFFu },
        { 65533u, 32767u, 0xFFFEFFFEu },
        { 65532u, 32767u, 0xFFFDFFFCu },
        { 65531u, 32767u, 0xFFFCFFFAu },
        { 65538u, 32769u, 0xFFFFFFFFu },
        { 65539u, 32769u, 0xFFFFFFFFu },
        { 65540u, 32769u, 0xFFFFFFFFu },
        { 65541u, 32769u, 0xFFFFFFFFu },
        { 131070u, 65536u, 0xFFFEFFFFu },
        { 131074u, 65536u, 0xFFFFFFFFu },
        { 131069u, 65536u, 0xFFFE7FFFu },
        { 131075u, 65536u, 0xFFFFFFFFu },
        { 131070u, 65535u, 0xFFFFFFFFu },
        { 131069u, 65535u, 0xFFFF7FFFu },
        { 131068u, 65535u, 0xFFFEFFFFu },
        { 131067u, 65535u, 0xFFFE7FFEu },
        { 131074u, 65537u, 0xFFFFFFFFu },
        { 131075u, 65537u, 0xFFFFFFFFu },
        { 131076u, 65537u, 0xFFFFFFFFu },
        { 131077u, 65537u, 0xFFFFFFFFu },
        { 262142u, 131072u, 0xFFFF7FFFu },
        { 262146u, 131072u, 0xFFFFFFFFu },
        { 262141u, 131072u, 0xFFFF3FFFu },
        { 262147u, 131072u, 0xFFFFFFFFu },
        { 262142u, 131071u, 0xFFFFFFFFu },
        { 262141u, 131071u, 0xFFFFC000u },
        { 262140u, 131071u, 0xFFFF8000u },
        { 262139u, 131071u, 0xFFFF4000u },
        { 262146u, 131073u, 0xFFFFFFFFu },
        { 262147u, 131073u, 0xFFFFFFFFu },
        { 262148u, 131073u, 0xFFFFFFFFu },
        { 262149u, 131073u, 0xFFFFFFFFu },
        { 524286u, 262144u, 0xFFFFBFFFu },
        { 524290u, 262144u, 0xFFFFFFFFu },
        { 524285u, 262144u, 0xFFFF9FFFu },
        { 524291u, 262144u, 0xFFFFFFFFu },
        { 524286u, 262143u, 0xFFFFFFFFu },
        { 524285u, 262143u, 0xFFFFE000u },
        { 524284u, 262143u, 0xFFFFC000u },
        { 524283u, 262143u, 0xFFFFA000u },
        { 524290u, 262145u, 0xFFFFFFFFu },
        { 524291u, 262145u, 0xFFFFFFFFu },
        { 524292u, 262145u, 0xFFFFFFFFu },
        { 524293u, 262145u, 0xFFFFFFFFu },
        { 1048574u, 524288u, 0xFFFFDFFFu },
        { 1048578u, 524288u, 0xFFFFFFFFu },
        { 1048573u, 524288u, 0xFFFFCFFFu },
        { 1048579u, 524288u, 0xFFFFFFFFu },
        { 1048574u, 524287u, 0xFFFFFFFFu },
        { 1048573u, 524287u, 0xFFFFF000u },
        { 1048572u, 524287u, 0xFFFFE000u },
        { 1048571u, 524287u, 0xFFFFD000u },
        { 1048578u, 524289u, 0xFFFFFFFFu },
        { 1048579u, 524289u, 0xFFFFFFFFu },
        { 1048580u, 524289u, 0xFFFFFFFFu },
        { 1048581u, 524289u, 0xFFFFFFFFu },
        { 2097150u, 1048576u, 0xFFFFEFFFu },
        { 2097154u, 1048576u, 0xFFFFFFFFu },
        { 2097149u, 1048576u, 0xFFFFE7FFu },
        { 2097155u, 1048576u, 0xFFFFFFFFu },
        { 2097150u, 1048575u, 0xFFFFFFFFu },
        { 2097149u, 1048575u, 0xFFFFF800u },
        { 2097148u, 1048575u, 0xFFFFF000u },
        { 2097147u, 1048575u, 0xFFFFE800u },
        { 2097154u, 1048577u, 0xFFFFFFFFu },
        { 2097155u, 1048577u, 0xFFFFFFFFu },
        { 2097156u, 1048577u, 0xFFFFFFFFu },
        { 2097157u, 1048577u, 0xFFFFFFFFu },
        { 4194302u, 2097152u, 0xFFFFF7FFu },
        { 4194306u, 2097152u, 0xFFFFFFFFu },
        { 4194301u, 2097152u, 0xFFFFF3FFu },
        { 4194307u, 2097152u, 0xFFFFFFFFu },
        { 4194302u, 2097151u, 0xFFFFFFFFu },
        { 4194301u, 2097151u, 0xFFFFFC00u },
        { 4194300u, 2097151u, 0xFFFFF800u },
        { 4194299u, 2097151u, 0xFFFFF400u },
        { 4194306u, 2097153u, 0xFFFFFFFFu },
        { 4194307u, 2097153u, 0xFFFFFFFFu },
        { 4194308u, 2097153u, 0xFFFFFFFFu },
        { 4194309u, 2097153u, 0xFFFFFFFFu },
        { 8388606u, 4194304u, 0xFFFFFBFFu },
        { 8388610u, 4194304u, 0xFFFFFFFFu },
        { 8388605u, 4194304u, 0xFFFFF9FFu },
        { 8388611u, 4194304u, 0xFFFFFFFFu },
        { 8388606u, 4194303u, 0xFFFFFFFFu },
        { 8388605u, 4194303u, 0xFFFFFE00u },
        { 8388604u, 4194303u, 0xFFFFFC00u },
        { 8388603u, 4194303u, 0xFFFFFA00u },
        { 8388610u, 4194305u, 0xFFFFFFFFu },
        { 8388611u, 4194305u, 0xFFFFFFFFu },
        { 8388612u, 4194305u, 0xFFFFFFFFu },
        { 8388613u, 4194305u, 0xFFFFFFFFu },
        { 16777214u, 8388608u, 0xFFFFFDFFu },
        { 16777218u, 8388608u, 0xFFFFFFFFu },
        { 16777213u, 8388608u, 0xFFFFFCFFu },
        { 16777219u, 8388608u, 0xFFFFFFFFu },
        { 16777214u, 8388607u, 0xFFFFFFFFu },
        { 16777213u, 8388607u, 0xFFFFFF00u },
        { 16777212u, 8388607u, 0xFFFFFE00u },
        { 16777211u, 8388607u, 0xFFFFFD00u },
        { 16777218u, 8388609u, 0xFFFFFFFFu },
        { 16777219u, 8388609u, 0xFFFFFFFFu },
        { 16777220u, 8388609u, 0xFFFFFFFFu },
        { 16777221u, 8388609u, 0xFFFFFFFFu },
        { 33554430u, 16777216u, 0xFFFFFEFFu },
        { 33554434u, 16777216u, 0xFFFFFFFFu },
        { 33554429u, 16777216u, 0xFFFFFE7Fu },
        { 33554435u, 16777216u, 0xFFFFFFFFu },
        { 33554430u, 16777215u, 0xFFFFFFFFu },
        { 33554429u, 16777215u, 0xFFFFFF80u },
        { 33554428u, 16777215u, 0xFFFFFF00u },
        { 33554427u, 16777215u, 0xFFFFFE80u },
        { 33554434u, 16777217u, 0xFFFFFFFFu },
        { 33554435u, 16777217u, 0xFFFFFFFFu },
        { 33554436u, 16777217u, 0xFFFFFFFFu },
        { 33554437u, 16777217u, 0xFFFFFFFFu },
        { 67108862u, 33554432u, 0xFFFFFF7Fu },
        { 67108866u, 33554432u, 0xFFFFFFFFu },
        { 67108861u, 33554432u, 0xFFFFFF3Fu },
        { 67108867u, 33554432u, 0xFFFFFFFFu },
        { 67108862u, 33554431u, 0xFFFFFFFFu },
        { 67108861u, 33554431u, 0xFFFFFFC0u },
        { 67108860u, 33554431u, 0xFFFFFF80u },
        { 67108859u, 33554431u, 0xFFFFFF40u },
        { 67108866u, 33554433u, 0xFFFFFFFFu },
        { 67108867u, 33554433u, 0xFFFFFFFFu },
        { 67108868u, 33554433u, 0xFFFFFFFFu },
        { 67108869u, 33554433u, 0xFFFFFFFFu },
        { 134217726u, 67108864u, 0xFFFFFFBFu },
        { 134217730u, 67108864u, 0xFFFFFFFFu },
        { 134217725u, 67108864u, 0xFFFFFF9Fu },
        { 134217731u, 67108864u, 0xFFFFFFFFu },
        { 134217726u, 67108863u, 0xFFFFFFFFu },
        { 134217725u, 67108863u, 0xFFFFFFE0u },
        { 134217724u, 67108863u, 0xFFFFFFC0u },
        { 134217723u, 67108863u, 0xFFFFFFA0u },
        { 134217730u, 67108865u, 0xFFFFFFFFu },
        { 134217731u, 67108865u, 0xFFFFFFFFu },
        { 134217732u, 67108865u, 0xFFFFFFFFu },
        { 134217733u, 67108865u, 0xFFFFFFFFu },
        { 268435454u, 134217728u, 0xFFFFFFDFu },
        { 268435458u, 134217728u, 0xFFFFFFFFu },
        { 268435453u, 134217728u, 0xFFFFFFCFu },
        { 268435459u, 134217728u, 0xFFFFFFFFu },
        { 268435454u, 134217727u, 0xFFFFFFFFu },
        { 268435453u, 134217727u, 0xFFFFFFF0u },
        { 268435452u, 134217727u, 0xFFFFFFE0u },
        { 268435451u, 134217727u, 0xFFFFFFD0u },
        { 268435458u, 134217729u, 0xFFFFFFFFu },
        { 268435459u, 134217729u, 0xFFFFFFFFu },
        { 268435460u, 134217729u, 0xFFFFFFFFu },
        { 268435461u, 134217729u, 0xFFFFFFFFu },
        { 536870910u, 268435456u, 0xFFFFFFEFu },
        { 536870914u, 268435456u, 0xFFFFFFFFu },
        { 536870909u, 268435456u, 0xFFFFFFE7u },
        { 536870915u, 268435456u, 0xFFFFFFFFu },
        { 536870910u, 268435455u, 0xFFFFFFFFu },
        { 536870909u, 268435455u, 0xFFFFFFF8u },
        { 536870908u, 268435455u, 0xFFFFFFF0u },
        { 536870907u, 268435455u, 0xFFFFFFE8u },
        { 536870914u, 268435457u, 0xFFFFFFFFu },
        { 536870915u, 268435457u, 0xFFFFFFFFu },
        { 536870916u, 268435457u, 0xFFFFFFFFu },
        { 536870917u, 268435457u, 0xFFFFFFFFu },
        { 1073741822u, 536870912u, 0xFFFFFFF7u },
        { 1073741826u, 536870912u, 0xFFFFFFFFu },
        { 1073741821u, 536870912u, 0xFFFFFFF3u },
        { 1073741827u, 536870912u, 0xFFFFFFFFu },
        { 1073741822u, 536870911u, 0xFFFFFFFFu },
        { 1073741821u, 536870911u, 0xFFFFFFFCu },
        { 1073741820u, 536870911u, 0xFFFFFFF8u },
        { 1073741819u, 536870911u, 0xFFFFFFF4u },
        { 1073741826u, 536870913u, 0xFFFFFFFFu },
        { 1073741827u, 536870913u, 0xFFFFFFFFu },
        { 1073741828u, 536870913u, 0xFFFFFFFFu },
        { 1073741829u, 536870913u, 0xFFFFFFFFu },
        { 2147483646u, 1073741824u, 0xFFFFFFFBu },
        { 2147483650u, 1073741824u, 0xFFFFFFFFu },
        { 2147483645u, 1073741824u, 0xFFFFFFF9u },
        { 2147483651u, 1073741824u, 0xFFFFFFFFu },
        { 2147483646u, 1073741823u, 0xFFFFFFFFu },
        { 2147483645u, 1073741823u, 0xFFFFFFFEu },
        { 2147483644u, 1073741823u, 0xFFFFFFFCu },
        { 2147483643u, 1073741823u, 0xFFFFFFFAu },
        { 2147483650u, 1073741825u, 0xFFFFFFFFu },
        { 2147483651u, 1073741825u, 0xFFFFFFFFu },
        { 2147483652u, 1073741825u, 0xFFFFFFFFu },
        { 2147483653u, 1073741825u, 0xFFFFFFFFu },
        { 4294967293u, 2147483648u, 0xFFFFFFFCu },
        { 4294967293u, 2147483647u, 0xFFFFFFFEu },
        { 4294967292u, 2147483647u, 0xFFFFFFFDu },
        { 4294967291u, 2147483647u, 0xFFFFFFFCu },
        { 3432032859u, 3696203854u, 0x76DA0AB0u },
        { 4216977669u, 883606064u, 0xFFFFFFFFu },
        { 900821951u, 2184157922u, 0x34CAA6DAu },
        { 3039156489u, 2482446052u, 0x9CB48362u },
        { 1021250403u, 1440849590u, 0x5AB96ADEu },
        { 1706733901u, 2231295704u, 0x61E879BAu },
        { 2625230151u, 536033226u, 0xFFFFFFFFu },
        { 2926020049u, 3919689228u, 0x5F8D140Au },
        { 3340793195u, 765671966u, 0xFFFFFFFFu },
        { 2992872085u, 4048722048u, 0x5E9E909Cu },
        { 521392079u, 2843064754u, 0x17795A01u },
        { 349336473u, 3150690868u, 0x0E31308Fu },
        { 3688564851u, 1426590342u, 0xFFFFFFFFu },
        { 3473396957u, 3204615976u, 0x8ABC5A4Fu },
        { 36143959u, 941932698u, 0x04E960B7u },
        { 3809198689u, 2757479260u, 0xB0D1EA51u },
        { 301524091u, 420982766u, 0x5BADB488u },
        { 777945125u, 2434753232u, 0x28E5EF21u },
        { 1325469663u, 3527535746u, 0x30188EF4u },
        { 3774648873u, 237799812u, 0xFFFFFFFFu },
        { 3343395203u, 3639462486u, 0x759659A2u },
        { 1554168941u, 49132408u, 0xFFFFFFFFu },
        { 2081461607u, 2304957802u, 0x7396B552u },
        { 2152858353u, 2005701804u, 0x896428ACu },
        { 1358624651u, 205126078u, 0xFFFFFFFFu },
        { 2752752053u, 308683040u, 0xFFFFFFFFu },
        { 2775200751u, 3908121426u, 0x5AE4EC67u },
        { 3372037305u, 2227080404u, 0xC1CE3F5Du },
        { 3156700819u, 2579488294u, 0x9CA48035u },
        { 3245631485u, 1521830856u, 0xFFFFFFFFu },
        { 1430653815u, 3031076410u, 0x3C6A578Au },
        { 1437812609u, 3799585276u, 0x306FD6A5u },
        { 508014235u, 2111248270u, 0x1ECCB96Au },
        { 2827753285u, 515625840u, 0xFFFFFFFFu },
        { 3699391487u, 4146105890u, 0x7235792Au },
        { 1617779529u, 4167484452u, 0x31B03D45u },
        { 1975113635u, 3236644342u, 0x4E1C2E24u },
        { 1487263629u, 596531224u, 0xFFFFFFFFu },
        { 991487367u, 1614336778u, 0x4E9D541Cu },
        { 3739783185u, 1806058316u, 0xFFFFFFFFu },
        { 440404395u, 3187411294u, 0x11AF8D61u },
        { 3239102677u, 1526036928u, 0xFFFFFFFFu },
        { 2561943567u, 4088200434u, 0x5036A683u },
        { 2938504665u, 1900687220u, 0xC5E40E51u },
        { 3179308211u, 3105685958u, 0x8308C945u },
        { 3047164701u, 1575868520u, 0xF7819032u },
        { 1293558679u, 126528474u, 0xFFFFFFFFu },
        { 3555384481u, 4040763548u, 0x709FE31Eu },
        { 4219799739u, 3321220910u, 0xA2A19AC1u },
        { 4079664741u, 3072857104u, 0xA9F04937u },
        { 2025256991u, 2461237186u, 0x6953856Fu },
        { 3242210409u, 1993199300u, 0xD0359E98u },
        { 2067535299u, 4265742742u, 0x3E0A1C3Cu },
        { 873202349u, 4253600952u, 0x1A46CB19u },
        { 756729255u, 3411876010u, 0x1C63B42Cu },
        { 3102944561u, 4145463788u, 0x5FCF5C73u },
        { 2667031499u, 139553022u, 0xFFFFFFFFu },
        { 1419966453u, 3198722656u, 0x38D2434Fu },
        { 628730927u, 361830034u, 0xDE6B0A69u },
        { 924116729u, 1603707412u, 0x49C2287Du },
    };
    for (const auto& c : cs)
        if (div32u_nonzero<31>(c.a, c.b) != c.r) return false;
    return true;
}
static_assert(div_u_bomb_q31());

static constexpr bool div_i_bomb_q31() {
    struct C { int32_t a, b, r; };
    constexpr C cs[] = {
        { 0, 1, 1 },
        { 0, 2, 1 },
        { 0, 3, 1 },
        { 0, -1, -1 },
        { 0, -2, -1 },
        { 0, 1, 1 },
        { 0, 2, 1 },
        { 0, 2, 1 },
        { 0, 1, 1 },
        { 0, 3, 1 },
        { 0, 4, 1 },
        { 0, 3, 1 },
        { 0, 5, 1 },
        { 0, 8, 1 },
        { 0, 7, 1 },
        { 0, 9, 1 },
        { 0, 16, 1 },
        { 0, 15, 1 },
        { 0, 17, 1 },
        { 0, 32, 1 },
        { 0, 31, 1 },
        { 0, 33, 1 },
        { 0, 64, 1 },
        { 0, 63, 1 },
        { 0, 65, 1 },
        { 0, 128, 1 },
        { 0, 127, 1 },
        { 0, 129, 1 },
        { 0, 256, 1 },
        { 0, 255, 1 },
        { 0, 257, 1 },
        { 0, 512, 1 },
        { 0, 511, 1 },
        { 0, 513, 1 },
        { 0, 1024, 1 },
        { 0, 1023, 1 },
        { 0, 1025, 1 },
        { 0, 2048, 1 },
        { 0, 2047, 1 },
        { 0, 2049, 1 },
        { -444796327, -999996940, 955195763 },
        { -1947196109, 2109823046, -1981953800 },
        { 636272541, 930419432, 1468568724 },
        { -1402672105, -1817744806, 1657116775 },
        { -1745233631, -851506404, 2147483647 },
        { 424368443, 1044477358, 872517040 },
        { -2003795227, -720953712, 2147483647 },
        { 2074169503, -632517054, -2147483648 },
        { -1244053271, -1452768956, 1838960040 },
        { 58390083, -852555754, -147077477 },
        { -1703094483, -1488345288, 2147483647 },
        { -588861913, 755791658, -1673174501 },
        { -450344527, -1408220052, 686758797 },
        { 722541643, -1038504066, -1494116793 },
        { 1615912053, 253054176, 2147483647 },
        { 1839801519, 1966130450, 2009502309 },
        { -835185799, 1247343764, -1437893786 },
        { 1954802515, 2141522918, 1960243527 },
        { 2100277949, -965300344, -2147483648 },
        { 1166070839, -262727686, -2147483648 },
        { -1742881215, 2111386044, -1772678626 },
        { -1733459109, 1510522190, -2147483648 },
        { 2000714245, 1798205232, 2147483647 },
        { -827728705, -1091498014, 1628526883 },
        { 1966238217, -149185564, -2147483648 },
        { -2058615709, 227566518, -2147483648 },
        { 204362317, -651088936, -674047292 },
        { 780426823, -1027322678, -1631380167 },
        { 1066612433, 538891020, 2147483647 },
        { 1300336235, -2061787362, -1354383509 },
        { -1784128619, 1428653440, -2147483648 },
        { 1041529039, -848662862, -2147483648 },
        { 631325849, -288000204, -2147483648 },
        { -1437318797, -258076794, 2147483647 },
        { 2111944157, -2031215576, -2147483648 },
        { 310529111, 517019034, 1289809745 },
        { 1719776097, -2019153828, -1829078595 },
        { 187579771, 731862254, 550410257 },
        { -1005485787, 1142263760, -1890337732 },
        { 362412255, 867819906, 896815556 },
    };
    for (const auto& c : cs)
        if (div32i_nonzero<31>(c.a, c.b) != c.r) return false;
    return true;
}
static_assert(div_i_bomb_q31());

    static_assert(rcp32u_nonzero<0>(0x00000001u) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<0>(0x00000002u) == 0x80000000u);
    static_assert(rcp32u_nonzero<0>(0x00000003u) == 0x55555556u);
    static_assert(rcp32u_nonzero<0>(0x00000004u) == 0x40000000u);
    static_assert(rcp32u_nonzero<0>(0x00000005u) == 0x33333334u);
    static_assert(rcp32u_nonzero<0>(0x00000007u) == 0x24924925u);
    static_assert(rcp32u_nonzero<0>(0x00000008u) == 0x20000000u);
    static_assert(rcp32u_nonzero<0>(0x00000009u) == 0x1C71C71Du);
    static_assert(rcp32u_nonzero<0>(0x0000000Fu) == 0x11111112u);
    static_assert(rcp32u_nonzero<0>(0x00000010u) == 0x10000000u);
    static_assert(rcp32u_nonzero<0>(0x00000011u) == 0x0F0F0F10u);
    static_assert(rcp32u_nonzero<0>(0x0000001Fu) == 0x08421085u);
    static_assert(rcp32u_nonzero<0>(0x00000020u) == 0x08000000u);
    static_assert(rcp32u_nonzero<0>(0x00000021u) == 0x07C1F07Du);
    static_assert(rcp32u_nonzero<0>(0x0000003Fu) == 0x04104105u);
    static_assert(rcp32u_nonzero<0>(0x00000040u) == 0x04000000u);
    static_assert(rcp32u_nonzero<0>(0x00000041u) == 0x03F03F04u);
    static_assert(rcp32u_nonzero<0>(0x0000007Fu) == 0x02040811u);
    static_assert(rcp32u_nonzero<0>(0x00000080u) == 0x02000000u);
    static_assert(rcp32u_nonzero<0>(0x00000081u) == 0x01FC07F1u);
    static_assert(rcp32u_nonzero<0>(0x000000FFu) == 0x01010102u);
    static_assert(rcp32u_nonzero<0>(0x00000100u) == 0x01000000u);
    static_assert(rcp32u_nonzero<0>(0x00000101u) == 0x00FF0100u);
    static_assert(rcp32u_nonzero<0>(0x000001FFu) == 0x00804021u);
    static_assert(rcp32u_nonzero<0>(0x00000200u) == 0x00800000u);
    static_assert(rcp32u_nonzero<0>(0x00000201u) == 0x007FC020u);
    static_assert(rcp32u_nonzero<0>(0x000003FFu) == 0x00401005u);
    static_assert(rcp32u_nonzero<0>(0x00000400u) == 0x00400000u);
    static_assert(rcp32u_nonzero<0>(0x00000401u) == 0x003FF004u);
    static_assert(rcp32u_nonzero<0>(0x000007FFu) == 0x00200401u);
    static_assert(rcp32u_nonzero<0>(0x00000800u) == 0x00200000u);
    static_assert(rcp32u_nonzero<0>(0x00000801u) == 0x001FFC01u);
    static_assert(rcp32u_nonzero<0>(0x00000FFFu) == 0x00100101u);
    static_assert(rcp32u_nonzero<0>(0x00001000u) == 0x00100000u);
    static_assert(rcp32u_nonzero<0>(0x00001001u) == 0x000FFF01u);
    static_assert(rcp32u_nonzero<0>(0x00001FFFu) == 0x00080041u);
    static_assert(rcp32u_nonzero<0>(0x00002000u) == 0x00080000u);
    static_assert(rcp32u_nonzero<0>(0x00002001u) == 0x0007FFC1u);
    static_assert(rcp32u_nonzero<0>(0x00003FFFu) == 0x00040011u);
    static_assert(rcp32u_nonzero<0>(0x00004000u) == 0x00040000u);
    static_assert(rcp32u_nonzero<0>(0x00004001u) == 0x0003FFF1u);
    static_assert(rcp32u_nonzero<0>(0x00007FFFu) == 0x00020005u);
    static_assert(rcp32u_nonzero<0>(0x00008000u) == 0x00020000u);
    static_assert(rcp32u_nonzero<0>(0x00008001u) == 0x0001FFFDu);
    static_assert(rcp32u_nonzero<0>(0x0000FFFFu) == 0x00010002u);
    static_assert(rcp32u_nonzero<0>(0x00010000u) == 0x00010000u);
    static_assert(rcp32u_nonzero<0>(0x00010001u) == 0x00010000u);
    static_assert(rcp32u_nonzero<0>(0x0001FFFFu) == 0x00008001u);
    static_assert(rcp32u_nonzero<0>(0x00020000u) == 0x00008000u);
    static_assert(rcp32u_nonzero<0>(0x00020001u) == 0x00008000u);
    static_assert(rcp32u_nonzero<0>(0x0003FFFFu) == 0x00004001u);
    static_assert(rcp32u_nonzero<0>(0x00040000u) == 0x00004000u);
    static_assert(rcp32u_nonzero<0>(0x00040001u) == 0x00004000u);
    static_assert(rcp32u_nonzero<0>(0x0007FFFFu) == 0x00002001u);
    static_assert(rcp32u_nonzero<0>(0x00080000u) == 0x00002000u);
    static_assert(rcp32u_nonzero<0>(0x00080001u) == 0x00002000u);
    static_assert(rcp32u_nonzero<0>(0x000FFFFFu) == 0x00001001u);
    static_assert(rcp32u_nonzero<0>(0x00100000u) == 0x00001000u);
    static_assert(rcp32u_nonzero<0>(0x00100001u) == 0x00001000u);
    static_assert(rcp32u_nonzero<0>(0x001FFFFFu) == 0x00000801u);
    static_assert(rcp32u_nonzero<0>(0x00200000u) == 0x00000800u);
    static_assert(rcp32u_nonzero<0>(0x00200001u) == 0x00000800u);
    static_assert(rcp32u_nonzero<0>(0x003FFFFFu) == 0x00000401u);
    static_assert(rcp32u_nonzero<0>(0x00400000u) == 0x00000400u);
    static_assert(rcp32u_nonzero<0>(0x00400001u) == 0x00000400u);
    static_assert(rcp32u_nonzero<0>(0x00663D81u) == 0x00000282u);
    static_assert(rcp32u_nonzero<0>(0x007FFFFFu) == 0x00000201u);
    static_assert(rcp32u_nonzero<0>(0x00800000u) == 0x00000200u);
    static_assert(rcp32u_nonzero<0>(0x00800001u) == 0x00000200u);
    static_assert(rcp32u_nonzero<0>(0x00FFFFFFu) == 0x00000101u);
    static_assert(rcp32u_nonzero<0>(0x01000000u) == 0x00000100u);
    static_assert(rcp32u_nonzero<0>(0x01000001u) == 0x00000100u);
    static_assert(rcp32u_nonzero<0>(0x01FFFFFFu) == 0x00000081u);
    static_assert(rcp32u_nonzero<0>(0x02000000u) == 0x00000080u);
    static_assert(rcp32u_nonzero<0>(0x02000001u) == 0x00000080u);
    static_assert(rcp32u_nonzero<0>(0x03FFFFFFu) == 0x00000041u);
    static_assert(rcp32u_nonzero<0>(0x04000000u) == 0x00000040u);
    static_assert(rcp32u_nonzero<0>(0x04000001u) == 0x00000040u);
    static_assert(rcp32u_nonzero<0>(0x07FFFFFFu) == 0x00000021u);
    static_assert(rcp32u_nonzero<0>(0x08000000u) == 0x00000020u);
    static_assert(rcp32u_nonzero<0>(0x08000001u) == 0x00000020u);
    static_assert(rcp32u_nonzero<0>(0x0FFFFFFFu) == 0x00000011u);
    static_assert(rcp32u_nonzero<0>(0x10000000u) == 0x00000010u);
    static_assert(rcp32u_nonzero<0>(0x10000001u) == 0x00000010u);
    static_assert(rcp32u_nonzero<0>(0x1FFFFFFFu) == 0x00000009u);
    static_assert(rcp32u_nonzero<0>(0x20000000u) == 0x00000008u);
    static_assert(rcp32u_nonzero<0>(0x20000001u) == 0x00000008u);
    static_assert(rcp32u_nonzero<0>(0x3FFFFFFFu) == 0x00000005u);
    static_assert(rcp32u_nonzero<0>(0x40000000u) == 0x00000004u);
    static_assert(rcp32u_nonzero<0>(0x40000001u) == 0x00000004u);
    static_assert(rcp32u_nonzero<0>(0x7FFFFFFFu) == 0x00000003u);
    static_assert(rcp32u_nonzero<0>(0x80000000u) == 0x00000002u);
    static_assert(rcp32u_nonzero<0>(0xFFFFFFFDu) == 0x00000002u);
    static_assert(rcp32u_nonzero<0>(0xFFFFFFFEu) == 0x00000002u);
    static_assert(rcp32u_nonzero<0>(0xFFFFFFFFu) == 0x00000002u);

// ============ rcp Q=4（ONE=2^4） ============
    static_assert(rcp32u_nonzero<4>(0x00000001u) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<4>(0x00000002u) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<4>(0x00000003u) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<4>(0x00000004u) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<4>(0x00000005u) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<4>(0x00000007u) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<4>(0x00000008u) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<4>(0x00000009u) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<4>(0x0000000Eu) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<4>(0x0000000Fu) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<4>(0x00000010u) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<4>(0x00000011u) == 0xF0F0F0F1u);
    static_assert(rcp32u_nonzero<4>(0x00000012u) == 0xE38E38E5u);
    static_assert(rcp32u_nonzero<4>(0x00000019u) == 0xA3D70A3Fu);
    static_assert(rcp32u_nonzero<4>(0x0000001Fu) == 0x84210843u);
    static_assert(rcp32u_nonzero<4>(0x00000020u) == 0x80000000u);
    static_assert(rcp32u_nonzero<4>(0x00000021u) == 0x7C1F07C3u);
    static_assert(rcp32u_nonzero<4>(0x0000003Fu) == 0x41041042u);
    static_assert(rcp32u_nonzero<4>(0x00000040u) == 0x40000000u);
    static_assert(rcp32u_nonzero<4>(0x00000041u) == 0x3F03F040u);
    static_assert(rcp32u_nonzero<4>(0x0000007Fu) == 0x20408103u);
    static_assert(rcp32u_nonzero<4>(0x00000080u) == 0x20000000u);
    static_assert(rcp32u_nonzero<4>(0x00000081u) == 0x1FC07F02u);
    static_assert(rcp32u_nonzero<4>(0x000000FFu) == 0x10101011u);
    static_assert(rcp32u_nonzero<4>(0x00000100u) == 0x10000000u);
    static_assert(rcp32u_nonzero<4>(0x00000101u) == 0x0FF00FF1u);
    static_assert(rcp32u_nonzero<4>(0x000001FFu) == 0x08040202u);
    static_assert(rcp32u_nonzero<4>(0x00000200u) == 0x08000000u);
    static_assert(rcp32u_nonzero<4>(0x00000201u) == 0x07FC0200u);
    static_assert(rcp32u_nonzero<4>(0x000003FFu) == 0x04010041u);
    static_assert(rcp32u_nonzero<4>(0x00000400u) == 0x04000000u);
    static_assert(rcp32u_nonzero<4>(0x00000401u) == 0x03FF0040u);
    static_assert(rcp32u_nonzero<4>(0x000007FFu) == 0x02004009u);
    static_assert(rcp32u_nonzero<4>(0x00000800u) == 0x02000000u);
    static_assert(rcp32u_nonzero<4>(0x00000801u) == 0x01FFC008u);
    static_assert(rcp32u_nonzero<4>(0x00000FFFu) == 0x01001002u);
    static_assert(rcp32u_nonzero<4>(0x00001000u) == 0x01000000u);
    static_assert(rcp32u_nonzero<4>(0x00001001u) == 0x00FFF001u);
    static_assert(rcp32u_nonzero<4>(0x00001FFFu) == 0x00800401u);
    static_assert(rcp32u_nonzero<4>(0x00002000u) == 0x00800000u);
    static_assert(rcp32u_nonzero<4>(0x00002001u) == 0x007FFC01u);
    static_assert(rcp32u_nonzero<4>(0x00003FFFu) == 0x00400101u);
    static_assert(rcp32u_nonzero<4>(0x00004000u) == 0x00400000u);
    static_assert(rcp32u_nonzero<4>(0x00004001u) == 0x003FFF01u);
    static_assert(rcp32u_nonzero<4>(0x00007FFFu) == 0x00200041u);
    static_assert(rcp32u_nonzero<4>(0x00008000u) == 0x00200000u);
    static_assert(rcp32u_nonzero<4>(0x00008001u) == 0x001FFFC1u);
    static_assert(rcp32u_nonzero<4>(0x0000FFFFu) == 0x00100011u);
    static_assert(rcp32u_nonzero<4>(0x00010000u) == 0x00100000u);
    static_assert(rcp32u_nonzero<4>(0x00010001u) == 0x000FFFF1u);
    static_assert(rcp32u_nonzero<4>(0x0001FFFFu) == 0x00080005u);
    static_assert(rcp32u_nonzero<4>(0x00020000u) == 0x00080000u);
    static_assert(rcp32u_nonzero<4>(0x00020001u) == 0x0007FFFDu);
    static_assert(rcp32u_nonzero<4>(0x0003FFFFu) == 0x00040002u);
    static_assert(rcp32u_nonzero<4>(0x00040000u) == 0x00040000u);
    static_assert(rcp32u_nonzero<4>(0x00040001u) == 0x00040000u);
    static_assert(rcp32u_nonzero<4>(0x0007FFFFu) == 0x00020001u);
    static_assert(rcp32u_nonzero<4>(0x00080000u) == 0x00020000u);
    static_assert(rcp32u_nonzero<4>(0x00080001u) == 0x00020000u);
    static_assert(rcp32u_nonzero<4>(0x000FFFFFu) == 0x00010001u);
    static_assert(rcp32u_nonzero<4>(0x00100000u) == 0x00010000u);
    static_assert(rcp32u_nonzero<4>(0x00100001u) == 0x00010000u);
    static_assert(rcp32u_nonzero<4>(0x001FFFFFu) == 0x00008001u);
    static_assert(rcp32u_nonzero<4>(0x00200000u) == 0x00008000u);
    static_assert(rcp32u_nonzero<4>(0x00200001u) == 0x00008000u);
    static_assert(rcp32u_nonzero<4>(0x003FFFFFu) == 0x00004001u);
    static_assert(rcp32u_nonzero<4>(0x00400000u) == 0x00004000u);
    static_assert(rcp32u_nonzero<4>(0x00400001u) == 0x00004000u);
    static_assert(rcp32u_nonzero<4>(0x007FFFFFu) == 0x00002001u);
    static_assert(rcp32u_nonzero<4>(0x00800000u) == 0x00002000u);
    static_assert(rcp32u_nonzero<4>(0x00800001u) == 0x00002000u);
    static_assert(rcp32u_nonzero<4>(0x00FFFFFFu) == 0x00001001u);
    static_assert(rcp32u_nonzero<4>(0x01000000u) == 0x00001000u);
    static_assert(rcp32u_nonzero<4>(0x01000001u) == 0x00001000u);
    static_assert(rcp32u_nonzero<4>(0x01FFFFFFu) == 0x00000801u);
    static_assert(rcp32u_nonzero<4>(0x02000000u) == 0x00000800u);
    static_assert(rcp32u_nonzero<4>(0x02000001u) == 0x00000800u);
    static_assert(rcp32u_nonzero<4>(0x03FFFFFFu) == 0x00000401u);
    static_assert(rcp32u_nonzero<4>(0x04000000u) == 0x00000400u);
    static_assert(rcp32u_nonzero<4>(0x04000001u) == 0x00000400u);
    static_assert(rcp32u_nonzero<4>(0x07FFFFFFu) == 0x00000201u);
    static_assert(rcp32u_nonzero<4>(0x08000000u) == 0x00000200u);
    static_assert(rcp32u_nonzero<4>(0x08000001u) == 0x00000200u);
    static_assert(rcp32u_nonzero<4>(0x0FFFFFFFu) == 0x00000101u);
    static_assert(rcp32u_nonzero<4>(0x10000000u) == 0x00000100u);
    static_assert(rcp32u_nonzero<4>(0x10000001u) == 0x00000100u);
    static_assert(rcp32u_nonzero<4>(0x1FFFFFFFu) == 0x00000081u);
    static_assert(rcp32u_nonzero<4>(0x20000000u) == 0x00000080u);
    static_assert(rcp32u_nonzero<4>(0x20000001u) == 0x00000080u);
    static_assert(rcp32u_nonzero<4>(0x3FFFFFFFu) == 0x00000041u);
    static_assert(rcp32u_nonzero<4>(0x40000000u) == 0x00000040u);
    static_assert(rcp32u_nonzero<4>(0x40000001u) == 0x00000040u);
    static_assert(rcp32u_nonzero<4>(0x7FFFFFFFu) == 0x00000021u);
    static_assert(rcp32u_nonzero<4>(0x80000000u) == 0x00000020u);
    static_assert(rcp32u_nonzero<4>(0xFFFFFFFDu) == 0x00000011u);
    static_assert(rcp32u_nonzero<4>(0xFFFFFFFEu) == 0x00000011u);
    static_assert(rcp32u_nonzero<4>(0xFFFFFFFFu) == 0x00000011u);

// ============ rcp Q=8（ONE=2^8） ============
    static_assert(rcp32u_nonzero<8>(0x00000001u) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<8>(0x00000002u) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<8>(0x00000003u) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<8>(0x00000004u) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<8>(0x00000005u) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<8>(0x00000007u) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<8>(0x00000008u) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<8>(0x00000009u) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<8>(0x0000000Fu) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<8>(0x00000010u) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<8>(0x00000011u) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<8>(0x0000001Fu) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<8>(0x00000020u) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<8>(0x00000021u) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<8>(0x0000003Fu) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<8>(0x00000040u) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<8>(0x00000041u) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<8>(0x0000007Fu) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<8>(0x00000080u) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<8>(0x00000081u) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<8>(0x000000FEu) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<8>(0x000000FFu) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<8>(0x00000100u) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<8>(0x00000101u) == 0xFF00FF01u);
    static_assert(rcp32u_nonzero<8>(0x00000102u) == 0xFE03F80Fu);
    static_assert(rcp32u_nonzero<8>(0x000001EAu) == 0x85BF3763u);
    static_assert(rcp32u_nonzero<8>(0x000001FFu) == 0x80402011u);
    static_assert(rcp32u_nonzero<8>(0x00000200u) == 0x80000000u);
    static_assert(rcp32u_nonzero<8>(0x00000201u) == 0x7FC01FF1u);
    static_assert(rcp32u_nonzero<8>(0x000003FFu) == 0x40100402u);
    static_assert(rcp32u_nonzero<8>(0x00000400u) == 0x40000000u);
    static_assert(rcp32u_nonzero<8>(0x00000401u) == 0x3FF00400u);
    static_assert(rcp32u_nonzero<8>(0x000007FFu) == 0x20040081u);
    static_assert(rcp32u_nonzero<8>(0x00000800u) == 0x20000000u);
    static_assert(rcp32u_nonzero<8>(0x00000801u) == 0x1FFC0080u);
    static_assert(rcp32u_nonzero<8>(0x00000FFFu) == 0x10010011u);
    static_assert(rcp32u_nonzero<8>(0x00001000u) == 0x10000000u);
    static_assert(rcp32u_nonzero<8>(0x00001001u) == 0x0FFF0010u);
    static_assert(rcp32u_nonzero<8>(0x00001FFFu) == 0x08004003u);
    static_assert(rcp32u_nonzero<8>(0x00002000u) == 0x08000000u);
    static_assert(rcp32u_nonzero<8>(0x00002001u) == 0x07FFC002u);
    static_assert(rcp32u_nonzero<8>(0x00003FFFu) == 0x04001001u);
    static_assert(rcp32u_nonzero<8>(0x00004000u) == 0x04000000u);
    static_assert(rcp32u_nonzero<8>(0x00004001u) == 0x03FFF001u);
    static_assert(rcp32u_nonzero<8>(0x00007FFFu) == 0x02000401u);
    static_assert(rcp32u_nonzero<8>(0x00008000u) == 0x02000000u);
    static_assert(rcp32u_nonzero<8>(0x00008001u) == 0x01FFFC01u);
    static_assert(rcp32u_nonzero<8>(0x0000FFFFu) == 0x01000101u);
    static_assert(rcp32u_nonzero<8>(0x00010000u) == 0x01000000u);
    static_assert(rcp32u_nonzero<8>(0x00010001u) == 0x00FFFF01u);
    static_assert(rcp32u_nonzero<8>(0x0001FFFFu) == 0x00800041u);
    static_assert(rcp32u_nonzero<8>(0x00020000u) == 0x00800000u);
    static_assert(rcp32u_nonzero<8>(0x00020001u) == 0x007FFFC1u);
    static_assert(rcp32u_nonzero<8>(0x0003FFFFu) == 0x00400011u);
    static_assert(rcp32u_nonzero<8>(0x00040000u) == 0x00400000u);
    static_assert(rcp32u_nonzero<8>(0x00040001u) == 0x003FFFF1u);
    static_assert(rcp32u_nonzero<8>(0x0007FFFFu) == 0x00200005u);
    static_assert(rcp32u_nonzero<8>(0x00080000u) == 0x00200000u);
    static_assert(rcp32u_nonzero<8>(0x00080001u) == 0x001FFFFDu);
    static_assert(rcp32u_nonzero<8>(0x000FFFFFu) == 0x00100002u);
    static_assert(rcp32u_nonzero<8>(0x00100000u) == 0x00100000u);
    static_assert(rcp32u_nonzero<8>(0x00100001u) == 0x00100000u);
    static_assert(rcp32u_nonzero<8>(0x001FFFFFu) == 0x00080001u);
    static_assert(rcp32u_nonzero<8>(0x00200000u) == 0x00080000u);
    static_assert(rcp32u_nonzero<8>(0x00200001u) == 0x00080000u);
    static_assert(rcp32u_nonzero<8>(0x003FFFFFu) == 0x00040001u);
    static_assert(rcp32u_nonzero<8>(0x00400000u) == 0x00040000u);
    static_assert(rcp32u_nonzero<8>(0x00400001u) == 0x00040000u);
    static_assert(rcp32u_nonzero<8>(0x007FFFFFu) == 0x00020001u);
    static_assert(rcp32u_nonzero<8>(0x00800000u) == 0x00020000u);
    static_assert(rcp32u_nonzero<8>(0x00800001u) == 0x00020000u);
    static_assert(rcp32u_nonzero<8>(0x00FFFFFFu) == 0x00010001u);
    static_assert(rcp32u_nonzero<8>(0x01000000u) == 0x00010000u);
    static_assert(rcp32u_nonzero<8>(0x01000001u) == 0x00010000u);
    static_assert(rcp32u_nonzero<8>(0x01FFFFFFu) == 0x00008001u);
    static_assert(rcp32u_nonzero<8>(0x02000000u) == 0x00008000u);
    static_assert(rcp32u_nonzero<8>(0x02000001u) == 0x00008000u);
    static_assert(rcp32u_nonzero<8>(0x03FFFFFFu) == 0x00004001u);
    static_assert(rcp32u_nonzero<8>(0x04000000u) == 0x00004000u);
    static_assert(rcp32u_nonzero<8>(0x04000001u) == 0x00004000u);
    static_assert(rcp32u_nonzero<8>(0x07FFFFFFu) == 0x00002001u);
    static_assert(rcp32u_nonzero<8>(0x08000000u) == 0x00002000u);
    static_assert(rcp32u_nonzero<8>(0x08000001u) == 0x00002000u);
    static_assert(rcp32u_nonzero<8>(0x0FFFFFFFu) == 0x00001001u);
    static_assert(rcp32u_nonzero<8>(0x10000000u) == 0x00001000u);
    static_assert(rcp32u_nonzero<8>(0x10000001u) == 0x00001000u);
    static_assert(rcp32u_nonzero<8>(0x1FFFFFFFu) == 0x00000801u);
    static_assert(rcp32u_nonzero<8>(0x20000000u) == 0x00000800u);
    static_assert(rcp32u_nonzero<8>(0x20000001u) == 0x00000800u);
    static_assert(rcp32u_nonzero<8>(0x3FFFFFFFu) == 0x00000401u);
    static_assert(rcp32u_nonzero<8>(0x40000000u) == 0x00000400u);
    static_assert(rcp32u_nonzero<8>(0x40000001u) == 0x00000400u);
    static_assert(rcp32u_nonzero<8>(0x7FFFFFFFu) == 0x00000201u);
    static_assert(rcp32u_nonzero<8>(0x80000000u) == 0x00000200u);
    static_assert(rcp32u_nonzero<8>(0xFFFFFFFDu) == 0x00000101u);
    static_assert(rcp32u_nonzero<8>(0xFFFFFFFEu) == 0x00000101u);
    static_assert(rcp32u_nonzero<8>(0xFFFFFFFFu) == 0x00000101u);

// ============ rcp Q=12（ONE=2^12） ============
    static_assert(rcp32u_nonzero<12>(0x00000001u) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<12>(0x00000002u) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<12>(0x00000003u) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<12>(0x00000004u) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<12>(0x00000005u) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<12>(0x00000007u) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<12>(0x00000008u) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<12>(0x00000009u) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<12>(0x0000000Fu) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<12>(0x00000010u) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<12>(0x00000011u) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<12>(0x0000001Fu) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<12>(0x00000020u) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<12>(0x00000021u) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<12>(0x0000003Fu) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<12>(0x00000040u) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<12>(0x00000041u) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<12>(0x0000007Fu) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<12>(0x00000080u) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<12>(0x00000081u) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<12>(0x000000FFu) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<12>(0x00000100u) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<12>(0x00000101u) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<12>(0x000001FFu) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<12>(0x00000200u) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<12>(0x00000201u) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<12>(0x000003FFu) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<12>(0x00000400u) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<12>(0x00000401u) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<12>(0x000007FFu) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<12>(0x00000800u) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<12>(0x00000801u) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<12>(0x00000FFEu) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<12>(0x00000FFFu) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<12>(0x00001000u) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<12>(0x00001001u) == 0xFFF000FFu);
    static_assert(rcp32u_nonzero<12>(0x00001002u) == 0xFFE003FFu);
    static_assert(rcp32u_nonzero<12>(0x000010C3u) == 0xF45DC901u);
    static_assert(rcp32u_nonzero<12>(0x00001FFFu) == 0x80040021u);
    static_assert(rcp32u_nonzero<12>(0x00002000u) == 0x80000000u);
    static_assert(rcp32u_nonzero<12>(0x00002001u) == 0x7FFC0020u);
    static_assert(rcp32u_nonzero<12>(0x00003FFFu) == 0x40010005u);
    static_assert(rcp32u_nonzero<12>(0x00004000u) == 0x40000000u);
    static_assert(rcp32u_nonzero<12>(0x00004001u) == 0x3FFF0004u);
    static_assert(rcp32u_nonzero<12>(0x00007FFFu) == 0x20004001u);
    static_assert(rcp32u_nonzero<12>(0x00008000u) == 0x20000000u);
    static_assert(rcp32u_nonzero<12>(0x00008001u) == 0x1FFFC001u);
    static_assert(rcp32u_nonzero<12>(0x0000FFFFu) == 0x10001001u);
    static_assert(rcp32u_nonzero<12>(0x00010000u) == 0x10000000u);
    static_assert(rcp32u_nonzero<12>(0x00010001u) == 0x0FFFF001u);
    static_assert(rcp32u_nonzero<12>(0x0001FFFFu) == 0x08000401u);
    static_assert(rcp32u_nonzero<12>(0x00020000u) == 0x08000000u);
    static_assert(rcp32u_nonzero<12>(0x00020001u) == 0x07FFFC01u);
    static_assert(rcp32u_nonzero<12>(0x0003FFFFu) == 0x04000101u);
    static_assert(rcp32u_nonzero<12>(0x00040000u) == 0x04000000u);
    static_assert(rcp32u_nonzero<12>(0x00040001u) == 0x03FFFF01u);
    static_assert(rcp32u_nonzero<12>(0x0007FFFFu) == 0x02000041u);
    static_assert(rcp32u_nonzero<12>(0x00080000u) == 0x02000000u);
    static_assert(rcp32u_nonzero<12>(0x00080001u) == 0x01FFFFC1u);
    static_assert(rcp32u_nonzero<12>(0x000FFFFFu) == 0x01000011u);
    static_assert(rcp32u_nonzero<12>(0x00100000u) == 0x01000000u);
    static_assert(rcp32u_nonzero<12>(0x00100001u) == 0x00FFFFF1u);
    static_assert(rcp32u_nonzero<12>(0x001FFFFFu) == 0x00800005u);
    static_assert(rcp32u_nonzero<12>(0x00200000u) == 0x00800000u);
    static_assert(rcp32u_nonzero<12>(0x00200001u) == 0x007FFFFDu);
    static_assert(rcp32u_nonzero<12>(0x003FFFFFu) == 0x00400002u);
    static_assert(rcp32u_nonzero<12>(0x00400000u) == 0x00400000u);
    static_assert(rcp32u_nonzero<12>(0x00400001u) == 0x00400000u);
    static_assert(rcp32u_nonzero<12>(0x007FFFFFu) == 0x00200001u);
    static_assert(rcp32u_nonzero<12>(0x00800000u) == 0x00200000u);
    static_assert(rcp32u_nonzero<12>(0x00800001u) == 0x00200000u);
    static_assert(rcp32u_nonzero<12>(0x00FFFFFFu) == 0x00100001u);
    static_assert(rcp32u_nonzero<12>(0x01000000u) == 0x00100000u);
    static_assert(rcp32u_nonzero<12>(0x01000001u) == 0x00100000u);
    static_assert(rcp32u_nonzero<12>(0x01FFFFFFu) == 0x00080001u);
    static_assert(rcp32u_nonzero<12>(0x02000000u) == 0x00080000u);
    static_assert(rcp32u_nonzero<12>(0x02000001u) == 0x00080000u);
    static_assert(rcp32u_nonzero<12>(0x03FFFFFFu) == 0x00040001u);
    static_assert(rcp32u_nonzero<12>(0x04000000u) == 0x00040000u);
    static_assert(rcp32u_nonzero<12>(0x04000001u) == 0x00040000u);
    static_assert(rcp32u_nonzero<12>(0x07FFFFFFu) == 0x00020001u);
    static_assert(rcp32u_nonzero<12>(0x08000000u) == 0x00020000u);
    static_assert(rcp32u_nonzero<12>(0x08000001u) == 0x00020000u);
    static_assert(rcp32u_nonzero<12>(0x0FFFFFFFu) == 0x00010001u);
    static_assert(rcp32u_nonzero<12>(0x10000000u) == 0x00010000u);
    static_assert(rcp32u_nonzero<12>(0x10000001u) == 0x00010000u);
    static_assert(rcp32u_nonzero<12>(0x1FFFFFFFu) == 0x00008001u);
    static_assert(rcp32u_nonzero<12>(0x20000000u) == 0x00008000u);
    static_assert(rcp32u_nonzero<12>(0x20000001u) == 0x00008000u);
    static_assert(rcp32u_nonzero<12>(0x3FFFFFFFu) == 0x00004001u);
    static_assert(rcp32u_nonzero<12>(0x40000000u) == 0x00004000u);
    static_assert(rcp32u_nonzero<12>(0x40000001u) == 0x00004000u);
    static_assert(rcp32u_nonzero<12>(0x7FFFFFFFu) == 0x00002001u);
    static_assert(rcp32u_nonzero<12>(0x80000000u) == 0x00002000u);
    static_assert(rcp32u_nonzero<12>(0xFFFFFFFDu) == 0x00001001u);
    static_assert(rcp32u_nonzero<12>(0xFFFFFFFEu) == 0x00001001u);
    static_assert(rcp32u_nonzero<12>(0xFFFFFFFFu) == 0x00001001u);

// ============ rcp Q=16（ONE=2^16） ============
    static_assert(rcp32u_nonzero<16>(0x00000001u) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<16>(0x00000002u) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<16>(0x00000003u) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<16>(0x00000004u) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<16>(0x00000005u) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<16>(0x00000007u) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<16>(0x00000008u) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<16>(0x00000009u) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<16>(0x0000000Fu) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<16>(0x00000010u) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<16>(0x00000011u) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<16>(0x0000001Fu) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<16>(0x00000020u) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<16>(0x00000021u) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<16>(0x0000003Fu) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<16>(0x00000040u) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<16>(0x00000041u) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<16>(0x0000007Fu) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<16>(0x00000080u) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<16>(0x00000081u) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<16>(0x000000FFu) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<16>(0x00000100u) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<16>(0x00000101u) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<16>(0x000001FFu) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<16>(0x00000200u) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<16>(0x00000201u) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<16>(0x000003FFu) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<16>(0x00000400u) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<16>(0x00000401u) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<16>(0x000007FFu) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<16>(0x00000800u) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<16>(0x00000801u) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<16>(0x00000FFFu) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<16>(0x00001000u) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<16>(0x00001001u) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<16>(0x00001FFFu) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<16>(0x00002000u) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<16>(0x00002001u) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<16>(0x00003FFFu) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<16>(0x00004000u) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<16>(0x00004001u) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<16>(0x00007FFFu) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<16>(0x00008000u) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<16>(0x00008001u) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<16>(0x0000FFFEu) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<16>(0x0000FFFFu) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<16>(0x00010000u) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<16>(0x00010001u) == 0xFFFF0001u);
    static_assert(rcp32u_nonzero<16>(0x00010002u) == 0xFFFE0005u);
    static_assert(rcp32u_nonzero<16>(0x000105C9u) == 0xFA57BA7Du);
    static_assert(rcp32u_nonzero<16>(0x0001FFFFu) == 0x80004001u);
    static_assert(rcp32u_nonzero<16>(0x00020000u) == 0x80000000u);
    static_assert(rcp32u_nonzero<16>(0x00020001u) == 0x7FFFC001u);
    static_assert(rcp32u_nonzero<16>(0x0003FFFFu) == 0x40001001u);
    static_assert(rcp32u_nonzero<16>(0x00040000u) == 0x40000000u);
    static_assert(rcp32u_nonzero<16>(0x00040001u) == 0x3FFFF001u);
    static_assert(rcp32u_nonzero<16>(0x0007FFFFu) == 0x20000401u);
    static_assert(rcp32u_nonzero<16>(0x00080000u) == 0x20000000u);
    static_assert(rcp32u_nonzero<16>(0x00080001u) == 0x1FFFFC01u);
    static_assert(rcp32u_nonzero<16>(0x000FFFFFu) == 0x10000101u);
    static_assert(rcp32u_nonzero<16>(0x00100000u) == 0x10000000u);
    static_assert(rcp32u_nonzero<16>(0x00100001u) == 0x0FFFFF01u);
    static_assert(rcp32u_nonzero<16>(0x001FFFFFu) == 0x08000041u);
    static_assert(rcp32u_nonzero<16>(0x00200000u) == 0x08000000u);
    static_assert(rcp32u_nonzero<16>(0x00200001u) == 0x07FFFFC1u);
    static_assert(rcp32u_nonzero<16>(0x003FFFFFu) == 0x04000011u);
    static_assert(rcp32u_nonzero<16>(0x00400000u) == 0x04000000u);
    static_assert(rcp32u_nonzero<16>(0x00400001u) == 0x03FFFFF1u);
    static_assert(rcp32u_nonzero<16>(0x007FFFFFu) == 0x02000005u);
    static_assert(rcp32u_nonzero<16>(0x00800000u) == 0x02000000u);
    static_assert(rcp32u_nonzero<16>(0x00800001u) == 0x01FFFFFDu);
    static_assert(rcp32u_nonzero<16>(0x00FFFFFFu) == 0x01000002u);
    static_assert(rcp32u_nonzero<16>(0x01000000u) == 0x01000000u);
    static_assert(rcp32u_nonzero<16>(0x01000001u) == 0x01000000u);
    static_assert(rcp32u_nonzero<16>(0x01FFFFFFu) == 0x00800001u);
    static_assert(rcp32u_nonzero<16>(0x02000000u) == 0x00800000u);
    static_assert(rcp32u_nonzero<16>(0x02000001u) == 0x00800000u);
    static_assert(rcp32u_nonzero<16>(0x03FFFFFFu) == 0x00400001u);
    static_assert(rcp32u_nonzero<16>(0x04000000u) == 0x00400000u);
    static_assert(rcp32u_nonzero<16>(0x04000001u) == 0x00400000u);
    static_assert(rcp32u_nonzero<16>(0x07FFFFFFu) == 0x00200001u);
    static_assert(rcp32u_nonzero<16>(0x08000000u) == 0x00200000u);
    static_assert(rcp32u_nonzero<16>(0x08000001u) == 0x00200000u);
    static_assert(rcp32u_nonzero<16>(0x0FFFFFFFu) == 0x00100001u);
    static_assert(rcp32u_nonzero<16>(0x10000000u) == 0x00100000u);
    static_assert(rcp32u_nonzero<16>(0x10000001u) == 0x00100000u);
    static_assert(rcp32u_nonzero<16>(0x1FFFFFFFu) == 0x00080001u);
    static_assert(rcp32u_nonzero<16>(0x20000000u) == 0x00080000u);
    static_assert(rcp32u_nonzero<16>(0x20000001u) == 0x00080000u);
    static_assert(rcp32u_nonzero<16>(0x3FFFFFFFu) == 0x00040001u);
    static_assert(rcp32u_nonzero<16>(0x40000000u) == 0x00040000u);
    static_assert(rcp32u_nonzero<16>(0x40000001u) == 0x00040000u);
    static_assert(rcp32u_nonzero<16>(0x7FFFFFFFu) == 0x00020001u);
    static_assert(rcp32u_nonzero<16>(0x80000000u) == 0x00020000u);
    static_assert(rcp32u_nonzero<16>(0xFFFFFFFDu) == 0x00010001u);
    static_assert(rcp32u_nonzero<16>(0xFFFFFFFEu) == 0x00010001u);
    static_assert(rcp32u_nonzero<16>(0xFFFFFFFFu) == 0x00010001u);

// ============ rcp Q=20（ONE=2^20） ============
    static_assert(rcp32u_nonzero<20>(0x00000001u) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<20>(0x00000002u) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<20>(0x00000003u) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<20>(0x00000004u) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<20>(0x00000005u) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<20>(0x00000007u) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<20>(0x00000008u) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<20>(0x00000009u) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<20>(0x0000000Fu) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<20>(0x00000010u) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<20>(0x00000011u) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<20>(0x0000001Fu) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<20>(0x00000020u) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<20>(0x00000021u) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<20>(0x0000003Fu) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<20>(0x00000040u) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<20>(0x00000041u) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<20>(0x0000007Fu) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<20>(0x00000080u) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<20>(0x00000081u) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<20>(0x000000FFu) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<20>(0x00000100u) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<20>(0x00000101u) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<20>(0x000001FFu) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<20>(0x00000200u) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<20>(0x00000201u) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<20>(0x000003FFu) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<20>(0x00000400u) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<20>(0x00000401u) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<20>(0x000007FFu) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<20>(0x00000800u) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<20>(0x00000801u) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<20>(0x00000FFFu) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<20>(0x00001000u) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<20>(0x00001001u) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<20>(0x00001FFFu) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<20>(0x00002000u) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<20>(0x00002001u) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<20>(0x00003FFFu) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<20>(0x00004000u) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<20>(0x00004001u) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<20>(0x00007FFFu) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<20>(0x00008000u) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<20>(0x00008001u) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<20>(0x0000FFFFu) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<20>(0x00010000u) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<20>(0x00010001u) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<20>(0x0001FFFFu) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<20>(0x00020000u) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<20>(0x00020001u) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<20>(0x0003FFFFu) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<20>(0x00040000u) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<20>(0x00040001u) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<20>(0x0007FFFFu) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<20>(0x00080000u) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<20>(0x00080001u) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<20>(0x000FFFFEu) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<20>(0x000FFFFFu) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<20>(0x00100000u) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<20>(0x00100001u) == 0xFFFFF001u);
    static_assert(rcp32u_nonzero<20>(0x00100002u) == 0xFFFFE001u);
    static_assert(rcp32u_nonzero<20>(0x001023D4u) == 0xFDC7B889u);
    static_assert(rcp32u_nonzero<20>(0x001FFFFFu) == 0x80000401u);
    static_assert(rcp32u_nonzero<20>(0x00200000u) == 0x80000000u);
    static_assert(rcp32u_nonzero<20>(0x00200001u) == 0x7FFFFC01u);
    static_assert(rcp32u_nonzero<20>(0x003FFFFFu) == 0x40000101u);
    static_assert(rcp32u_nonzero<20>(0x00400000u) == 0x40000000u);
    static_assert(rcp32u_nonzero<20>(0x00400001u) == 0x3FFFFF01u);
    static_assert(rcp32u_nonzero<20>(0x007FFFFFu) == 0x20000041u);
    static_assert(rcp32u_nonzero<20>(0x00800000u) == 0x20000000u);
    static_assert(rcp32u_nonzero<20>(0x00800001u) == 0x1FFFFFC1u);
    static_assert(rcp32u_nonzero<20>(0x00FFFFFFu) == 0x10000011u);
    static_assert(rcp32u_nonzero<20>(0x01000000u) == 0x10000000u);
    static_assert(rcp32u_nonzero<20>(0x01000001u) == 0x0FFFFFF1u);
    static_assert(rcp32u_nonzero<20>(0x01FFFFFFu) == 0x08000005u);
    static_assert(rcp32u_nonzero<20>(0x02000000u) == 0x08000000u);
    static_assert(rcp32u_nonzero<20>(0x02000001u) == 0x07FFFFFDu);
    static_assert(rcp32u_nonzero<20>(0x03FFFFFFu) == 0x04000002u);
    static_assert(rcp32u_nonzero<20>(0x04000000u) == 0x04000000u);
    static_assert(rcp32u_nonzero<20>(0x04000001u) == 0x04000000u);
    static_assert(rcp32u_nonzero<20>(0x07FFFFFFu) == 0x02000001u);
    static_assert(rcp32u_nonzero<20>(0x08000000u) == 0x02000000u);
    static_assert(rcp32u_nonzero<20>(0x08000001u) == 0x02000000u);
    static_assert(rcp32u_nonzero<20>(0x0FFFFFFFu) == 0x01000001u);
    static_assert(rcp32u_nonzero<20>(0x10000000u) == 0x01000000u);
    static_assert(rcp32u_nonzero<20>(0x10000001u) == 0x01000000u);
    static_assert(rcp32u_nonzero<20>(0x1FFFFFFFu) == 0x00800001u);
    static_assert(rcp32u_nonzero<20>(0x20000000u) == 0x00800000u);
    static_assert(rcp32u_nonzero<20>(0x20000001u) == 0x00800000u);
    static_assert(rcp32u_nonzero<20>(0x3FFFFFFFu) == 0x00400001u);
    static_assert(rcp32u_nonzero<20>(0x40000000u) == 0x00400000u);
    static_assert(rcp32u_nonzero<20>(0x40000001u) == 0x00400000u);
    static_assert(rcp32u_nonzero<20>(0x7FFFFFFFu) == 0x00200001u);
    static_assert(rcp32u_nonzero<20>(0x80000000u) == 0x00200000u);
    static_assert(rcp32u_nonzero<20>(0xFFFFFFFDu) == 0x00100001u);
    static_assert(rcp32u_nonzero<20>(0xFFFFFFFEu) == 0x00100001u);
    static_assert(rcp32u_nonzero<20>(0xFFFFFFFFu) == 0x00100001u);

// ============ rcp Q=24（ONE=2^24） ============
    static_assert(rcp32u_nonzero<24>(0x00000001u) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<24>(0x00000002u) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<24>(0x00000003u) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<24>(0x00000004u) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<24>(0x00000005u) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<24>(0x00000007u) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<24>(0x00000008u) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<24>(0x00000009u) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<24>(0x0000000Fu) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<24>(0x00000010u) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<24>(0x00000011u) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<24>(0x0000001Fu) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<24>(0x00000020u) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<24>(0x00000021u) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<24>(0x0000003Fu) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<24>(0x00000040u) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<24>(0x00000041u) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<24>(0x0000007Fu) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<24>(0x00000080u) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<24>(0x00000081u) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<24>(0x000000FFu) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<24>(0x00000100u) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<24>(0x00000101u) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<24>(0x000001FFu) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<24>(0x00000200u) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<24>(0x00000201u) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<24>(0x000003FFu) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<24>(0x00000400u) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<24>(0x00000401u) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<24>(0x000007FFu) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<24>(0x00000800u) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<24>(0x00000801u) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<24>(0x00000FFFu) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<24>(0x00001000u) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<24>(0x00001001u) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<24>(0x00001FFFu) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<24>(0x00002000u) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<24>(0x00002001u) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<24>(0x00003FFFu) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<24>(0x00004000u) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<24>(0x00004001u) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<24>(0x00007FFFu) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<24>(0x00008000u) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<24>(0x00008001u) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<24>(0x0000FFFFu) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<24>(0x00010000u) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<24>(0x00010001u) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<24>(0x0001FFFFu) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<24>(0x00020000u) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<24>(0x00020001u) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<24>(0x0003FFFFu) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<24>(0x00040000u) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<24>(0x00040001u) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<24>(0x0007FFFFu) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<24>(0x00080000u) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<24>(0x00080001u) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<24>(0x000FFFFFu) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<24>(0x00100000u) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<24>(0x00100001u) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<24>(0x001FFFFFu) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<24>(0x00200000u) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<24>(0x00200001u) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<24>(0x003FFFFFu) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<24>(0x00400000u) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<24>(0x00400001u) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<24>(0x007FFFFFu) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<24>(0x00800000u) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<24>(0x00800001u) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<24>(0x00FFFFFEu) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<24>(0x00FFFFFFu) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<24>(0x01000000u) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<24>(0x01000001u) == 0xFFFFFF01u);
    static_assert(rcp32u_nonzero<24>(0x01000002u) == 0xFFFFFE01u);
    static_assert(rcp32u_nonzero<24>(0x01023707u) == 0xFDCDD62Du);
    static_assert(rcp32u_nonzero<24>(0x01FFFFFFu) == 0x80000041u);
    static_assert(rcp32u_nonzero<24>(0x02000000u) == 0x80000000u);
    static_assert(rcp32u_nonzero<24>(0x02000001u) == 0x7FFFFFC1u);
    static_assert(rcp32u_nonzero<24>(0x03FFFFFFu) == 0x40000011u);
    static_assert(rcp32u_nonzero<24>(0x04000000u) == 0x40000000u);
    static_assert(rcp32u_nonzero<24>(0x04000001u) == 0x3FFFFFF1u);
    static_assert(rcp32u_nonzero<24>(0x07FFFFFFu) == 0x20000005u);
    static_assert(rcp32u_nonzero<24>(0x08000000u) == 0x20000000u);
    static_assert(rcp32u_nonzero<24>(0x08000001u) == 0x1FFFFFFDu);
    static_assert(rcp32u_nonzero<24>(0x0FFFFFFFu) == 0x10000002u);
    static_assert(rcp32u_nonzero<24>(0x10000000u) == 0x10000000u);
    static_assert(rcp32u_nonzero<24>(0x10000001u) == 0x10000000u);
    static_assert(rcp32u_nonzero<24>(0x1FFFFFFFu) == 0x08000001u);
    static_assert(rcp32u_nonzero<24>(0x20000000u) == 0x08000000u);
    static_assert(rcp32u_nonzero<24>(0x20000001u) == 0x08000000u);
    static_assert(rcp32u_nonzero<24>(0x3FFFFFFFu) == 0x04000001u);
    static_assert(rcp32u_nonzero<24>(0x40000000u) == 0x04000000u);
    static_assert(rcp32u_nonzero<24>(0x40000001u) == 0x04000000u);
    static_assert(rcp32u_nonzero<24>(0x7FFFFFFFu) == 0x02000001u);
    static_assert(rcp32u_nonzero<24>(0x80000000u) == 0x02000000u);
    static_assert(rcp32u_nonzero<24>(0xFFFFFFFDu) == 0x01000001u);
    static_assert(rcp32u_nonzero<24>(0xFFFFFFFEu) == 0x01000001u);
    static_assert(rcp32u_nonzero<24>(0xFFFFFFFFu) == 0x01000001u);

// ============ rcp Q=28（ONE=2^28） ============
    static_assert(rcp32u_nonzero<28>(0x00000001u) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<28>(0x00000002u) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<28>(0x00000003u) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<28>(0x00000004u) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<28>(0x00000005u) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<28>(0x00000007u) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<28>(0x00000008u) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<28>(0x00000009u) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<28>(0x0000000Fu) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<28>(0x00000010u) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<28>(0x00000011u) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<28>(0x0000001Fu) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<28>(0x00000020u) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<28>(0x00000021u) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<28>(0x0000003Fu) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<28>(0x00000040u) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<28>(0x00000041u) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<28>(0x0000007Fu) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<28>(0x00000080u) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<28>(0x00000081u) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<28>(0x000000FFu) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<28>(0x00000100u) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<28>(0x00000101u) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<28>(0x000001FFu) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<28>(0x00000200u) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<28>(0x00000201u) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<28>(0x000003FFu) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<28>(0x00000400u) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<28>(0x00000401u) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<28>(0x000007FFu) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<28>(0x00000800u) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<28>(0x00000801u) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<28>(0x00000FFFu) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<28>(0x00001000u) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<28>(0x00001001u) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<28>(0x00001FFFu) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<28>(0x00002000u) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<28>(0x00002001u) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<28>(0x00003FFFu) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<28>(0x00004000u) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<28>(0x00004001u) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<28>(0x00007FFFu) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<28>(0x00008000u) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<28>(0x00008001u) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<28>(0x0000FFFFu) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<28>(0x00010000u) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<28>(0x00010001u) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<28>(0x0001FFFFu) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<28>(0x00020000u) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<28>(0x00020001u) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<28>(0x0003FFFFu) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<28>(0x00040000u) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<28>(0x00040001u) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<28>(0x0007FFFFu) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<28>(0x00080000u) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<28>(0x00080001u) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<28>(0x000FFFFFu) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<28>(0x00100000u) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<28>(0x00100001u) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<28>(0x001FFFFFu) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<28>(0x00200000u) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<28>(0x00200001u) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<28>(0x003FFFFFu) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<28>(0x00400000u) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<28>(0x00400001u) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<28>(0x007FFFFFu) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<28>(0x00800000u) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<28>(0x00800001u) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<28>(0x00FFFFFFu) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<28>(0x01000000u) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<28>(0x01000001u) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<28>(0x01FFFFFFu) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<28>(0x02000000u) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<28>(0x02000001u) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<28>(0x03FFFFFFu) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<28>(0x04000000u) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<28>(0x04000001u) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<28>(0x07FFFFFFu) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<28>(0x08000000u) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<28>(0x08000001u) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<28>(0x0FFFFFFEu) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<28>(0x0FFFFFFFu) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<28>(0x10000000u) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<28>(0x10000001u) == 0xFFFFFFF1u);
    static_assert(rcp32u_nonzero<28>(0x10000002u) == 0xFFFFFFE1u);
    static_assert(rcp32u_nonzero<28>(0x101ECB77u) == 0xFE16F5D1u);
    static_assert(rcp32u_nonzero<28>(0x1FFFFFFFu) == 0x80000005u);
    static_assert(rcp32u_nonzero<28>(0x20000000u) == 0x80000000u);
    static_assert(rcp32u_nonzero<28>(0x20000001u) == 0x7FFFFFFDu);
    static_assert(rcp32u_nonzero<28>(0x3FFFFFFFu) == 0x40000002u);
    static_assert(rcp32u_nonzero<28>(0x40000000u) == 0x40000000u);
    static_assert(rcp32u_nonzero<28>(0x40000001u) == 0x40000000u);
    static_assert(rcp32u_nonzero<28>(0x7FFFFFFFu) == 0x20000001u);
    static_assert(rcp32u_nonzero<28>(0x80000000u) == 0x20000000u);
    static_assert(rcp32u_nonzero<28>(0xFFFFFFFDu) == 0x10000001u);
    static_assert(rcp32u_nonzero<28>(0xFFFFFFFEu) == 0x10000001u);
    static_assert(rcp32u_nonzero<28>(0xFFFFFFFFu) == 0x10000001u);

// ============ rcp Q=31（ONE=2^31） ============
    static_assert(rcp32u_nonzero<31>(0x00000001u) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<31>(0x00000002u) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<31>(0x00000003u) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<31>(0x00000004u) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<31>(0x00000005u) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<31>(0x00000007u) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<31>(0x00000008u) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<31>(0x00000009u) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<31>(0x0000000Fu) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<31>(0x00000010u) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<31>(0x00000011u) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<31>(0x0000001Fu) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<31>(0x00000020u) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<31>(0x00000021u) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<31>(0x0000003Fu) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<31>(0x00000040u) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<31>(0x00000041u) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<31>(0x0000007Fu) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<31>(0x00000080u) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<31>(0x00000081u) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<31>(0x000000FFu) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<31>(0x00000100u) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<31>(0x00000101u) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<31>(0x000001FFu) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<31>(0x00000200u) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<31>(0x00000201u) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<31>(0x000003FFu) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<31>(0x00000400u) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<31>(0x00000401u) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<31>(0x000007FFu) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<31>(0x00000800u) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<31>(0x00000801u) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<31>(0x00000FFFu) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<31>(0x00001000u) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<31>(0x00001001u) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<31>(0x00001FFFu) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<31>(0x00002000u) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<31>(0x00002001u) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<31>(0x00003FFFu) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<31>(0x00004000u) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<31>(0x00004001u) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<31>(0x00007FFFu) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<31>(0x00008000u) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<31>(0x00008001u) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<31>(0x0000FFFFu) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<31>(0x00010000u) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<31>(0x00010001u) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<31>(0x0001FFFFu) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<31>(0x00020000u) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<31>(0x00020001u) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<31>(0x0003FFFFu) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<31>(0x00040000u) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<31>(0x00040001u) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<31>(0x0007FFFFu) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<31>(0x00080000u) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<31>(0x00080001u) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<31>(0x000FFFFFu) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<31>(0x00100000u) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<31>(0x00100001u) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<31>(0x001FFFFFu) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<31>(0x00200000u) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<31>(0x00200001u) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<31>(0x003FFFFFu) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<31>(0x00400000u) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<31>(0x00400001u) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<31>(0x007FFFFFu) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<31>(0x00800000u) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<31>(0x00800001u) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<31>(0x00FFFFFFu) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<31>(0x01000000u) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<31>(0x01000001u) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<31>(0x01FFFFFFu) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<31>(0x02000000u) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<31>(0x02000001u) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<31>(0x03FFFFFFu) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<31>(0x04000000u) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<31>(0x04000001u) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<31>(0x07FFFFFFu) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<31>(0x08000000u) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<31>(0x08000001u) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<31>(0x0FFFFFFFu) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<31>(0x10000000u) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<31>(0x10000001u) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<31>(0x1FFFFFFFu) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<31>(0x20000000u) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<31>(0x20000001u) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<31>(0x3FFFFFFFu) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<31>(0x40000000u) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<31>(0x40000001u) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<31>(0x7FFFFFFEu) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<31>(0x7FFFFFFFu) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<31>(0x80000000u) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<31>(0x80000001u) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<31>(0x80000002u) == 0xFFFFFFFDu);
    static_assert(rcp32u_nonzero<31>(0x80F65EDFu) == 0xFE16EF9Bu);
    static_assert(rcp32u_nonzero<31>(0xFFFFFFFDu) == 0x80000003u);
    static_assert(rcp32u_nonzero<31>(0xFFFFFFFEu) == 0x80000001u);
    static_assert(rcp32u_nonzero<31>(0xFFFFFFFFu) == 0x80000001u);

// ============ rcp Q=32（ONE=2^32） ============
    static_assert(rcp32u_nonzero<32>(0x00000001u) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<32>(0x00000002u) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<32>(0x00000003u) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<32>(0x00000004u) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<32>(0x00000005u) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<32>(0x00000007u) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<32>(0x00000008u) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<32>(0x00000009u) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<32>(0x0000000Fu) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<32>(0x00000010u) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<32>(0x00000011u) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<32>(0x0000001Fu) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<32>(0x00000020u) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<32>(0x00000021u) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<32>(0x0000003Fu) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<32>(0x00000040u) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<32>(0x00000041u) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<32>(0x0000007Fu) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<32>(0x00000080u) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<32>(0x00000081u) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<32>(0x000000FFu) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<32>(0x00000100u) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<32>(0x00000101u) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<32>(0x000001FFu) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<32>(0x00000200u) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<32>(0x00000201u) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<32>(0x000003FFu) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<32>(0x00000400u) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<32>(0x00000401u) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<32>(0x000007FFu) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<32>(0x00000800u) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<32>(0x00000801u) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<32>(0x00000FFFu) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<32>(0x00001000u) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<32>(0x00001001u) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<32>(0x00001FFFu) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<32>(0x00002000u) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<32>(0x00002001u) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<32>(0x00003FFFu) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<32>(0x00004000u) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<32>(0x00004001u) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<32>(0x00007FFFu) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<32>(0x00008000u) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<32>(0x00008001u) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<32>(0x0000FFFFu) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<32>(0x00010000u) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<32>(0x00010001u) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<32>(0x0001FFFFu) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<32>(0x00020000u) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<32>(0x00020001u) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<32>(0x0003FFFFu) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<32>(0x00040000u) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<32>(0x00040001u) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<32>(0x0007FFFFu) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<32>(0x00080000u) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<32>(0x00080001u) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<32>(0x000FFFFFu) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<32>(0x00100000u) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<32>(0x00100001u) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<32>(0x001FFFFFu) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<32>(0x00200000u) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<32>(0x00200001u) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<32>(0x003FFFFFu) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<32>(0x00400000u) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<32>(0x00400001u) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<32>(0x007FFFFFu) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<32>(0x00800000u) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<32>(0x00800001u) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<32>(0x00FFFFFFu) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<32>(0x01000000u) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<32>(0x01000001u) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<32>(0x01FFFFFFu) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<32>(0x02000000u) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<32>(0x02000001u) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<32>(0x03FFFFFFu) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<32>(0x04000000u) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<32>(0x04000001u) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<32>(0x07FFFFFFu) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<32>(0x08000000u) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<32>(0x08000001u) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<32>(0x0FFFFFFFu) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<32>(0x10000000u) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<32>(0x10000001u) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<32>(0x1FFFFFFFu) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<32>(0x20000000u) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<32>(0x20000001u) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<32>(0x3FFFFFFFu) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<32>(0x40000000u) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<32>(0x40000001u) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<32>(0x7FFFFFFFu) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<32>(0x80000000u) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<32>(0xFFFFFFFDu) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<32>(0xFFFFFFFEu) == 0xFFFFFFFFu);
    static_assert(rcp32u_nonzero<32>(0xFFFFFFFFu) == 0xFFFFFFFFu);



static constexpr bool rcp_bomb_q0() {
    struct C { uint32_t a, r; };
    constexpr C cs[] = {
        { 0xFFFFFFC1u, 0x00000002u },
        { 0xFFFFFFC2u, 0x00000002u },
        { 0xFFFFFFC3u, 0x00000002u },
        { 0xFFFFFFC4u, 0x00000002u },
        { 0xFFFFFFC5u, 0x00000002u },
        { 0xFFFFFFC6u, 0x00000002u },
        { 0xFFFFFFC7u, 0x00000002u },
        { 0xFFFFFFC8u, 0x00000002u },
        { 0xFFFFFFC9u, 0x00000002u },
        { 0xFFFFFFCAu, 0x00000002u },
        { 0xFFFFFFCBu, 0x00000002u },
        { 0xFFFFFFCCu, 0x00000002u },
        { 0xFFFFFFCDu, 0x00000002u },
        { 0xFFFFFFCEu, 0x00000002u },
        { 0xFFFFFFCFu, 0x00000002u },
        { 0xFFFFFFD0u, 0x00000002u },
        { 0xFFFFFFD1u, 0x00000002u },
        { 0xFFFFFFD2u, 0x00000002u },
        { 0xFFFFFFD3u, 0x00000002u },
        { 0xFFFFFFD4u, 0x00000002u },
        { 0xFFFFFFD5u, 0x00000002u },
        { 0xFFFFFFD6u, 0x00000002u },
        { 0xFFFFFFD7u, 0x00000002u },
        { 0xFFFFFFD8u, 0x00000002u },
        { 0xFFFFFFD9u, 0x00000002u },
        { 0xFFFFFFDAu, 0x00000002u },
        { 0xFFFFFFDBu, 0x00000002u },
        { 0xFFFFFFDCu, 0x00000002u },
        { 0xFFFFFFDDu, 0x00000002u },
        { 0xFFFFFFDEu, 0x00000002u },
        { 0xFFFFFFDFu, 0x00000002u },
        { 0xFFFFFFE0u, 0x00000002u },
        { 0xFFFFFFE1u, 0x00000002u },
        { 0xFFFFFFE2u, 0x00000002u },
        { 0xFFFFFFE3u, 0x00000002u },
        { 0xFFFFFFE4u, 0x00000002u },
        { 0xFFFFFFE5u, 0x00000002u },
        { 0xFFFFFFE6u, 0x00000002u },
        { 0xFFFFFFE7u, 0x00000002u },
        { 0xFFFFFFE8u, 0x00000002u },
        { 0xFFFFFFE9u, 0x00000002u },
        { 0xFFFFFFEAu, 0x00000002u },
        { 0xFFFFFFEBu, 0x00000002u },
        { 0xFFFFFFECu, 0x00000002u },
        { 0xFFFFFFEDu, 0x00000002u },
        { 0xFFFFFFEEu, 0x00000002u },
        { 0xFFFFFFEFu, 0x00000002u },
        { 0xFFFFFFF0u, 0x00000002u },
        { 0xFFFFFFF1u, 0x00000002u },
        { 0xFFFFFFF2u, 0x00000002u },
        { 0xFFFFFFF3u, 0x00000002u },
        { 0xFFFFFFF4u, 0x00000002u },
        { 0xFFFFFFF5u, 0x00000002u },
        { 0xFFFFFFF6u, 0x00000002u },
        { 0xFFFFFFF7u, 0x00000002u },
        { 0xFFFFFFF8u, 0x00000002u },
        { 0xFFFFFFF9u, 0x00000002u },
        { 0xFFFFFFFAu, 0x00000002u },
        { 0xFFFFFFFBu, 0x00000002u },
        { 0xFFFFFFFCu, 0x00000002u },
        { 0xFFFFFFFDu, 0x00000002u },
        { 0xFFFFFFFEu, 0x00000002u },
        { 0xFFFFFFFFu, 0x00000002u },
        { 0x00000001u, 0xFFFFFFFFu },
        { 0x00000002u, 0x80000000u },
        { 0x00000003u, 0x55555556u },
        { 0x00000004u, 0x40000000u },
        { 0x00000005u, 0x33333334u },
        { 0x00000006u, 0x2AAAAAABu },
        { 0x00000007u, 0x24924925u },
        { 0x00000008u, 0x20000000u },
        { 0x00000009u, 0x1C71C71Du },
        { 0x0000000Au, 0x1999999Au },
        { 0x0000000Bu, 0x1745D175u },
        { 0x0000000Cu, 0x15555556u },
        { 0x0000000Du, 0x13B13B14u },
        { 0x0000000Eu, 0x12492493u },
        { 0x0000000Fu, 0x11111112u },
        { 0x00000010u, 0x10000000u },
        { 0x00000011u, 0x0F0F0F10u },
        { 0x00000012u, 0x0E38E38Fu },
        { 0x00000013u, 0x0D79435Fu },
        { 0x00000014u, 0x0CCCCCCDu },
        { 0x00000015u, 0x0C30C30Du },
        { 0x00000016u, 0x0BA2E8BBu },
        { 0x00000017u, 0x0B21642Du },
        { 0x00000018u, 0x0AAAAAABu },
        { 0x00000019u, 0x0A3D70A4u },
        { 0x0000001Au, 0x09D89D8Au },
        { 0x0000001Bu, 0x097B425Fu },
        { 0x0000001Cu, 0x0924924Au },
        { 0x0000001Du, 0x08D3DCB1u },
        { 0x0000001Eu, 0x08888889u },
        { 0x0000001Fu, 0x08421085u },
        { 0x00000020u, 0x08000000u },
        { 0x00000021u, 0x07C1F07Du },
        { 0x00000022u, 0x07878788u },
        { 0x00000023u, 0x07507508u },
        { 0x00000024u, 0x071C71C8u },
        { 0x00000025u, 0x06EB3E46u },
        { 0x00000026u, 0x06BCA1B0u },
        { 0x00000027u, 0x06906907u },
        { 0x00000028u, 0x06666667u },
        { 0x00000029u, 0x063E7064u },
        { 0x0000002Au, 0x06186187u },
        { 0x0000002Bu, 0x05F417D1u },
        { 0x0000002Cu, 0x05D1745Eu },
        { 0x0000002Du, 0x05B05B06u },
        { 0x0000002Eu, 0x0590B217u },
        { 0x0000002Fu, 0x0572620Bu },
        { 0x00000030u, 0x05555556u },
        { 0x00000031u, 0x0539782Au },
        { 0x00000032u, 0x051EB852u },
        { 0x00000033u, 0x05050506u },
        { 0x00000034u, 0x04EC4EC5u },
        { 0x00000035u, 0x04D4873Fu },
        { 0x00000036u, 0x04BDA130u },
        { 0x00000037u, 0x04A7904Bu },
        { 0x00000038u, 0x04924925u },
        { 0x00000039u, 0x047DC120u },
        { 0x0000003Au, 0x0469EE59u },
        { 0x0000003Bu, 0x0456C798u },
        { 0x0000003Cu, 0x04444445u },
        { 0x0000003Du, 0x04325C54u },
        { 0x0000003Eu, 0x04210843u },
        { 0x0000003Fu, 0x04104105u },
        { 0x00000040u, 0x04000000u },
        { 0x00000041u, 0x03F03F04u },
        { 0xBF46BC00u, 0x00000002u },
        { 0x1A1A8D4Fu, 0x0000000Au },
        { 0x6D278932u, 0x00000003u },
        { 0x76846D19u, 0x00000003u },
        { 0x6A5B15B4u, 0x00000003u },
        { 0xEAF29DF3u, 0x00000002u },
        { 0xB2D7D206u, 0x00000002u },
        { 0x7E06665Du, 0x00000003u },
        { 0x7B70A2A8u, 0x00000003u },
        { 0x16AD70D7u, 0x0000000Cu },
        { 0x8002001Au, 0x00000002u },
        { 0x3CF06BE1u, 0x00000005u },
        { 0x892416DCu, 0x00000002u },
        { 0x9822A9FBu, 0x00000002u },
        { 0x5AE9E76Eu, 0x00000003u },
        { 0x575AC1A5u, 0x00000003u },
        { 0x09756650u, 0x0000001Cu },
        { 0x2B5C2D5Fu, 0x00000006u },
        { 0xED689C02u, 0x00000002u },
        { 0xFD59EBA9u, 0x00000002u },
        { 0x717BC504u, 0x00000003u },
        { 0x2C3A1F03u, 0x00000006u },
        { 0x83C071D6u, 0x00000002u },
        { 0x6242ADEDu, 0x00000003u },
        { 0xE859A6F8u, 0x00000002u },
        { 0x1756E2E7u, 0x0000000Bu },
        { 0xD0B0FCEAu, 0x00000002u },
        { 0x202E0C71u, 0x00000008u },
        { 0x4170C02Cu, 0x00000004u },
        { 0x512B1D0Bu, 0x00000004u },
        { 0xCACB113Eu, 0x00000002u },
        { 0xCBBD4B35u, 0x00000002u },
        { 0x31D604A0u, 0x00000006u },
        { 0x1771B16Fu, 0x0000000Bu },
        { 0xB704C2D2u, 0x00000002u },
        { 0x3C1DEE39u, 0x00000005u },
        { 0xF505A854u, 0x00000002u },
        { 0xC0CBC413u, 0x00000002u },
        { 0xB48D65A6u, 0x00000002u },
        { 0x4B4DB97Du, 0x00000004u },
        { 0xD4D71F48u, 0x00000002u },
        { 0xAEA4B8F7u, 0x00000002u },
        { 0x5DE18DBAu, 0x00000003u },
        { 0x129EB101u, 0x0000000Eu },
        { 0x48B11D7Cu, 0x00000004u },
        { 0x9556341Bu, 0x00000002u },
        { 0x531F0F0Eu, 0x00000004u },
        { 0xE77B18C5u, 0x00000002u },
        { 0x9FFD96F0u, 0x00000002u },
        { 0xFE8C197Fu, 0x00000002u },
        { 0xC198FDA2u, 0x00000002u },
        { 0x9C6974C9u, 0x00000002u },
        { 0x6BDDBFA4u, 0x00000003u },
        { 0x29E88D23u, 0x00000007u },
        { 0x3CABAD76u, 0x00000005u },
        { 0xCA50890Du, 0x00000002u },
        { 0x1C1E0B98u, 0x0000000Au },
        { 0xAFE7F307u, 0x00000002u },
        { 0x7BD0B28Au, 0x00000003u },
        { 0x25FB5991u, 0x00000007u },
        { 0x836A2ECCu, 0x00000002u },
        { 0x8B04EF2Bu, 0x00000002u },
        { 0xD1F2E0DEu, 0x00000002u },
        { 0x25DD2A55u, 0x00000007u },
    };
    for (const auto& e : cs)
        if (rcp32u_nonzero<0>(e.a) != e.r) return false;
    return true;
}
static_assert(rcp_bomb_q0());

static constexpr bool rcp_bomb_q4() {
    struct C { uint32_t a, r; };
    constexpr C cs[] = {
        { 0xFFFFFFD0u, 0x00000011u },
        { 0xFFFFFFD1u, 0x00000011u },
        { 0xFFFFFFD2u, 0x00000011u },
        { 0xFFFFFFD3u, 0x00000011u },
        { 0xFFFFFFD4u, 0x00000011u },
        { 0xFFFFFFD5u, 0x00000011u },
        { 0xFFFFFFD6u, 0x00000011u },
        { 0xFFFFFFD7u, 0x00000011u },
        { 0xFFFFFFD8u, 0x00000011u },
        { 0xFFFFFFD9u, 0x00000011u },
        { 0xFFFFFFDAu, 0x00000011u },
        { 0xFFFFFFDBu, 0x00000011u },
        { 0xFFFFFFDCu, 0x00000011u },
        { 0xFFFFFFDDu, 0x00000011u },
        { 0xFFFFFFDEu, 0x00000011u },
        { 0xFFFFFFDFu, 0x00000011u },
        { 0xFFFFFFE0u, 0x00000011u },
        { 0xFFFFFFE1u, 0x00000011u },
        { 0xFFFFFFE2u, 0x00000011u },
        { 0xFFFFFFE3u, 0x00000011u },
        { 0xFFFFFFE4u, 0x00000011u },
        { 0xFFFFFFE5u, 0x00000011u },
        { 0xFFFFFFE6u, 0x00000011u },
        { 0xFFFFFFE7u, 0x00000011u },
        { 0xFFFFFFE8u, 0x00000011u },
        { 0xFFFFFFE9u, 0x00000011u },
        { 0xFFFFFFEAu, 0x00000011u },
        { 0xFFFFFFEBu, 0x00000011u },
        { 0xFFFFFFECu, 0x00000011u },
        { 0xFFFFFFEDu, 0x00000011u },
        { 0xFFFFFFEEu, 0x00000011u },
        { 0xFFFFFFEFu, 0x00000011u },
        { 0xFFFFFFF0u, 0x00000011u },
        { 0xFFFFFFF1u, 0x00000011u },
        { 0xFFFFFFF2u, 0x00000011u },
        { 0xFFFFFFF3u, 0x00000011u },
        { 0xFFFFFFF4u, 0x00000011u },
        { 0xFFFFFFF5u, 0x00000011u },
        { 0xFFFFFFF6u, 0x00000011u },
        { 0xFFFFFFF7u, 0x00000011u },
        { 0xFFFFFFF8u, 0x00000011u },
        { 0xFFFFFFF9u, 0x00000011u },
        { 0xFFFFFFFAu, 0x00000011u },
        { 0xFFFFFFFBu, 0x00000011u },
        { 0xFFFFFFFCu, 0x00000011u },
        { 0xFFFFFFFDu, 0x00000011u },
        { 0xFFFFFFFEu, 0x00000011u },
        { 0xFFFFFFFFu, 0x00000011u },
        { 0x00000001u, 0xFFFFFFFFu },
        { 0x00000002u, 0xFFFFFFFFu },
        { 0x00000003u, 0xFFFFFFFFu },
        { 0x00000004u, 0xFFFFFFFFu },
        { 0x00000005u, 0xFFFFFFFFu },
        { 0x00000006u, 0xFFFFFFFFu },
        { 0x00000007u, 0xFFFFFFFFu },
        { 0x00000008u, 0xFFFFFFFFu },
        { 0x00000009u, 0xFFFFFFFFu },
        { 0x0000000Au, 0xFFFFFFFFu },
        { 0x0000000Bu, 0xFFFFFFFFu },
        { 0x0000000Cu, 0xFFFFFFFFu },
        { 0x0000000Du, 0xFFFFFFFFu },
        { 0x0000000Eu, 0xFFFFFFFFu },
        { 0x0000000Fu, 0xFFFFFFFFu },
        { 0x00000010u, 0xFFFFFFFFu },
        { 0x00000011u, 0xF0F0F0F1u },
        { 0x00000012u, 0xE38E38E5u },
        { 0x00000013u, 0xD79435E5u },
        { 0x00000014u, 0xCCCCCCCDu },
        { 0x00000015u, 0xC30C30C3u },
        { 0x00000016u, 0xBA2E8BA3u },
        { 0x00000017u, 0xB21642C9u },
        { 0x00000018u, 0xAAAAAAABu },
        { 0x00000019u, 0xA3D70A3Fu },
        { 0x0000001Au, 0x9D89D89Du },
        { 0x0000001Bu, 0x97B425EDu },
        { 0x0000001Cu, 0x92492493u },
        { 0x0000001Du, 0x8D3DCB09u },
        { 0x0000001Eu, 0x88888889u },
        { 0x0000001Fu, 0x84210843u },
        { 0x00000020u, 0x80000000u },
        { 0x00000021u, 0x7C1F07C3u },
        { 0x00000022u, 0x78787879u },
        { 0x00000023u, 0x75075076u },
        { 0x00000024u, 0x71C71C73u },
        { 0x00000025u, 0x6EB3E454u },
        { 0x00000026u, 0x6BCA1AF3u },
        { 0x00000027u, 0x6906906Au },
        { 0x00000028u, 0x66666667u },
        { 0x00000029u, 0x63E7063Fu },
        { 0x0000002Au, 0x61861862u },
        { 0x0000002Bu, 0x5F417D07u },
        { 0x0000002Cu, 0x5D1745D2u },
        { 0x0000002Du, 0x5B05B05Cu },
        { 0x0000002Eu, 0x590B2165u },
        { 0x0000002Fu, 0x572620AFu },
        { 0x00000030u, 0x55555556u },
        { 0x00000031u, 0x5397829Du },
        { 0x00000032u, 0x51EB8520u },
        { 0x00000033u, 0x50505051u },
        { 0x00000034u, 0x4EC4EC4Fu },
        { 0x00000035u, 0x4D4873EEu },
        { 0x00000036u, 0x4BDA12F7u },
        { 0x00000037u, 0x4A7904A8u },
        { 0x00000038u, 0x4924924Au },
        { 0x00000039u, 0x47DC11F8u },
        { 0x0000003Au, 0x469EE585u },
        { 0x0000003Bu, 0x456C797Fu },
        { 0x0000003Cu, 0x44444445u },
        { 0x0000003Du, 0x4325C540u },
        { 0x0000003Eu, 0x42108422u },
        { 0x0000003Fu, 0x41041042u },
        { 0x00000040u, 0x40000000u },
        { 0x00000041u, 0x3F03F040u },
        { 0x00000042u, 0x3E0F83E2u },
        { 0x00000043u, 0x3D226358u },
        { 0x00000044u, 0x3C3C3C3Du },
        { 0x00000045u, 0x3B5CC0EEu },
        { 0x00000046u, 0x3A83A83Bu },
        { 0x00000047u, 0x39B0AD13u },
        { 0x00000048u, 0x38E38E3Au },
        { 0x00000049u, 0x381C0E08u },
        { 0x0000004Au, 0x3759F22Au },
        { 0x0000004Bu, 0x369D036Au },
        { 0x0000004Cu, 0x35E50D7Au },
        { 0x0000004Du, 0x3531DEC1u },
        { 0x0000004Eu, 0x34834835u },
        { 0x0000004Fu, 0x33D91D2Bu },
        { 0x00000050u, 0x33333334u },
        { 0x866D0FA4u, 0x0000001Fu },
        { 0x7DC99D23u, 0x00000021u },
        { 0xF22B7D76u, 0x00000011u },
        { 0x29F8190Du, 0x00000062u },
        { 0xDD025B98u, 0x00000013u },
        { 0x6BBA0307u, 0x00000027u },
        { 0x05AD828Au, 0x000002D2u },
        { 0xFCFBE991u, 0x00000011u },
        { 0x65F37ECCu, 0x00000029u },
        { 0x0BD7FF2Bu, 0x0000015Au },
        { 0x7BFCB0DEu, 0x00000022u },
        { 0xF7C6BA55u, 0x00000011u },
        { 0xCB3F6D40u, 0x00000015u },
        { 0xBF00758Fu, 0x00000016u },
        { 0xA5091C72u, 0x00000019u },
        { 0xE5780F59u, 0x00000012u },
        { 0x37EC5AF4u, 0x0000004Au },
        { 0x6D168A33u, 0x00000026u },
        { 0xE69C1946u, 0x00000012u },
        { 0x6F1FAC9Du, 0x00000025u },
        { 0x49FBBBE8u, 0x00000038u },
        { 0x18E7A117u, 0x000000A5u },
        { 0xD76C3B5Au, 0x00000014u },
        { 0xCA419621u, 0x00000015u },
        { 0x3B9E441Cu, 0x00000045u },
        { 0xEA4F5E3Bu, 0x00000012u },
        { 0xE37156AEu, 0x00000013u },
        { 0x479A0FE5u, 0x0000003Au },
        { 0x37A7E790u, 0x0000004Au },
        { 0x929BA59Fu, 0x0000001Cu },
        { 0x8D787F42u, 0x0000001Du },
        { 0x46219DE9u, 0x0000003Bu },
        { 0x0D43DA44u, 0x00000135u },
        { 0x2F309B43u, 0x00000057u },
        { 0xA1F80916u, 0x0000001Au },
        { 0x4E51042Du, 0x00000035u },
        { 0xB6E89038u, 0x00000017u },
        { 0x0E6CA327u, 0x0000011Cu },
        { 0xEF23882Au, 0x00000012u },
        { 0x59A546B1u, 0x0000002Eu },
        { 0x688BBD6Cu, 0x00000028u },
        { 0xFACC614Bu, 0x00000011u },
        { 0x563FD07Eu, 0x00000030u },
        { 0x8A63A975u, 0x0000001Eu },
        { 0x191655E0u, 0x000000A4u },
        { 0xF04EB9AFu, 0x00000012u },
        { 0x4A36F612u, 0x00000038u },
        { 0xD79DB079u, 0x00000013u },
        { 0xBB188D94u, 0x00000016u },
        { 0x6018D053u, 0x0000002Bu },
        { 0x0F6C4CE6u, 0x0000010Au },
        { 0x71751FBDu, 0x00000025u },
        { 0x98BDD888u, 0x0000001Bu },
        { 0x665A0937u, 0x00000029u },
        { 0x50D068FAu, 0x00000033u },
        { 0xE19FFB41u, 0x00000013u },
        { 0x8700EABCu, 0x0000001Fu },
        { 0x9670085Bu, 0x0000001Cu },
        { 0xDE351E4Eu, 0x00000013u },
        { 0x2C2C8705u, 0x0000005Du },
        { 0xE41FB830u, 0x00000012u },
        { 0x414AB1BFu, 0x0000003Fu },
        { 0xA7E180E2u, 0x00000019u },
        { 0x74854709u, 0x00000024u },
    };
    for (const auto& e : cs)
        if (rcp32u_nonzero<4>(e.a) != e.r) return false;
    return true;
}
static_assert(rcp_bomb_q4());

static constexpr bool rcp_bomb_q8() {
    struct C { uint32_t a, r; };
    constexpr C cs[] = {
        { 0x000000C0u, 0xFFFFFFFFu },
        { 0x000000C1u, 0xFFFFFFFFu },
        { 0x000000C2u, 0xFFFFFFFFu },
        { 0x000000C3u, 0xFFFFFFFFu },
        { 0x000000C4u, 0xFFFFFFFFu },
        { 0x000000C5u, 0xFFFFFFFFu },
        { 0x000000C6u, 0xFFFFFFFFu },
        { 0x000000C7u, 0xFFFFFFFFu },
        { 0x000000C8u, 0xFFFFFFFFu },
        { 0x000000C9u, 0xFFFFFFFFu },
        { 0x000000CAu, 0xFFFFFFFFu },
        { 0x000000CBu, 0xFFFFFFFFu },
        { 0x000000CCu, 0xFFFFFFFFu },
        { 0x000000CDu, 0xFFFFFFFFu },
        { 0x000000CEu, 0xFFFFFFFFu },
        { 0x000000CFu, 0xFFFFFFFFu },
        { 0x000000D0u, 0xFFFFFFFFu },
        { 0x000000D1u, 0xFFFFFFFFu },
        { 0x000000D2u, 0xFFFFFFFFu },
        { 0x000000D3u, 0xFFFFFFFFu },
        { 0x000000D4u, 0xFFFFFFFFu },
        { 0x000000D5u, 0xFFFFFFFFu },
        { 0x000000D6u, 0xFFFFFFFFu },
        { 0x000000D7u, 0xFFFFFFFFu },
        { 0x000000D8u, 0xFFFFFFFFu },
        { 0x000000D9u, 0xFFFFFFFFu },
        { 0x000000DAu, 0xFFFFFFFFu },
        { 0x000000DBu, 0xFFFFFFFFu },
        { 0x000000DCu, 0xFFFFFFFFu },
        { 0x000000DDu, 0xFFFFFFFFu },
        { 0x000000DEu, 0xFFFFFFFFu },
        { 0x000000DFu, 0xFFFFFFFFu },
        { 0x000000E0u, 0xFFFFFFFFu },
        { 0x000000E1u, 0xFFFFFFFFu },
        { 0x000000E2u, 0xFFFFFFFFu },
        { 0x000000E3u, 0xFFFFFFFFu },
        { 0x000000E4u, 0xFFFFFFFFu },
        { 0x000000E5u, 0xFFFFFFFFu },
        { 0x000000E6u, 0xFFFFFFFFu },
        { 0x000000E7u, 0xFFFFFFFFu },
        { 0x000000E8u, 0xFFFFFFFFu },
        { 0x000000E9u, 0xFFFFFFFFu },
        { 0x000000EAu, 0xFFFFFFFFu },
        { 0x000000EBu, 0xFFFFFFFFu },
        { 0x000000ECu, 0xFFFFFFFFu },
        { 0x000000EDu, 0xFFFFFFFFu },
        { 0x000000EEu, 0xFFFFFFFFu },
        { 0x000000EFu, 0xFFFFFFFFu },
        { 0x000000F0u, 0xFFFFFFFFu },
        { 0x000000F1u, 0xFFFFFFFFu },
        { 0x000000F2u, 0xFFFFFFFFu },
        { 0x000000F3u, 0xFFFFFFFFu },
        { 0x000000F4u, 0xFFFFFFFFu },
        { 0x000000F5u, 0xFFFFFFFFu },
        { 0x000000F6u, 0xFFFFFFFFu },
        { 0x000000F7u, 0xFFFFFFFFu },
        { 0x000000F8u, 0xFFFFFFFFu },
        { 0x000000F9u, 0xFFFFFFFFu },
        { 0x000000FAu, 0xFFFFFFFFu },
        { 0x000000FBu, 0xFFFFFFFFu },
        { 0x000000FCu, 0xFFFFFFFFu },
        { 0x000000FDu, 0xFFFFFFFFu },
        { 0x000000FEu, 0xFFFFFFFFu },
        { 0x000000FFu, 0xFFFFFFFFu },
        { 0x00000100u, 0xFFFFFFFFu },
        { 0x00000101u, 0xFF00FF01u },
        { 0x00000102u, 0xFE03F80Fu },
        { 0x00000103u, 0xFD08E551u },
        { 0x00000104u, 0xFC0FC0FDu },
        { 0x00000105u, 0xFB188565u },
        { 0x00000106u, 0xFA232CF3u },
        { 0x00000107u, 0xF92FB221u },
        { 0x00000108u, 0xF83E0F85u },
        { 0x00000109u, 0xF74E3FC3u },
        { 0x0000010Au, 0xF6603D99u },
        { 0x0000010Bu, 0xF57403D5u },
        { 0x0000010Cu, 0xF4898D5Fu },
        { 0x0000010Du, 0xF3A0D52Du },
        { 0x0000010Eu, 0xF2B9D649u },
        { 0x0000010Fu, 0xF1D48BCFu },
        { 0x00000110u, 0xF0F0F0F1u },
        { 0x00000111u, 0xF00F00F1u },
        { 0x00000112u, 0xEF2EB71Fu },
        { 0x00000113u, 0xEE500EE5u },
        { 0x00000114u, 0xED7303B7u },
        { 0x00000115u, 0xEC979119u },
        { 0x00000116u, 0xEBBDB2A5u },
        { 0x00000117u, 0xEAE56403u },
        { 0x00000118u, 0xEA0EA0EBu },
        { 0x00000119u, 0xE9396521u },
        { 0x0000011Au, 0xE865AC7Bu },
        { 0x0000011Bu, 0xE79372E3u },
        { 0x0000011Cu, 0xE6C2B449u },
        { 0x0000011Du, 0xE5F36CB1u },
        { 0x0000011Eu, 0xE525982Bu },
        { 0x0000011Fu, 0xE45932D9u },
        { 0x00000120u, 0xE38E38E5u },
        { 0x00000121u, 0xE2C4A689u },
        { 0x00000122u, 0xE1FC780Fu },
        { 0x00000123u, 0xE135A9C9u },
        { 0x00000124u, 0xE070381Du },
        { 0x00000125u, 0xDFAC1F75u },
        { 0x00000126u, 0xDEE95C4Du },
        { 0x00000127u, 0xDE27EB2Du },
        { 0x00000128u, 0xDD67C8A7u },
        { 0x00000129u, 0xDCA8F159u },
        { 0x0000012Au, 0xDBEB61EFu },
        { 0x0000012Bu, 0xDB2F171Fu },
        { 0x0000012Cu, 0xDA740DA7u },
        { 0x0000012Du, 0xD9BA4257u },
        { 0x0000012Eu, 0xD901B203u },
        { 0x0000012Fu, 0xD84A598Fu },
        { 0x00000130u, 0xD79435E5u },
        { 0x00000131u, 0xD6DF43FDu },
        { 0x00000132u, 0xD62B80D7u },
        { 0x00000133u, 0xD578E97Du },
        { 0x00000134u, 0xD4C77B03u },
        { 0x00000135u, 0xD4173289u },
        { 0x00000136u, 0xD3680D37u },
        { 0x00000137u, 0xD2BA083Du },
        { 0x00000138u, 0xD20D20D3u },
        { 0x00000139u, 0xD161543Fu },
        { 0x0000013Au, 0xD0B69FCDu },
        { 0x0000013Bu, 0xD00D00D1u },
        { 0x0000013Cu, 0xCF6474A9u },
        { 0x0000013Du, 0xCEBCF8BBu },
        { 0x0000013Eu, 0xCE168A77u },
        { 0x0000013Fu, 0xCD712753u },
        { 0x00000140u, 0xCCCCCCCDu },
        { 0x22303BB8u, 0x0000077Du },
        { 0x499A48A7u, 0x0000037Bu },
        { 0x4EC41FAAu, 0x00000341u },
        { 0x01886831u, 0x0000A703u },
        { 0x189720ECu, 0x00000A6Au },
        { 0x7CA95ECBu, 0x0000020Eu },
        { 0x575ADFFEu, 0x000002EFu },
        { 0x2E55E2F5u, 0x00000587u },
        { 0x8CB0F160u, 0x000001D2u },
        { 0x77208F2Fu, 0x00000227u },
        { 0x5983FD92u, 0x000002DDu },
        { 0x1C6081F9u, 0x00000906u },
        { 0x66C5E114u, 0x0000027Eu },
        { 0x237CFDD3u, 0x00000737u },
        { 0x961ACC66u, 0x000001B5u },
        { 0xE4E2093Du, 0x0000011Fu },
        { 0xD2396408u, 0x00000138u },
        { 0xFCC60EB7u, 0x00000104u },
        { 0x8C07E07Au, 0x000001D5u },
        { 0x5C287CC1u, 0x000002C8u },
        { 0x28BE2E3Cu, 0x00000649u },
        { 0x32B165DBu, 0x0000050Du },
        { 0x2E950DCEu, 0x0000057Fu },
        { 0x4A5A2085u, 0x00000372u },
        { 0x28CA33B0u, 0x00000647u },
        { 0xC806E73Fu, 0x00000148u },
        { 0xD9016862u, 0x0000012Fu },
        { 0xA8797889u, 0x00000185u },
        { 0xAB4AA864u, 0x0000017Fu },
        { 0xCF44B6E3u, 0x0000013Du },
        { 0x53554436u, 0x00000313u },
        { 0xA5A948CDu, 0x0000018Cu },
        { 0x4C980058u, 0x00000358u },
        { 0x298338C7u, 0x0000062Bu },
        { 0x7C76354Au, 0x0000020Fu },
        { 0x78B09551u, 0x00000220u },
        { 0xBCA9EF8Cu, 0x0000015Cu },
        { 0x6B9910EBu, 0x00000262u },
        { 0x6D7B0F9Eu, 0x00000257u },
        { 0x41BEA215u, 0x000003E5u },
        { 0xAA8B6A00u, 0x00000181u },
        { 0xCD7F234Fu, 0x0000013Fu },
        { 0x2A3FE732u, 0x00000610u },
        { 0x806EF319u, 0x000001FFu },
        { 0x7F0EA3B4u, 0x00000204u },
        { 0x47F493F3u, 0x0000038Fu },
        { 0x333A1006u, 0x00000500u },
        { 0xE20D4C5Du, 0x00000122u },
        { 0x5AC110A8u, 0x000002D3u },
        { 0x4462C6D7u, 0x000003BFu },
        { 0x8C8C1E1Au, 0x000001D3u },
        { 0x6C19B1E1u, 0x0000025Fu },
        { 0x0B1F64DCu, 0x00001705u },
        { 0x83015FFBu, 0x000001F5u },
        { 0x0E59E56Eu, 0x000011D7u },
        { 0x470C67A5u, 0x0000039Bu },
        { 0xEB099450u, 0x00000117u },
        { 0x1B3A435Fu, 0x00000967u },
        { 0x125C7A02u, 0x00000DF2u },
        { 0xAD59F1A9u, 0x0000017Bu },
        { 0xE276D304u, 0x00000122u },
        { 0xBA4D9503u, 0x00000160u },
        { 0xD2B62FD6u, 0x00000138u },
        { 0xC2B713EDu, 0x00000151u },
    };
    for (const auto& e : cs)
        if (rcp32u_nonzero<8>(e.a) != e.r) return false;
    return true;
}
static_assert(rcp_bomb_q8());

static constexpr bool rcp_bomb_q12() {
    struct C { uint32_t a, r; };
    constexpr C cs[] = {
        { 0x00000FC0u, 0xFFFFFFFFu },
        { 0x00000FC1u, 0xFFFFFFFFu },
        { 0x00000FC2u, 0xFFFFFFFFu },
        { 0x00000FC3u, 0xFFFFFFFFu },
        { 0x00000FC4u, 0xFFFFFFFFu },
        { 0x00000FC5u, 0xFFFFFFFFu },
        { 0x00000FC6u, 0xFFFFFFFFu },
        { 0x00000FC7u, 0xFFFFFFFFu },
        { 0x00000FC8u, 0xFFFFFFFFu },
        { 0x00000FC9u, 0xFFFFFFFFu },
        { 0x00000FCAu, 0xFFFFFFFFu },
        { 0x00000FCBu, 0xFFFFFFFFu },
        { 0x00000FCCu, 0xFFFFFFFFu },
        { 0x00000FCDu, 0xFFFFFFFFu },
        { 0x00000FCEu, 0xFFFFFFFFu },
        { 0x00000FCFu, 0xFFFFFFFFu },
        { 0x00000FD0u, 0xFFFFFFFFu },
        { 0x00000FD1u, 0xFFFFFFFFu },
        { 0x00000FD2u, 0xFFFFFFFFu },
        { 0x00000FD3u, 0xFFFFFFFFu },
        { 0x00000FD4u, 0xFFFFFFFFu },
        { 0x00000FD5u, 0xFFFFFFFFu },
        { 0x00000FD6u, 0xFFFFFFFFu },
        { 0x00000FD7u, 0xFFFFFFFFu },
        { 0x00000FD8u, 0xFFFFFFFFu },
        { 0x00000FD9u, 0xFFFFFFFFu },
        { 0x00000FDAu, 0xFFFFFFFFu },
        { 0x00000FDBu, 0xFFFFFFFFu },
        { 0x00000FDCu, 0xFFFFFFFFu },
        { 0x00000FDDu, 0xFFFFFFFFu },
        { 0x00000FDEu, 0xFFFFFFFFu },
        { 0x00000FDFu, 0xFFFFFFFFu },
        { 0x00000FE0u, 0xFFFFFFFFu },
        { 0x00000FE1u, 0xFFFFFFFFu },
        { 0x00000FE2u, 0xFFFFFFFFu },
        { 0x00000FE3u, 0xFFFFFFFFu },
        { 0x00000FE4u, 0xFFFFFFFFu },
        { 0x00000FE5u, 0xFFFFFFFFu },
        { 0x00000FE6u, 0xFFFFFFFFu },
        { 0x00000FE7u, 0xFFFFFFFFu },
        { 0x00000FE8u, 0xFFFFFFFFu },
        { 0x00000FE9u, 0xFFFFFFFFu },
        { 0x00000FEAu, 0xFFFFFFFFu },
        { 0x00000FEBu, 0xFFFFFFFFu },
        { 0x00000FECu, 0xFFFFFFFFu },
        { 0x00000FEDu, 0xFFFFFFFFu },
        { 0x00000FEEu, 0xFFFFFFFFu },
        { 0x00000FEFu, 0xFFFFFFFFu },
        { 0x00000FF0u, 0xFFFFFFFFu },
        { 0x00000FF1u, 0xFFFFFFFFu },
        { 0x00000FF2u, 0xFFFFFFFFu },
        { 0x00000FF3u, 0xFFFFFFFFu },
        { 0x00000FF4u, 0xFFFFFFFFu },
        { 0x00000FF5u, 0xFFFFFFFFu },
        { 0x00000FF6u, 0xFFFFFFFFu },
        { 0x00000FF7u, 0xFFFFFFFFu },
        { 0x00000FF8u, 0xFFFFFFFFu },
        { 0x00000FF9u, 0xFFFFFFFFu },
        { 0x00000FFAu, 0xFFFFFFFFu },
        { 0x00000FFBu, 0xFFFFFFFFu },
        { 0x00000FFCu, 0xFFFFFFFFu },
        { 0x00000FFDu, 0xFFFFFFFFu },
        { 0x00000FFEu, 0xFFFFFFFFu },
        { 0x00000FFFu, 0xFFFFFFFFu },
        { 0x00001000u, 0xFFFFFFFFu },
        { 0x00001001u, 0xFFF000FFu },
        { 0x00001002u, 0xFFE003FFu },
        { 0x00001003u, 0xFFD008FFu },
        { 0x00001004u, 0xFFC00FFDu },
        { 0x00001005u, 0xFFB018F9u },
        { 0x00001006u, 0xFFA023F3u },
        { 0x00001007u, 0xFF9030EBu },
        { 0x00001008u, 0xFF803FE1u },
        { 0x00001009u, 0xFF7050D3u },
        { 0x0000100Au, 0xFF6063C1u },
        { 0x0000100Bu, 0xFF5078ADu },
        { 0x0000100Cu, 0xFF408F95u },
        { 0x0000100Du, 0xFF30A877u },
        { 0x0000100Eu, 0xFF20C355u },
        { 0x0000100Fu, 0xFF10E02Du },
        { 0x00001010u, 0xFF00FF01u },
        { 0x00001011u, 0xFEF11FCFu },
        { 0x00001012u, 0xFEE14295u },
        { 0x00001013u, 0xFED16755u },
        { 0x00001014u, 0xFEC18E0Fu },
        { 0x00001015u, 0xFEB1B6C1u },
        { 0x00001016u, 0xFEA1E16Bu },
        { 0x00001017u, 0xFE920E0Du },
        { 0x00001018u, 0xFE823CA5u },
        { 0x00001019u, 0xFE726D35u },
        { 0x0000101Au, 0xFE629FBDu },
        { 0x0000101Bu, 0xFE52D43Bu },
        { 0x0000101Cu, 0xFE430AAFu },
        { 0x0000101Du, 0xFE334317u },
        { 0x0000101Eu, 0xFE237D77u },
        { 0x0000101Fu, 0xFE13B9C9u },
        { 0x00001020u, 0xFE03F80Fu },
        { 0x00001021u, 0xFDF4384Du },
        { 0x00001022u, 0xFDE47A7Du },
        { 0x00001023u, 0xFDD4BE9Fu },
        { 0x00001024u, 0xFDC504B7u },
        { 0x00001025u, 0xFDB54CBFu },
        { 0x00001026u, 0xFDA596BBu },
        { 0x00001027u, 0xFD95E2A7u },
        { 0x00001028u, 0xFD863087u },
        { 0x00001029u, 0xFD768059u },
        { 0x0000102Au, 0xFD66D219u },
        { 0x0000102Bu, 0xFD5725CBu },
        { 0x0000102Cu, 0xFD477B6Fu },
        { 0x0000102Du, 0xFD37D2FFu },
        { 0x0000102Eu, 0xFD282C81u },
        { 0x0000102Fu, 0xFD1887F1u },
        { 0x00001030u, 0xFD08E551u },
        { 0x00001031u, 0xFCF9449Du },
        { 0x00001032u, 0xFCE9A5D9u },
        { 0x00001033u, 0xFCDA0903u },
        { 0x00001034u, 0xFCCA6E1Bu },
        { 0x00001035u, 0xFCBAD51Fu },
        { 0x00001036u, 0xFCAB3E0Fu },
        { 0x00001037u, 0xFC9BA8EBu },
        { 0x00001038u, 0xFC8C15B5u },
        { 0x00001039u, 0xFC7C8469u },
        { 0x0000103Au, 0xFC6CF507u },
        { 0x0000103Bu, 0xFC5D6793u },
        { 0x0000103Cu, 0xFC4DDC07u },
        { 0x0000103Du, 0xFC3E5267u },
        { 0x0000103Eu, 0xFC2ECAAFu },
        { 0x0000103Fu, 0xFC1F44E1u },
        { 0x00001040u, 0xFC0FC0FDu },
        { 0xFB3374FCu, 0x0000104Fu },
        { 0x8D28159Bu, 0x00001D05u },
        { 0x4162328Eu, 0x00003EA6u },
        { 0xC164D645u, 0x0000152Eu },
        { 0x2E966670u, 0x000057ECu },
        { 0xA3D912FFu, 0x00001900u },
        { 0x37675922u, 0x000049EFu },
        { 0xF2940A49u, 0x000010E3u },
        { 0xB5048724u, 0x000016A1u },
        { 0x60321EA3u, 0x00002A95u },
        { 0xF648C0F6u, 0x000010A2u },
        { 0xB119768Du, 0x00001721u },
        { 0x96C24B18u, 0x00001B2Cu },
        { 0xAFC79C87u, 0x0000174Eu },
        { 0x12B7FE0Au, 0x0000DAD2u },
        { 0x5C981F11u, 0x00002C3Du },
        { 0xD673664Cu, 0x0000131Au },
        { 0x03AC30ABu, 0x00045B48u },
        { 0x2057E45Eu, 0x00007EA5u },
        { 0x13DB47D5u, 0x0000CE48u },
        { 0x488ECCC0u, 0x00003874u },
        { 0xBBD4BF0Fu, 0x000015CFu },
        { 0x2E5087F2u, 0x00005871u },
        { 0x06DA74D9u, 0x000255ABu },
        { 0xFA12B274u, 0x00001062u },
        { 0x80BC6BB3u, 0x00001FD2u },
        { 0xE5233CC6u, 0x000011E1u },
        { 0xE0FD6A1Du, 0x00001235u },
        { 0x9A788B68u, 0x00001A85u },
        { 0xEF489A97u, 0x0000111Fu },
        { 0xD9BE96DAu, 0x000012D0u },
        { 0x4FA02BA1u, 0x00003371u },
        { 0x9CE90B9Cu, 0x00001A1Bu },
        { 0x3AECEFBBu, 0x00004583u },
        { 0xE9D26A2Eu, 0x00001185u },
        { 0xE8D6FD65u, 0x00001198u },
        { 0x04B02710u, 0x000369B4u },
        { 0xAA0F4F1Fu, 0x00001816u },
        { 0xB563CAC2u, 0x00001695u },
        { 0xF6726369u, 0x0000109Fu },
        { 0x10F111C4u, 0x0000F1C6u },
        { 0x10ABDCC3u, 0x0000F5B1u },
        { 0x89A10C96u, 0x00001DC3u },
        { 0xE94321ADu, 0x00001190u },
        { 0x3B9A3FB8u, 0x000044B9u },
        { 0xAD38FCA7u, 0x000017A6u },
        { 0x50F5C3AAu, 0x00003298u },
        { 0x789E3C31u, 0x000021F6u },
        { 0x3F9964ECu, 0x00004068u },
        { 0x0BCB52CBu, 0x00015B4Au },
        { 0x5C5EC3FEu, 0x00002C58u },
        { 0xB220F6F5u, 0x000016FFu },
        { 0x1A4F7560u, 0x00009BAFu },
        { 0xD379C32Fu, 0x0000135Fu },
        { 0x19FE2192u, 0x00009D96u },
        { 0x7DB4D5F9u, 0x00002096u },
        { 0x3C44A514u, 0x000043F7u },
        { 0xA20171D3u, 0x00001949u },
        { 0x0CEF3066u, 0x00013CAEu },
        { 0x59D39D3Du, 0x00002D9Au },
        { 0x5D1C6808u, 0x00002BFEu },
        { 0x59A9C2B7u, 0x00002DAFu },
        { 0x9A5A847Au, 0x00001A8Au },
        { 0x540B50C1u, 0x000030BDu },
    };
    for (const auto& e : cs)
        if (rcp32u_nonzero<12>(e.a) != e.r) return false;
    return true;
}
static_assert(rcp_bomb_q12());

static constexpr bool rcp_bomb_q16() {
    struct C { uint32_t a, r; };
    constexpr C cs[] = {
        { 0x0000FFC0u, 0xFFFFFFFFu },
        { 0x0000FFC1u, 0xFFFFFFFFu },
        { 0x0000FFC2u, 0xFFFFFFFFu },
        { 0x0000FFC3u, 0xFFFFFFFFu },
        { 0x0000FFC4u, 0xFFFFFFFFu },
        { 0x0000FFC5u, 0xFFFFFFFFu },
        { 0x0000FFC6u, 0xFFFFFFFFu },
        { 0x0000FFC7u, 0xFFFFFFFFu },
        { 0x0000FFC8u, 0xFFFFFFFFu },
        { 0x0000FFC9u, 0xFFFFFFFFu },
        { 0x0000FFCAu, 0xFFFFFFFFu },
        { 0x0000FFCBu, 0xFFFFFFFFu },
        { 0x0000FFCCu, 0xFFFFFFFFu },
        { 0x0000FFCDu, 0xFFFFFFFFu },
        { 0x0000FFCEu, 0xFFFFFFFFu },
        { 0x0000FFCFu, 0xFFFFFFFFu },
        { 0x0000FFD0u, 0xFFFFFFFFu },
        { 0x0000FFD1u, 0xFFFFFFFFu },
        { 0x0000FFD2u, 0xFFFFFFFFu },
        { 0x0000FFD3u, 0xFFFFFFFFu },
        { 0x0000FFD4u, 0xFFFFFFFFu },
        { 0x0000FFD5u, 0xFFFFFFFFu },
        { 0x0000FFD6u, 0xFFFFFFFFu },
        { 0x0000FFD7u, 0xFFFFFFFFu },
        { 0x0000FFD8u, 0xFFFFFFFFu },
        { 0x0000FFD9u, 0xFFFFFFFFu },
        { 0x0000FFDAu, 0xFFFFFFFFu },
        { 0x0000FFDBu, 0xFFFFFFFFu },
        { 0x0000FFDCu, 0xFFFFFFFFu },
        { 0x0000FFDDu, 0xFFFFFFFFu },
        { 0x0000FFDEu, 0xFFFFFFFFu },
        { 0x0000FFDFu, 0xFFFFFFFFu },
        { 0x0000FFE0u, 0xFFFFFFFFu },
        { 0x0000FFE1u, 0xFFFFFFFFu },
        { 0x0000FFE2u, 0xFFFFFFFFu },
        { 0x0000FFE3u, 0xFFFFFFFFu },
        { 0x0000FFE4u, 0xFFFFFFFFu },
        { 0x0000FFE5u, 0xFFFFFFFFu },
        { 0x0000FFE6u, 0xFFFFFFFFu },
        { 0x0000FFE7u, 0xFFFFFFFFu },
        { 0x0000FFE8u, 0xFFFFFFFFu },
        { 0x0000FFE9u, 0xFFFFFFFFu },
        { 0x0000FFEAu, 0xFFFFFFFFu },
        { 0x0000FFEBu, 0xFFFFFFFFu },
        { 0x0000FFECu, 0xFFFFFFFFu },
        { 0x0000FFEDu, 0xFFFFFFFFu },
        { 0x0000FFEEu, 0xFFFFFFFFu },
        { 0x0000FFEFu, 0xFFFFFFFFu },
        { 0x0000FFF0u, 0xFFFFFFFFu },
        { 0x0000FFF1u, 0xFFFFFFFFu },
        { 0x0000FFF2u, 0xFFFFFFFFu },
        { 0x0000FFF3u, 0xFFFFFFFFu },
        { 0x0000FFF4u, 0xFFFFFFFFu },
        { 0x0000FFF5u, 0xFFFFFFFFu },
        { 0x0000FFF6u, 0xFFFFFFFFu },
        { 0x0000FFF7u, 0xFFFFFFFFu },
        { 0x0000FFF8u, 0xFFFFFFFFu },
        { 0x0000FFF9u, 0xFFFFFFFFu },
        { 0x0000FFFAu, 0xFFFFFFFFu },
        { 0x0000FFFBu, 0xFFFFFFFFu },
        { 0x0000FFFCu, 0xFFFFFFFFu },
        { 0x0000FFFDu, 0xFFFFFFFFu },
        { 0x0000FFFEu, 0xFFFFFFFFu },
        { 0x0000FFFFu, 0xFFFFFFFFu },
        { 0x00010000u, 0xFFFFFFFFu },
        { 0x00010001u, 0xFFFF0001u },
        { 0x00010002u, 0xFFFE0005u },
        { 0x00010003u, 0xFFFD0009u },
        { 0x00010004u, 0xFFFC000Fu },
        { 0x00010005u, 0xFFFB0019u },
        { 0x00010006u, 0xFFFA0023u },
        { 0x00010007u, 0xFFF90031u },
        { 0x00010008u, 0xFFF8003Fu },
        { 0x00010009u, 0xFFF70051u },
        { 0x0001000Au, 0xFFF60063u },
        { 0x0001000Bu, 0xFFF50079u },
        { 0x0001000Cu, 0xFFF4008Fu },
        { 0x0001000Du, 0xFFF300A9u },
        { 0x0001000Eu, 0xFFF200C3u },
        { 0x0001000Fu, 0xFFF100E1u },
        { 0x00010010u, 0xFFF000FFu },
        { 0x00010011u, 0xFFEF0121u },
        { 0x00010012u, 0xFFEE0143u },
        { 0x00010013u, 0xFFED0169u },
        { 0x00010014u, 0xFFEC018Fu },
        { 0x00010015u, 0xFFEB01B9u },
        { 0x00010016u, 0xFFEA01E3u },
        { 0x00010017u, 0xFFE90211u },
        { 0x00010018u, 0xFFE8023Fu },
        { 0x00010019u, 0xFFE70271u },
        { 0x0001001Au, 0xFFE602A3u },
        { 0x0001001Bu, 0xFFE502D9u },
        { 0x0001001Cu, 0xFFE4030Fu },
        { 0x0001001Du, 0xFFE30349u },
        { 0x0001001Eu, 0xFFE20383u },
        { 0x0001001Fu, 0xFFE103C1u },
        { 0x00010020u, 0xFFE003FFu },
        { 0x00010021u, 0xFFDF0441u },
        { 0x00010022u, 0xFFDE0483u },
        { 0x00010023u, 0xFFDD04C9u },
        { 0x00010024u, 0xFFDC050Fu },
        { 0x00010025u, 0xFFDB0559u },
        { 0x00010026u, 0xFFDA05A3u },
        { 0x00010027u, 0xFFD905F1u },
        { 0x00010028u, 0xFFD8063Fu },
        { 0x00010029u, 0xFFD7068Fu },
        { 0x0001002Au, 0xFFD606E3u },
        { 0x0001002Bu, 0xFFD50737u },
        { 0x0001002Cu, 0xFFD4078Fu },
        { 0x0001002Du, 0xFFD307E7u },
        { 0x0001002Eu, 0xFFD20843u },
        { 0x0001002Fu, 0xFFD1089Fu },
        { 0x00010030u, 0xFFD008FFu },
        { 0x00010031u, 0xFFCF095Fu },
        { 0x00010032u, 0xFFCE09C3u },
        { 0x00010033u, 0xFFCD0A27u },
        { 0x00010034u, 0xFFCC0A8Du },
        { 0x00010035u, 0xFFCB0AF7u },
        { 0x00010036u, 0xFFCA0B61u },
        { 0x00010037u, 0xFFC90BCFu },
        { 0x00010038u, 0xFFC80C3Du },
        { 0x00010039u, 0xFFC70CAFu },
        { 0x0001003Au, 0xFFC60D21u },
        { 0x0001003Bu, 0xFFC50D95u },
        { 0x0001003Cu, 0xFFC40E0Du },
        { 0x0001003Du, 0xFFC30E85u },
        { 0x0001003Eu, 0xFFC20F01u },
        { 0x0001003Fu, 0xFFC10F7Du },
        { 0x00010040u, 0xFFC00FFDu },
        { 0xA426A110u, 0x00018F3Fu },
        { 0x7A68C11Fu, 0x00021763u },
        { 0x0EAAD4C2u, 0x0011742Cu },
        { 0xB7E52569u, 0x00016461u },
        { 0xEA5B2BC4u, 0x000117A5u },
        { 0x0D386EC3u, 0x00135D2Du },
        { 0xA4C4B696u, 0x00018DC0u },
        { 0x51DE03ADu, 0x00032084u },
        { 0xFEF1F9B8u, 0x00010110u },
        { 0xCAEAAEA7u, 0x000142F9u },
        { 0x4A800DAAu, 0x00036FADu },
        { 0x02A33E31u, 0x00610E32u },
        { 0x2878BEECu, 0x0006534Fu },
        { 0x2AB424CBu, 0x0005FEACu },
        { 0x8579ADFEu, 0x0001EB00u },
        { 0x77F218F5u, 0x00022262u },
        { 0x69F06F60u, 0x00026A9Fu },
        { 0x30CBB52Fu, 0x00053F12u },
        { 0x0273AB92u, 0x0068695Au },
        { 0xFBD417F9u, 0x0001043Eu },
        { 0x53813F14u, 0x000310D2u },
        { 0x6A0E83D3u, 0x000269F0u },
        { 0x2D295A66u, 0x0005AB26u },
        { 0x50E2FF3Du, 0x00032A39u },
        { 0x766EA208u, 0x0002295Du },
        { 0x59E3F4B7u, 0x0002D911u },
        { 0x9D634E7Au, 0x0001A066u },
        { 0xCACCD2C1u, 0x00014328u },
        { 0x304B4C3Cu, 0x00054D05u },
        { 0xFE61ABDBu, 0x000101A1u },
        { 0x2D4B5BCEu, 0x0005A6E5u },
        { 0xE717D685u, 0x00011B98u },
        { 0xC16D31B0u, 0x000152D1u },
        { 0x4EAF8D3Fu, 0x000340E2u },
        { 0xCD009662u, 0x00013FB0u },
        { 0xEA268E89u, 0x000117E4u },
        { 0xE2A18664u, 0x0001212Du },
        { 0xD7ABBCE3u, 0x00012FDFu },
        { 0x676B5236u, 0x000279B2u },
        { 0x447BBECDu, 0x0003BCF7u },
        { 0x4E20BE58u, 0x000346D5u },
        { 0xDACE9EC7u, 0x00012B84u },
        { 0x6C51234Au, 0x00025D0Bu },
        { 0xC43E6B51u, 0x00014DF4u },
        { 0xEFC28D8Cu, 0x00011158u },
        { 0x934ED6EBu, 0x0001BCE5u },
        { 0xD3A8DD9Eu, 0x000135A2u },
        { 0xD6FDD815u, 0x000130D5u },
        { 0xB071E800u, 0x0001736Du },
        { 0x8585494Fu, 0x0001EAD5u },
        { 0xAE2E9532u, 0x00017841u },
        { 0x5FB58919u, 0x0002ACBEu },
        { 0x10E101B4u, 0x000F2AB6u },
        { 0xFC9119F3u, 0x0001037Bu },
        { 0x97379E06u, 0x0001B164u },
        { 0xE511425Du, 0x00011E1Au },
        { 0x077D4EA8u, 0x00222E68u },
        { 0x1A3BACD7u, 0x0009C238u },
        { 0x9BC68C1Au, 0x0001A4B6u },
        { 0x1BF107E1u, 0x00092979u },
        { 0xD5A382DCu, 0x000132C3u },
        { 0x1D1CA5FBu, 0x0008CB2Du },
        { 0x6ADF336Eu, 0x00026539u },
        { 0x122D1DA5u, 0x000E1597u },
    };
    for (const auto& e : cs)
        if (rcp32u_nonzero<16>(e.a) != e.r) return false;
    return true;
}
static_assert(rcp_bomb_q16());

static constexpr bool rcp_bomb_q20() {
    struct C { uint32_t a, r; };
    constexpr C cs[] = {
        { 0x000FFFC0u, 0xFFFFFFFFu },
        { 0x000FFFC1u, 0xFFFFFFFFu },
        { 0x000FFFC2u, 0xFFFFFFFFu },
        { 0x000FFFC3u, 0xFFFFFFFFu },
        { 0x000FFFC4u, 0xFFFFFFFFu },
        { 0x000FFFC5u, 0xFFFFFFFFu },
        { 0x000FFFC6u, 0xFFFFFFFFu },
        { 0x000FFFC7u, 0xFFFFFFFFu },
        { 0x000FFFC8u, 0xFFFFFFFFu },
        { 0x000FFFC9u, 0xFFFFFFFFu },
        { 0x000FFFCAu, 0xFFFFFFFFu },
        { 0x000FFFCBu, 0xFFFFFFFFu },
        { 0x000FFFCCu, 0xFFFFFFFFu },
        { 0x000FFFCDu, 0xFFFFFFFFu },
        { 0x000FFFCEu, 0xFFFFFFFFu },
        { 0x000FFFCFu, 0xFFFFFFFFu },
        { 0x000FFFD0u, 0xFFFFFFFFu },
        { 0x000FFFD1u, 0xFFFFFFFFu },
        { 0x000FFFD2u, 0xFFFFFFFFu },
        { 0x000FFFD3u, 0xFFFFFFFFu },
        { 0x000FFFD4u, 0xFFFFFFFFu },
        { 0x000FFFD5u, 0xFFFFFFFFu },
        { 0x000FFFD6u, 0xFFFFFFFFu },
        { 0x000FFFD7u, 0xFFFFFFFFu },
        { 0x000FFFD8u, 0xFFFFFFFFu },
        { 0x000FFFD9u, 0xFFFFFFFFu },
        { 0x000FFFDAu, 0xFFFFFFFFu },
        { 0x000FFFDBu, 0xFFFFFFFFu },
        { 0x000FFFDCu, 0xFFFFFFFFu },
        { 0x000FFFDDu, 0xFFFFFFFFu },
        { 0x000FFFDEu, 0xFFFFFFFFu },
        { 0x000FFFDFu, 0xFFFFFFFFu },
        { 0x000FFFE0u, 0xFFFFFFFFu },
        { 0x000FFFE1u, 0xFFFFFFFFu },
        { 0x000FFFE2u, 0xFFFFFFFFu },
        { 0x000FFFE3u, 0xFFFFFFFFu },
        { 0x000FFFE4u, 0xFFFFFFFFu },
        { 0x000FFFE5u, 0xFFFFFFFFu },
        { 0x000FFFE6u, 0xFFFFFFFFu },
        { 0x000FFFE7u, 0xFFFFFFFFu },
        { 0x000FFFE8u, 0xFFFFFFFFu },
        { 0x000FFFE9u, 0xFFFFFFFFu },
        { 0x000FFFEAu, 0xFFFFFFFFu },
        { 0x000FFFEBu, 0xFFFFFFFFu },
        { 0x000FFFECu, 0xFFFFFFFFu },
        { 0x000FFFEDu, 0xFFFFFFFFu },
        { 0x000FFFEEu, 0xFFFFFFFFu },
        { 0x000FFFEFu, 0xFFFFFFFFu },
        { 0x000FFFF0u, 0xFFFFFFFFu },
        { 0x000FFFF1u, 0xFFFFFFFFu },
        { 0x000FFFF2u, 0xFFFFFFFFu },
        { 0x000FFFF3u, 0xFFFFFFFFu },
        { 0x000FFFF4u, 0xFFFFFFFFu },
        { 0x000FFFF5u, 0xFFFFFFFFu },
        { 0x000FFFF6u, 0xFFFFFFFFu },
        { 0x000FFFF7u, 0xFFFFFFFFu },
        { 0x000FFFF8u, 0xFFFFFFFFu },
        { 0x000FFFF9u, 0xFFFFFFFFu },
        { 0x000FFFFAu, 0xFFFFFFFFu },
        { 0x000FFFFBu, 0xFFFFFFFFu },
        { 0x000FFFFCu, 0xFFFFFFFFu },
        { 0x000FFFFDu, 0xFFFFFFFFu },
        { 0x000FFFFEu, 0xFFFFFFFFu },
        { 0x000FFFFFu, 0xFFFFFFFFu },
        { 0x00100000u, 0xFFFFFFFFu },
        { 0x00100001u, 0xFFFFF001u },
        { 0x00100002u, 0xFFFFE001u },
        { 0x00100003u, 0xFFFFD001u },
        { 0x00100004u, 0xFFFFC001u },
        { 0x00100005u, 0xFFFFB001u },
        { 0x00100006u, 0xFFFFA001u },
        { 0x00100007u, 0xFFFF9001u },
        { 0x00100008u, 0xFFFF8001u },
        { 0x00100009u, 0xFFFF7001u },
        { 0x0010000Au, 0xFFFF6001u },
        { 0x0010000Bu, 0xFFFF5001u },
        { 0x0010000Cu, 0xFFFF4001u },
        { 0x0010000Du, 0xFFFF3001u },
        { 0x0010000Eu, 0xFFFF2001u },
        { 0x0010000Fu, 0xFFFF1001u },
        { 0x00100010u, 0xFFFF0001u },
        { 0x00100011u, 0xFFFEF001u },
        { 0x00100012u, 0xFFFEE001u },
        { 0x00100013u, 0xFFFED001u },
        { 0x00100014u, 0xFFFEC001u },
        { 0x00100015u, 0xFFFEB001u },
        { 0x00100016u, 0xFFFEA001u },
        { 0x00100017u, 0xFFFE9003u },
        { 0x00100018u, 0xFFFE8003u },
        { 0x00100019u, 0xFFFE7003u },
        { 0x0010001Au, 0xFFFE6003u },
        { 0x0010001Bu, 0xFFFE5003u },
        { 0x0010001Cu, 0xFFFE4003u },
        { 0x0010001Du, 0xFFFE3003u },
        { 0x0010001Eu, 0xFFFE2003u },
        { 0x0010001Fu, 0xFFFE1003u },
        { 0x00100020u, 0xFFFE0005u },
        { 0x00100021u, 0xFFFDF005u },
        { 0x00100022u, 0xFFFDE005u },
        { 0x00100023u, 0xFFFDD005u },
        { 0x00100024u, 0xFFFDC005u },
        { 0x00100025u, 0xFFFDB005u },
        { 0x00100026u, 0xFFFDA005u },
        { 0x00100027u, 0xFFFD9005u },
        { 0x00100028u, 0xFFFD8007u },
        { 0x00100029u, 0xFFFD7007u },
        { 0x0010002Au, 0xFFFD6007u },
        { 0x0010002Bu, 0xFFFD5007u },
        { 0x0010002Cu, 0xFFFD4007u },
        { 0x0010002Du, 0xFFFD3007u },
        { 0x0010002Eu, 0xFFFD2009u },
        { 0x0010002Fu, 0xFFFD1009u },
        { 0x00100030u, 0xFFFD0009u },
        { 0x00100031u, 0xFFFCF009u },
        { 0x00100032u, 0xFFFCE009u },
        { 0x00100033u, 0xFFFCD00Bu },
        { 0x00100034u, 0xFFFCC00Bu },
        { 0x00100035u, 0xFFFCB00Bu },
        { 0x00100036u, 0xFFFCA00Bu },
        { 0x00100037u, 0xFFFC900Bu },
        { 0x00100038u, 0xFFFC800Du },
        { 0x00100039u, 0xFFFC700Du },
        { 0x0010003Au, 0xFFFC600Du },
        { 0x0010003Bu, 0xFFFC500Du },
        { 0x0010003Cu, 0xFFFC400Fu },
        { 0x0010003Du, 0xFFFC300Fu },
        { 0x0010003Eu, 0xFFFC200Fu },
        { 0x0010003Fu, 0xFFFC100Fu },
        { 0x00100040u, 0xFFFC000Fu },
        { 0x609457F4u, 0x002A6922u },
        { 0x2A210333u, 0x006139ADu },
        { 0xC07A5E46u, 0x001547C6u },
        { 0x286CCD9Du, 0x006552CBu },
        { 0x54E988E8u, 0x00303CF0u },
        { 0x4E67AA17u, 0x00343DDAu },
        { 0x0064D05Au, 0x28A11BB1u },
        { 0x08DEC721u, 0x01CDC500u },
        { 0xBD8EE11Cu, 0x00159BB0u },
        { 0x807DF73Bu, 0x001FE0A2u },
        { 0x74893BAEu, 0x002325DEu },
        { 0xEC6850E5u, 0x00115376u },
        { 0x57285490u, 0x002EFED0u },
        { 0x4341CE9Fu, 0x003CE693u },
        { 0xE604B442u, 0x0011CEAAu },
        { 0x3E11EEE9u, 0x0041FD6Eu },
        { 0xFFB11744u, 0x001004F1u },
        { 0x7EA75443u, 0x00205716u },
        { 0x2C9D8E16u, 0x005BCE89u },
        { 0x3364652Du, 0x004FB36Cu },
        { 0x0D6F9D38u, 0x0130DA52u },
        { 0xD49CEC27u, 0x001343DBu },
        { 0x36D75D2Au, 0x004AB034u },
        { 0x23ECB7B1u, 0x0072042Fu },
        { 0x2D299A6Cu, 0x005AB1D8u },
        { 0x7C2F3A4Bu, 0x0020FBB3u },
        { 0x6B46F57Eu, 0x00262E75u },
        { 0x51002A75u, 0x00329148u },
        { 0xBB9802E0u, 0x0015D59Cu },
        { 0x86ED22AFu, 0x001E5B79u },
        { 0x77266B12u, 0x00226077u },
        { 0xA1C04179u, 0x001952A8u },
        { 0xCE1B0A94u, 0x0013DF91u },
        { 0xB48BC953u, 0x0016AFCEu },
        { 0xDE2911E6u, 0x00126FE8u },
        { 0x175EC0BDu, 0x00AF4438u },
        { 0x5EAE2588u, 0x002B42EBu },
        { 0x38CA9237u, 0x00481FADu },
        { 0xDF8F7DFAu, 0x00125259u },
        { 0xFDA1AC41u, 0x00102640u },
        { 0x4F1C07BCu, 0x0033C6BFu },
        { 0x1797215Bu, 0x00ADA15Cu },
        { 0x847B834Eu, 0x001EEAD5u },
        { 0x1BA74805u, 0x00941E77u },
        { 0x3772A530u, 0x0049DF0Au },
        { 0xFB715ABFu, 0x00104A3Du },
        { 0xEB8435E2u, 0x0011643Eu },
        { 0x68EA1809u, 0x00270A96u },
        { 0x33B731E4u, 0x004F33D1u },
        { 0xAA0F6263u, 0x001815EBu },
        { 0x2589E9B6u, 0x006D1D2Fu },
        { 0x0A84E04Du, 0x0185638Du },
        { 0x24DA21D8u, 0x006F25A6u },
        { 0x7B419C47u, 0x00213B49u },
        { 0x37CA32CAu, 0x00496B1Cu },
        { 0x9CB6A4D1u, 0x001A230Bu },
        { 0x18EB290Cu, 0x00A46010u },
        { 0x7616AC6Bu, 0x0022AF93u },
        { 0x1733E51Eu, 0x00B087F5u },
        { 0x0CA6A995u, 0x0143C4ABu },
        { 0xCE8D3B80u, 0x0013D495u },
        { 0xF83F76CFu, 0x00107FE9u },
        { 0xB0FB14B2u, 0x001724CEu },
        { 0x86687299u, 0x001E7971u },
    };
    for (const auto& e : cs)
        if (rcp32u_nonzero<20>(e.a) != e.r) return false;
    return true;
}
static_assert(rcp_bomb_q20());

static constexpr bool rcp_bomb_q24() {
    struct C { uint32_t a, r; };
    constexpr C cs[] = {
        { 0x00FFFFC0u, 0xFFFFFFFFu },
        { 0x00FFFFC1u, 0xFFFFFFFFu },
        { 0x00FFFFC2u, 0xFFFFFFFFu },
        { 0x00FFFFC3u, 0xFFFFFFFFu },
        { 0x00FFFFC4u, 0xFFFFFFFFu },
        { 0x00FFFFC5u, 0xFFFFFFFFu },
        { 0x00FFFFC6u, 0xFFFFFFFFu },
        { 0x00FFFFC7u, 0xFFFFFFFFu },
        { 0x00FFFFC8u, 0xFFFFFFFFu },
        { 0x00FFFFC9u, 0xFFFFFFFFu },
        { 0x00FFFFCAu, 0xFFFFFFFFu },
        { 0x00FFFFCBu, 0xFFFFFFFFu },
        { 0x00FFFFCCu, 0xFFFFFFFFu },
        { 0x00FFFFCDu, 0xFFFFFFFFu },
        { 0x00FFFFCEu, 0xFFFFFFFFu },
        { 0x00FFFFCFu, 0xFFFFFFFFu },
        { 0x00FFFFD0u, 0xFFFFFFFFu },
        { 0x00FFFFD1u, 0xFFFFFFFFu },
        { 0x00FFFFD2u, 0xFFFFFFFFu },
        { 0x00FFFFD3u, 0xFFFFFFFFu },
        { 0x00FFFFD4u, 0xFFFFFFFFu },
        { 0x00FFFFD5u, 0xFFFFFFFFu },
        { 0x00FFFFD6u, 0xFFFFFFFFu },
        { 0x00FFFFD7u, 0xFFFFFFFFu },
        { 0x00FFFFD8u, 0xFFFFFFFFu },
        { 0x00FFFFD9u, 0xFFFFFFFFu },
        { 0x00FFFFDAu, 0xFFFFFFFFu },
        { 0x00FFFFDBu, 0xFFFFFFFFu },
        { 0x00FFFFDCu, 0xFFFFFFFFu },
        { 0x00FFFFDDu, 0xFFFFFFFFu },
        { 0x00FFFFDEu, 0xFFFFFFFFu },
        { 0x00FFFFDFu, 0xFFFFFFFFu },
        { 0x00FFFFE0u, 0xFFFFFFFFu },
        { 0x00FFFFE1u, 0xFFFFFFFFu },
        { 0x00FFFFE2u, 0xFFFFFFFFu },
        { 0x00FFFFE3u, 0xFFFFFFFFu },
        { 0x00FFFFE4u, 0xFFFFFFFFu },
        { 0x00FFFFE5u, 0xFFFFFFFFu },
        { 0x00FFFFE6u, 0xFFFFFFFFu },
        { 0x00FFFFE7u, 0xFFFFFFFFu },
        { 0x00FFFFE8u, 0xFFFFFFFFu },
        { 0x00FFFFE9u, 0xFFFFFFFFu },
        { 0x00FFFFEAu, 0xFFFFFFFFu },
        { 0x00FFFFEBu, 0xFFFFFFFFu },
        { 0x00FFFFECu, 0xFFFFFFFFu },
        { 0x00FFFFEDu, 0xFFFFFFFFu },
        { 0x00FFFFEEu, 0xFFFFFFFFu },
        { 0x00FFFFEFu, 0xFFFFFFFFu },
        { 0x00FFFFF0u, 0xFFFFFFFFu },
        { 0x00FFFFF1u, 0xFFFFFFFFu },
        { 0x00FFFFF2u, 0xFFFFFFFFu },
        { 0x00FFFFF3u, 0xFFFFFFFFu },
        { 0x00FFFFF4u, 0xFFFFFFFFu },
        { 0x00FFFFF5u, 0xFFFFFFFFu },
        { 0x00FFFFF6u, 0xFFFFFFFFu },
        { 0x00FFFFF7u, 0xFFFFFFFFu },
        { 0x00FFFFF8u, 0xFFFFFFFFu },
        { 0x00FFFFF9u, 0xFFFFFFFFu },
        { 0x00FFFFFAu, 0xFFFFFFFFu },
        { 0x00FFFFFBu, 0xFFFFFFFFu },
        { 0x00FFFFFCu, 0xFFFFFFFFu },
        { 0x00FFFFFDu, 0xFFFFFFFFu },
        { 0x00FFFFFEu, 0xFFFFFFFFu },
        { 0x00FFFFFFu, 0xFFFFFFFFu },
        { 0x01000000u, 0xFFFFFFFFu },
        { 0x01000001u, 0xFFFFFF01u },
        { 0x01000002u, 0xFFFFFE01u },
        { 0x01000003u, 0xFFFFFD01u },
        { 0x01000004u, 0xFFFFFC01u },
        { 0x01000005u, 0xFFFFFB01u },
        { 0x01000006u, 0xFFFFFA01u },
        { 0x01000007u, 0xFFFFF901u },
        { 0x01000008u, 0xFFFFF801u },
        { 0x01000009u, 0xFFFFF701u },
        { 0x0100000Au, 0xFFFFF601u },
        { 0x0100000Bu, 0xFFFFF501u },
        { 0x0100000Cu, 0xFFFFF401u },
        { 0x0100000Du, 0xFFFFF301u },
        { 0x0100000Eu, 0xFFFFF201u },
        { 0x0100000Fu, 0xFFFFF101u },
        { 0x01000010u, 0xFFFFF001u },
        { 0x01000011u, 0xFFFFEF01u },
        { 0x01000012u, 0xFFFFEE01u },
        { 0x01000013u, 0xFFFFED01u },
        { 0x01000014u, 0xFFFFEC01u },
        { 0x01000015u, 0xFFFFEB01u },
        { 0x01000016u, 0xFFFFEA01u },
        { 0x01000017u, 0xFFFFE901u },
        { 0x01000018u, 0xFFFFE801u },
        { 0x01000019u, 0xFFFFE701u },
        { 0x0100001Au, 0xFFFFE601u },
        { 0x0100001Bu, 0xFFFFE501u },
        { 0x0100001Cu, 0xFFFFE401u },
        { 0x0100001Du, 0xFFFFE301u },
        { 0x0100001Eu, 0xFFFFE201u },
        { 0x0100001Fu, 0xFFFFE101u },
        { 0x01000020u, 0xFFFFE001u },
        { 0x01000021u, 0xFFFFDF01u },
        { 0x01000022u, 0xFFFFDE01u },
        { 0x01000023u, 0xFFFFDD01u },
        { 0x01000024u, 0xFFFFDC01u },
        { 0x01000025u, 0xFFFFDB01u },
        { 0x01000026u, 0xFFFFDA01u },
        { 0x01000027u, 0xFFFFD901u },
        { 0x01000028u, 0xFFFFD801u },
        { 0x01000029u, 0xFFFFD701u },
        { 0x0100002Au, 0xFFFFD601u },
        { 0x0100002Bu, 0xFFFFD501u },
        { 0x0100002Cu, 0xFFFFD401u },
        { 0x0100002Du, 0xFFFFD301u },
        { 0x0100002Eu, 0xFFFFD201u },
        { 0x0100002Fu, 0xFFFFD101u },
        { 0x01000030u, 0xFFFFD001u },
        { 0x01000031u, 0xFFFFCF01u },
        { 0x01000032u, 0xFFFFCE01u },
        { 0x01000033u, 0xFFFFCD01u },
        { 0x01000034u, 0xFFFFCC01u },
        { 0x01000035u, 0xFFFFCB01u },
        { 0x01000036u, 0xFFFFCA01u },
        { 0x01000037u, 0xFFFFC901u },
        { 0x01000038u, 0xFFFFC801u },
        { 0x01000039u, 0xFFFFC701u },
        { 0x0100003Au, 0xFFFFC601u },
        { 0x0100003Bu, 0xFFFFC501u },
        { 0x0100003Cu, 0xFFFFC401u },
        { 0x0100003Du, 0xFFFFC301u },
        { 0x0100003Eu, 0xFFFFC201u },
        { 0x0100003Fu, 0xFFFFC101u },
        { 0x01000040u, 0xFFFFC001u },
        { 0x02EF8408u, 0x573480ECu },
        { 0x86A9AEB7u, 0x01E6AAD9u },
        { 0xD56B007Au, 0x01331403u },
        { 0x0F751CC1u, 0x108FC32Du },
        { 0xD0964E3Cu, 0x013A30A7u },
        { 0x8B8F05DBu, 0x01D59836u },
        { 0xDFEA2DCEu, 0x0124AECDu },
        { 0x5130C085u, 0x0327304Cu },
        { 0xF5E453B0u, 0x010A860Du },
        { 0x6B7E873Fu, 0x0261AB79u },
        { 0x0D688862u, 0x1317B51Eu },
        { 0xA77A1889u, 0x01875047u },
        { 0xEDC6C864u, 0x01139EC5u },
        { 0xB2F656E3u, 0x016E333Bu },
        { 0x97EE6436u, 0x01AF5A65u },
        { 0x4B73E8CDu, 0x036491E0u },
        { 0x16962058u, 0x0B5590ABu },
        { 0x5D0ED8C7u, 0x02C03FBFu },
        { 0xF061554Au, 0x0110A280u },
        { 0x1DE53551u, 0x08902E48u },
        { 0x024A0F8Cu, 0x6FD3183Eu },
        { 0xB89EB0EBu, 0x0162FA5Fu },
        { 0xE1D82F9Eu, 0x01222E98u },
        { 0x88FD4215u, 0x01DE6702u },
        { 0x61ED8A00u, 0x029D3A27u },
        { 0x579EC34Fu, 0x02EBF4A6u },
        { 0x422F0732u, 0x03DE36ACu },
        { 0xF6579319u, 0x010A095Cu },
        { 0xC052C3B4u, 0x0154C272u },
        { 0x2CCE33F3u, 0x05B6ADA0u },
        { 0x83DB3006u, 0x01F106BCu },
        { 0x9D3FEC5Du, 0x01A0C390u },
        { 0x800730A8u, 0x01FFE33Fu },
        { 0x3B9666D7u, 0x044BD3EFu },
        { 0xBCFF3E1Au, 0x015AC1BBu },
        { 0xAD3651E1u, 0x017A5B54u },
        { 0xD08784DCu, 0x013A46EFu },
        { 0x7E2EFFFBu, 0x02075EC7u },
        { 0xF7BF056Eu, 0x01088760u },
        { 0x18B307A5u, 0x0A5D59CBu },
        { 0x8EB3B450u, 0x01CB4038u },
        { 0xE601E35Fu, 0x011CEE15u },
        { 0xDFD39A02u, 0x0124CC53u },
        { 0x842A91A9u, 0x01EFDC36u },
        { 0x4482F304u, 0x03BC91AEu },
        { 0x9A4F3503u, 0x01A8B486u },
        { 0x215F4FD6u, 0x07ABC89Du },
        { 0x1D51B3EDu, 0x08BB4333u },
        { 0xBBF7B4F8u, 0x015CA7E4u },
        { 0xD91158E7u, 0x012DEA3Au },
        { 0x0D01BAEAu, 0x13AE9C81u },
        { 0x5EA17271u, 0x02B48B90u },
        { 0xD953AE2Cu, 0x012D8E13u },
        { 0x1E20F30Bu, 0x087F337Cu },
        { 0x552BAF3Eu, 0x0301778Fu },
        { 0x031B1135u, 0x526DA1DDu },
        { 0xB08BD2A0u, 0x0173362Fu },
        { 0x7498E76Fu, 0x02321249u },
        { 0xF8B340D2u, 0x0107839Au },
        { 0xAE4C1439u, 0x01780062u },
        { 0x09FC5654u, 0x19A2FD7Bu },
        { 0x167A5A13u, 0x0B6391F0u },
        { 0xAEA7C3A6u, 0x01773B00u },
        { 0x0C923F7Du, 0x145D26EAu },
    };
    for (const auto& e : cs)
        if (rcp32u_nonzero<24>(e.a) != e.r) return false;
    return true;
}
static_assert(rcp_bomb_q24());

static constexpr bool rcp_bomb_q28() {
    struct C { uint32_t a, r; };
    constexpr C cs[] = {
        { 0x0FFFFFC0u, 0xFFFFFFFFu },
        { 0x0FFFFFC1u, 0xFFFFFFFFu },
        { 0x0FFFFFC2u, 0xFFFFFFFFu },
        { 0x0FFFFFC3u, 0xFFFFFFFFu },
        { 0x0FFFFFC4u, 0xFFFFFFFFu },
        { 0x0FFFFFC5u, 0xFFFFFFFFu },
        { 0x0FFFFFC6u, 0xFFFFFFFFu },
        { 0x0FFFFFC7u, 0xFFFFFFFFu },
        { 0x0FFFFFC8u, 0xFFFFFFFFu },
        { 0x0FFFFFC9u, 0xFFFFFFFFu },
        { 0x0FFFFFCAu, 0xFFFFFFFFu },
        { 0x0FFFFFCBu, 0xFFFFFFFFu },
        { 0x0FFFFFCCu, 0xFFFFFFFFu },
        { 0x0FFFFFCDu, 0xFFFFFFFFu },
        { 0x0FFFFFCEu, 0xFFFFFFFFu },
        { 0x0FFFFFCFu, 0xFFFFFFFFu },
        { 0x0FFFFFD0u, 0xFFFFFFFFu },
        { 0x0FFFFFD1u, 0xFFFFFFFFu },
        { 0x0FFFFFD2u, 0xFFFFFFFFu },
        { 0x0FFFFFD3u, 0xFFFFFFFFu },
        { 0x0FFFFFD4u, 0xFFFFFFFFu },
        { 0x0FFFFFD5u, 0xFFFFFFFFu },
        { 0x0FFFFFD6u, 0xFFFFFFFFu },
        { 0x0FFFFFD7u, 0xFFFFFFFFu },
        { 0x0FFFFFD8u, 0xFFFFFFFFu },
        { 0x0FFFFFD9u, 0xFFFFFFFFu },
        { 0x0FFFFFDAu, 0xFFFFFFFFu },
        { 0x0FFFFFDBu, 0xFFFFFFFFu },
        { 0x0FFFFFDCu, 0xFFFFFFFFu },
        { 0x0FFFFFDDu, 0xFFFFFFFFu },
        { 0x0FFFFFDEu, 0xFFFFFFFFu },
        { 0x0FFFFFDFu, 0xFFFFFFFFu },
        { 0x0FFFFFE0u, 0xFFFFFFFFu },
        { 0x0FFFFFE1u, 0xFFFFFFFFu },
        { 0x0FFFFFE2u, 0xFFFFFFFFu },
        { 0x0FFFFFE3u, 0xFFFFFFFFu },
        { 0x0FFFFFE4u, 0xFFFFFFFFu },
        { 0x0FFFFFE5u, 0xFFFFFFFFu },
        { 0x0FFFFFE6u, 0xFFFFFFFFu },
        { 0x0FFFFFE7u, 0xFFFFFFFFu },
        { 0x0FFFFFE8u, 0xFFFFFFFFu },
        { 0x0FFFFFE9u, 0xFFFFFFFFu },
        { 0x0FFFFFEAu, 0xFFFFFFFFu },
        { 0x0FFFFFEBu, 0xFFFFFFFFu },
        { 0x0FFFFFECu, 0xFFFFFFFFu },
        { 0x0FFFFFEDu, 0xFFFFFFFFu },
        { 0x0FFFFFEEu, 0xFFFFFFFFu },
        { 0x0FFFFFEFu, 0xFFFFFFFFu },
        { 0x0FFFFFF0u, 0xFFFFFFFFu },
        { 0x0FFFFFF1u, 0xFFFFFFFFu },
        { 0x0FFFFFF2u, 0xFFFFFFFFu },
        { 0x0FFFFFF3u, 0xFFFFFFFFu },
        { 0x0FFFFFF4u, 0xFFFFFFFFu },
        { 0x0FFFFFF5u, 0xFFFFFFFFu },
        { 0x0FFFFFF6u, 0xFFFFFFFFu },
        { 0x0FFFFFF7u, 0xFFFFFFFFu },
        { 0x0FFFFFF8u, 0xFFFFFFFFu },
        { 0x0FFFFFF9u, 0xFFFFFFFFu },
        { 0x0FFFFFFAu, 0xFFFFFFFFu },
        { 0x0FFFFFFBu, 0xFFFFFFFFu },
        { 0x0FFFFFFCu, 0xFFFFFFFFu },
        { 0x0FFFFFFDu, 0xFFFFFFFFu },
        { 0x0FFFFFFEu, 0xFFFFFFFFu },
        { 0x0FFFFFFFu, 0xFFFFFFFFu },
        { 0x10000000u, 0xFFFFFFFFu },
        { 0x10000001u, 0xFFFFFFF1u },
        { 0x10000002u, 0xFFFFFFE1u },
        { 0x10000003u, 0xFFFFFFD1u },
        { 0x10000004u, 0xFFFFFFC1u },
        { 0x10000005u, 0xFFFFFFB1u },
        { 0x10000006u, 0xFFFFFFA1u },
        { 0x10000007u, 0xFFFFFF91u },
        { 0x10000008u, 0xFFFFFF81u },
        { 0x10000009u, 0xFFFFFF71u },
        { 0x1000000Au, 0xFFFFFF61u },
        { 0x1000000Bu, 0xFFFFFF51u },
        { 0x1000000Cu, 0xFFFFFF41u },
        { 0x1000000Du, 0xFFFFFF31u },
        { 0x1000000Eu, 0xFFFFFF21u },
        { 0x1000000Fu, 0xFFFFFF11u },
        { 0x10000010u, 0xFFFFFF01u },
        { 0x10000011u, 0xFFFFFEF1u },
        { 0x10000012u, 0xFFFFFEE1u },
        { 0x10000013u, 0xFFFFFED1u },
        { 0x10000014u, 0xFFFFFEC1u },
        { 0x10000015u, 0xFFFFFEB1u },
        { 0x10000016u, 0xFFFFFEA1u },
        { 0x10000017u, 0xFFFFFE91u },
        { 0x10000018u, 0xFFFFFE81u },
        { 0x10000019u, 0xFFFFFE71u },
        { 0x1000001Au, 0xFFFFFE61u },
        { 0x1000001Bu, 0xFFFFFE51u },
        { 0x1000001Cu, 0xFFFFFE41u },
        { 0x1000001Du, 0xFFFFFE31u },
        { 0x1000001Eu, 0xFFFFFE21u },
        { 0x1000001Fu, 0xFFFFFE11u },
        { 0x10000020u, 0xFFFFFE01u },
        { 0x10000021u, 0xFFFFFDF1u },
        { 0x10000022u, 0xFFFFFDE1u },
        { 0x10000023u, 0xFFFFFDD1u },
        { 0x10000024u, 0xFFFFFDC1u },
        { 0x10000025u, 0xFFFFFDB1u },
        { 0x10000026u, 0xFFFFFDA1u },
        { 0x10000027u, 0xFFFFFD91u },
        { 0x10000028u, 0xFFFFFD81u },
        { 0x10000029u, 0xFFFFFD71u },
        { 0x1000002Au, 0xFFFFFD61u },
        { 0x1000002Bu, 0xFFFFFD51u },
        { 0x1000002Cu, 0xFFFFFD41u },
        { 0x1000002Du, 0xFFFFFD31u },
        { 0x1000002Eu, 0xFFFFFD21u },
        { 0x1000002Fu, 0xFFFFFD11u },
        { 0x10000030u, 0xFFFFFD01u },
        { 0x10000031u, 0xFFFFFCF1u },
        { 0x10000032u, 0xFFFFFCE1u },
        { 0x10000033u, 0xFFFFFCD1u },
        { 0x10000034u, 0xFFFFFCC1u },
        { 0x10000035u, 0xFFFFFCB1u },
        { 0x10000036u, 0xFFFFFCA1u },
        { 0x10000037u, 0xFFFFFC91u },
        { 0x10000038u, 0xFFFFFC81u },
        { 0x10000039u, 0xFFFFFC71u },
        { 0x1000003Au, 0xFFFFFC61u },
        { 0x1000003Bu, 0xFFFFFC51u },
        { 0x1000003Cu, 0xFFFFFC41u },
        { 0x1000003Du, 0xFFFFFC31u },
        { 0x1000003Eu, 0xFFFFFC21u },
        { 0x1000003Fu, 0xFFFFFC11u },
        { 0x10000040u, 0xFFFFFC01u },
        { 0xC82ABD4Cu, 0x147681D4u },
        { 0x180F7BABu, 0xAA3CD76Fu },
        { 0x9F01135Eu, 0x19C2A4B2u },
        { 0xA0E98AD5u, 0x197471F1u },
        { 0x264D93C0u, 0x6AEFCB29u },
        { 0x2E16BA0Fu, 0x58DF38E9u },
        { 0x166EA6F2u, 0xB698293Bu },
        { 0xD086E7D9u, 0x13A47DADu },
        { 0xE96FE974u, 0x118BE602u },
        { 0xD56816B3u, 0x1331833Au },
        { 0x78254BC6u, 0x2217899Eu },
        { 0x78CB0D1Du, 0x21E8C17Cu },
        { 0x2C7B3268u, 0x5C1571D6u },
        { 0x1D98F597u, 0x8A63DC37u },
        { 0xD20395DAu, 0x1380E2D6u },
        { 0x9941FEA1u, 0x1AB9E8EFu },
        { 0xA508229Cu, 0x18D1C849u },
        { 0x77CCFABBu, 0x2230AB86u },
        { 0x29A9592Eu, 0x6250EF47u },
        { 0xDD300065u, 0x1284AA65u },
        { 0xDFD2AE10u, 0x124CD86Bu },
        { 0xE31A0A1Fu, 0x12093567u },
        { 0xE60BA9C2u, 0x11CE1F8Bu },
        { 0x96959669u, 0x1B33617Au },
        { 0x5C6E08C4u, 0x2C509053u },
        { 0x172C47C3u, 0xB0C1F625u },
        { 0xAA48DB96u, 0x180DC906u },
        { 0x617384ADu, 0x2A0801A4u },
        { 0xFC38A6B8u, 0x103D5D77u },
        { 0x112A17A7u, 0xEEA2147Fu },
        { 0x35BC82AAu, 0x4C3956E1u },
        { 0x734ECF31u, 0x2385B574u },
        { 0x78903BECu, 0x21F94C6Au },
        { 0xA6D81DCBu, 0x188CC2E5u },
        { 0x1D5372FEu, 0x8BABE169u },
        { 0xDAF4B9F5u, 0x12B4FB34u },
        { 0xD445BC60u, 0x134BC415u },
        { 0x03FD3E2Fu, 0xFFFFFFFFu },
        { 0x721FC092u, 0x23E409DBu },
        { 0x347EC8F9u, 0x4E06AE90u },
        { 0xFC515C14u, 0x103BC65Au },
        { 0x36069CD3u, 0x4BD0CA41u },
        { 0xA92CBF66u, 0x18362E55u },
        { 0x9596C03Du, 0x1B61B827u },
        { 0x0BC68F08u, 0xFFFFFFFFu },
        { 0x29EB9DB7u, 0x61B5843Cu },
        { 0x5893037Au, 0x2E3E619Bu },
        { 0xB5FAA3C1u, 0x168211CCu },
        { 0xE708093Cu, 0x11BAAC5Cu },
        { 0xC051E4DBu, 0x154C3FC8u },
        { 0x9DCC60CEu, 0x19F509A8u },
        { 0x9840B785u, 0x1AE71270u },
        { 0x223BBEB0u, 0x77A638FBu },
        { 0xDBF1563Fu, 0x129F7EECu },
        { 0x4147EB62u, 0x3EBE83D3u },
        { 0x36DB7F89u, 0x4AAA926Au },
        { 0x66FEE364u, 0x27C4C75Eu },
        { 0x8E3815E3u, 0x1CCCF674u },
        { 0xEB3DF736u, 0x11696F30u },
        { 0xF95DBFCDu, 0x106CF6DDu },
        { 0xCD59EB58u, 0x13F2417Du },
        { 0xC62E87C7u, 0x14AAFB3Du },
        { 0xFDC4184Au, 0x10240F0Au },
        { 0xF5FE7C51u, 0x10A69B49u },
    };
    for (const auto& e : cs)
        if (rcp32u_nonzero<28>(e.a) != e.r) return false;
    return true;
}
static_assert(rcp_bomb_q28());

static constexpr bool rcp_bomb_q31() {
    struct C { uint32_t a, r; };
    constexpr C cs[] = {
        { 0x7FFFFFC0u, 0xFFFFFFFFu },
        { 0x7FFFFFC1u, 0xFFFFFFFFu },
        { 0x7FFFFFC2u, 0xFFFFFFFFu },
        { 0x7FFFFFC3u, 0xFFFFFFFFu },
        { 0x7FFFFFC4u, 0xFFFFFFFFu },
        { 0x7FFFFFC5u, 0xFFFFFFFFu },
        { 0x7FFFFFC6u, 0xFFFFFFFFu },
        { 0x7FFFFFC7u, 0xFFFFFFFFu },
        { 0x7FFFFFC8u, 0xFFFFFFFFu },
        { 0x7FFFFFC9u, 0xFFFFFFFFu },
        { 0x7FFFFFCAu, 0xFFFFFFFFu },
        { 0x7FFFFFCBu, 0xFFFFFFFFu },
        { 0x7FFFFFCCu, 0xFFFFFFFFu },
        { 0x7FFFFFCDu, 0xFFFFFFFFu },
        { 0x7FFFFFCEu, 0xFFFFFFFFu },
        { 0x7FFFFFCFu, 0xFFFFFFFFu },
        { 0x7FFFFFD0u, 0xFFFFFFFFu },
        { 0x7FFFFFD1u, 0xFFFFFFFFu },
        { 0x7FFFFFD2u, 0xFFFFFFFFu },
        { 0x7FFFFFD3u, 0xFFFFFFFFu },
        { 0x7FFFFFD4u, 0xFFFFFFFFu },
        { 0x7FFFFFD5u, 0xFFFFFFFFu },
        { 0x7FFFFFD6u, 0xFFFFFFFFu },
        { 0x7FFFFFD7u, 0xFFFFFFFFu },
        { 0x7FFFFFD8u, 0xFFFFFFFFu },
        { 0x7FFFFFD9u, 0xFFFFFFFFu },
        { 0x7FFFFFDAu, 0xFFFFFFFFu },
        { 0x7FFFFFDBu, 0xFFFFFFFFu },
        { 0x7FFFFFDCu, 0xFFFFFFFFu },
        { 0x7FFFFFDDu, 0xFFFFFFFFu },
        { 0x7FFFFFDEu, 0xFFFFFFFFu },
        { 0x7FFFFFDFu, 0xFFFFFFFFu },
        { 0x7FFFFFE0u, 0xFFFFFFFFu },
        { 0x7FFFFFE1u, 0xFFFFFFFFu },
        { 0x7FFFFFE2u, 0xFFFFFFFFu },
        { 0x7FFFFFE3u, 0xFFFFFFFFu },
        { 0x7FFFFFE4u, 0xFFFFFFFFu },
        { 0x7FFFFFE5u, 0xFFFFFFFFu },
        { 0x7FFFFFE6u, 0xFFFFFFFFu },
        { 0x7FFFFFE7u, 0xFFFFFFFFu },
        { 0x7FFFFFE8u, 0xFFFFFFFFu },
        { 0x7FFFFFE9u, 0xFFFFFFFFu },
        { 0x7FFFFFEAu, 0xFFFFFFFFu },
        { 0x7FFFFFEBu, 0xFFFFFFFFu },
        { 0x7FFFFFECu, 0xFFFFFFFFu },
        { 0x7FFFFFEDu, 0xFFFFFFFFu },
        { 0x7FFFFFEEu, 0xFFFFFFFFu },
        { 0x7FFFFFEFu, 0xFFFFFFFFu },
        { 0x7FFFFFF0u, 0xFFFFFFFFu },
        { 0x7FFFFFF1u, 0xFFFFFFFFu },
        { 0x7FFFFFF2u, 0xFFFFFFFFu },
        { 0x7FFFFFF3u, 0xFFFFFFFFu },
        { 0x7FFFFFF4u, 0xFFFFFFFFu },
        { 0x7FFFFFF5u, 0xFFFFFFFFu },
        { 0x7FFFFFF6u, 0xFFFFFFFFu },
        { 0x7FFFFFF7u, 0xFFFFFFFFu },
        { 0x7FFFFFF8u, 0xFFFFFFFFu },
        { 0x7FFFFFF9u, 0xFFFFFFFFu },
        { 0x7FFFFFFAu, 0xFFFFFFFFu },
        { 0x7FFFFFFBu, 0xFFFFFFFFu },
        { 0x7FFFFFFCu, 0xFFFFFFFFu },
        { 0x7FFFFFFDu, 0xFFFFFFFFu },
        { 0x7FFFFFFEu, 0xFFFFFFFFu },
        { 0x7FFFFFFFu, 0xFFFFFFFFu },
        { 0x80000000u, 0xFFFFFFFFu },
        { 0x80000001u, 0xFFFFFFFFu },
        { 0x80000002u, 0xFFFFFFFDu },
        { 0x80000003u, 0xFFFFFFFBu },
        { 0x80000004u, 0xFFFFFFF9u },
        { 0x80000005u, 0xFFFFFFF7u },
        { 0x80000006u, 0xFFFFFFF5u },
        { 0x80000007u, 0xFFFFFFF3u },
        { 0x80000008u, 0xFFFFFFF1u },
        { 0x80000009u, 0xFFFFFFEFu },
        { 0x8000000Au, 0xFFFFFFEDu },
        { 0x8000000Bu, 0xFFFFFFEBu },
        { 0x8000000Cu, 0xFFFFFFE9u },
        { 0x8000000Du, 0xFFFFFFE7u },
        { 0x8000000Eu, 0xFFFFFFE5u },
        { 0x8000000Fu, 0xFFFFFFE3u },
        { 0x80000010u, 0xFFFFFFE1u },
        { 0x80000011u, 0xFFFFFFDFu },
        { 0x80000012u, 0xFFFFFFDDu },
        { 0x80000013u, 0xFFFFFFDBu },
        { 0x80000014u, 0xFFFFFFD9u },
        { 0x80000015u, 0xFFFFFFD7u },
        { 0x80000016u, 0xFFFFFFD5u },
        { 0x80000017u, 0xFFFFFFD3u },
        { 0x80000018u, 0xFFFFFFD1u },
        { 0x80000019u, 0xFFFFFFCFu },
        { 0x8000001Au, 0xFFFFFFCDu },
        { 0x8000001Bu, 0xFFFFFFCBu },
        { 0x8000001Cu, 0xFFFFFFC9u },
        { 0x8000001Du, 0xFFFFFFC7u },
        { 0x8000001Eu, 0xFFFFFFC5u },
        { 0x8000001Fu, 0xFFFFFFC3u },
        { 0x80000020u, 0xFFFFFFC1u },
        { 0x80000021u, 0xFFFFFFBFu },
        { 0x80000022u, 0xFFFFFFBDu },
        { 0x80000023u, 0xFFFFFFBBu },
        { 0x80000024u, 0xFFFFFFB9u },
        { 0x80000025u, 0xFFFFFFB7u },
        { 0x80000026u, 0xFFFFFFB5u },
        { 0x80000027u, 0xFFFFFFB3u },
        { 0x80000028u, 0xFFFFFFB1u },
        { 0x80000029u, 0xFFFFFFAFu },
        { 0x8000002Au, 0xFFFFFFADu },
        { 0x8000002Bu, 0xFFFFFFABu },
        { 0x8000002Cu, 0xFFFFFFA9u },
        { 0x8000002Du, 0xFFFFFFA7u },
        { 0x8000002Eu, 0xFFFFFFA5u },
        { 0x8000002Fu, 0xFFFFFFA3u },
        { 0x80000030u, 0xFFFFFFA1u },
        { 0x80000031u, 0xFFFFFF9Fu },
        { 0x80000032u, 0xFFFFFF9Du },
        { 0x80000033u, 0xFFFFFF9Bu },
        { 0x80000034u, 0xFFFFFF99u },
        { 0x80000035u, 0xFFFFFF97u },
        { 0x80000036u, 0xFFFFFF95u },
        { 0x80000037u, 0xFFFFFF93u },
        { 0x80000038u, 0xFFFFFF91u },
        { 0x80000039u, 0xFFFFFF8Fu },
        { 0x8000003Au, 0xFFFFFF8Du },
        { 0x8000003Bu, 0xFFFFFF8Bu },
        { 0x8000003Cu, 0xFFFFFF89u },
        { 0x8000003Du, 0xFFFFFF87u },
        { 0x8000003Eu, 0xFFFFFF85u },
        { 0x8000003Fu, 0xFFFFFF83u },
        { 0x80000040u, 0xFFFFFF81u },
        { 0xCC90AA5Bu, 0xA02F08B9u },
        { 0xDC4F984Eu, 0x94BC3985u },
        { 0xFB59F905u, 0x825E0499u },
        { 0x34AAC230u, 0xFFFFFFFFu },
        { 0x35B173BFu, 0xFFFFFFFFu },
        { 0x822F9AE2u, 0xFBB3952Bu },
        { 0xB525D909u, 0xB4E41359u },
        { 0x93F71EE4u, 0xDD7511FBu },
        { 0x3CDF0B63u, 0xFFFFFFFFu },
        { 0x55E19EB6u, 0xFFFFFFFFu },
        { 0x65BAB14Du, 0xFFFFFFFFu },
        { 0x84FEDED8u, 0xF6625543u },
        { 0x9C79D547u, 0xD16994BDu },
        { 0x1FF337CAu, 0xFFFFFFFFu },
        { 0xAE6785D1u, 0xBBE29B63u },
        { 0xE9A1B60Cu, 0x8C41445Du },
        { 0xC720756Bu, 0xA48EF7D7u },
        { 0x2DA33A1Eu, 0xFFFFFFFFu },
        { 0xB2639A95u, 0xB7B0396Fu },
        { 0xF1529880u, 0x87C8F73Bu },
        { 0x1F13CFCFu, 0xFFFFFFFFu },
        { 0xA975B9B2u, 0xC15E08BBu },
        { 0x14D27399u, 0xFFFFFFFFu },
        { 0xBBCBBA34u, 0xAE7CC555u },
        { 0xDBDB0873u, 0x950B1493u },
        { 0x55080A86u, 0xFFFFFFFFu },
        { 0xCF07D4DDu, 0x9E46B02Fu },
        { 0xBF028F28u, 0xAB8D1D71u },
        { 0x02278357u, 0xFFFFFFFFu },
        { 0x3824C09Au, 0xFFFFFFFFu },
        { 0xE30BC261u, 0x9052BE6Fu },
        { 0xA45BCB5Cu, 0xC75E7527u },
        { 0x11F8E47Bu, 0xFFFFFFFFu },
        { 0x1917AFEEu, 0xFFFFFFFFu },
        { 0x2E5E8025u, 0xFFFFFFFFu },
        { 0x911F62D0u, 0xE1CB982Du },
        { 0x4F010FDFu, 0xFFFFFFFFu },
        { 0xD241EC82u, 0x9BD8D413u },
        { 0xE0FC9229u, 0x91A4EC01u },
        { 0x0E2C8984u, 0xFFFFFFFFu },
        { 0xC7482983u, 0xA46E2EC3u },
        { 0xD8EDCA56u, 0x970DDB01u },
        { 0x5CA2BC6Du, 0xFFFFFFFFu },
        { 0x02EDB378u, 0xFFFFFFFFu },
        { 0x7C109567u, 0xFFFFFFFFu },
        { 0x8962DD6Au, 0xEE8298B3u },
        { 0x805202F1u, 0xFF5C62F3u },
        { 0x778C94ACu, 0xFFFFFFFFu },
        { 0x50FAF78Bu, 0xFFFFFFFFu },
        { 0x0C39F9BEu, 0xFFFFFFFFu },
        { 0xA413A9B5u, 0xC7B61AAFu },
        { 0x12662120u, 0xFFFFFFFFu },
        { 0xA56A33EFu, 0xC6188B19u },
        { 0xE8F13352u, 0x8CAB8B61u },
        { 0xC8FD34B9u, 0xA308A26Bu },
        { 0x84BE8CD4u, 0xF6D9B781u },
        { 0xBC276E93u, 0xAE27BA2Fu },
        { 0x99BFDE26u, 0xD5203C3Fu },
        { 0xC17467FDu, 0xA96220CFu },
        { 0x5AB54BC8u, 0xFFFFFFFFu },
        { 0x55460B77u, 0xFFFFFFFFu },
        { 0xB4AA8E3Au, 0xB55F8569u },
        { 0x55B34781u, 0xFFFFFFFFu },
        { 0xE27911FCu, 0x90B03941u },
    };
    for (const auto& e : cs)
        if (rcp32u_nonzero<31>(e.a) != e.r) return false;
    return true;
}
static_assert(rcp_bomb_q31());

static constexpr bool rcp_bomb_q32() {
    struct C { uint32_t a, r; };
    constexpr C cs[] = {
        { 0xFFFFFFBFu, 0xFFFFFFFFu },
        { 0xFFFFFFC0u, 0xFFFFFFFFu },
        { 0xFFFFFFC1u, 0xFFFFFFFFu },
        { 0xFFFFFFC2u, 0xFFFFFFFFu },
        { 0xFFFFFFC3u, 0xFFFFFFFFu },
        { 0xFFFFFFC4u, 0xFFFFFFFFu },
        { 0xFFFFFFC5u, 0xFFFFFFFFu },
        { 0xFFFFFFC6u, 0xFFFFFFFFu },
        { 0xFFFFFFC7u, 0xFFFFFFFFu },
        { 0xFFFFFFC8u, 0xFFFFFFFFu },
        { 0xFFFFFFC9u, 0xFFFFFFFFu },
        { 0xFFFFFFCAu, 0xFFFFFFFFu },
        { 0xFFFFFFCBu, 0xFFFFFFFFu },
        { 0xFFFFFFCCu, 0xFFFFFFFFu },
        { 0xFFFFFFCDu, 0xFFFFFFFFu },
        { 0xFFFFFFCEu, 0xFFFFFFFFu },
        { 0xFFFFFFCFu, 0xFFFFFFFFu },
        { 0xFFFFFFD0u, 0xFFFFFFFFu },
        { 0xFFFFFFD1u, 0xFFFFFFFFu },
        { 0xFFFFFFD2u, 0xFFFFFFFFu },
        { 0xFFFFFFD3u, 0xFFFFFFFFu },
        { 0xFFFFFFD4u, 0xFFFFFFFFu },
        { 0xFFFFFFD5u, 0xFFFFFFFFu },
        { 0xFFFFFFD6u, 0xFFFFFFFFu },
        { 0xFFFFFFD7u, 0xFFFFFFFFu },
        { 0xFFFFFFD8u, 0xFFFFFFFFu },
        { 0xFFFFFFD9u, 0xFFFFFFFFu },
        { 0xFFFFFFDAu, 0xFFFFFFFFu },
        { 0xFFFFFFDBu, 0xFFFFFFFFu },
        { 0xFFFFFFDCu, 0xFFFFFFFFu },
        { 0xFFFFFFDDu, 0xFFFFFFFFu },
        { 0xFFFFFFDEu, 0xFFFFFFFFu },
        { 0xFFFFFFDFu, 0xFFFFFFFFu },
        { 0xFFFFFFE0u, 0xFFFFFFFFu },
        { 0xFFFFFFE1u, 0xFFFFFFFFu },
        { 0xFFFFFFE2u, 0xFFFFFFFFu },
        { 0xFFFFFFE3u, 0xFFFFFFFFu },
        { 0xFFFFFFE4u, 0xFFFFFFFFu },
        { 0xFFFFFFE5u, 0xFFFFFFFFu },
        { 0xFFFFFFE6u, 0xFFFFFFFFu },
        { 0xFFFFFFE7u, 0xFFFFFFFFu },
        { 0xFFFFFFE8u, 0xFFFFFFFFu },
        { 0xFFFFFFE9u, 0xFFFFFFFFu },
        { 0xFFFFFFEAu, 0xFFFFFFFFu },
        { 0xFFFFFFEBu, 0xFFFFFFFFu },
        { 0xFFFFFFECu, 0xFFFFFFFFu },
        { 0xFFFFFFEDu, 0xFFFFFFFFu },
        { 0xFFFFFFEEu, 0xFFFFFFFFu },
        { 0xFFFFFFEFu, 0xFFFFFFFFu },
        { 0xFFFFFFF0u, 0xFFFFFFFFu },
        { 0xFFFFFFF1u, 0xFFFFFFFFu },
        { 0xFFFFFFF2u, 0xFFFFFFFFu },
        { 0xFFFFFFF3u, 0xFFFFFFFFu },
        { 0xFFFFFFF4u, 0xFFFFFFFFu },
        { 0xFFFFFFF5u, 0xFFFFFFFFu },
        { 0xFFFFFFF6u, 0xFFFFFFFFu },
        { 0xFFFFFFF7u, 0xFFFFFFFFu },
        { 0xFFFFFFF8u, 0xFFFFFFFFu },
        { 0xFFFFFFF9u, 0xFFFFFFFFu },
        { 0xFFFFFFFAu, 0xFFFFFFFFu },
        { 0xFFFFFFFBu, 0xFFFFFFFFu },
        { 0xFFFFFFFCu, 0xFFFFFFFFu },
        { 0xFFFFFFFDu, 0xFFFFFFFFu },
        { 0xFFFFFFFEu, 0xFFFFFFFFu },
        { 0xFFFFFFFFu, 0xFFFFFFFFu },
        { 0x00000001u, 0xFFFFFFFFu },
        { 0x00000002u, 0xFFFFFFFFu },
        { 0x00000003u, 0xFFFFFFFFu },
        { 0x00000004u, 0xFFFFFFFFu },
        { 0x00000005u, 0xFFFFFFFFu },
        { 0x00000006u, 0xFFFFFFFFu },
        { 0x00000007u, 0xFFFFFFFFu },
        { 0x00000008u, 0xFFFFFFFFu },
        { 0x00000009u, 0xFFFFFFFFu },
        { 0x0000000Au, 0xFFFFFFFFu },
        { 0x0000000Bu, 0xFFFFFFFFu },
        { 0x0000000Cu, 0xFFFFFFFFu },
        { 0x0000000Du, 0xFFFFFFFFu },
        { 0x0000000Eu, 0xFFFFFFFFu },
        { 0x0000000Fu, 0xFFFFFFFFu },
        { 0x00000010u, 0xFFFFFFFFu },
        { 0x00000011u, 0xFFFFFFFFu },
        { 0x00000012u, 0xFFFFFFFFu },
        { 0x00000013u, 0xFFFFFFFFu },
        { 0x00000014u, 0xFFFFFFFFu },
        { 0x00000015u, 0xFFFFFFFFu },
        { 0x00000016u, 0xFFFFFFFFu },
        { 0x00000017u, 0xFFFFFFFFu },
        { 0x00000018u, 0xFFFFFFFFu },
        { 0x00000019u, 0xFFFFFFFFu },
        { 0x0000001Au, 0xFFFFFFFFu },
        { 0x0000001Bu, 0xFFFFFFFFu },
        { 0x0000001Cu, 0xFFFFFFFFu },
        { 0x0000001Du, 0xFFFFFFFFu },
        { 0x0000001Eu, 0xFFFFFFFFu },
        { 0x0000001Fu, 0xFFFFFFFFu },
        { 0x00000020u, 0xFFFFFFFFu },
        { 0x00000021u, 0xFFFFFFFFu },
        { 0x00000022u, 0xFFFFFFFFu },
        { 0x00000023u, 0xFFFFFFFFu },
        { 0x00000024u, 0xFFFFFFFFu },
        { 0x00000025u, 0xFFFFFFFFu },
        { 0x00000026u, 0xFFFFFFFFu },
        { 0x00000027u, 0xFFFFFFFFu },
        { 0x00000028u, 0xFFFFFFFFu },
        { 0x00000029u, 0xFFFFFFFFu },
        { 0x0000002Au, 0xFFFFFFFFu },
        { 0x0000002Bu, 0xFFFFFFFFu },
        { 0x0000002Cu, 0xFFFFFFFFu },
        { 0x0000002Du, 0xFFFFFFFFu },
        { 0x0000002Eu, 0xFFFFFFFFu },
        { 0x0000002Fu, 0xFFFFFFFFu },
        { 0x00000030u, 0xFFFFFFFFu },
        { 0x00000031u, 0xFFFFFFFFu },
        { 0x00000032u, 0xFFFFFFFFu },
        { 0x00000033u, 0xFFFFFFFFu },
        { 0x00000034u, 0xFFFFFFFFu },
        { 0x00000035u, 0xFFFFFFFFu },
        { 0x00000036u, 0xFFFFFFFFu },
        { 0x00000037u, 0xFFFFFFFFu },
        { 0x00000038u, 0xFFFFFFFFu },
        { 0x00000039u, 0xFFFFFFFFu },
        { 0x0000003Au, 0xFFFFFFFFu },
        { 0x0000003Bu, 0xFFFFFFFFu },
        { 0x0000003Cu, 0xFFFFFFFFu },
        { 0x0000003Du, 0xFFFFFFFFu },
        { 0x0000003Eu, 0xFFFFFFFFu },
        { 0x0000003Fu, 0xFFFFFFFFu },
        { 0x6A85E960u, 0xFFFFFFFFu },
        { 0x7498272Fu, 0xFFFFFFFFu },
        { 0xB3F1B592u, 0xFFFFFFFFu },
        { 0x87F1D9F9u, 0xFFFFFFFFu },
        { 0xA1FA5914u, 0xFFFFFFFFu },
        { 0x6B3E15D3u, 0xFFFFFFFFu },
        { 0xF5F40466u, 0xFFFFFFFFu },
        { 0x18D8E13Du, 0xFFFFFFFFu },
        { 0x21C55C08u, 0xFFFFFFFFu },
        { 0xC068A6B7u, 0xFFFFFFFFu },
        { 0x1104987Au, 0xFFFFFFFFu },
        { 0x33DCD4C1u, 0xFFFFFFFFu },
        { 0xC319A63Cu, 0xFFFFFFFFu },
        { 0x8D4D7DDBu, 0xFFFFFFFFu },
        { 0x83ED45CEu, 0xFFFFFFFFu },
        { 0xA6A3F885u, 0xFFFFFFFFu },
        { 0xBBED2BB0u, 0xFFFFFFFFu },
        { 0x56347F3Fu, 0xFFFFFFFFu },
        { 0xED6D2062u, 0xFFFFFFFFu },
        { 0xC7B0D089u, 0xFFFFFFFFu },
        { 0xD4AD2064u, 0xFFFFFFFFu },
        { 0xC71BCEE3u, 0xFFFFFFFFu },
        { 0x910C7C36u, 0xFFFFFFFFu },
        { 0xFBA620CDu, 0xFFFFFFFFu },
        { 0x9131F858u, 0xFFFFFFFFu },
        { 0xF29BD0C7u, 0xFFFFFFFFu },
        { 0x8130ED4Au, 0xFFFFFFFFu },
        { 0x06CAED51u, 0xFFFFFFFFu },
        { 0x00F3678Cu, 0xFFFFFFFFu },
        { 0xB70B28EBu, 0xFFFFFFFFu },
        { 0x4271479Eu, 0xFFFFFFFFu },
        { 0x6ECE7A15u, 0xFFFFFFFFu },
        { 0x2A7C6200u, 0xFFFFFFFFu },
        { 0x2DE2BB4Fu, 0xFFFFFFFFu },
        { 0xFC299F32u, 0xFFFFFFFFu },
        { 0x70CC4B19u, 0xFFFFFFFFu },
        { 0x461F1BB4u, 0xFFFFFFFFu },
        { 0x4961ABF3u, 0xFFFFFFFFu },
        { 0x8A4F4806u, 0xFFFFFFFFu },
        { 0x4F90245Du, 0xFFFFFFFFu },
        { 0x3BE908A8u, 0xFFFFFFFFu },
        { 0x04715ED7u, 0xFFFFFFFFu },
        { 0x0484D61Au, 0xFFFFFFFFu },
        { 0xFE1A09E1u, 0xFFFFFFFFu },
        { 0x18D6DCDCu, 0xFFFFFFFFu },
        { 0xC8C977FBu, 0xFFFFFFFFu },
        { 0x8E6E1D6Eu, 0xFFFFFFFFu },
        { 0x6A623FA5u, 0xFFFFFFFFu },
        { 0x6F488C50u, 0xFFFFFFFFu },
        { 0xEF53DB5Fu, 0xFFFFFFFFu },
        { 0x85443202u, 0xFFFFFFFFu },
        { 0xEC5D49A9u, 0xFFFFFFFFu },
        { 0xD6B54B04u, 0xFFFFFFFFu },
        { 0x7ED0AD03u, 0xFFFFFFFFu },
        { 0x5EA967D6u, 0xFFFFFFFFu },
        { 0x9D3FEBEDu, 0xFFFFFFFFu },
        { 0xFE9F8CF8u, 0xFFFFFFFFu },
        { 0x8CBA50E7u, 0xFFFFFFFFu },
        { 0xCCBD52EAu, 0xFFFFFFFFu },
        { 0x9B032A71u, 0xFFFFFFFFu },
        { 0x08C9062Cu, 0xFFFFFFFFu },
        { 0xE4696B0Bu, 0xFFFFFFFFu },
        { 0xFB70C73Eu, 0xFFFFFFFFu },
        { 0x7C284935u, 0xFFFFFFFFu },
    };
    for (const auto& e : cs)
        if (rcp32u_nonzero<32>(e.a) != e.r) return false;
    return true;
}
static_assert(rcp_bomb_q32());
}
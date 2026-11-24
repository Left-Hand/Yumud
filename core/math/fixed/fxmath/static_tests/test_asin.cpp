#include "setup_test.hpp"
#include "../asin_acos.hpp"

namespace {


// ---- asin/acos<16> 边界与对称 ----
    static_assert(ymd::math::asin<16>(ymd::math::fixed<16, int32_t>::from_bits(0)).to_bits() == 0);  // x=0
    static_assert(ymd::math::acos<16>(ymd::math::fixed<16, int32_t>::from_bits(0)).to_bits() == 843314856);  // x=0
    static_assert(ymd::math::asin<16>(ymd::math::fixed<16, int32_t>::from_bits(1)).to_bits() == 8191);  // x=1
    static_assert(ymd::math::acos<16>(ymd::math::fixed<16, int32_t>::from_bits(1)).to_bits() == 843306665);  // x=1
    static_assert(ymd::math::asin<16>(ymd::math::fixed<16, int32_t>::from_bits(2)).to_bits() == 16383);  // x=2
    static_assert(ymd::math::acos<16>(ymd::math::fixed<16, int32_t>::from_bits(2)).to_bits() == 843298473);  // x=2
    static_assert(ymd::math::asin<16>(ymd::math::fixed<16, int32_t>::from_bits(3)).to_bits() == 24575);  // x=3
    static_assert(ymd::math::acos<16>(ymd::math::fixed<16, int32_t>::from_bits(3)).to_bits() == 843290281);  // x=3
    static_assert(ymd::math::asin<16>(ymd::math::fixed<16, int32_t>::from_bits(4)).to_bits() == 32767);  // x=4
    static_assert(ymd::math::acos<16>(ymd::math::fixed<16, int32_t>::from_bits(4)).to_bits() == 843282089);  // x=4
    static_assert(ymd::math::asin<16>(ymd::math::fixed<16, int32_t>::from_bits(16384)).to_bits() == 135656678);  // x=16384
    static_assert(ymd::math::acos<16>(ymd::math::fixed<16, int32_t>::from_bits(16384)).to_bits() == 707658178);  // x=16384
    static_assert(ymd::math::asin<16>(ymd::math::fixed<16, int32_t>::from_bits(32767)).to_bits() == 281095492);  // x=32767
    static_assert(ymd::math::acos<16>(ymd::math::fixed<16, int32_t>::from_bits(32767)).to_bits() == 562219364);  // x=32767
    static_assert(ymd::math::asin<16>(ymd::math::fixed<16, int32_t>::from_bits(32768)).to_bits() == 281104952);  // x=32768
    static_assert(ymd::math::acos<16>(ymd::math::fixed<16, int32_t>::from_bits(32768)).to_bits() == 562209904);  // x=32768
    static_assert(ymd::math::asin<16>(ymd::math::fixed<16, int32_t>::from_bits(65534)).to_bits() == 839120542);  // x=65534
    static_assert(ymd::math::acos<16>(ymd::math::fixed<16, int32_t>::from_bits(65534)).to_bits() == 4194314);  // x=65534
    static_assert(ymd::math::asin<16>(ymd::math::fixed<16, int32_t>::from_bits(65535)).to_bits() == 840349032);  // x=65535
    static_assert(ymd::math::acos<16>(ymd::math::fixed<16, int32_t>::from_bits(65535)).to_bits() == 2965824);  // x=65535
    static_assert(ymd::math::asin<16>(ymd::math::fixed<16, int32_t>::from_bits(-1)).to_bits() == -8192);  // x=-1
    static_assert(ymd::math::acos<16>(ymd::math::fixed<16, int32_t>::from_bits(-1)).to_bits() == 843323048);  // x=-1
    static_assert(ymd::math::asin<16>(ymd::math::fixed<16, int32_t>::from_bits(-2)).to_bits() == -16384);  // x=-2
    static_assert(ymd::math::acos<16>(ymd::math::fixed<16, int32_t>::from_bits(-2)).to_bits() == 843331240);  // x=-2
    static_assert(ymd::math::asin<16>(ymd::math::fixed<16, int32_t>::from_bits(-16384)).to_bits() == -135656679);  // x=-16384
    static_assert(ymd::math::acos<16>(ymd::math::fixed<16, int32_t>::from_bits(-16384)).to_bits() == 978971535);  // x=-16384
    static_assert(ymd::math::asin<16>(ymd::math::fixed<16, int32_t>::from_bits(-32767)).to_bits() == -281095493);  // x=-32767
    static_assert(ymd::math::acos<16>(ymd::math::fixed<16, int32_t>::from_bits(-32767)).to_bits() == 1124410349);  // x=-32767
    static_assert(ymd::math::asin<16>(ymd::math::fixed<16, int32_t>::from_bits(-32768)).to_bits() == -281104953);  // x=-32768
    static_assert(ymd::math::acos<16>(ymd::math::fixed<16, int32_t>::from_bits(-32768)).to_bits() == 1124419809);  // x=-32768
    static_assert(ymd::math::asin<16>(ymd::math::fixed<16, int32_t>::from_bits(-65535)).to_bits() == -840349033);  // x=-65535
    static_assert(ymd::math::acos<16>(ymd::math::fixed<16, int32_t>::from_bits(-65535)).to_bits() == 1683663889);  // x=-65535

// ---- asin<16> 全量扫描最坏 ulp 点（含负对称）----
    static_assert(ymd::math::asin<16>(ymd::math::fixed<16, int32_t>::from_bits(36762)).to_bits() == 319720150);  // worst |ulp|=3.944
    static_assert(ymd::math::asin<16>(ymd::math::fixed<16, int32_t>::from_bits(-36762)).to_bits() == -319720151);  // -对称 |ulp|=3.944
    static_assert(ymd::math::asin<16>(ymd::math::fixed<16, int32_t>::from_bits(36761)).to_bits() == 319710254);  // worst |ulp|=3.347
    static_assert(ymd::math::asin<16>(ymd::math::fixed<16, int32_t>::from_bits(-36761)).to_bits() == -319710255);  // -对称 |ulp|=3.347
    static_assert(ymd::math::asin<16>(ymd::math::fixed<16, int32_t>::from_bits(36745)).to_bits() == 319551944);  // worst |ulp|=2.988
    static_assert(ymd::math::asin<16>(ymd::math::fixed<16, int32_t>::from_bits(-36745)).to_bits() == -319551945);  // -对称 |ulp|=2.988

// ---- asin<24> 全量扫描最坏 ulp 点（含负对称）----
    static_assert(ymd::math::asin<24>(ymd::math::fixed<24, int32_t>::from_bits(9707371)).to_bits() == 331258234);  // worst |ulp|=4.253
    static_assert(ymd::math::asin<24>(ymd::math::fixed<24, int32_t>::from_bits(-9707371)).to_bits() == -331258235);  // -对称 |ulp|=4.253
    static_assert(ymd::math::asin<24>(ymd::math::fixed<24, int32_t>::from_bits(9572808)).to_bits() == 325996924);  // worst |ulp|=4.191
    static_assert(ymd::math::asin<24>(ymd::math::fixed<24, int32_t>::from_bits(-9572808)).to_bits() == -325996925);  // -对称 |ulp|=4.191
    static_assert(ymd::math::asin<24>(ymd::math::fixed<24, int32_t>::from_bits(9456210)).to_bits() == 321466850);  // worst |ulp|=4.163
    static_assert(ymd::math::asin<24>(ymd::math::fixed<24, int32_t>::from_bits(-9456210)).to_bits() == -321466851);  // -对称 |ulp|=4.163

// ---- asin<31> 全量扫描最坏 ulp 点（含负对称）----
    static_assert(ymd::math::asin<31>(ymd::math::fixed<31, int32_t>::from_bits(1205871451)).to_bits() == 320099002);  // worst |ulp|=4.418
    static_assert(ymd::math::asin<31>(ymd::math::fixed<31, int32_t>::from_bits(-1205871451)).to_bits() == -320099003);  // -对称 |ulp|=4.418
    static_assert(ymd::math::asin<31>(ymd::math::fixed<31, int32_t>::from_bits(1204866824)).to_bits() == 319795532);  // worst |ulp|=4.334
    static_assert(ymd::math::asin<31>(ymd::math::fixed<31, int32_t>::from_bits(-1204866824)).to_bits() == -319795533);  // -对称 |ulp|=4.334
    static_assert(ymd::math::asin<31>(ymd::math::fixed<31, int32_t>::from_bits(1204092793)).to_bits() == 319561798);  // worst |ulp|=4.322
    static_assert(ymd::math::asin<31>(ymd::math::fixed<31, int32_t>::from_bits(-1204092793)).to_bits() == -319561799);  // -对称 |ulp|=4.322

// ---- guard 点：|x|=2³¹（temp=0，sqrt 非零约束跳过）----
    static_assert(ymd::math::asin<16>(ymd::math::fixed<16, int32_t>::from_bits(-2147483648)).to_bits() == -843314857);  // INT32_MIN guard
    static_assert(ymd::math::acos<16>(ymd::math::fixed<16, int32_t>::from_bits(-2147483648)).to_bits() == 1686629713);  // INT32_MIN guard
    static_assert(ymd::math::asin<24>(ymd::math::fixed<24, int32_t>::from_bits(-2147483648)).to_bits() == -843314857);  // INT32_MIN guard
    static_assert(ymd::math::acos<24>(ymd::math::fixed<24, int32_t>::from_bits(-2147483648)).to_bits() == 1686629713);  // INT32_MIN guard
    static_assert(ymd::math::asin<31>(ymd::math::fixed<31, int32_t>::from_bits(-2147483648)).to_bits() == -843314857);  // INT32_MIN guard
    static_assert(ymd::math::acos<31>(ymd::math::fixed<31, int32_t>::from_bits(-2147483648)).to_bits() == 1686629713);  // INT32_MIN guard

// ============ asin/acos<16> ============
    static_assert(ymd::math::asin<16>(ymd::math::fixed<16, int32_t>::from_bits(65536)).to_bits() == 843314856);  // corner
    static_assert(ymd::math::acos<16>(ymd::math::fixed<16, int32_t>::from_bits(65536)).to_bits() == 0);  // corner
    static_assert(ymd::math::asin<16>(ymd::math::fixed<16, int32_t>::from_bits(-65535)).to_bits() == -840349033);  // corner
    static_assert(ymd::math::acos<16>(ymd::math::fixed<16, int32_t>::from_bits(-65535)).to_bits() == 1683663889);  // corner
    static_assert(ymd::math::asin<16>(ymd::math::fixed<16, int32_t>::from_bits(-65534)).to_bits() == -839120543);  // corner
    static_assert(ymd::math::acos<16>(ymd::math::fixed<16, int32_t>::from_bits(-65534)).to_bits() == 1682435399);  // corner
    static_assert(ymd::math::asin<16>(ymd::math::fixed<16, int32_t>::from_bits(-65533)).to_bits() == -838177887);  // corner
    static_assert(ymd::math::acos<16>(ymd::math::fixed<16, int32_t>::from_bits(-65533)).to_bits() == 1681492743);  // corner
    static_assert(ymd::math::asin<16>(ymd::math::fixed<16, int32_t>::from_bits(-65520)).to_bits() == -831451333);  // corner
    static_assert(ymd::math::acos<16>(ymd::math::fixed<16, int32_t>::from_bits(-65520)).to_bits() == 1674766189);  // corner
    static_assert(ymd::math::asin<16>(ymd::math::fixed<16, int32_t>::from_bits(-65280)).to_bits() == -795846265);  // corner
    static_assert(ymd::math::acos<16>(ymd::math::fixed<16, int32_t>::from_bits(-65280)).to_bits() == 1639161121);  // corner
    static_assert(ymd::math::asin<16>(ymd::math::fixed<16, int32_t>::from_bits(-32769)).to_bits() == -281114413);  // corner
    static_assert(ymd::math::acos<16>(ymd::math::fixed<16, int32_t>::from_bits(-32769)).to_bits() == 1124429269);  // corner
    static_assert(ymd::math::asin<16>(ymd::math::fixed<16, int32_t>::from_bits(-32768)).to_bits() == -281104953);  // corner
    static_assert(ymd::math::acos<16>(ymd::math::fixed<16, int32_t>::from_bits(-32768)).to_bits() == 1124419809);  // corner
    static_assert(ymd::math::asin<16>(ymd::math::fixed<16, int32_t>::from_bits(-32767)).to_bits() == -281095493);  // corner
    static_assert(ymd::math::acos<16>(ymd::math::fixed<16, int32_t>::from_bits(-32767)).to_bits() == 1124410349);  // corner
    static_assert(ymd::math::asin<16>(ymd::math::fixed<16, int32_t>::from_bits(-16385)).to_bits() == -135665140);  // corner
    static_assert(ymd::math::acos<16>(ymd::math::fixed<16, int32_t>::from_bits(-16385)).to_bits() == 978979996);  // corner
    static_assert(ymd::math::asin<16>(ymd::math::fixed<16, int32_t>::from_bits(-16384)).to_bits() == -135656679);  // corner
    static_assert(ymd::math::acos<16>(ymd::math::fixed<16, int32_t>::from_bits(-16384)).to_bits() == 978971535);  // corner
    static_assert(ymd::math::asin<16>(ymd::math::fixed<16, int32_t>::from_bits(-16383)).to_bits() == -135648219);  // corner
    static_assert(ymd::math::acos<16>(ymd::math::fixed<16, int32_t>::from_bits(-16383)).to_bits() == 978963075);  // corner
    static_assert(ymd::math::asin<16>(ymd::math::fixed<16, int32_t>::from_bits(-8193)).to_bits() == -67293124);  // corner
    static_assert(ymd::math::acos<16>(ymd::math::fixed<16, int32_t>::from_bits(-8193)).to_bits() == 910607980);  // corner
    static_assert(ymd::math::asin<16>(ymd::math::fixed<16, int32_t>::from_bits(-8192)).to_bits() == -67284868);  // corner
    static_assert(ymd::math::acos<16>(ymd::math::fixed<16, int32_t>::from_bits(-8192)).to_bits() == 910599724);  // corner
    static_assert(ymd::math::asin<16>(ymd::math::fixed<16, int32_t>::from_bits(-8191)).to_bits() == -67276611);  // corner
    static_assert(ymd::math::acos<16>(ymd::math::fixed<16, int32_t>::from_bits(-8191)).to_bits() == 910591467);  // corner
    static_assert(ymd::math::asin<16>(ymd::math::fixed<16, int32_t>::from_bits(-4097)).to_bits() == -33584525);  // corner
    static_assert(ymd::math::acos<16>(ymd::math::fixed<16, int32_t>::from_bits(-4097)).to_bits() == 876899381);  // corner
    static_assert(ymd::math::asin<16>(ymd::math::fixed<16, int32_t>::from_bits(-4096)).to_bits() == -33576317);  // corner
    static_assert(ymd::math::acos<16>(ymd::math::fixed<16, int32_t>::from_bits(-4096)).to_bits() == 876891173);  // corner
    static_assert(ymd::math::asin<16>(ymd::math::fixed<16, int32_t>::from_bits(-4095)).to_bits() == -33568108);  // corner
    static_assert(ymd::math::acos<16>(ymd::math::fixed<16, int32_t>::from_bits(-4095)).to_bits() == 876882964);  // corner
    static_assert(ymd::math::asin<16>(ymd::math::fixed<16, int32_t>::from_bits(-2049)).to_bits() == -16788144);  // corner
    static_assert(ymd::math::acos<16>(ymd::math::fixed<16, int32_t>::from_bits(-2049)).to_bits() == 860103000);  // corner
    static_assert(ymd::math::asin<16>(ymd::math::fixed<16, int32_t>::from_bits(-2048)).to_bits() == -16779948);  // corner
    static_assert(ymd::math::acos<16>(ymd::math::fixed<16, int32_t>::from_bits(-2048)).to_bits() == 860094804);  // corner
    static_assert(ymd::math::asin<16>(ymd::math::fixed<16, int32_t>::from_bits(-2047)).to_bits() == -16771752);  // corner
    static_assert(ymd::math::acos<16>(ymd::math::fixed<16, int32_t>::from_bits(-2047)).to_bits() == 860086608);  // corner
    static_assert(ymd::math::asin<16>(ymd::math::fixed<16, int32_t>::from_bits(-1025)).to_bits() == -8397143);  // corner
    static_assert(ymd::math::acos<16>(ymd::math::fixed<16, int32_t>::from_bits(-1025)).to_bits() == 851711999);  // corner
    static_assert(ymd::math::asin<16>(ymd::math::fixed<16, int32_t>::from_bits(-1024)).to_bits() == -8388950);  // corner
    static_assert(ymd::math::acos<16>(ymd::math::fixed<16, int32_t>::from_bits(-1024)).to_bits() == 851703806);  // corner
    static_assert(ymd::math::asin<16>(ymd::math::fixed<16, int32_t>::from_bits(-1023)).to_bits() == -8380757);  // corner
    static_assert(ymd::math::acos<16>(ymd::math::fixed<16, int32_t>::from_bits(-1023)).to_bits() == 851695613);  // corner
    static_assert(ymd::math::asin<16>(ymd::math::fixed<16, int32_t>::from_bits(-513)).to_bits() == -4202539);  // corner
    static_assert(ymd::math::acos<16>(ymd::math::fixed<16, int32_t>::from_bits(-513)).to_bits() == 847517395);  // corner
    static_assert(ymd::math::asin<16>(ymd::math::fixed<16, int32_t>::from_bits(-512)).to_bits() == -4194347);  // corner
    static_assert(ymd::math::acos<16>(ymd::math::fixed<16, int32_t>::from_bits(-512)).to_bits() == 847509203);  // corner
    static_assert(ymd::math::asin<16>(ymd::math::fixed<16, int32_t>::from_bits(-511)).to_bits() == -4186155);  // corner
    static_assert(ymd::math::acos<16>(ymd::math::fixed<16, int32_t>::from_bits(-511)).to_bits() == 847501011);  // corner
    static_assert(ymd::math::asin<16>(ymd::math::fixed<16, int32_t>::from_bits(-257)).to_bits() == -2105350);  // corner
    static_assert(ymd::math::acos<16>(ymd::math::fixed<16, int32_t>::from_bits(-257)).to_bits() == 845420206);  // corner
    static_assert(ymd::math::asin<16>(ymd::math::fixed<16, int32_t>::from_bits(-256)).to_bits() == -2097158);  // corner
    static_assert(ymd::math::acos<16>(ymd::math::fixed<16, int32_t>::from_bits(-256)).to_bits() == 845412014);  // corner
    static_assert(ymd::math::asin<16>(ymd::math::fixed<16, int32_t>::from_bits(-255)).to_bits() == -2088966);  // corner
    static_assert(ymd::math::acos<16>(ymd::math::fixed<16, int32_t>::from_bits(-255)).to_bits() == 845403822);  // corner
    static_assert(ymd::math::asin<16>(ymd::math::fixed<16, int32_t>::from_bits(-129)).to_bits() == -1056769);  // corner
    static_assert(ymd::math::acos<16>(ymd::math::fixed<16, int32_t>::from_bits(-129)).to_bits() == 844371625);  // corner
    static_assert(ymd::math::asin<16>(ymd::math::fixed<16, int32_t>::from_bits(-128)).to_bits() == -1048577);  // corner
    static_assert(ymd::math::acos<16>(ymd::math::fixed<16, int32_t>::from_bits(-128)).to_bits() == 844363433);  // corner
    static_assert(ymd::math::asin<16>(ymd::math::fixed<16, int32_t>::from_bits(-127)).to_bits() == -1040385);  // corner
    static_assert(ymd::math::acos<16>(ymd::math::fixed<16, int32_t>::from_bits(-127)).to_bits() == 844355241);  // corner
    static_assert(ymd::math::asin<16>(ymd::math::fixed<16, int32_t>::from_bits(-65)).to_bits() == -532481);  // corner
    static_assert(ymd::math::acos<16>(ymd::math::fixed<16, int32_t>::from_bits(-65)).to_bits() == 843847337);  // corner
    static_assert(ymd::math::asin<16>(ymd::math::fixed<16, int32_t>::from_bits(-64)).to_bits() == -524289);  // corner
    static_assert(ymd::math::acos<16>(ymd::math::fixed<16, int32_t>::from_bits(-64)).to_bits() == 843839145);  // corner
    static_assert(ymd::math::asin<16>(ymd::math::fixed<16, int32_t>::from_bits(-63)).to_bits() == -516097);  // corner
    static_assert(ymd::math::acos<16>(ymd::math::fixed<16, int32_t>::from_bits(-63)).to_bits() == 843830953);  // corner
    static_assert(ymd::math::asin<16>(ymd::math::fixed<16, int32_t>::from_bits(-33)).to_bits() == -270337);  // corner
    static_assert(ymd::math::acos<16>(ymd::math::fixed<16, int32_t>::from_bits(-33)).to_bits() == 843585193);  // corner
    static_assert(ymd::math::asin<16>(ymd::math::fixed<16, int32_t>::from_bits(-32)).to_bits() == -262145);  // corner
    static_assert(ymd::math::acos<16>(ymd::math::fixed<16, int32_t>::from_bits(-32)).to_bits() == 843577001);  // corner
    static_assert(ymd::math::asin<16>(ymd::math::fixed<16, int32_t>::from_bits(-31)).to_bits() == -253953);  // corner
    static_assert(ymd::math::acos<16>(ymd::math::fixed<16, int32_t>::from_bits(-31)).to_bits() == 843568809);  // corner
    static_assert(ymd::math::asin<16>(ymd::math::fixed<16, int32_t>::from_bits(-17)).to_bits() == -139265);  // corner
    static_assert(ymd::math::acos<16>(ymd::math::fixed<16, int32_t>::from_bits(-17)).to_bits() == 843454121);  // corner
    static_assert(ymd::math::asin<16>(ymd::math::fixed<16, int32_t>::from_bits(-16)).to_bits() == -131073);  // corner
    static_assert(ymd::math::acos<16>(ymd::math::fixed<16, int32_t>::from_bits(-16)).to_bits() == 843445929);  // corner
    static_assert(ymd::math::asin<16>(ymd::math::fixed<16, int32_t>::from_bits(-15)).to_bits() == -122881);  // corner
    static_assert(ymd::math::acos<16>(ymd::math::fixed<16, int32_t>::from_bits(-15)).to_bits() == 843437737);  // corner
    static_assert(ymd::math::asin<16>(ymd::math::fixed<16, int32_t>::from_bits(-9)).to_bits() == -73728);  // corner
    static_assert(ymd::math::acos<16>(ymd::math::fixed<16, int32_t>::from_bits(-9)).to_bits() == 843388584);  // corner
    static_assert(ymd::math::asin<16>(ymd::math::fixed<16, int32_t>::from_bits(-8)).to_bits() == -65536);  // corner
    static_assert(ymd::math::acos<16>(ymd::math::fixed<16, int32_t>::from_bits(-8)).to_bits() == 843380392);  // corner
    static_assert(ymd::math::asin<16>(ymd::math::fixed<16, int32_t>::from_bits(-7)).to_bits() == -57344);  // corner
    static_assert(ymd::math::acos<16>(ymd::math::fixed<16, int32_t>::from_bits(-7)).to_bits() == 843372200);  // corner
    static_assert(ymd::math::asin<16>(ymd::math::fixed<16, int32_t>::from_bits(-5)).to_bits() == -40960);  // corner
    static_assert(ymd::math::acos<16>(ymd::math::fixed<16, int32_t>::from_bits(-5)).to_bits() == 843355816);  // corner
    static_assert(ymd::math::asin<16>(ymd::math::fixed<16, int32_t>::from_bits(-4)).to_bits() == -32768);  // corner
    static_assert(ymd::math::acos<16>(ymd::math::fixed<16, int32_t>::from_bits(-4)).to_bits() == 843347624);  // corner
    static_assert(ymd::math::asin<16>(ymd::math::fixed<16, int32_t>::from_bits(-3)).to_bits() == -24576);  // corner
    static_assert(ymd::math::acos<16>(ymd::math::fixed<16, int32_t>::from_bits(-3)).to_bits() == 843339432);  // corner
    static_assert(ymd::math::asin<16>(ymd::math::fixed<16, int32_t>::from_bits(-2)).to_bits() == -16384);  // corner
    static_assert(ymd::math::acos<16>(ymd::math::fixed<16, int32_t>::from_bits(-2)).to_bits() == 843331240);  // corner
    static_assert(ymd::math::asin<16>(ymd::math::fixed<16, int32_t>::from_bits(-1)).to_bits() == -8192);  // corner
    static_assert(ymd::math::acos<16>(ymd::math::fixed<16, int32_t>::from_bits(-1)).to_bits() == 843323048);  // corner
    static_assert(ymd::math::asin<16>(ymd::math::fixed<16, int32_t>::from_bits(0)).to_bits() == 0);  // corner
    static_assert(ymd::math::acos<16>(ymd::math::fixed<16, int32_t>::from_bits(0)).to_bits() == 843314856);  // corner
    static_assert(ymd::math::asin<16>(ymd::math::fixed<16, int32_t>::from_bits(1)).to_bits() == 8191);  // corner
    static_assert(ymd::math::acos<16>(ymd::math::fixed<16, int32_t>::from_bits(1)).to_bits() == 843306665);  // corner
    static_assert(ymd::math::asin<16>(ymd::math::fixed<16, int32_t>::from_bits(2)).to_bits() == 16383);  // corner
    static_assert(ymd::math::acos<16>(ymd::math::fixed<16, int32_t>::from_bits(2)).to_bits() == 843298473);  // corner
    static_assert(ymd::math::asin<16>(ymd::math::fixed<16, int32_t>::from_bits(3)).to_bits() == 24575);  // corner
    static_assert(ymd::math::acos<16>(ymd::math::fixed<16, int32_t>::from_bits(3)).to_bits() == 843290281);  // corner
    static_assert(ymd::math::asin<16>(ymd::math::fixed<16, int32_t>::from_bits(4)).to_bits() == 32767);  // corner
    static_assert(ymd::math::acos<16>(ymd::math::fixed<16, int32_t>::from_bits(4)).to_bits() == 843282089);  // corner
    static_assert(ymd::math::asin<16>(ymd::math::fixed<16, int32_t>::from_bits(5)).to_bits() == 40959);  // corner
    static_assert(ymd::math::acos<16>(ymd::math::fixed<16, int32_t>::from_bits(5)).to_bits() == 843273897);  // corner
    static_assert(ymd::math::asin<16>(ymd::math::fixed<16, int32_t>::from_bits(7)).to_bits() == 57343);  // corner
    static_assert(ymd::math::acos<16>(ymd::math::fixed<16, int32_t>::from_bits(7)).to_bits() == 843257513);  // corner
    static_assert(ymd::math::asin<16>(ymd::math::fixed<16, int32_t>::from_bits(8)).to_bits() == 65535);  // corner
    static_assert(ymd::math::acos<16>(ymd::math::fixed<16, int32_t>::from_bits(8)).to_bits() == 843249321);  // corner
    static_assert(ymd::math::asin<16>(ymd::math::fixed<16, int32_t>::from_bits(9)).to_bits() == 73727);  // corner
    static_assert(ymd::math::acos<16>(ymd::math::fixed<16, int32_t>::from_bits(9)).to_bits() == 843241129);  // corner
    static_assert(ymd::math::asin<16>(ymd::math::fixed<16, int32_t>::from_bits(15)).to_bits() == 122880);  // corner
    static_assert(ymd::math::acos<16>(ymd::math::fixed<16, int32_t>::from_bits(15)).to_bits() == 843191976);  // corner
    static_assert(ymd::math::asin<16>(ymd::math::fixed<16, int32_t>::from_bits(16)).to_bits() == 131072);  // corner
    static_assert(ymd::math::acos<16>(ymd::math::fixed<16, int32_t>::from_bits(16)).to_bits() == 843183784);  // corner
    static_assert(ymd::math::asin<16>(ymd::math::fixed<16, int32_t>::from_bits(17)).to_bits() == 139264);  // corner
    static_assert(ymd::math::acos<16>(ymd::math::fixed<16, int32_t>::from_bits(17)).to_bits() == 843175592);  // corner
    static_assert(ymd::math::asin<16>(ymd::math::fixed<16, int32_t>::from_bits(31)).to_bits() == 253952);  // corner
    static_assert(ymd::math::acos<16>(ymd::math::fixed<16, int32_t>::from_bits(31)).to_bits() == 843060904);  // corner
    static_assert(ymd::math::asin<16>(ymd::math::fixed<16, int32_t>::from_bits(32)).to_bits() == 262144);  // corner
    static_assert(ymd::math::acos<16>(ymd::math::fixed<16, int32_t>::from_bits(32)).to_bits() == 843052712);  // corner
    static_assert(ymd::math::asin<16>(ymd::math::fixed<16, int32_t>::from_bits(33)).to_bits() == 270336);  // corner
    static_assert(ymd::math::acos<16>(ymd::math::fixed<16, int32_t>::from_bits(33)).to_bits() == 843044520);  // corner
    static_assert(ymd::math::asin<16>(ymd::math::fixed<16, int32_t>::from_bits(63)).to_bits() == 516096);  // corner
    static_assert(ymd::math::acos<16>(ymd::math::fixed<16, int32_t>::from_bits(63)).to_bits() == 842798760);  // corner
    static_assert(ymd::math::asin<16>(ymd::math::fixed<16, int32_t>::from_bits(64)).to_bits() == 524288);  // corner
    static_assert(ymd::math::acos<16>(ymd::math::fixed<16, int32_t>::from_bits(64)).to_bits() == 842790568);  // corner
    static_assert(ymd::math::asin<16>(ymd::math::fixed<16, int32_t>::from_bits(65)).to_bits() == 532480);  // corner
    static_assert(ymd::math::acos<16>(ymd::math::fixed<16, int32_t>::from_bits(65)).to_bits() == 842782376);  // corner
    static_assert(ymd::math::asin<16>(ymd::math::fixed<16, int32_t>::from_bits(127)).to_bits() == 1040384);  // corner
    static_assert(ymd::math::acos<16>(ymd::math::fixed<16, int32_t>::from_bits(127)).to_bits() == 842274472);  // corner
    static_assert(ymd::math::asin<16>(ymd::math::fixed<16, int32_t>::from_bits(128)).to_bits() == 1048576);  // corner
    static_assert(ymd::math::acos<16>(ymd::math::fixed<16, int32_t>::from_bits(128)).to_bits() == 842266280);  // corner
    static_assert(ymd::math::asin<16>(ymd::math::fixed<16, int32_t>::from_bits(129)).to_bits() == 1056768);  // corner
    static_assert(ymd::math::acos<16>(ymd::math::fixed<16, int32_t>::from_bits(129)).to_bits() == 842258088);  // corner
    static_assert(ymd::math::asin<16>(ymd::math::fixed<16, int32_t>::from_bits(255)).to_bits() == 2088965);  // corner
    static_assert(ymd::math::acos<16>(ymd::math::fixed<16, int32_t>::from_bits(255)).to_bits() == 841225891);  // corner
    static_assert(ymd::math::asin<16>(ymd::math::fixed<16, int32_t>::from_bits(256)).to_bits() == 2097157);  // corner
    static_assert(ymd::math::acos<16>(ymd::math::fixed<16, int32_t>::from_bits(256)).to_bits() == 841217699);  // corner
    static_assert(ymd::math::asin<16>(ymd::math::fixed<16, int32_t>::from_bits(257)).to_bits() == 2105349);  // corner
    static_assert(ymd::math::acos<16>(ymd::math::fixed<16, int32_t>::from_bits(257)).to_bits() == 841209507);  // corner
    static_assert(ymd::math::asin<16>(ymd::math::fixed<16, int32_t>::from_bits(511)).to_bits() == 4186154);  // corner
    static_assert(ymd::math::acos<16>(ymd::math::fixed<16, int32_t>::from_bits(511)).to_bits() == 839128702);  // corner
    static_assert(ymd::math::asin<16>(ymd::math::fixed<16, int32_t>::from_bits(512)).to_bits() == 4194346);  // corner
    static_assert(ymd::math::acos<16>(ymd::math::fixed<16, int32_t>::from_bits(512)).to_bits() == 839120510);  // corner
    static_assert(ymd::math::asin<16>(ymd::math::fixed<16, int32_t>::from_bits(513)).to_bits() == 4202538);  // corner
    static_assert(ymd::math::acos<16>(ymd::math::fixed<16, int32_t>::from_bits(513)).to_bits() == 839112318);  // corner
    static_assert(ymd::math::asin<16>(ymd::math::fixed<16, int32_t>::from_bits(1023)).to_bits() == 8380756);  // corner
    static_assert(ymd::math::acos<16>(ymd::math::fixed<16, int32_t>::from_bits(1023)).to_bits() == 834934100);  // corner
    static_assert(ymd::math::asin<16>(ymd::math::fixed<16, int32_t>::from_bits(1024)).to_bits() == 8388949);  // corner
    static_assert(ymd::math::acos<16>(ymd::math::fixed<16, int32_t>::from_bits(1024)).to_bits() == 834925907);  // corner
    static_assert(ymd::math::asin<16>(ymd::math::fixed<16, int32_t>::from_bits(1025)).to_bits() == 8397142);  // corner
    static_assert(ymd::math::acos<16>(ymd::math::fixed<16, int32_t>::from_bits(1025)).to_bits() == 834917714);  // corner
    static_assert(ymd::math::asin<16>(ymd::math::fixed<16, int32_t>::from_bits(2047)).to_bits() == 16771751);  // corner
    static_assert(ymd::math::acos<16>(ymd::math::fixed<16, int32_t>::from_bits(2047)).to_bits() == 826543105);  // corner
    static_assert(ymd::math::asin<16>(ymd::math::fixed<16, int32_t>::from_bits(2048)).to_bits() == 16779947);  // corner
    static_assert(ymd::math::acos<16>(ymd::math::fixed<16, int32_t>::from_bits(2048)).to_bits() == 826534909);  // corner
    static_assert(ymd::math::asin<16>(ymd::math::fixed<16, int32_t>::from_bits(2049)).to_bits() == 16788143);  // corner
    static_assert(ymd::math::acos<16>(ymd::math::fixed<16, int32_t>::from_bits(2049)).to_bits() == 826526713);  // corner
    static_assert(ymd::math::asin<16>(ymd::math::fixed<16, int32_t>::from_bits(4095)).to_bits() == 33568107);  // corner
    static_assert(ymd::math::acos<16>(ymd::math::fixed<16, int32_t>::from_bits(4095)).to_bits() == 809746749);  // corner
    static_assert(ymd::math::asin<16>(ymd::math::fixed<16, int32_t>::from_bits(4096)).to_bits() == 33576316);  // corner
    static_assert(ymd::math::acos<16>(ymd::math::fixed<16, int32_t>::from_bits(4096)).to_bits() == 809738540);  // corner
    static_assert(ymd::math::asin<16>(ymd::math::fixed<16, int32_t>::from_bits(4097)).to_bits() == 33584524);  // corner
    static_assert(ymd::math::acos<16>(ymd::math::fixed<16, int32_t>::from_bits(4097)).to_bits() == 809730332);  // corner
    static_assert(ymd::math::asin<16>(ymd::math::fixed<16, int32_t>::from_bits(8191)).to_bits() == 67276610);  // corner
    static_assert(ymd::math::acos<16>(ymd::math::fixed<16, int32_t>::from_bits(8191)).to_bits() == 776038246);  // corner
    static_assert(ymd::math::asin<16>(ymd::math::fixed<16, int32_t>::from_bits(8192)).to_bits() == 67284867);  // corner
    static_assert(ymd::math::acos<16>(ymd::math::fixed<16, int32_t>::from_bits(8192)).to_bits() == 776029989);  // corner
    static_assert(ymd::math::asin<16>(ymd::math::fixed<16, int32_t>::from_bits(8193)).to_bits() == 67293123);  // corner
    static_assert(ymd::math::acos<16>(ymd::math::fixed<16, int32_t>::from_bits(8193)).to_bits() == 776021733);  // corner
    static_assert(ymd::math::asin<16>(ymd::math::fixed<16, int32_t>::from_bits(16383)).to_bits() == 135648218);  // corner
    static_assert(ymd::math::acos<16>(ymd::math::fixed<16, int32_t>::from_bits(16383)).to_bits() == 707666638);  // corner
    static_assert(ymd::math::asin<16>(ymd::math::fixed<16, int32_t>::from_bits(16384)).to_bits() == 135656678);  // corner
    static_assert(ymd::math::acos<16>(ymd::math::fixed<16, int32_t>::from_bits(16384)).to_bits() == 707658178);  // corner
    static_assert(ymd::math::asin<16>(ymd::math::fixed<16, int32_t>::from_bits(16385)).to_bits() == 135665139);  // corner
    static_assert(ymd::math::acos<16>(ymd::math::fixed<16, int32_t>::from_bits(16385)).to_bits() == 707649717);  // corner
    static_assert(ymd::math::asin<16>(ymd::math::fixed<16, int32_t>::from_bits(32767)).to_bits() == 281095492);  // corner
    static_assert(ymd::math::acos<16>(ymd::math::fixed<16, int32_t>::from_bits(32767)).to_bits() == 562219364);  // corner
    static_assert(ymd::math::asin<16>(ymd::math::fixed<16, int32_t>::from_bits(32768)).to_bits() == 281104952);  // corner
    static_assert(ymd::math::acos<16>(ymd::math::fixed<16, int32_t>::from_bits(32768)).to_bits() == 562209904);  // corner
    static_assert(ymd::math::asin<16>(ymd::math::fixed<16, int32_t>::from_bits(32769)).to_bits() == 281114412);  // corner
    static_assert(ymd::math::acos<16>(ymd::math::fixed<16, int32_t>::from_bits(32769)).to_bits() == 562200444);  // corner
    static_assert(ymd::math::asin<16>(ymd::math::fixed<16, int32_t>::from_bits(65280)).to_bits() == 795846264);  // corner
    static_assert(ymd::math::acos<16>(ymd::math::fixed<16, int32_t>::from_bits(65280)).to_bits() == 47468592);  // corner
    static_assert(ymd::math::asin<16>(ymd::math::fixed<16, int32_t>::from_bits(65520)).to_bits() == 831451332);  // corner
    static_assert(ymd::math::acos<16>(ymd::math::fixed<16, int32_t>::from_bits(65520)).to_bits() == 11863524);  // corner
    static_assert(ymd::math::asin<16>(ymd::math::fixed<16, int32_t>::from_bits(65533)).to_bits() == 838177886);  // corner
    static_assert(ymd::math::acos<16>(ymd::math::fixed<16, int32_t>::from_bits(65533)).to_bits() == 5136970);  // corner
    static_assert(ymd::math::asin<16>(ymd::math::fixed<16, int32_t>::from_bits(65534)).to_bits() == 839120542);  // corner
    static_assert(ymd::math::acos<16>(ymd::math::fixed<16, int32_t>::from_bits(65534)).to_bits() == 4194314);  // corner
    static_assert(ymd::math::asin<16>(ymd::math::fixed<16, int32_t>::from_bits(65535)).to_bits() == 840349032);  // corner
    static_assert(ymd::math::acos<16>(ymd::math::fixed<16, int32_t>::from_bits(65535)).to_bits() == 2965824);  // corner
    static_assert(ymd::math::asin<16>(ymd::math::fixed<16, int32_t>::from_bits(-65536)).to_bits() == -843314857);  // corner
    static_assert(ymd::math::acos<16>(ymd::math::fixed<16, int32_t>::from_bits(-65536)).to_bits() == 1686629713);  // corner

// ============ asin/acos<24> ============
    static_assert(ymd::math::asin<24>(ymd::math::fixed<24, int32_t>::from_bits(-16777215)).to_bits() == -843129495);  // corner
    static_assert(ymd::math::acos<24>(ymd::math::fixed<24, int32_t>::from_bits(-16777215)).to_bits() == 1686444351);  // corner
    static_assert(ymd::math::asin<24>(ymd::math::fixed<24, int32_t>::from_bits(-16777214)).to_bits() == -843052715);  // corner
    static_assert(ymd::math::acos<24>(ymd::math::fixed<24, int32_t>::from_bits(-16777214)).to_bits() == 1686367571);  // corner
    static_assert(ymd::math::asin<24>(ymd::math::fixed<24, int32_t>::from_bits(-16777213)).to_bits() == -842993799);  // corner
    static_assert(ymd::math::acos<24>(ymd::math::fixed<24, int32_t>::from_bits(-16777213)).to_bits() == 1686308655);  // corner
    static_assert(ymd::math::asin<24>(ymd::math::fixed<24, int32_t>::from_bits(-16777200)).to_bits() == -842573403);  // corner
    static_assert(ymd::math::acos<24>(ymd::math::fixed<24, int32_t>::from_bits(-16777200)).to_bits() == 1685888259);  // corner
    static_assert(ymd::math::asin<24>(ymd::math::fixed<24, int32_t>::from_bits(-16773120)).to_bits() == -831451333);  // corner
    static_assert(ymd::math::acos<24>(ymd::math::fixed<24, int32_t>::from_bits(-16773120)).to_bits() == 1674766189);  // corner
    static_assert(ymd::math::asin<24>(ymd::math::fixed<24, int32_t>::from_bits(-16711680)).to_bits() == -795846265);  // corner
    static_assert(ymd::math::acos<24>(ymd::math::fixed<24, int32_t>::from_bits(-16711680)).to_bits() == 1639161121);  // corner
    static_assert(ymd::math::asin<24>(ymd::math::fixed<24, int32_t>::from_bits(-8388609)).to_bits() == -281104991);  // corner
    static_assert(ymd::math::acos<24>(ymd::math::fixed<24, int32_t>::from_bits(-8388609)).to_bits() == 1124419847);  // corner
    static_assert(ymd::math::asin<24>(ymd::math::fixed<24, int32_t>::from_bits(-8388608)).to_bits() == -281104953);  // corner
    static_assert(ymd::math::acos<24>(ymd::math::fixed<24, int32_t>::from_bits(-8388608)).to_bits() == 1124419809);  // corner
    static_assert(ymd::math::asin<24>(ymd::math::fixed<24, int32_t>::from_bits(-8388607)).to_bits() == -281104916);  // corner
    static_assert(ymd::math::acos<24>(ymd::math::fixed<24, int32_t>::from_bits(-8388607)).to_bits() == 1124419772);  // corner
    static_assert(ymd::math::asin<24>(ymd::math::fixed<24, int32_t>::from_bits(-4194305)).to_bits() == -135656712);  // corner
    static_assert(ymd::math::acos<24>(ymd::math::fixed<24, int32_t>::from_bits(-4194305)).to_bits() == 978971568);  // corner
    static_assert(ymd::math::asin<24>(ymd::math::fixed<24, int32_t>::from_bits(-4194304)).to_bits() == -135656679);  // corner
    static_assert(ymd::math::acos<24>(ymd::math::fixed<24, int32_t>::from_bits(-4194304)).to_bits() == 978971535);  // corner
    static_assert(ymd::math::asin<24>(ymd::math::fixed<24, int32_t>::from_bits(-4194303)).to_bits() == -135656647);  // corner
    static_assert(ymd::math::acos<24>(ymd::math::fixed<24, int32_t>::from_bits(-4194303)).to_bits() == 978971503);  // corner
    static_assert(ymd::math::asin<24>(ymd::math::fixed<24, int32_t>::from_bits(-2097153)).to_bits() == -67284900);  // corner
    static_assert(ymd::math::acos<24>(ymd::math::fixed<24, int32_t>::from_bits(-2097153)).to_bits() == 910599756);  // corner
    static_assert(ymd::math::asin<24>(ymd::math::fixed<24, int32_t>::from_bits(-2097152)).to_bits() == -67284868);  // corner
    static_assert(ymd::math::acos<24>(ymd::math::fixed<24, int32_t>::from_bits(-2097152)).to_bits() == 910599724);  // corner
    static_assert(ymd::math::asin<24>(ymd::math::fixed<24, int32_t>::from_bits(-2097151)).to_bits() == -67284836);  // corner
    static_assert(ymd::math::acos<24>(ymd::math::fixed<24, int32_t>::from_bits(-2097151)).to_bits() == 910599692);  // corner
    static_assert(ymd::math::asin<24>(ymd::math::fixed<24, int32_t>::from_bits(-1048577)).to_bits() == -33576349);  // corner
    static_assert(ymd::math::acos<24>(ymd::math::fixed<24, int32_t>::from_bits(-1048577)).to_bits() == 876891205);  // corner
    static_assert(ymd::math::asin<24>(ymd::math::fixed<24, int32_t>::from_bits(-1048576)).to_bits() == -33576317);  // corner
    static_assert(ymd::math::acos<24>(ymd::math::fixed<24, int32_t>::from_bits(-1048576)).to_bits() == 876891173);  // corner
    static_assert(ymd::math::asin<24>(ymd::math::fixed<24, int32_t>::from_bits(-1048575)).to_bits() == -33576284);  // corner
    static_assert(ymd::math::acos<24>(ymd::math::fixed<24, int32_t>::from_bits(-1048575)).to_bits() == 876891140);  // corner
    static_assert(ymd::math::asin<24>(ymd::math::fixed<24, int32_t>::from_bits(-524289)).to_bits() == -16779980);  // corner
    static_assert(ymd::math::acos<24>(ymd::math::fixed<24, int32_t>::from_bits(-524289)).to_bits() == 860094836);  // corner
    static_assert(ymd::math::asin<24>(ymd::math::fixed<24, int32_t>::from_bits(-524288)).to_bits() == -16779948);  // corner
    static_assert(ymd::math::acos<24>(ymd::math::fixed<24, int32_t>::from_bits(-524288)).to_bits() == 860094804);  // corner
    static_assert(ymd::math::asin<24>(ymd::math::fixed<24, int32_t>::from_bits(-524287)).to_bits() == -16779916);  // corner
    static_assert(ymd::math::acos<24>(ymd::math::fixed<24, int32_t>::from_bits(-524287)).to_bits() == 860094772);  // corner
    static_assert(ymd::math::asin<24>(ymd::math::fixed<24, int32_t>::from_bits(-262145)).to_bits() == -8388982);  // corner
    static_assert(ymd::math::acos<24>(ymd::math::fixed<24, int32_t>::from_bits(-262145)).to_bits() == 851703838);  // corner
    static_assert(ymd::math::asin<24>(ymd::math::fixed<24, int32_t>::from_bits(-262144)).to_bits() == -8388950);  // corner
    static_assert(ymd::math::acos<24>(ymd::math::fixed<24, int32_t>::from_bits(-262144)).to_bits() == 851703806);  // corner
    static_assert(ymd::math::asin<24>(ymd::math::fixed<24, int32_t>::from_bits(-262143)).to_bits() == -8388918);  // corner
    static_assert(ymd::math::acos<24>(ymd::math::fixed<24, int32_t>::from_bits(-262143)).to_bits() == 851703774);  // corner
    static_assert(ymd::math::asin<24>(ymd::math::fixed<24, int32_t>::from_bits(-131073)).to_bits() == -4194379);  // corner
    static_assert(ymd::math::acos<24>(ymd::math::fixed<24, int32_t>::from_bits(-131073)).to_bits() == 847509235);  // corner
    static_assert(ymd::math::asin<24>(ymd::math::fixed<24, int32_t>::from_bits(-131072)).to_bits() == -4194347);  // corner
    static_assert(ymd::math::acos<24>(ymd::math::fixed<24, int32_t>::from_bits(-131072)).to_bits() == 847509203);  // corner
    static_assert(ymd::math::asin<24>(ymd::math::fixed<24, int32_t>::from_bits(-131071)).to_bits() == -4194315);  // corner
    static_assert(ymd::math::acos<24>(ymd::math::fixed<24, int32_t>::from_bits(-131071)).to_bits() == 847509171);  // corner
    static_assert(ymd::math::asin<24>(ymd::math::fixed<24, int32_t>::from_bits(-65537)).to_bits() == -2097190);  // corner
    static_assert(ymd::math::acos<24>(ymd::math::fixed<24, int32_t>::from_bits(-65537)).to_bits() == 845412046);  // corner
    static_assert(ymd::math::asin<24>(ymd::math::fixed<24, int32_t>::from_bits(-65536)).to_bits() == -2097158);  // corner
    static_assert(ymd::math::acos<24>(ymd::math::fixed<24, int32_t>::from_bits(-65536)).to_bits() == 845412014);  // corner
    static_assert(ymd::math::asin<24>(ymd::math::fixed<24, int32_t>::from_bits(-65535)).to_bits() == -2097126);  // corner
    static_assert(ymd::math::acos<24>(ymd::math::fixed<24, int32_t>::from_bits(-65535)).to_bits() == 845411982);  // corner
    static_assert(ymd::math::asin<24>(ymd::math::fixed<24, int32_t>::from_bits(-32769)).to_bits() == -1048609);  // corner
    static_assert(ymd::math::acos<24>(ymd::math::fixed<24, int32_t>::from_bits(-32769)).to_bits() == 844363465);  // corner
    static_assert(ymd::math::asin<24>(ymd::math::fixed<24, int32_t>::from_bits(-32768)).to_bits() == -1048577);  // corner
    static_assert(ymd::math::acos<24>(ymd::math::fixed<24, int32_t>::from_bits(-32768)).to_bits() == 844363433);  // corner
    static_assert(ymd::math::asin<24>(ymd::math::fixed<24, int32_t>::from_bits(-32767)).to_bits() == -1048545);  // corner
    static_assert(ymd::math::acos<24>(ymd::math::fixed<24, int32_t>::from_bits(-32767)).to_bits() == 844363401);  // corner
    static_assert(ymd::math::asin<24>(ymd::math::fixed<24, int32_t>::from_bits(-16385)).to_bits() == -524321);  // corner
    static_assert(ymd::math::acos<24>(ymd::math::fixed<24, int32_t>::from_bits(-16385)).to_bits() == 843839177);  // corner
    static_assert(ymd::math::asin<24>(ymd::math::fixed<24, int32_t>::from_bits(-16384)).to_bits() == -524289);  // corner
    static_assert(ymd::math::acos<24>(ymd::math::fixed<24, int32_t>::from_bits(-16384)).to_bits() == 843839145);  // corner
    static_assert(ymd::math::asin<24>(ymd::math::fixed<24, int32_t>::from_bits(-16383)).to_bits() == -524257);  // corner
    static_assert(ymd::math::acos<24>(ymd::math::fixed<24, int32_t>::from_bits(-16383)).to_bits() == 843839113);  // corner
    static_assert(ymd::math::asin<24>(ymd::math::fixed<24, int32_t>::from_bits(-8193)).to_bits() == -262177);  // corner
    static_assert(ymd::math::acos<24>(ymd::math::fixed<24, int32_t>::from_bits(-8193)).to_bits() == 843577033);  // corner
    static_assert(ymd::math::asin<24>(ymd::math::fixed<24, int32_t>::from_bits(-8192)).to_bits() == -262145);  // corner
    static_assert(ymd::math::acos<24>(ymd::math::fixed<24, int32_t>::from_bits(-8192)).to_bits() == 843577001);  // corner
    static_assert(ymd::math::asin<24>(ymd::math::fixed<24, int32_t>::from_bits(-8191)).to_bits() == -262113);  // corner
    static_assert(ymd::math::acos<24>(ymd::math::fixed<24, int32_t>::from_bits(-8191)).to_bits() == 843576969);  // corner
    static_assert(ymd::math::asin<24>(ymd::math::fixed<24, int32_t>::from_bits(-4097)).to_bits() == -131105);  // corner
    static_assert(ymd::math::acos<24>(ymd::math::fixed<24, int32_t>::from_bits(-4097)).to_bits() == 843445961);  // corner
    static_assert(ymd::math::asin<24>(ymd::math::fixed<24, int32_t>::from_bits(-4096)).to_bits() == -131073);  // corner
    static_assert(ymd::math::acos<24>(ymd::math::fixed<24, int32_t>::from_bits(-4096)).to_bits() == 843445929);  // corner
    static_assert(ymd::math::asin<24>(ymd::math::fixed<24, int32_t>::from_bits(-4095)).to_bits() == -131041);  // corner
    static_assert(ymd::math::acos<24>(ymd::math::fixed<24, int32_t>::from_bits(-4095)).to_bits() == 843445897);  // corner
    static_assert(ymd::math::asin<24>(ymd::math::fixed<24, int32_t>::from_bits(-2049)).to_bits() == -65568);  // corner
    static_assert(ymd::math::acos<24>(ymd::math::fixed<24, int32_t>::from_bits(-2049)).to_bits() == 843380424);  // corner
    static_assert(ymd::math::asin<24>(ymd::math::fixed<24, int32_t>::from_bits(-2048)).to_bits() == -65536);  // corner
    static_assert(ymd::math::acos<24>(ymd::math::fixed<24, int32_t>::from_bits(-2048)).to_bits() == 843380392);  // corner
    static_assert(ymd::math::asin<24>(ymd::math::fixed<24, int32_t>::from_bits(-2047)).to_bits() == -65504);  // corner
    static_assert(ymd::math::acos<24>(ymd::math::fixed<24, int32_t>::from_bits(-2047)).to_bits() == 843380360);  // corner
    static_assert(ymd::math::asin<24>(ymd::math::fixed<24, int32_t>::from_bits(-1025)).to_bits() == -32800);  // corner
    static_assert(ymd::math::acos<24>(ymd::math::fixed<24, int32_t>::from_bits(-1025)).to_bits() == 843347656);  // corner
    static_assert(ymd::math::asin<24>(ymd::math::fixed<24, int32_t>::from_bits(-1024)).to_bits() == -32768);  // corner
    static_assert(ymd::math::acos<24>(ymd::math::fixed<24, int32_t>::from_bits(-1024)).to_bits() == 843347624);  // corner
    static_assert(ymd::math::asin<24>(ymd::math::fixed<24, int32_t>::from_bits(-1023)).to_bits() == -32736);  // corner
    static_assert(ymd::math::acos<24>(ymd::math::fixed<24, int32_t>::from_bits(-1023)).to_bits() == 843347592);  // corner
    static_assert(ymd::math::asin<24>(ymd::math::fixed<24, int32_t>::from_bits(-513)).to_bits() == -16416);  // corner
    static_assert(ymd::math::acos<24>(ymd::math::fixed<24, int32_t>::from_bits(-513)).to_bits() == 843331272);  // corner
    static_assert(ymd::math::asin<24>(ymd::math::fixed<24, int32_t>::from_bits(-512)).to_bits() == -16384);  // corner
    static_assert(ymd::math::acos<24>(ymd::math::fixed<24, int32_t>::from_bits(-512)).to_bits() == 843331240);  // corner
    static_assert(ymd::math::asin<24>(ymd::math::fixed<24, int32_t>::from_bits(-511)).to_bits() == -16352);  // corner
    static_assert(ymd::math::acos<24>(ymd::math::fixed<24, int32_t>::from_bits(-511)).to_bits() == 843331208);  // corner
    static_assert(ymd::math::asin<24>(ymd::math::fixed<24, int32_t>::from_bits(-257)).to_bits() == -8224);  // corner
    static_assert(ymd::math::acos<24>(ymd::math::fixed<24, int32_t>::from_bits(-257)).to_bits() == 843323080);  // corner
    static_assert(ymd::math::asin<24>(ymd::math::fixed<24, int32_t>::from_bits(-256)).to_bits() == -8192);  // corner
    static_assert(ymd::math::acos<24>(ymd::math::fixed<24, int32_t>::from_bits(-256)).to_bits() == 843323048);  // corner
    static_assert(ymd::math::asin<24>(ymd::math::fixed<24, int32_t>::from_bits(-255)).to_bits() == -8160);  // corner
    static_assert(ymd::math::acos<24>(ymd::math::fixed<24, int32_t>::from_bits(-255)).to_bits() == 843323016);  // corner
    static_assert(ymd::math::asin<24>(ymd::math::fixed<24, int32_t>::from_bits(-129)).to_bits() == -4128);  // corner
    static_assert(ymd::math::acos<24>(ymd::math::fixed<24, int32_t>::from_bits(-129)).to_bits() == 843318984);  // corner
    static_assert(ymd::math::asin<24>(ymd::math::fixed<24, int32_t>::from_bits(-128)).to_bits() == -4096);  // corner
    static_assert(ymd::math::acos<24>(ymd::math::fixed<24, int32_t>::from_bits(-128)).to_bits() == 843318952);  // corner
    static_assert(ymd::math::asin<24>(ymd::math::fixed<24, int32_t>::from_bits(-127)).to_bits() == -4064);  // corner
    static_assert(ymd::math::acos<24>(ymd::math::fixed<24, int32_t>::from_bits(-127)).to_bits() == 843318920);  // corner
    static_assert(ymd::math::asin<24>(ymd::math::fixed<24, int32_t>::from_bits(-65)).to_bits() == -2080);  // corner
    static_assert(ymd::math::acos<24>(ymd::math::fixed<24, int32_t>::from_bits(-65)).to_bits() == 843316936);  // corner
    static_assert(ymd::math::asin<24>(ymd::math::fixed<24, int32_t>::from_bits(-64)).to_bits() == -2048);  // corner
    static_assert(ymd::math::acos<24>(ymd::math::fixed<24, int32_t>::from_bits(-64)).to_bits() == 843316904);  // corner
    static_assert(ymd::math::asin<24>(ymd::math::fixed<24, int32_t>::from_bits(-63)).to_bits() == -2016);  // corner
    static_assert(ymd::math::acos<24>(ymd::math::fixed<24, int32_t>::from_bits(-63)).to_bits() == 843316872);  // corner
    static_assert(ymd::math::asin<24>(ymd::math::fixed<24, int32_t>::from_bits(-33)).to_bits() == -1056);  // corner
    static_assert(ymd::math::acos<24>(ymd::math::fixed<24, int32_t>::from_bits(-33)).to_bits() == 843315912);  // corner
    static_assert(ymd::math::asin<24>(ymd::math::fixed<24, int32_t>::from_bits(-32)).to_bits() == -1024);  // corner
    static_assert(ymd::math::acos<24>(ymd::math::fixed<24, int32_t>::from_bits(-32)).to_bits() == 843315880);  // corner
    static_assert(ymd::math::asin<24>(ymd::math::fixed<24, int32_t>::from_bits(-31)).to_bits() == -992);  // corner
    static_assert(ymd::math::acos<24>(ymd::math::fixed<24, int32_t>::from_bits(-31)).to_bits() == 843315848);  // corner
    static_assert(ymd::math::asin<24>(ymd::math::fixed<24, int32_t>::from_bits(-17)).to_bits() == -544);  // corner
    static_assert(ymd::math::acos<24>(ymd::math::fixed<24, int32_t>::from_bits(-17)).to_bits() == 843315400);  // corner
    static_assert(ymd::math::asin<24>(ymd::math::fixed<24, int32_t>::from_bits(-16)).to_bits() == -512);  // corner
    static_assert(ymd::math::acos<24>(ymd::math::fixed<24, int32_t>::from_bits(-16)).to_bits() == 843315368);  // corner
    static_assert(ymd::math::asin<24>(ymd::math::fixed<24, int32_t>::from_bits(-15)).to_bits() == -480);  // corner
    static_assert(ymd::math::acos<24>(ymd::math::fixed<24, int32_t>::from_bits(-15)).to_bits() == 843315336);  // corner
    static_assert(ymd::math::asin<24>(ymd::math::fixed<24, int32_t>::from_bits(-9)).to_bits() == -288);  // corner
    static_assert(ymd::math::acos<24>(ymd::math::fixed<24, int32_t>::from_bits(-9)).to_bits() == 843315144);  // corner
    static_assert(ymd::math::asin<24>(ymd::math::fixed<24, int32_t>::from_bits(-8)).to_bits() == -256);  // corner
    static_assert(ymd::math::acos<24>(ymd::math::fixed<24, int32_t>::from_bits(-8)).to_bits() == 843315112);  // corner
    static_assert(ymd::math::asin<24>(ymd::math::fixed<24, int32_t>::from_bits(-7)).to_bits() == -224);  // corner
    static_assert(ymd::math::acos<24>(ymd::math::fixed<24, int32_t>::from_bits(-7)).to_bits() == 843315080);  // corner
    static_assert(ymd::math::asin<24>(ymd::math::fixed<24, int32_t>::from_bits(-5)).to_bits() == -160);  // corner
    static_assert(ymd::math::acos<24>(ymd::math::fixed<24, int32_t>::from_bits(-5)).to_bits() == 843315016);  // corner
    static_assert(ymd::math::asin<24>(ymd::math::fixed<24, int32_t>::from_bits(-4)).to_bits() == -128);  // corner
    static_assert(ymd::math::acos<24>(ymd::math::fixed<24, int32_t>::from_bits(-4)).to_bits() == 843314984);  // corner
    static_assert(ymd::math::asin<24>(ymd::math::fixed<24, int32_t>::from_bits(-3)).to_bits() == -96);  // corner
    static_assert(ymd::math::acos<24>(ymd::math::fixed<24, int32_t>::from_bits(-3)).to_bits() == 843314952);  // corner
    static_assert(ymd::math::asin<24>(ymd::math::fixed<24, int32_t>::from_bits(-2)).to_bits() == -64);  // corner
    static_assert(ymd::math::acos<24>(ymd::math::fixed<24, int32_t>::from_bits(-2)).to_bits() == 843314920);  // corner
    static_assert(ymd::math::asin<24>(ymd::math::fixed<24, int32_t>::from_bits(-1)).to_bits() == -32);  // corner
    static_assert(ymd::math::acos<24>(ymd::math::fixed<24, int32_t>::from_bits(-1)).to_bits() == 843314888);  // corner
    static_assert(ymd::math::asin<24>(ymd::math::fixed<24, int32_t>::from_bits(0)).to_bits() == 0);  // corner
    static_assert(ymd::math::acos<24>(ymd::math::fixed<24, int32_t>::from_bits(0)).to_bits() == 843314856);  // corner
    static_assert(ymd::math::asin<24>(ymd::math::fixed<24, int32_t>::from_bits(1)).to_bits() == 31);  // corner
    static_assert(ymd::math::acos<24>(ymd::math::fixed<24, int32_t>::from_bits(1)).to_bits() == 843314825);  // corner
    static_assert(ymd::math::asin<24>(ymd::math::fixed<24, int32_t>::from_bits(2)).to_bits() == 63);  // corner
    static_assert(ymd::math::acos<24>(ymd::math::fixed<24, int32_t>::from_bits(2)).to_bits() == 843314793);  // corner
    static_assert(ymd::math::asin<24>(ymd::math::fixed<24, int32_t>::from_bits(3)).to_bits() == 95);  // corner
    static_assert(ymd::math::acos<24>(ymd::math::fixed<24, int32_t>::from_bits(3)).to_bits() == 843314761);  // corner
    static_assert(ymd::math::asin<24>(ymd::math::fixed<24, int32_t>::from_bits(4)).to_bits() == 127);  // corner
    static_assert(ymd::math::acos<24>(ymd::math::fixed<24, int32_t>::from_bits(4)).to_bits() == 843314729);  // corner
    static_assert(ymd::math::asin<24>(ymd::math::fixed<24, int32_t>::from_bits(5)).to_bits() == 159);  // corner
    static_assert(ymd::math::acos<24>(ymd::math::fixed<24, int32_t>::from_bits(5)).to_bits() == 843314697);  // corner
    static_assert(ymd::math::asin<24>(ymd::math::fixed<24, int32_t>::from_bits(7)).to_bits() == 223);  // corner
    static_assert(ymd::math::acos<24>(ymd::math::fixed<24, int32_t>::from_bits(7)).to_bits() == 843314633);  // corner
    static_assert(ymd::math::asin<24>(ymd::math::fixed<24, int32_t>::from_bits(8)).to_bits() == 255);  // corner
    static_assert(ymd::math::acos<24>(ymd::math::fixed<24, int32_t>::from_bits(8)).to_bits() == 843314601);  // corner
    static_assert(ymd::math::asin<24>(ymd::math::fixed<24, int32_t>::from_bits(9)).to_bits() == 287);  // corner
    static_assert(ymd::math::acos<24>(ymd::math::fixed<24, int32_t>::from_bits(9)).to_bits() == 843314569);  // corner
    static_assert(ymd::math::asin<24>(ymd::math::fixed<24, int32_t>::from_bits(15)).to_bits() == 479);  // corner
    static_assert(ymd::math::acos<24>(ymd::math::fixed<24, int32_t>::from_bits(15)).to_bits() == 843314377);  // corner
    static_assert(ymd::math::asin<24>(ymd::math::fixed<24, int32_t>::from_bits(16)).to_bits() == 511);  // corner
    static_assert(ymd::math::acos<24>(ymd::math::fixed<24, int32_t>::from_bits(16)).to_bits() == 843314345);  // corner
    static_assert(ymd::math::asin<24>(ymd::math::fixed<24, int32_t>::from_bits(17)).to_bits() == 543);  // corner
    static_assert(ymd::math::acos<24>(ymd::math::fixed<24, int32_t>::from_bits(17)).to_bits() == 843314313);  // corner
    static_assert(ymd::math::asin<24>(ymd::math::fixed<24, int32_t>::from_bits(31)).to_bits() == 991);  // corner
    static_assert(ymd::math::acos<24>(ymd::math::fixed<24, int32_t>::from_bits(31)).to_bits() == 843313865);  // corner
    static_assert(ymd::math::asin<24>(ymd::math::fixed<24, int32_t>::from_bits(32)).to_bits() == 1023);  // corner
    static_assert(ymd::math::acos<24>(ymd::math::fixed<24, int32_t>::from_bits(32)).to_bits() == 843313833);  // corner
    static_assert(ymd::math::asin<24>(ymd::math::fixed<24, int32_t>::from_bits(33)).to_bits() == 1055);  // corner
    static_assert(ymd::math::acos<24>(ymd::math::fixed<24, int32_t>::from_bits(33)).to_bits() == 843313801);  // corner
    static_assert(ymd::math::asin<24>(ymd::math::fixed<24, int32_t>::from_bits(63)).to_bits() == 2015);  // corner
    static_assert(ymd::math::acos<24>(ymd::math::fixed<24, int32_t>::from_bits(63)).to_bits() == 843312841);  // corner
    static_assert(ymd::math::asin<24>(ymd::math::fixed<24, int32_t>::from_bits(64)).to_bits() == 2047);  // corner
    static_assert(ymd::math::acos<24>(ymd::math::fixed<24, int32_t>::from_bits(64)).to_bits() == 843312809);  // corner
    static_assert(ymd::math::asin<24>(ymd::math::fixed<24, int32_t>::from_bits(65)).to_bits() == 2079);  // corner
    static_assert(ymd::math::acos<24>(ymd::math::fixed<24, int32_t>::from_bits(65)).to_bits() == 843312777);  // corner
    static_assert(ymd::math::asin<24>(ymd::math::fixed<24, int32_t>::from_bits(127)).to_bits() == 4063);  // corner
    static_assert(ymd::math::acos<24>(ymd::math::fixed<24, int32_t>::from_bits(127)).to_bits() == 843310793);  // corner
    static_assert(ymd::math::asin<24>(ymd::math::fixed<24, int32_t>::from_bits(128)).to_bits() == 4095);  // corner
    static_assert(ymd::math::acos<24>(ymd::math::fixed<24, int32_t>::from_bits(128)).to_bits() == 843310761);  // corner
    static_assert(ymd::math::asin<24>(ymd::math::fixed<24, int32_t>::from_bits(129)).to_bits() == 4127);  // corner
    static_assert(ymd::math::acos<24>(ymd::math::fixed<24, int32_t>::from_bits(129)).to_bits() == 843310729);  // corner
    static_assert(ymd::math::asin<24>(ymd::math::fixed<24, int32_t>::from_bits(255)).to_bits() == 8159);  // corner
    static_assert(ymd::math::acos<24>(ymd::math::fixed<24, int32_t>::from_bits(255)).to_bits() == 843306697);  // corner
    static_assert(ymd::math::asin<24>(ymd::math::fixed<24, int32_t>::from_bits(256)).to_bits() == 8191);  // corner
    static_assert(ymd::math::acos<24>(ymd::math::fixed<24, int32_t>::from_bits(256)).to_bits() == 843306665);  // corner
    static_assert(ymd::math::asin<24>(ymd::math::fixed<24, int32_t>::from_bits(257)).to_bits() == 8223);  // corner
    static_assert(ymd::math::acos<24>(ymd::math::fixed<24, int32_t>::from_bits(257)).to_bits() == 843306633);  // corner
    static_assert(ymd::math::asin<24>(ymd::math::fixed<24, int32_t>::from_bits(511)).to_bits() == 16351);  // corner
    static_assert(ymd::math::acos<24>(ymd::math::fixed<24, int32_t>::from_bits(511)).to_bits() == 843298505);  // corner
    static_assert(ymd::math::asin<24>(ymd::math::fixed<24, int32_t>::from_bits(512)).to_bits() == 16383);  // corner
    static_assert(ymd::math::acos<24>(ymd::math::fixed<24, int32_t>::from_bits(512)).to_bits() == 843298473);  // corner
    static_assert(ymd::math::asin<24>(ymd::math::fixed<24, int32_t>::from_bits(513)).to_bits() == 16415);  // corner
    static_assert(ymd::math::acos<24>(ymd::math::fixed<24, int32_t>::from_bits(513)).to_bits() == 843298441);  // corner
    static_assert(ymd::math::asin<24>(ymd::math::fixed<24, int32_t>::from_bits(1023)).to_bits() == 32735);  // corner
    static_assert(ymd::math::acos<24>(ymd::math::fixed<24, int32_t>::from_bits(1023)).to_bits() == 843282121);  // corner
    static_assert(ymd::math::asin<24>(ymd::math::fixed<24, int32_t>::from_bits(1024)).to_bits() == 32767);  // corner
    static_assert(ymd::math::acos<24>(ymd::math::fixed<24, int32_t>::from_bits(1024)).to_bits() == 843282089);  // corner
    static_assert(ymd::math::asin<24>(ymd::math::fixed<24, int32_t>::from_bits(1025)).to_bits() == 32799);  // corner
    static_assert(ymd::math::acos<24>(ymd::math::fixed<24, int32_t>::from_bits(1025)).to_bits() == 843282057);  // corner
    static_assert(ymd::math::asin<24>(ymd::math::fixed<24, int32_t>::from_bits(2047)).to_bits() == 65503);  // corner
    static_assert(ymd::math::acos<24>(ymd::math::fixed<24, int32_t>::from_bits(2047)).to_bits() == 843249353);  // corner
    static_assert(ymd::math::asin<24>(ymd::math::fixed<24, int32_t>::from_bits(2048)).to_bits() == 65535);  // corner
    static_assert(ymd::math::acos<24>(ymd::math::fixed<24, int32_t>::from_bits(2048)).to_bits() == 843249321);  // corner
    static_assert(ymd::math::asin<24>(ymd::math::fixed<24, int32_t>::from_bits(2049)).to_bits() == 65567);  // corner
    static_assert(ymd::math::acos<24>(ymd::math::fixed<24, int32_t>::from_bits(2049)).to_bits() == 843249289);  // corner
    static_assert(ymd::math::asin<24>(ymd::math::fixed<24, int32_t>::from_bits(4095)).to_bits() == 131040);  // corner
    static_assert(ymd::math::acos<24>(ymd::math::fixed<24, int32_t>::from_bits(4095)).to_bits() == 843183816);  // corner
    static_assert(ymd::math::asin<24>(ymd::math::fixed<24, int32_t>::from_bits(4096)).to_bits() == 131072);  // corner
    static_assert(ymd::math::acos<24>(ymd::math::fixed<24, int32_t>::from_bits(4096)).to_bits() == 843183784);  // corner
    static_assert(ymd::math::asin<24>(ymd::math::fixed<24, int32_t>::from_bits(4097)).to_bits() == 131104);  // corner
    static_assert(ymd::math::acos<24>(ymd::math::fixed<24, int32_t>::from_bits(4097)).to_bits() == 843183752);  // corner
    static_assert(ymd::math::asin<24>(ymd::math::fixed<24, int32_t>::from_bits(8191)).to_bits() == 262112);  // corner
    static_assert(ymd::math::acos<24>(ymd::math::fixed<24, int32_t>::from_bits(8191)).to_bits() == 843052744);  // corner
    static_assert(ymd::math::asin<24>(ymd::math::fixed<24, int32_t>::from_bits(8192)).to_bits() == 262144);  // corner
    static_assert(ymd::math::acos<24>(ymd::math::fixed<24, int32_t>::from_bits(8192)).to_bits() == 843052712);  // corner
    static_assert(ymd::math::asin<24>(ymd::math::fixed<24, int32_t>::from_bits(8193)).to_bits() == 262176);  // corner
    static_assert(ymd::math::acos<24>(ymd::math::fixed<24, int32_t>::from_bits(8193)).to_bits() == 843052680);  // corner
    static_assert(ymd::math::asin<24>(ymd::math::fixed<24, int32_t>::from_bits(16383)).to_bits() == 524256);  // corner
    static_assert(ymd::math::acos<24>(ymd::math::fixed<24, int32_t>::from_bits(16383)).to_bits() == 842790600);  // corner
    static_assert(ymd::math::asin<24>(ymd::math::fixed<24, int32_t>::from_bits(16384)).to_bits() == 524288);  // corner
    static_assert(ymd::math::acos<24>(ymd::math::fixed<24, int32_t>::from_bits(16384)).to_bits() == 842790568);  // corner
    static_assert(ymd::math::asin<24>(ymd::math::fixed<24, int32_t>::from_bits(16385)).to_bits() == 524320);  // corner
    static_assert(ymd::math::acos<24>(ymd::math::fixed<24, int32_t>::from_bits(16385)).to_bits() == 842790536);  // corner
    static_assert(ymd::math::asin<24>(ymd::math::fixed<24, int32_t>::from_bits(32767)).to_bits() == 1048544);  // corner
    static_assert(ymd::math::acos<24>(ymd::math::fixed<24, int32_t>::from_bits(32767)).to_bits() == 842266312);  // corner
    static_assert(ymd::math::asin<24>(ymd::math::fixed<24, int32_t>::from_bits(32768)).to_bits() == 1048576);  // corner
    static_assert(ymd::math::acos<24>(ymd::math::fixed<24, int32_t>::from_bits(32768)).to_bits() == 842266280);  // corner
    static_assert(ymd::math::asin<24>(ymd::math::fixed<24, int32_t>::from_bits(32769)).to_bits() == 1048608);  // corner
    static_assert(ymd::math::acos<24>(ymd::math::fixed<24, int32_t>::from_bits(32769)).to_bits() == 842266248);  // corner
    static_assert(ymd::math::asin<24>(ymd::math::fixed<24, int32_t>::from_bits(65535)).to_bits() == 2097125);  // corner
    static_assert(ymd::math::acos<24>(ymd::math::fixed<24, int32_t>::from_bits(65535)).to_bits() == 841217731);  // corner
    static_assert(ymd::math::asin<24>(ymd::math::fixed<24, int32_t>::from_bits(65536)).to_bits() == 2097157);  // corner
    static_assert(ymd::math::acos<24>(ymd::math::fixed<24, int32_t>::from_bits(65536)).to_bits() == 841217699);  // corner
    static_assert(ymd::math::asin<24>(ymd::math::fixed<24, int32_t>::from_bits(65537)).to_bits() == 2097189);  // corner
    static_assert(ymd::math::acos<24>(ymd::math::fixed<24, int32_t>::from_bits(65537)).to_bits() == 841217667);  // corner
    static_assert(ymd::math::asin<24>(ymd::math::fixed<24, int32_t>::from_bits(131071)).to_bits() == 4194314);  // corner
    static_assert(ymd::math::acos<24>(ymd::math::fixed<24, int32_t>::from_bits(131071)).to_bits() == 839120542);  // corner
    static_assert(ymd::math::asin<24>(ymd::math::fixed<24, int32_t>::from_bits(131072)).to_bits() == 4194346);  // corner
    static_assert(ymd::math::acos<24>(ymd::math::fixed<24, int32_t>::from_bits(131072)).to_bits() == 839120510);  // corner
    static_assert(ymd::math::asin<24>(ymd::math::fixed<24, int32_t>::from_bits(131073)).to_bits() == 4194378);  // corner
    static_assert(ymd::math::acos<24>(ymd::math::fixed<24, int32_t>::from_bits(131073)).to_bits() == 839120478);  // corner
    static_assert(ymd::math::asin<24>(ymd::math::fixed<24, int32_t>::from_bits(262143)).to_bits() == 8388917);  // corner
    static_assert(ymd::math::acos<24>(ymd::math::fixed<24, int32_t>::from_bits(262143)).to_bits() == 834925939);  // corner
    static_assert(ymd::math::asin<24>(ymd::math::fixed<24, int32_t>::from_bits(262144)).to_bits() == 8388949);  // corner
    static_assert(ymd::math::acos<24>(ymd::math::fixed<24, int32_t>::from_bits(262144)).to_bits() == 834925907);  // corner
    static_assert(ymd::math::asin<24>(ymd::math::fixed<24, int32_t>::from_bits(262145)).to_bits() == 8388981);  // corner
    static_assert(ymd::math::acos<24>(ymd::math::fixed<24, int32_t>::from_bits(262145)).to_bits() == 834925875);  // corner
    static_assert(ymd::math::asin<24>(ymd::math::fixed<24, int32_t>::from_bits(524287)).to_bits() == 16779915);  // corner
    static_assert(ymd::math::acos<24>(ymd::math::fixed<24, int32_t>::from_bits(524287)).to_bits() == 826534941);  // corner
    static_assert(ymd::math::asin<24>(ymd::math::fixed<24, int32_t>::from_bits(524288)).to_bits() == 16779947);  // corner
    static_assert(ymd::math::acos<24>(ymd::math::fixed<24, int32_t>::from_bits(524288)).to_bits() == 826534909);  // corner
    static_assert(ymd::math::asin<24>(ymd::math::fixed<24, int32_t>::from_bits(524289)).to_bits() == 16779979);  // corner
    static_assert(ymd::math::acos<24>(ymd::math::fixed<24, int32_t>::from_bits(524289)).to_bits() == 826534877);  // corner
    static_assert(ymd::math::asin<24>(ymd::math::fixed<24, int32_t>::from_bits(1048575)).to_bits() == 33576283);  // corner
    static_assert(ymd::math::acos<24>(ymd::math::fixed<24, int32_t>::from_bits(1048575)).to_bits() == 809738573);  // corner
    static_assert(ymd::math::asin<24>(ymd::math::fixed<24, int32_t>::from_bits(1048576)).to_bits() == 33576316);  // corner
    static_assert(ymd::math::acos<24>(ymd::math::fixed<24, int32_t>::from_bits(1048576)).to_bits() == 809738540);  // corner
    static_assert(ymd::math::asin<24>(ymd::math::fixed<24, int32_t>::from_bits(1048577)).to_bits() == 33576348);  // corner
    static_assert(ymd::math::acos<24>(ymd::math::fixed<24, int32_t>::from_bits(1048577)).to_bits() == 809738508);  // corner
    static_assert(ymd::math::asin<24>(ymd::math::fixed<24, int32_t>::from_bits(2097151)).to_bits() == 67284835);  // corner
    static_assert(ymd::math::acos<24>(ymd::math::fixed<24, int32_t>::from_bits(2097151)).to_bits() == 776030021);  // corner
    static_assert(ymd::math::asin<24>(ymd::math::fixed<24, int32_t>::from_bits(2097152)).to_bits() == 67284867);  // corner
    static_assert(ymd::math::acos<24>(ymd::math::fixed<24, int32_t>::from_bits(2097152)).to_bits() == 776029989);  // corner
    static_assert(ymd::math::asin<24>(ymd::math::fixed<24, int32_t>::from_bits(2097153)).to_bits() == 67284899);  // corner
    static_assert(ymd::math::acos<24>(ymd::math::fixed<24, int32_t>::from_bits(2097153)).to_bits() == 776029957);  // corner
    static_assert(ymd::math::asin<24>(ymd::math::fixed<24, int32_t>::from_bits(4194303)).to_bits() == 135656646);  // corner
    static_assert(ymd::math::acos<24>(ymd::math::fixed<24, int32_t>::from_bits(4194303)).to_bits() == 707658210);  // corner
    static_assert(ymd::math::asin<24>(ymd::math::fixed<24, int32_t>::from_bits(4194304)).to_bits() == 135656678);  // corner
    static_assert(ymd::math::acos<24>(ymd::math::fixed<24, int32_t>::from_bits(4194304)).to_bits() == 707658178);  // corner
    static_assert(ymd::math::asin<24>(ymd::math::fixed<24, int32_t>::from_bits(4194305)).to_bits() == 135656711);  // corner
    static_assert(ymd::math::acos<24>(ymd::math::fixed<24, int32_t>::from_bits(4194305)).to_bits() == 707658145);  // corner
    static_assert(ymd::math::asin<24>(ymd::math::fixed<24, int32_t>::from_bits(8388607)).to_bits() == 281104915);  // corner
    static_assert(ymd::math::acos<24>(ymd::math::fixed<24, int32_t>::from_bits(8388607)).to_bits() == 562209941);  // corner
    static_assert(ymd::math::asin<24>(ymd::math::fixed<24, int32_t>::from_bits(8388608)).to_bits() == 281104952);  // corner
    static_assert(ymd::math::acos<24>(ymd::math::fixed<24, int32_t>::from_bits(8388608)).to_bits() == 562209904);  // corner
    static_assert(ymd::math::asin<24>(ymd::math::fixed<24, int32_t>::from_bits(8388609)).to_bits() == 281104990);  // corner
    static_assert(ymd::math::acos<24>(ymd::math::fixed<24, int32_t>::from_bits(8388609)).to_bits() == 562209866);  // corner
    static_assert(ymd::math::asin<24>(ymd::math::fixed<24, int32_t>::from_bits(16711680)).to_bits() == 795846264);  // corner
    static_assert(ymd::math::acos<24>(ymd::math::fixed<24, int32_t>::from_bits(16711680)).to_bits() == 47468592);  // corner
    static_assert(ymd::math::asin<24>(ymd::math::fixed<24, int32_t>::from_bits(16773120)).to_bits() == 831451332);  // corner
    static_assert(ymd::math::acos<24>(ymd::math::fixed<24, int32_t>::from_bits(16773120)).to_bits() == 11863524);  // corner
    static_assert(ymd::math::asin<24>(ymd::math::fixed<24, int32_t>::from_bits(16777200)).to_bits() == 842573402);  // corner
    static_assert(ymd::math::acos<24>(ymd::math::fixed<24, int32_t>::from_bits(16777200)).to_bits() == 741454);  // corner
    static_assert(ymd::math::asin<24>(ymd::math::fixed<24, int32_t>::from_bits(16777213)).to_bits() == 842993798);  // corner
    static_assert(ymd::math::acos<24>(ymd::math::fixed<24, int32_t>::from_bits(16777213)).to_bits() == 321058);  // corner
    static_assert(ymd::math::asin<24>(ymd::math::fixed<24, int32_t>::from_bits(16777214)).to_bits() == 843052714);  // corner
    static_assert(ymd::math::acos<24>(ymd::math::fixed<24, int32_t>::from_bits(16777214)).to_bits() == 262142);  // corner
    static_assert(ymd::math::asin<24>(ymd::math::fixed<24, int32_t>::from_bits(16777215)).to_bits() == 843129494);  // corner
    static_assert(ymd::math::acos<24>(ymd::math::fixed<24, int32_t>::from_bits(16777215)).to_bits() == 185362);  // corner

// ============ asin/acos<30> ============
    static_assert(ymd::math::asin<30>(ymd::math::fixed<30, int32_t>::from_bits(-1073741823)).to_bits() == -843291687);  // corner
    static_assert(ymd::math::acos<30>(ymd::math::fixed<30, int32_t>::from_bits(-1073741823)).to_bits() == 1686606543);  // corner
    static_assert(ymd::math::asin<30>(ymd::math::fixed<30, int32_t>::from_bits(-1073741822)).to_bits() == -843282091);  // corner
    static_assert(ymd::math::acos<30>(ymd::math::fixed<30, int32_t>::from_bits(-1073741822)).to_bits() == 1686596947);  // corner
    static_assert(ymd::math::asin<30>(ymd::math::fixed<30, int32_t>::from_bits(-1073741821)).to_bits() == -843274725);  // corner
    static_assert(ymd::math::acos<30>(ymd::math::fixed<30, int32_t>::from_bits(-1073741821)).to_bits() == 1686589581);  // corner
    static_assert(ymd::math::asin<30>(ymd::math::fixed<30, int32_t>::from_bits(-1073740800)).to_bits() == -842573403);  // corner
    static_assert(ymd::math::acos<30>(ymd::math::fixed<30, int32_t>::from_bits(-1073740800)).to_bits() == 1685888259);  // corner
    static_assert(ymd::math::asin<30>(ymd::math::fixed<30, int32_t>::from_bits(-1073479680)).to_bits() == -831451333);  // corner
    static_assert(ymd::math::acos<30>(ymd::math::fixed<30, int32_t>::from_bits(-1073479680)).to_bits() == 1674766189);  // corner
    static_assert(ymd::math::asin<30>(ymd::math::fixed<30, int32_t>::from_bits(-1069547520)).to_bits() == -795846265);  // corner
    static_assert(ymd::math::acos<30>(ymd::math::fixed<30, int32_t>::from_bits(-1069547520)).to_bits() == 1639161121);  // corner
    static_assert(ymd::math::asin<30>(ymd::math::fixed<30, int32_t>::from_bits(-536870913)).to_bits() == -281104955);  // corner
    static_assert(ymd::math::acos<30>(ymd::math::fixed<30, int32_t>::from_bits(-536870913)).to_bits() == 1124419811);  // corner
    static_assert(ymd::math::asin<30>(ymd::math::fixed<30, int32_t>::from_bits(-536870912)).to_bits() == -281104953);  // corner
    static_assert(ymd::math::acos<30>(ymd::math::fixed<30, int32_t>::from_bits(-536870912)).to_bits() == 1124419809);  // corner
    static_assert(ymd::math::asin<30>(ymd::math::fixed<30, int32_t>::from_bits(-536870911)).to_bits() == -281104952);  // corner
    static_assert(ymd::math::acos<30>(ymd::math::fixed<30, int32_t>::from_bits(-536870911)).to_bits() == 1124419808);  // corner
    static_assert(ymd::math::asin<30>(ymd::math::fixed<30, int32_t>::from_bits(-268435457)).to_bits() == -135656680);  // corner
    static_assert(ymd::math::acos<30>(ymd::math::fixed<30, int32_t>::from_bits(-268435457)).to_bits() == 978971536);  // corner
    static_assert(ymd::math::asin<30>(ymd::math::fixed<30, int32_t>::from_bits(-268435456)).to_bits() == -135656679);  // corner
    static_assert(ymd::math::acos<30>(ymd::math::fixed<30, int32_t>::from_bits(-268435456)).to_bits() == 978971535);  // corner
    static_assert(ymd::math::asin<30>(ymd::math::fixed<30, int32_t>::from_bits(-268435455)).to_bits() == -135656679);  // corner
    static_assert(ymd::math::acos<30>(ymd::math::fixed<30, int32_t>::from_bits(-268435455)).to_bits() == 978971535);  // corner
    static_assert(ymd::math::asin<30>(ymd::math::fixed<30, int32_t>::from_bits(-134217729)).to_bits() == -67284868);  // corner
    static_assert(ymd::math::acos<30>(ymd::math::fixed<30, int32_t>::from_bits(-134217729)).to_bits() == 910599724);  // corner
    static_assert(ymd::math::asin<30>(ymd::math::fixed<30, int32_t>::from_bits(-134217728)).to_bits() == -67284868);  // corner
    static_assert(ymd::math::acos<30>(ymd::math::fixed<30, int32_t>::from_bits(-134217728)).to_bits() == 910599724);  // corner
    static_assert(ymd::math::asin<30>(ymd::math::fixed<30, int32_t>::from_bits(-134217727)).to_bits() == -67284867);  // corner
    static_assert(ymd::math::acos<30>(ymd::math::fixed<30, int32_t>::from_bits(-134217727)).to_bits() == 910599723);  // corner
    static_assert(ymd::math::asin<30>(ymd::math::fixed<30, int32_t>::from_bits(-67108865)).to_bits() == -33576317);  // corner
    static_assert(ymd::math::acos<30>(ymd::math::fixed<30, int32_t>::from_bits(-67108865)).to_bits() == 876891173);  // corner
    static_assert(ymd::math::asin<30>(ymd::math::fixed<30, int32_t>::from_bits(-67108864)).to_bits() == -33576317);  // corner
    static_assert(ymd::math::acos<30>(ymd::math::fixed<30, int32_t>::from_bits(-67108864)).to_bits() == 876891173);  // corner
    static_assert(ymd::math::asin<30>(ymd::math::fixed<30, int32_t>::from_bits(-67108863)).to_bits() == -33576316);  // corner
    static_assert(ymd::math::acos<30>(ymd::math::fixed<30, int32_t>::from_bits(-67108863)).to_bits() == 876891172);  // corner
    static_assert(ymd::math::asin<30>(ymd::math::fixed<30, int32_t>::from_bits(-33554433)).to_bits() == -16779949);  // corner
    static_assert(ymd::math::acos<30>(ymd::math::fixed<30, int32_t>::from_bits(-33554433)).to_bits() == 860094805);  // corner
    static_assert(ymd::math::asin<30>(ymd::math::fixed<30, int32_t>::from_bits(-33554432)).to_bits() == -16779948);  // corner
    static_assert(ymd::math::acos<30>(ymd::math::fixed<30, int32_t>::from_bits(-33554432)).to_bits() == 860094804);  // corner
    static_assert(ymd::math::asin<30>(ymd::math::fixed<30, int32_t>::from_bits(-33554431)).to_bits() == -16779948);  // corner
    static_assert(ymd::math::acos<30>(ymd::math::fixed<30, int32_t>::from_bits(-33554431)).to_bits() == 860094804);  // corner
    static_assert(ymd::math::asin<30>(ymd::math::fixed<30, int32_t>::from_bits(-16777217)).to_bits() == -8388950);  // corner
    static_assert(ymd::math::acos<30>(ymd::math::fixed<30, int32_t>::from_bits(-16777217)).to_bits() == 851703806);  // corner
    static_assert(ymd::math::asin<30>(ymd::math::fixed<30, int32_t>::from_bits(-16777216)).to_bits() == -8388950);  // corner
    static_assert(ymd::math::acos<30>(ymd::math::fixed<30, int32_t>::from_bits(-16777216)).to_bits() == 851703806);  // corner
    static_assert(ymd::math::asin<30>(ymd::math::fixed<30, int32_t>::from_bits(-16777215)).to_bits() == -8388949);  // corner
    static_assert(ymd::math::acos<30>(ymd::math::fixed<30, int32_t>::from_bits(-16777215)).to_bits() == 851703805);  // corner
    static_assert(ymd::math::asin<30>(ymd::math::fixed<30, int32_t>::from_bits(-8388609)).to_bits() == -4194348);  // corner
    static_assert(ymd::math::acos<30>(ymd::math::fixed<30, int32_t>::from_bits(-8388609)).to_bits() == 847509204);  // corner
    static_assert(ymd::math::asin<30>(ymd::math::fixed<30, int32_t>::from_bits(-8388608)).to_bits() == -4194347);  // corner
    static_assert(ymd::math::acos<30>(ymd::math::fixed<30, int32_t>::from_bits(-8388608)).to_bits() == 847509203);  // corner
    static_assert(ymd::math::asin<30>(ymd::math::fixed<30, int32_t>::from_bits(-8388607)).to_bits() == -4194347);  // corner
    static_assert(ymd::math::acos<30>(ymd::math::fixed<30, int32_t>::from_bits(-8388607)).to_bits() == 847509203);  // corner
    static_assert(ymd::math::asin<30>(ymd::math::fixed<30, int32_t>::from_bits(-4194305)).to_bits() == -2097158);  // corner
    static_assert(ymd::math::acos<30>(ymd::math::fixed<30, int32_t>::from_bits(-4194305)).to_bits() == 845412014);  // corner
    static_assert(ymd::math::asin<30>(ymd::math::fixed<30, int32_t>::from_bits(-4194304)).to_bits() == -2097158);  // corner
    static_assert(ymd::math::acos<30>(ymd::math::fixed<30, int32_t>::from_bits(-4194304)).to_bits() == 845412014);  // corner
    static_assert(ymd::math::asin<30>(ymd::math::fixed<30, int32_t>::from_bits(-4194303)).to_bits() == -2097157);  // corner
    static_assert(ymd::math::acos<30>(ymd::math::fixed<30, int32_t>::from_bits(-4194303)).to_bits() == 845412013);  // corner
    static_assert(ymd::math::asin<30>(ymd::math::fixed<30, int32_t>::from_bits(-2097153)).to_bits() == -1048578);  // corner
    static_assert(ymd::math::acos<30>(ymd::math::fixed<30, int32_t>::from_bits(-2097153)).to_bits() == 844363434);  // corner
    static_assert(ymd::math::asin<30>(ymd::math::fixed<30, int32_t>::from_bits(-2097152)).to_bits() == -1048577);  // corner
    static_assert(ymd::math::acos<30>(ymd::math::fixed<30, int32_t>::from_bits(-2097152)).to_bits() == 844363433);  // corner
    static_assert(ymd::math::asin<30>(ymd::math::fixed<30, int32_t>::from_bits(-2097151)).to_bits() == -1048577);  // corner
    static_assert(ymd::math::acos<30>(ymd::math::fixed<30, int32_t>::from_bits(-2097151)).to_bits() == 844363433);  // corner
    static_assert(ymd::math::asin<30>(ymd::math::fixed<30, int32_t>::from_bits(-1048577)).to_bits() == -524289);  // corner
    static_assert(ymd::math::acos<30>(ymd::math::fixed<30, int32_t>::from_bits(-1048577)).to_bits() == 843839145);  // corner
    static_assert(ymd::math::asin<30>(ymd::math::fixed<30, int32_t>::from_bits(-1048576)).to_bits() == -524289);  // corner
    static_assert(ymd::math::acos<30>(ymd::math::fixed<30, int32_t>::from_bits(-1048576)).to_bits() == 843839145);  // corner
    static_assert(ymd::math::asin<30>(ymd::math::fixed<30, int32_t>::from_bits(-1048575)).to_bits() == -524288);  // corner
    static_assert(ymd::math::acos<30>(ymd::math::fixed<30, int32_t>::from_bits(-1048575)).to_bits() == 843839144);  // corner
    static_assert(ymd::math::asin<30>(ymd::math::fixed<30, int32_t>::from_bits(-524289)).to_bits() == -262145);  // corner
    static_assert(ymd::math::acos<30>(ymd::math::fixed<30, int32_t>::from_bits(-524289)).to_bits() == 843577001);  // corner
    static_assert(ymd::math::asin<30>(ymd::math::fixed<30, int32_t>::from_bits(-524288)).to_bits() == -262145);  // corner
    static_assert(ymd::math::acos<30>(ymd::math::fixed<30, int32_t>::from_bits(-524288)).to_bits() == 843577001);  // corner
    static_assert(ymd::math::asin<30>(ymd::math::fixed<30, int32_t>::from_bits(-524287)).to_bits() == -262144);  // corner
    static_assert(ymd::math::acos<30>(ymd::math::fixed<30, int32_t>::from_bits(-524287)).to_bits() == 843577000);  // corner
    static_assert(ymd::math::asin<30>(ymd::math::fixed<30, int32_t>::from_bits(-262145)).to_bits() == -131073);  // corner
    static_assert(ymd::math::acos<30>(ymd::math::fixed<30, int32_t>::from_bits(-262145)).to_bits() == 843445929);  // corner
    static_assert(ymd::math::asin<30>(ymd::math::fixed<30, int32_t>::from_bits(-262144)).to_bits() == -131073);  // corner
    static_assert(ymd::math::acos<30>(ymd::math::fixed<30, int32_t>::from_bits(-262144)).to_bits() == 843445929);  // corner
    static_assert(ymd::math::asin<30>(ymd::math::fixed<30, int32_t>::from_bits(-262143)).to_bits() == -131072);  // corner
    static_assert(ymd::math::acos<30>(ymd::math::fixed<30, int32_t>::from_bits(-262143)).to_bits() == 843445928);  // corner
    static_assert(ymd::math::asin<30>(ymd::math::fixed<30, int32_t>::from_bits(-131073)).to_bits() == -65537);  // corner
    static_assert(ymd::math::acos<30>(ymd::math::fixed<30, int32_t>::from_bits(-131073)).to_bits() == 843380393);  // corner
    static_assert(ymd::math::asin<30>(ymd::math::fixed<30, int32_t>::from_bits(-131072)).to_bits() == -65536);  // corner
    static_assert(ymd::math::acos<30>(ymd::math::fixed<30, int32_t>::from_bits(-131072)).to_bits() == 843380392);  // corner
    static_assert(ymd::math::asin<30>(ymd::math::fixed<30, int32_t>::from_bits(-131071)).to_bits() == -65536);  // corner
    static_assert(ymd::math::acos<30>(ymd::math::fixed<30, int32_t>::from_bits(-131071)).to_bits() == 843380392);  // corner
    static_assert(ymd::math::asin<30>(ymd::math::fixed<30, int32_t>::from_bits(-65537)).to_bits() == -32769);  // corner
    static_assert(ymd::math::acos<30>(ymd::math::fixed<30, int32_t>::from_bits(-65537)).to_bits() == 843347625);  // corner
    static_assert(ymd::math::asin<30>(ymd::math::fixed<30, int32_t>::from_bits(-65536)).to_bits() == -32768);  // corner
    static_assert(ymd::math::acos<30>(ymd::math::fixed<30, int32_t>::from_bits(-65536)).to_bits() == 843347624);  // corner
    static_assert(ymd::math::asin<30>(ymd::math::fixed<30, int32_t>::from_bits(-65535)).to_bits() == -32768);  // corner
    static_assert(ymd::math::acos<30>(ymd::math::fixed<30, int32_t>::from_bits(-65535)).to_bits() == 843347624);  // corner
    static_assert(ymd::math::asin<30>(ymd::math::fixed<30, int32_t>::from_bits(-32769)).to_bits() == -16385);  // corner
    static_assert(ymd::math::acos<30>(ymd::math::fixed<30, int32_t>::from_bits(-32769)).to_bits() == 843331241);  // corner
    static_assert(ymd::math::asin<30>(ymd::math::fixed<30, int32_t>::from_bits(-32768)).to_bits() == -16384);  // corner
    static_assert(ymd::math::acos<30>(ymd::math::fixed<30, int32_t>::from_bits(-32768)).to_bits() == 843331240);  // corner
    static_assert(ymd::math::asin<30>(ymd::math::fixed<30, int32_t>::from_bits(-32767)).to_bits() == -16384);  // corner
    static_assert(ymd::math::acos<30>(ymd::math::fixed<30, int32_t>::from_bits(-32767)).to_bits() == 843331240);  // corner
    static_assert(ymd::math::asin<30>(ymd::math::fixed<30, int32_t>::from_bits(-16385)).to_bits() == -8193);  // corner
    static_assert(ymd::math::acos<30>(ymd::math::fixed<30, int32_t>::from_bits(-16385)).to_bits() == 843323049);  // corner
    static_assert(ymd::math::asin<30>(ymd::math::fixed<30, int32_t>::from_bits(-16384)).to_bits() == -8192);  // corner
    static_assert(ymd::math::acos<30>(ymd::math::fixed<30, int32_t>::from_bits(-16384)).to_bits() == 843323048);  // corner
    static_assert(ymd::math::asin<30>(ymd::math::fixed<30, int32_t>::from_bits(-16383)).to_bits() == -8192);  // corner
    static_assert(ymd::math::acos<30>(ymd::math::fixed<30, int32_t>::from_bits(-16383)).to_bits() == 843323048);  // corner
    static_assert(ymd::math::asin<30>(ymd::math::fixed<30, int32_t>::from_bits(-8193)).to_bits() == -4097);  // corner
    static_assert(ymd::math::acos<30>(ymd::math::fixed<30, int32_t>::from_bits(-8193)).to_bits() == 843318953);  // corner
    static_assert(ymd::math::asin<30>(ymd::math::fixed<30, int32_t>::from_bits(-8192)).to_bits() == -4096);  // corner
    static_assert(ymd::math::acos<30>(ymd::math::fixed<30, int32_t>::from_bits(-8192)).to_bits() == 843318952);  // corner
    static_assert(ymd::math::asin<30>(ymd::math::fixed<30, int32_t>::from_bits(-8191)).to_bits() == -4096);  // corner
    static_assert(ymd::math::acos<30>(ymd::math::fixed<30, int32_t>::from_bits(-8191)).to_bits() == 843318952);  // corner
    static_assert(ymd::math::asin<30>(ymd::math::fixed<30, int32_t>::from_bits(-4097)).to_bits() == -2049);  // corner
    static_assert(ymd::math::acos<30>(ymd::math::fixed<30, int32_t>::from_bits(-4097)).to_bits() == 843316905);  // corner
    static_assert(ymd::math::asin<30>(ymd::math::fixed<30, int32_t>::from_bits(-4096)).to_bits() == -2048);  // corner
    static_assert(ymd::math::acos<30>(ymd::math::fixed<30, int32_t>::from_bits(-4096)).to_bits() == 843316904);  // corner
    static_assert(ymd::math::asin<30>(ymd::math::fixed<30, int32_t>::from_bits(-4095)).to_bits() == -2048);  // corner
    static_assert(ymd::math::acos<30>(ymd::math::fixed<30, int32_t>::from_bits(-4095)).to_bits() == 843316904);  // corner
    static_assert(ymd::math::asin<30>(ymd::math::fixed<30, int32_t>::from_bits(-2049)).to_bits() == -1025);  // corner
    static_assert(ymd::math::acos<30>(ymd::math::fixed<30, int32_t>::from_bits(-2049)).to_bits() == 843315881);  // corner
    static_assert(ymd::math::asin<30>(ymd::math::fixed<30, int32_t>::from_bits(-2048)).to_bits() == -1024);  // corner
    static_assert(ymd::math::acos<30>(ymd::math::fixed<30, int32_t>::from_bits(-2048)).to_bits() == 843315880);  // corner
    static_assert(ymd::math::asin<30>(ymd::math::fixed<30, int32_t>::from_bits(-2047)).to_bits() == -1024);  // corner
    static_assert(ymd::math::acos<30>(ymd::math::fixed<30, int32_t>::from_bits(-2047)).to_bits() == 843315880);  // corner
    static_assert(ymd::math::asin<30>(ymd::math::fixed<30, int32_t>::from_bits(-1025)).to_bits() == -513);  // corner
    static_assert(ymd::math::acos<30>(ymd::math::fixed<30, int32_t>::from_bits(-1025)).to_bits() == 843315369);  // corner
    static_assert(ymd::math::asin<30>(ymd::math::fixed<30, int32_t>::from_bits(-1024)).to_bits() == -512);  // corner
    static_assert(ymd::math::acos<30>(ymd::math::fixed<30, int32_t>::from_bits(-1024)).to_bits() == 843315368);  // corner
    static_assert(ymd::math::asin<30>(ymd::math::fixed<30, int32_t>::from_bits(-1023)).to_bits() == -512);  // corner
    static_assert(ymd::math::acos<30>(ymd::math::fixed<30, int32_t>::from_bits(-1023)).to_bits() == 843315368);  // corner
    static_assert(ymd::math::asin<30>(ymd::math::fixed<30, int32_t>::from_bits(-513)).to_bits() == -257);  // corner
    static_assert(ymd::math::acos<30>(ymd::math::fixed<30, int32_t>::from_bits(-513)).to_bits() == 843315113);  // corner
    static_assert(ymd::math::asin<30>(ymd::math::fixed<30, int32_t>::from_bits(-512)).to_bits() == -256);  // corner
    static_assert(ymd::math::acos<30>(ymd::math::fixed<30, int32_t>::from_bits(-512)).to_bits() == 843315112);  // corner
    static_assert(ymd::math::asin<30>(ymd::math::fixed<30, int32_t>::from_bits(-511)).to_bits() == -256);  // corner
    static_assert(ymd::math::acos<30>(ymd::math::fixed<30, int32_t>::from_bits(-511)).to_bits() == 843315112);  // corner
    static_assert(ymd::math::asin<30>(ymd::math::fixed<30, int32_t>::from_bits(-257)).to_bits() == -129);  // corner
    static_assert(ymd::math::acos<30>(ymd::math::fixed<30, int32_t>::from_bits(-257)).to_bits() == 843314985);  // corner
    static_assert(ymd::math::asin<30>(ymd::math::fixed<30, int32_t>::from_bits(-256)).to_bits() == -128);  // corner
    static_assert(ymd::math::acos<30>(ymd::math::fixed<30, int32_t>::from_bits(-256)).to_bits() == 843314984);  // corner
    static_assert(ymd::math::asin<30>(ymd::math::fixed<30, int32_t>::from_bits(-255)).to_bits() == -128);  // corner
    static_assert(ymd::math::acos<30>(ymd::math::fixed<30, int32_t>::from_bits(-255)).to_bits() == 843314984);  // corner
    static_assert(ymd::math::asin<30>(ymd::math::fixed<30, int32_t>::from_bits(-129)).to_bits() == -65);  // corner
    static_assert(ymd::math::acos<30>(ymd::math::fixed<30, int32_t>::from_bits(-129)).to_bits() == 843314921);  // corner
    static_assert(ymd::math::asin<30>(ymd::math::fixed<30, int32_t>::from_bits(-128)).to_bits() == -64);  // corner
    static_assert(ymd::math::acos<30>(ymd::math::fixed<30, int32_t>::from_bits(-128)).to_bits() == 843314920);  // corner
    static_assert(ymd::math::asin<30>(ymd::math::fixed<30, int32_t>::from_bits(-127)).to_bits() == -64);  // corner
    static_assert(ymd::math::acos<30>(ymd::math::fixed<30, int32_t>::from_bits(-127)).to_bits() == 843314920);  // corner
    static_assert(ymd::math::asin<30>(ymd::math::fixed<30, int32_t>::from_bits(-65)).to_bits() == -33);  // corner
    static_assert(ymd::math::acos<30>(ymd::math::fixed<30, int32_t>::from_bits(-65)).to_bits() == 843314889);  // corner
    static_assert(ymd::math::asin<30>(ymd::math::fixed<30, int32_t>::from_bits(-64)).to_bits() == -32);  // corner
    static_assert(ymd::math::acos<30>(ymd::math::fixed<30, int32_t>::from_bits(-64)).to_bits() == 843314888);  // corner
    static_assert(ymd::math::asin<30>(ymd::math::fixed<30, int32_t>::from_bits(-63)).to_bits() == -32);  // corner
    static_assert(ymd::math::acos<30>(ymd::math::fixed<30, int32_t>::from_bits(-63)).to_bits() == 843314888);  // corner
    static_assert(ymd::math::asin<30>(ymd::math::fixed<30, int32_t>::from_bits(-33)).to_bits() == -17);  // corner
    static_assert(ymd::math::acos<30>(ymd::math::fixed<30, int32_t>::from_bits(-33)).to_bits() == 843314873);  // corner
    static_assert(ymd::math::asin<30>(ymd::math::fixed<30, int32_t>::from_bits(-32)).to_bits() == -16);  // corner
    static_assert(ymd::math::acos<30>(ymd::math::fixed<30, int32_t>::from_bits(-32)).to_bits() == 843314872);  // corner
    static_assert(ymd::math::asin<30>(ymd::math::fixed<30, int32_t>::from_bits(-31)).to_bits() == -16);  // corner
    static_assert(ymd::math::acos<30>(ymd::math::fixed<30, int32_t>::from_bits(-31)).to_bits() == 843314872);  // corner
    static_assert(ymd::math::asin<30>(ymd::math::fixed<30, int32_t>::from_bits(-17)).to_bits() == -9);  // corner
    static_assert(ymd::math::acos<30>(ymd::math::fixed<30, int32_t>::from_bits(-17)).to_bits() == 843314865);  // corner
    static_assert(ymd::math::asin<30>(ymd::math::fixed<30, int32_t>::from_bits(-16)).to_bits() == -8);  // corner
    static_assert(ymd::math::acos<30>(ymd::math::fixed<30, int32_t>::from_bits(-16)).to_bits() == 843314864);  // corner
    static_assert(ymd::math::asin<30>(ymd::math::fixed<30, int32_t>::from_bits(-15)).to_bits() == -8);  // corner
    static_assert(ymd::math::acos<30>(ymd::math::fixed<30, int32_t>::from_bits(-15)).to_bits() == 843314864);  // corner
    static_assert(ymd::math::asin<30>(ymd::math::fixed<30, int32_t>::from_bits(-9)).to_bits() == -5);  // corner
    static_assert(ymd::math::acos<30>(ymd::math::fixed<30, int32_t>::from_bits(-9)).to_bits() == 843314861);  // corner
    static_assert(ymd::math::asin<30>(ymd::math::fixed<30, int32_t>::from_bits(-8)).to_bits() == -4);  // corner
    static_assert(ymd::math::acos<30>(ymd::math::fixed<30, int32_t>::from_bits(-8)).to_bits() == 843314860);  // corner
    static_assert(ymd::math::asin<30>(ymd::math::fixed<30, int32_t>::from_bits(-7)).to_bits() == -4);  // corner
    static_assert(ymd::math::acos<30>(ymd::math::fixed<30, int32_t>::from_bits(-7)).to_bits() == 843314860);  // corner
    static_assert(ymd::math::asin<30>(ymd::math::fixed<30, int32_t>::from_bits(-5)).to_bits() == -3);  // corner
    static_assert(ymd::math::acos<30>(ymd::math::fixed<30, int32_t>::from_bits(-5)).to_bits() == 843314859);  // corner
    static_assert(ymd::math::asin<30>(ymd::math::fixed<30, int32_t>::from_bits(-4)).to_bits() == -2);  // corner
    static_assert(ymd::math::acos<30>(ymd::math::fixed<30, int32_t>::from_bits(-4)).to_bits() == 843314858);  // corner
    static_assert(ymd::math::asin<30>(ymd::math::fixed<30, int32_t>::from_bits(-3)).to_bits() == -2);  // corner
    static_assert(ymd::math::acos<30>(ymd::math::fixed<30, int32_t>::from_bits(-3)).to_bits() == 843314858);  // corner
    static_assert(ymd::math::asin<30>(ymd::math::fixed<30, int32_t>::from_bits(-2)).to_bits() == -1);  // corner
    static_assert(ymd::math::acos<30>(ymd::math::fixed<30, int32_t>::from_bits(-2)).to_bits() == 843314857);  // corner
    static_assert(ymd::math::asin<30>(ymd::math::fixed<30, int32_t>::from_bits(-1)).to_bits() == -1);  // corner
    static_assert(ymd::math::acos<30>(ymd::math::fixed<30, int32_t>::from_bits(-1)).to_bits() == 843314857);  // corner
    static_assert(ymd::math::asin<30>(ymd::math::fixed<30, int32_t>::from_bits(0)).to_bits() == 0);  // corner
    static_assert(ymd::math::acos<30>(ymd::math::fixed<30, int32_t>::from_bits(0)).to_bits() == 843314856);  // corner
    static_assert(ymd::math::asin<30>(ymd::math::fixed<30, int32_t>::from_bits(1)).to_bits() == 0);  // corner
    static_assert(ymd::math::acos<30>(ymd::math::fixed<30, int32_t>::from_bits(1)).to_bits() == 843314856);  // corner
    static_assert(ymd::math::asin<30>(ymd::math::fixed<30, int32_t>::from_bits(2)).to_bits() == 0);  // corner
    static_assert(ymd::math::acos<30>(ymd::math::fixed<30, int32_t>::from_bits(2)).to_bits() == 843314856);  // corner
    static_assert(ymd::math::asin<30>(ymd::math::fixed<30, int32_t>::from_bits(3)).to_bits() == 1);  // corner
    static_assert(ymd::math::acos<30>(ymd::math::fixed<30, int32_t>::from_bits(3)).to_bits() == 843314855);  // corner
    static_assert(ymd::math::asin<30>(ymd::math::fixed<30, int32_t>::from_bits(4)).to_bits() == 1);  // corner
    static_assert(ymd::math::acos<30>(ymd::math::fixed<30, int32_t>::from_bits(4)).to_bits() == 843314855);  // corner
    static_assert(ymd::math::asin<30>(ymd::math::fixed<30, int32_t>::from_bits(5)).to_bits() == 2);  // corner
    static_assert(ymd::math::acos<30>(ymd::math::fixed<30, int32_t>::from_bits(5)).to_bits() == 843314854);  // corner
    static_assert(ymd::math::asin<30>(ymd::math::fixed<30, int32_t>::from_bits(7)).to_bits() == 3);  // corner
    static_assert(ymd::math::acos<30>(ymd::math::fixed<30, int32_t>::from_bits(7)).to_bits() == 843314853);  // corner
    static_assert(ymd::math::asin<30>(ymd::math::fixed<30, int32_t>::from_bits(8)).to_bits() == 3);  // corner
    static_assert(ymd::math::acos<30>(ymd::math::fixed<30, int32_t>::from_bits(8)).to_bits() == 843314853);  // corner
    static_assert(ymd::math::asin<30>(ymd::math::fixed<30, int32_t>::from_bits(9)).to_bits() == 4);  // corner
    static_assert(ymd::math::acos<30>(ymd::math::fixed<30, int32_t>::from_bits(9)).to_bits() == 843314852);  // corner
    static_assert(ymd::math::asin<30>(ymd::math::fixed<30, int32_t>::from_bits(15)).to_bits() == 7);  // corner
    static_assert(ymd::math::acos<30>(ymd::math::fixed<30, int32_t>::from_bits(15)).to_bits() == 843314849);  // corner
    static_assert(ymd::math::asin<30>(ymd::math::fixed<30, int32_t>::from_bits(16)).to_bits() == 7);  // corner
    static_assert(ymd::math::acos<30>(ymd::math::fixed<30, int32_t>::from_bits(16)).to_bits() == 843314849);  // corner
    static_assert(ymd::math::asin<30>(ymd::math::fixed<30, int32_t>::from_bits(17)).to_bits() == 8);  // corner
    static_assert(ymd::math::acos<30>(ymd::math::fixed<30, int32_t>::from_bits(17)).to_bits() == 843314848);  // corner
    static_assert(ymd::math::asin<30>(ymd::math::fixed<30, int32_t>::from_bits(31)).to_bits() == 15);  // corner
    static_assert(ymd::math::acos<30>(ymd::math::fixed<30, int32_t>::from_bits(31)).to_bits() == 843314841);  // corner
    static_assert(ymd::math::asin<30>(ymd::math::fixed<30, int32_t>::from_bits(32)).to_bits() == 15);  // corner
    static_assert(ymd::math::acos<30>(ymd::math::fixed<30, int32_t>::from_bits(32)).to_bits() == 843314841);  // corner
    static_assert(ymd::math::asin<30>(ymd::math::fixed<30, int32_t>::from_bits(33)).to_bits() == 16);  // corner
    static_assert(ymd::math::acos<30>(ymd::math::fixed<30, int32_t>::from_bits(33)).to_bits() == 843314840);  // corner
    static_assert(ymd::math::asin<30>(ymd::math::fixed<30, int32_t>::from_bits(63)).to_bits() == 31);  // corner
    static_assert(ymd::math::acos<30>(ymd::math::fixed<30, int32_t>::from_bits(63)).to_bits() == 843314825);  // corner
    static_assert(ymd::math::asin<30>(ymd::math::fixed<30, int32_t>::from_bits(64)).to_bits() == 31);  // corner
    static_assert(ymd::math::acos<30>(ymd::math::fixed<30, int32_t>::from_bits(64)).to_bits() == 843314825);  // corner
    static_assert(ymd::math::asin<30>(ymd::math::fixed<30, int32_t>::from_bits(65)).to_bits() == 32);  // corner
    static_assert(ymd::math::acos<30>(ymd::math::fixed<30, int32_t>::from_bits(65)).to_bits() == 843314824);  // corner
    static_assert(ymd::math::asin<30>(ymd::math::fixed<30, int32_t>::from_bits(127)).to_bits() == 63);  // corner
    static_assert(ymd::math::acos<30>(ymd::math::fixed<30, int32_t>::from_bits(127)).to_bits() == 843314793);  // corner
    static_assert(ymd::math::asin<30>(ymd::math::fixed<30, int32_t>::from_bits(128)).to_bits() == 63);  // corner
    static_assert(ymd::math::acos<30>(ymd::math::fixed<30, int32_t>::from_bits(128)).to_bits() == 843314793);  // corner
    static_assert(ymd::math::asin<30>(ymd::math::fixed<30, int32_t>::from_bits(129)).to_bits() == 64);  // corner
    static_assert(ymd::math::acos<30>(ymd::math::fixed<30, int32_t>::from_bits(129)).to_bits() == 843314792);  // corner
    static_assert(ymd::math::asin<30>(ymd::math::fixed<30, int32_t>::from_bits(255)).to_bits() == 127);  // corner
    static_assert(ymd::math::acos<30>(ymd::math::fixed<30, int32_t>::from_bits(255)).to_bits() == 843314729);  // corner
    static_assert(ymd::math::asin<30>(ymd::math::fixed<30, int32_t>::from_bits(256)).to_bits() == 127);  // corner
    static_assert(ymd::math::acos<30>(ymd::math::fixed<30, int32_t>::from_bits(256)).to_bits() == 843314729);  // corner
    static_assert(ymd::math::asin<30>(ymd::math::fixed<30, int32_t>::from_bits(257)).to_bits() == 128);  // corner
    static_assert(ymd::math::acos<30>(ymd::math::fixed<30, int32_t>::from_bits(257)).to_bits() == 843314728);  // corner
    static_assert(ymd::math::asin<30>(ymd::math::fixed<30, int32_t>::from_bits(511)).to_bits() == 255);  // corner
    static_assert(ymd::math::acos<30>(ymd::math::fixed<30, int32_t>::from_bits(511)).to_bits() == 843314601);  // corner
    static_assert(ymd::math::asin<30>(ymd::math::fixed<30, int32_t>::from_bits(512)).to_bits() == 255);  // corner
    static_assert(ymd::math::acos<30>(ymd::math::fixed<30, int32_t>::from_bits(512)).to_bits() == 843314601);  // corner
    static_assert(ymd::math::asin<30>(ymd::math::fixed<30, int32_t>::from_bits(513)).to_bits() == 256);  // corner
    static_assert(ymd::math::acos<30>(ymd::math::fixed<30, int32_t>::from_bits(513)).to_bits() == 843314600);  // corner
    static_assert(ymd::math::asin<30>(ymd::math::fixed<30, int32_t>::from_bits(1023)).to_bits() == 511);  // corner
    static_assert(ymd::math::acos<30>(ymd::math::fixed<30, int32_t>::from_bits(1023)).to_bits() == 843314345);  // corner
    static_assert(ymd::math::asin<30>(ymd::math::fixed<30, int32_t>::from_bits(1024)).to_bits() == 511);  // corner
    static_assert(ymd::math::acos<30>(ymd::math::fixed<30, int32_t>::from_bits(1024)).to_bits() == 843314345);  // corner
    static_assert(ymd::math::asin<30>(ymd::math::fixed<30, int32_t>::from_bits(1025)).to_bits() == 512);  // corner
    static_assert(ymd::math::acos<30>(ymd::math::fixed<30, int32_t>::from_bits(1025)).to_bits() == 843314344);  // corner
    static_assert(ymd::math::asin<30>(ymd::math::fixed<30, int32_t>::from_bits(2047)).to_bits() == 1023);  // corner
    static_assert(ymd::math::acos<30>(ymd::math::fixed<30, int32_t>::from_bits(2047)).to_bits() == 843313833);  // corner
    static_assert(ymd::math::asin<30>(ymd::math::fixed<30, int32_t>::from_bits(2048)).to_bits() == 1023);  // corner
    static_assert(ymd::math::acos<30>(ymd::math::fixed<30, int32_t>::from_bits(2048)).to_bits() == 843313833);  // corner
    static_assert(ymd::math::asin<30>(ymd::math::fixed<30, int32_t>::from_bits(2049)).to_bits() == 1024);  // corner
    static_assert(ymd::math::acos<30>(ymd::math::fixed<30, int32_t>::from_bits(2049)).to_bits() == 843313832);  // corner
    static_assert(ymd::math::asin<30>(ymd::math::fixed<30, int32_t>::from_bits(4095)).to_bits() == 2047);  // corner
    static_assert(ymd::math::acos<30>(ymd::math::fixed<30, int32_t>::from_bits(4095)).to_bits() == 843312809);  // corner
    static_assert(ymd::math::asin<30>(ymd::math::fixed<30, int32_t>::from_bits(4096)).to_bits() == 2047);  // corner
    static_assert(ymd::math::acos<30>(ymd::math::fixed<30, int32_t>::from_bits(4096)).to_bits() == 843312809);  // corner
    static_assert(ymd::math::asin<30>(ymd::math::fixed<30, int32_t>::from_bits(4097)).to_bits() == 2048);  // corner
    static_assert(ymd::math::acos<30>(ymd::math::fixed<30, int32_t>::from_bits(4097)).to_bits() == 843312808);  // corner
    static_assert(ymd::math::asin<30>(ymd::math::fixed<30, int32_t>::from_bits(8191)).to_bits() == 4095);  // corner
    static_assert(ymd::math::acos<30>(ymd::math::fixed<30, int32_t>::from_bits(8191)).to_bits() == 843310761);  // corner
    static_assert(ymd::math::asin<30>(ymd::math::fixed<30, int32_t>::from_bits(8192)).to_bits() == 4095);  // corner
    static_assert(ymd::math::acos<30>(ymd::math::fixed<30, int32_t>::from_bits(8192)).to_bits() == 843310761);  // corner
    static_assert(ymd::math::asin<30>(ymd::math::fixed<30, int32_t>::from_bits(8193)).to_bits() == 4096);  // corner
    static_assert(ymd::math::acos<30>(ymd::math::fixed<30, int32_t>::from_bits(8193)).to_bits() == 843310760);  // corner
    static_assert(ymd::math::asin<30>(ymd::math::fixed<30, int32_t>::from_bits(16383)).to_bits() == 8191);  // corner
    static_assert(ymd::math::acos<30>(ymd::math::fixed<30, int32_t>::from_bits(16383)).to_bits() == 843306665);  // corner
    static_assert(ymd::math::asin<30>(ymd::math::fixed<30, int32_t>::from_bits(16384)).to_bits() == 8191);  // corner
    static_assert(ymd::math::acos<30>(ymd::math::fixed<30, int32_t>::from_bits(16384)).to_bits() == 843306665);  // corner
    static_assert(ymd::math::asin<30>(ymd::math::fixed<30, int32_t>::from_bits(16385)).to_bits() == 8192);  // corner
    static_assert(ymd::math::acos<30>(ymd::math::fixed<30, int32_t>::from_bits(16385)).to_bits() == 843306664);  // corner
    static_assert(ymd::math::asin<30>(ymd::math::fixed<30, int32_t>::from_bits(32767)).to_bits() == 16383);  // corner
    static_assert(ymd::math::acos<30>(ymd::math::fixed<30, int32_t>::from_bits(32767)).to_bits() == 843298473);  // corner
    static_assert(ymd::math::asin<30>(ymd::math::fixed<30, int32_t>::from_bits(32768)).to_bits() == 16383);  // corner
    static_assert(ymd::math::acos<30>(ymd::math::fixed<30, int32_t>::from_bits(32768)).to_bits() == 843298473);  // corner
    static_assert(ymd::math::asin<30>(ymd::math::fixed<30, int32_t>::from_bits(32769)).to_bits() == 16384);  // corner
    static_assert(ymd::math::acos<30>(ymd::math::fixed<30, int32_t>::from_bits(32769)).to_bits() == 843298472);  // corner
    static_assert(ymd::math::asin<30>(ymd::math::fixed<30, int32_t>::from_bits(65535)).to_bits() == 32767);  // corner
    static_assert(ymd::math::acos<30>(ymd::math::fixed<30, int32_t>::from_bits(65535)).to_bits() == 843282089);  // corner
    static_assert(ymd::math::asin<30>(ymd::math::fixed<30, int32_t>::from_bits(65536)).to_bits() == 32767);  // corner
    static_assert(ymd::math::acos<30>(ymd::math::fixed<30, int32_t>::from_bits(65536)).to_bits() == 843282089);  // corner
    static_assert(ymd::math::asin<30>(ymd::math::fixed<30, int32_t>::from_bits(65537)).to_bits() == 32768);  // corner
    static_assert(ymd::math::acos<30>(ymd::math::fixed<30, int32_t>::from_bits(65537)).to_bits() == 843282088);  // corner
    static_assert(ymd::math::asin<30>(ymd::math::fixed<30, int32_t>::from_bits(131071)).to_bits() == 65535);  // corner
    static_assert(ymd::math::acos<30>(ymd::math::fixed<30, int32_t>::from_bits(131071)).to_bits() == 843249321);  // corner
    static_assert(ymd::math::asin<30>(ymd::math::fixed<30, int32_t>::from_bits(131072)).to_bits() == 65535);  // corner
    static_assert(ymd::math::acos<30>(ymd::math::fixed<30, int32_t>::from_bits(131072)).to_bits() == 843249321);  // corner
    static_assert(ymd::math::asin<30>(ymd::math::fixed<30, int32_t>::from_bits(131073)).to_bits() == 65536);  // corner
    static_assert(ymd::math::acos<30>(ymd::math::fixed<30, int32_t>::from_bits(131073)).to_bits() == 843249320);  // corner
    static_assert(ymd::math::asin<30>(ymd::math::fixed<30, int32_t>::from_bits(262143)).to_bits() == 131071);  // corner
    static_assert(ymd::math::acos<30>(ymd::math::fixed<30, int32_t>::from_bits(262143)).to_bits() == 843183785);  // corner
    static_assert(ymd::math::asin<30>(ymd::math::fixed<30, int32_t>::from_bits(262144)).to_bits() == 131072);  // corner
    static_assert(ymd::math::acos<30>(ymd::math::fixed<30, int32_t>::from_bits(262144)).to_bits() == 843183784);  // corner
    static_assert(ymd::math::asin<30>(ymd::math::fixed<30, int32_t>::from_bits(262145)).to_bits() == 131072);  // corner
    static_assert(ymd::math::acos<30>(ymd::math::fixed<30, int32_t>::from_bits(262145)).to_bits() == 843183784);  // corner
    static_assert(ymd::math::asin<30>(ymd::math::fixed<30, int32_t>::from_bits(524287)).to_bits() == 262143);  // corner
    static_assert(ymd::math::acos<30>(ymd::math::fixed<30, int32_t>::from_bits(524287)).to_bits() == 843052713);  // corner
    static_assert(ymd::math::asin<30>(ymd::math::fixed<30, int32_t>::from_bits(524288)).to_bits() == 262144);  // corner
    static_assert(ymd::math::acos<30>(ymd::math::fixed<30, int32_t>::from_bits(524288)).to_bits() == 843052712);  // corner
    static_assert(ymd::math::asin<30>(ymd::math::fixed<30, int32_t>::from_bits(524289)).to_bits() == 262144);  // corner
    static_assert(ymd::math::acos<30>(ymd::math::fixed<30, int32_t>::from_bits(524289)).to_bits() == 843052712);  // corner
    static_assert(ymd::math::asin<30>(ymd::math::fixed<30, int32_t>::from_bits(1048575)).to_bits() == 524287);  // corner
    static_assert(ymd::math::acos<30>(ymd::math::fixed<30, int32_t>::from_bits(1048575)).to_bits() == 842790569);  // corner
    static_assert(ymd::math::asin<30>(ymd::math::fixed<30, int32_t>::from_bits(1048576)).to_bits() == 524288);  // corner
    static_assert(ymd::math::acos<30>(ymd::math::fixed<30, int32_t>::from_bits(1048576)).to_bits() == 842790568);  // corner
    static_assert(ymd::math::asin<30>(ymd::math::fixed<30, int32_t>::from_bits(1048577)).to_bits() == 524288);  // corner
    static_assert(ymd::math::acos<30>(ymd::math::fixed<30, int32_t>::from_bits(1048577)).to_bits() == 842790568);  // corner
    static_assert(ymd::math::asin<30>(ymd::math::fixed<30, int32_t>::from_bits(2097151)).to_bits() == 1048576);  // corner
    static_assert(ymd::math::acos<30>(ymd::math::fixed<30, int32_t>::from_bits(2097151)).to_bits() == 842266280);  // corner
    static_assert(ymd::math::asin<30>(ymd::math::fixed<30, int32_t>::from_bits(2097152)).to_bits() == 1048576);  // corner
    static_assert(ymd::math::acos<30>(ymd::math::fixed<30, int32_t>::from_bits(2097152)).to_bits() == 842266280);  // corner
    static_assert(ymd::math::asin<30>(ymd::math::fixed<30, int32_t>::from_bits(2097153)).to_bits() == 1048577);  // corner
    static_assert(ymd::math::acos<30>(ymd::math::fixed<30, int32_t>::from_bits(2097153)).to_bits() == 842266279);  // corner
    static_assert(ymd::math::asin<30>(ymd::math::fixed<30, int32_t>::from_bits(4194303)).to_bits() == 2097156);  // corner
    static_assert(ymd::math::acos<30>(ymd::math::fixed<30, int32_t>::from_bits(4194303)).to_bits() == 841217700);  // corner
    static_assert(ymd::math::asin<30>(ymd::math::fixed<30, int32_t>::from_bits(4194304)).to_bits() == 2097157);  // corner
    static_assert(ymd::math::acos<30>(ymd::math::fixed<30, int32_t>::from_bits(4194304)).to_bits() == 841217699);  // corner
    static_assert(ymd::math::asin<30>(ymd::math::fixed<30, int32_t>::from_bits(4194305)).to_bits() == 2097157);  // corner
    static_assert(ymd::math::acos<30>(ymd::math::fixed<30, int32_t>::from_bits(4194305)).to_bits() == 841217699);  // corner
    static_assert(ymd::math::asin<30>(ymd::math::fixed<30, int32_t>::from_bits(8388607)).to_bits() == 4194346);  // corner
    static_assert(ymd::math::acos<30>(ymd::math::fixed<30, int32_t>::from_bits(8388607)).to_bits() == 839120510);  // corner
    static_assert(ymd::math::asin<30>(ymd::math::fixed<30, int32_t>::from_bits(8388608)).to_bits() == 4194346);  // corner
    static_assert(ymd::math::acos<30>(ymd::math::fixed<30, int32_t>::from_bits(8388608)).to_bits() == 839120510);  // corner
    static_assert(ymd::math::asin<30>(ymd::math::fixed<30, int32_t>::from_bits(8388609)).to_bits() == 4194347);  // corner
    static_assert(ymd::math::acos<30>(ymd::math::fixed<30, int32_t>::from_bits(8388609)).to_bits() == 839120509);  // corner
    static_assert(ymd::math::asin<30>(ymd::math::fixed<30, int32_t>::from_bits(16777215)).to_bits() == 8388948);  // corner
    static_assert(ymd::math::acos<30>(ymd::math::fixed<30, int32_t>::from_bits(16777215)).to_bits() == 834925908);  // corner
    static_assert(ymd::math::asin<30>(ymd::math::fixed<30, int32_t>::from_bits(16777216)).to_bits() == 8388949);  // corner
    static_assert(ymd::math::acos<30>(ymd::math::fixed<30, int32_t>::from_bits(16777216)).to_bits() == 834925907);  // corner
    static_assert(ymd::math::asin<30>(ymd::math::fixed<30, int32_t>::from_bits(16777217)).to_bits() == 8388949);  // corner
    static_assert(ymd::math::acos<30>(ymd::math::fixed<30, int32_t>::from_bits(16777217)).to_bits() == 834925907);  // corner
    static_assert(ymd::math::asin<30>(ymd::math::fixed<30, int32_t>::from_bits(33554431)).to_bits() == 16779947);  // corner
    static_assert(ymd::math::acos<30>(ymd::math::fixed<30, int32_t>::from_bits(33554431)).to_bits() == 826534909);  // corner
    static_assert(ymd::math::asin<30>(ymd::math::fixed<30, int32_t>::from_bits(33554432)).to_bits() == 16779947);  // corner
    static_assert(ymd::math::acos<30>(ymd::math::fixed<30, int32_t>::from_bits(33554432)).to_bits() == 826534909);  // corner
    static_assert(ymd::math::asin<30>(ymd::math::fixed<30, int32_t>::from_bits(33554433)).to_bits() == 16779948);  // corner
    static_assert(ymd::math::acos<30>(ymd::math::fixed<30, int32_t>::from_bits(33554433)).to_bits() == 826534908);  // corner
    static_assert(ymd::math::asin<30>(ymd::math::fixed<30, int32_t>::from_bits(67108863)).to_bits() == 33576315);  // corner
    static_assert(ymd::math::acos<30>(ymd::math::fixed<30, int32_t>::from_bits(67108863)).to_bits() == 809738541);  // corner
    static_assert(ymd::math::asin<30>(ymd::math::fixed<30, int32_t>::from_bits(67108864)).to_bits() == 33576316);  // corner
    static_assert(ymd::math::acos<30>(ymd::math::fixed<30, int32_t>::from_bits(67108864)).to_bits() == 809738540);  // corner
    static_assert(ymd::math::asin<30>(ymd::math::fixed<30, int32_t>::from_bits(67108865)).to_bits() == 33576316);  // corner
    static_assert(ymd::math::acos<30>(ymd::math::fixed<30, int32_t>::from_bits(67108865)).to_bits() == 809738540);  // corner
    static_assert(ymd::math::asin<30>(ymd::math::fixed<30, int32_t>::from_bits(134217727)).to_bits() == 67284866);  // corner
    static_assert(ymd::math::acos<30>(ymd::math::fixed<30, int32_t>::from_bits(134217727)).to_bits() == 776029990);  // corner
    static_assert(ymd::math::asin<30>(ymd::math::fixed<30, int32_t>::from_bits(134217728)).to_bits() == 67284867);  // corner
    static_assert(ymd::math::acos<30>(ymd::math::fixed<30, int32_t>::from_bits(134217728)).to_bits() == 776029989);  // corner
    static_assert(ymd::math::asin<30>(ymd::math::fixed<30, int32_t>::from_bits(134217729)).to_bits() == 67284867);  // corner
    static_assert(ymd::math::acos<30>(ymd::math::fixed<30, int32_t>::from_bits(134217729)).to_bits() == 776029989);  // corner
    static_assert(ymd::math::asin<30>(ymd::math::fixed<30, int32_t>::from_bits(268435455)).to_bits() == 135656678);  // corner
    static_assert(ymd::math::acos<30>(ymd::math::fixed<30, int32_t>::from_bits(268435455)).to_bits() == 707658178);  // corner
    static_assert(ymd::math::asin<30>(ymd::math::fixed<30, int32_t>::from_bits(268435456)).to_bits() == 135656678);  // corner
    static_assert(ymd::math::acos<30>(ymd::math::fixed<30, int32_t>::from_bits(268435456)).to_bits() == 707658178);  // corner
    static_assert(ymd::math::asin<30>(ymd::math::fixed<30, int32_t>::from_bits(268435457)).to_bits() == 135656679);  // corner
    static_assert(ymd::math::acos<30>(ymd::math::fixed<30, int32_t>::from_bits(268435457)).to_bits() == 707658177);  // corner
    static_assert(ymd::math::asin<30>(ymd::math::fixed<30, int32_t>::from_bits(536870911)).to_bits() == 281104951);  // corner
    static_assert(ymd::math::acos<30>(ymd::math::fixed<30, int32_t>::from_bits(536870911)).to_bits() == 562209905);  // corner
    static_assert(ymd::math::asin<30>(ymd::math::fixed<30, int32_t>::from_bits(536870912)).to_bits() == 281104952);  // corner
    static_assert(ymd::math::acos<30>(ymd::math::fixed<30, int32_t>::from_bits(536870912)).to_bits() == 562209904);  // corner
    static_assert(ymd::math::asin<30>(ymd::math::fixed<30, int32_t>::from_bits(536870913)).to_bits() == 281104954);  // corner
    static_assert(ymd::math::acos<30>(ymd::math::fixed<30, int32_t>::from_bits(536870913)).to_bits() == 562209902);  // corner
    static_assert(ymd::math::asin<30>(ymd::math::fixed<30, int32_t>::from_bits(1069547520)).to_bits() == 795846264);  // corner
    static_assert(ymd::math::acos<30>(ymd::math::fixed<30, int32_t>::from_bits(1069547520)).to_bits() == 47468592);  // corner
    static_assert(ymd::math::asin<30>(ymd::math::fixed<30, int32_t>::from_bits(1073479680)).to_bits() == 831451332);  // corner
    static_assert(ymd::math::acos<30>(ymd::math::fixed<30, int32_t>::from_bits(1073479680)).to_bits() == 11863524);  // corner
    static_assert(ymd::math::asin<30>(ymd::math::fixed<30, int32_t>::from_bits(1073740800)).to_bits() == 842573402);  // corner
    static_assert(ymd::math::acos<30>(ymd::math::fixed<30, int32_t>::from_bits(1073740800)).to_bits() == 741454);  // corner
    static_assert(ymd::math::asin<30>(ymd::math::fixed<30, int32_t>::from_bits(1073741821)).to_bits() == 843274724);  // corner
    static_assert(ymd::math::acos<30>(ymd::math::fixed<30, int32_t>::from_bits(1073741821)).to_bits() == 40132);  // corner
    static_assert(ymd::math::asin<30>(ymd::math::fixed<30, int32_t>::from_bits(1073741822)).to_bits() == 843282090);  // corner
    static_assert(ymd::math::acos<30>(ymd::math::fixed<30, int32_t>::from_bits(1073741822)).to_bits() == 32766);  // corner
    static_assert(ymd::math::asin<30>(ymd::math::fixed<30, int32_t>::from_bits(1073741823)).to_bits() == 843291686);  // corner
    static_assert(ymd::math::acos<30>(ymd::math::fixed<30, int32_t>::from_bits(1073741823)).to_bits() == 23170);  // corner

// ============ asin/acos<31> ============
    static_assert(ymd::math::asin<31>(ymd::math::fixed<31, int32_t>::from_bits(-2147483647)).to_bits() == -843298475);  // corner
    static_assert(ymd::math::acos<31>(ymd::math::fixed<31, int32_t>::from_bits(-2147483647)).to_bits() == 1686613331);  // corner
    static_assert(ymd::math::asin<31>(ymd::math::fixed<31, int32_t>::from_bits(-2147483646)).to_bits() == -843291687);  // corner
    static_assert(ymd::math::acos<31>(ymd::math::fixed<31, int32_t>::from_bits(-2147483646)).to_bits() == 1686606543);  // corner
    static_assert(ymd::math::asin<31>(ymd::math::fixed<31, int32_t>::from_bits(-2147483645)).to_bits() == -843286481);  // corner
    static_assert(ymd::math::acos<31>(ymd::math::fixed<31, int32_t>::from_bits(-2147483645)).to_bits() == 1686601337);  // corner
    static_assert(ymd::math::asin<31>(ymd::math::fixed<31, int32_t>::from_bits(-2147481600)).to_bits() == -842573403);  // corner
    static_assert(ymd::math::acos<31>(ymd::math::fixed<31, int32_t>::from_bits(-2147481600)).to_bits() == 1685888259);  // corner
    static_assert(ymd::math::asin<31>(ymd::math::fixed<31, int32_t>::from_bits(-2146959360)).to_bits() == -831451333);  // corner
    static_assert(ymd::math::acos<31>(ymd::math::fixed<31, int32_t>::from_bits(-2146959360)).to_bits() == 1674766189);  // corner
    static_assert(ymd::math::asin<31>(ymd::math::fixed<31, int32_t>::from_bits(-2139095040)).to_bits() == -795846265);  // corner
    static_assert(ymd::math::acos<31>(ymd::math::fixed<31, int32_t>::from_bits(-2139095040)).to_bits() == 1639161121);  // corner
    static_assert(ymd::math::asin<31>(ymd::math::fixed<31, int32_t>::from_bits(-1073741825)).to_bits() == -281104955);  // corner
    static_assert(ymd::math::acos<31>(ymd::math::fixed<31, int32_t>::from_bits(-1073741825)).to_bits() == 1124419811);  // corner
    static_assert(ymd::math::asin<31>(ymd::math::fixed<31, int32_t>::from_bits(-1073741824)).to_bits() == -281104953);  // corner
    static_assert(ymd::math::acos<31>(ymd::math::fixed<31, int32_t>::from_bits(-1073741824)).to_bits() == 1124419809);  // corner
    static_assert(ymd::math::asin<31>(ymd::math::fixed<31, int32_t>::from_bits(-1073741823)).to_bits() == -281104952);  // corner
    static_assert(ymd::math::acos<31>(ymd::math::fixed<31, int32_t>::from_bits(-1073741823)).to_bits() == 1124419808);  // corner
    static_assert(ymd::math::asin<31>(ymd::math::fixed<31, int32_t>::from_bits(-536870913)).to_bits() == -135656680);  // corner
    static_assert(ymd::math::acos<31>(ymd::math::fixed<31, int32_t>::from_bits(-536870913)).to_bits() == 978971536);  // corner
    static_assert(ymd::math::asin<31>(ymd::math::fixed<31, int32_t>::from_bits(-536870912)).to_bits() == -135656679);  // corner
    static_assert(ymd::math::acos<31>(ymd::math::fixed<31, int32_t>::from_bits(-536870912)).to_bits() == 978971535);  // corner
    static_assert(ymd::math::asin<31>(ymd::math::fixed<31, int32_t>::from_bits(-536870911)).to_bits() == -135656679);  // corner
    static_assert(ymd::math::acos<31>(ymd::math::fixed<31, int32_t>::from_bits(-536870911)).to_bits() == 978971535);  // corner
    static_assert(ymd::math::asin<31>(ymd::math::fixed<31, int32_t>::from_bits(-268435457)).to_bits() == -67284868);  // corner
    static_assert(ymd::math::acos<31>(ymd::math::fixed<31, int32_t>::from_bits(-268435457)).to_bits() == 910599724);  // corner
    static_assert(ymd::math::asin<31>(ymd::math::fixed<31, int32_t>::from_bits(-268435456)).to_bits() == -67284868);  // corner
    static_assert(ymd::math::acos<31>(ymd::math::fixed<31, int32_t>::from_bits(-268435456)).to_bits() == 910599724);  // corner
    static_assert(ymd::math::asin<31>(ymd::math::fixed<31, int32_t>::from_bits(-268435455)).to_bits() == -67284868);  // corner
    static_assert(ymd::math::acos<31>(ymd::math::fixed<31, int32_t>::from_bits(-268435455)).to_bits() == 910599724);  // corner
    static_assert(ymd::math::asin<31>(ymd::math::fixed<31, int32_t>::from_bits(-134217729)).to_bits() == -33576317);  // corner
    static_assert(ymd::math::acos<31>(ymd::math::fixed<31, int32_t>::from_bits(-134217729)).to_bits() == 876891173);  // corner
    static_assert(ymd::math::asin<31>(ymd::math::fixed<31, int32_t>::from_bits(-134217728)).to_bits() == -33576317);  // corner
    static_assert(ymd::math::acos<31>(ymd::math::fixed<31, int32_t>::from_bits(-134217728)).to_bits() == 876891173);  // corner
    static_assert(ymd::math::asin<31>(ymd::math::fixed<31, int32_t>::from_bits(-134217727)).to_bits() == -33576316);  // corner
    static_assert(ymd::math::acos<31>(ymd::math::fixed<31, int32_t>::from_bits(-134217727)).to_bits() == 876891172);  // corner
    static_assert(ymd::math::asin<31>(ymd::math::fixed<31, int32_t>::from_bits(-67108865)).to_bits() == -16779949);  // corner
    static_assert(ymd::math::acos<31>(ymd::math::fixed<31, int32_t>::from_bits(-67108865)).to_bits() == 860094805);  // corner
    static_assert(ymd::math::asin<31>(ymd::math::fixed<31, int32_t>::from_bits(-67108864)).to_bits() == -16779948);  // corner
    static_assert(ymd::math::acos<31>(ymd::math::fixed<31, int32_t>::from_bits(-67108864)).to_bits() == 860094804);  // corner
    static_assert(ymd::math::asin<31>(ymd::math::fixed<31, int32_t>::from_bits(-67108863)).to_bits() == -16779948);  // corner
    static_assert(ymd::math::acos<31>(ymd::math::fixed<31, int32_t>::from_bits(-67108863)).to_bits() == 860094804);  // corner
    static_assert(ymd::math::asin<31>(ymd::math::fixed<31, int32_t>::from_bits(-33554433)).to_bits() == -8388950);  // corner
    static_assert(ymd::math::acos<31>(ymd::math::fixed<31, int32_t>::from_bits(-33554433)).to_bits() == 851703806);  // corner
    static_assert(ymd::math::asin<31>(ymd::math::fixed<31, int32_t>::from_bits(-33554432)).to_bits() == -8388950);  // corner
    static_assert(ymd::math::acos<31>(ymd::math::fixed<31, int32_t>::from_bits(-33554432)).to_bits() == 851703806);  // corner
    static_assert(ymd::math::asin<31>(ymd::math::fixed<31, int32_t>::from_bits(-33554431)).to_bits() == -8388950);  // corner
    static_assert(ymd::math::acos<31>(ymd::math::fixed<31, int32_t>::from_bits(-33554431)).to_bits() == 851703806);  // corner
    static_assert(ymd::math::asin<31>(ymd::math::fixed<31, int32_t>::from_bits(-16777217)).to_bits() == -4194347);  // corner
    static_assert(ymd::math::acos<31>(ymd::math::fixed<31, int32_t>::from_bits(-16777217)).to_bits() == 847509203);  // corner
    static_assert(ymd::math::asin<31>(ymd::math::fixed<31, int32_t>::from_bits(-16777216)).to_bits() == -4194347);  // corner
    static_assert(ymd::math::acos<31>(ymd::math::fixed<31, int32_t>::from_bits(-16777216)).to_bits() == 847509203);  // corner
    static_assert(ymd::math::asin<31>(ymd::math::fixed<31, int32_t>::from_bits(-16777215)).to_bits() == -4194347);  // corner
    static_assert(ymd::math::acos<31>(ymd::math::fixed<31, int32_t>::from_bits(-16777215)).to_bits() == 847509203);  // corner
    static_assert(ymd::math::asin<31>(ymd::math::fixed<31, int32_t>::from_bits(-8388609)).to_bits() == -2097158);  // corner
    static_assert(ymd::math::acos<31>(ymd::math::fixed<31, int32_t>::from_bits(-8388609)).to_bits() == 845412014);  // corner
    static_assert(ymd::math::asin<31>(ymd::math::fixed<31, int32_t>::from_bits(-8388608)).to_bits() == -2097158);  // corner
    static_assert(ymd::math::acos<31>(ymd::math::fixed<31, int32_t>::from_bits(-8388608)).to_bits() == 845412014);  // corner
    static_assert(ymd::math::asin<31>(ymd::math::fixed<31, int32_t>::from_bits(-8388607)).to_bits() == -2097158);  // corner
    static_assert(ymd::math::acos<31>(ymd::math::fixed<31, int32_t>::from_bits(-8388607)).to_bits() == 845412014);  // corner
    static_assert(ymd::math::asin<31>(ymd::math::fixed<31, int32_t>::from_bits(-4194305)).to_bits() == -1048577);  // corner
    static_assert(ymd::math::acos<31>(ymd::math::fixed<31, int32_t>::from_bits(-4194305)).to_bits() == 844363433);  // corner
    static_assert(ymd::math::asin<31>(ymd::math::fixed<31, int32_t>::from_bits(-4194304)).to_bits() == -1048577);  // corner
    static_assert(ymd::math::acos<31>(ymd::math::fixed<31, int32_t>::from_bits(-4194304)).to_bits() == 844363433);  // corner
    static_assert(ymd::math::asin<31>(ymd::math::fixed<31, int32_t>::from_bits(-4194303)).to_bits() == -1048577);  // corner
    static_assert(ymd::math::acos<31>(ymd::math::fixed<31, int32_t>::from_bits(-4194303)).to_bits() == 844363433);  // corner
    static_assert(ymd::math::asin<31>(ymd::math::fixed<31, int32_t>::from_bits(-2097153)).to_bits() == -524289);  // corner
    static_assert(ymd::math::acos<31>(ymd::math::fixed<31, int32_t>::from_bits(-2097153)).to_bits() == 843839145);  // corner
    static_assert(ymd::math::asin<31>(ymd::math::fixed<31, int32_t>::from_bits(-2097152)).to_bits() == -524289);  // corner
    static_assert(ymd::math::acos<31>(ymd::math::fixed<31, int32_t>::from_bits(-2097152)).to_bits() == 843839145);  // corner
    static_assert(ymd::math::asin<31>(ymd::math::fixed<31, int32_t>::from_bits(-2097151)).to_bits() == -524288);  // corner
    static_assert(ymd::math::acos<31>(ymd::math::fixed<31, int32_t>::from_bits(-2097151)).to_bits() == 843839144);  // corner
    static_assert(ymd::math::asin<31>(ymd::math::fixed<31, int32_t>::from_bits(-1048577)).to_bits() == -262145);  // corner
    static_assert(ymd::math::acos<31>(ymd::math::fixed<31, int32_t>::from_bits(-1048577)).to_bits() == 843577001);  // corner
    static_assert(ymd::math::asin<31>(ymd::math::fixed<31, int32_t>::from_bits(-1048576)).to_bits() == -262145);  // corner
    static_assert(ymd::math::acos<31>(ymd::math::fixed<31, int32_t>::from_bits(-1048576)).to_bits() == 843577001);  // corner
    static_assert(ymd::math::asin<31>(ymd::math::fixed<31, int32_t>::from_bits(-1048575)).to_bits() == -262144);  // corner
    static_assert(ymd::math::acos<31>(ymd::math::fixed<31, int32_t>::from_bits(-1048575)).to_bits() == 843577000);  // corner
    static_assert(ymd::math::asin<31>(ymd::math::fixed<31, int32_t>::from_bits(-524289)).to_bits() == -131073);  // corner
    static_assert(ymd::math::acos<31>(ymd::math::fixed<31, int32_t>::from_bits(-524289)).to_bits() == 843445929);  // corner
    static_assert(ymd::math::asin<31>(ymd::math::fixed<31, int32_t>::from_bits(-524288)).to_bits() == -131073);  // corner
    static_assert(ymd::math::acos<31>(ymd::math::fixed<31, int32_t>::from_bits(-524288)).to_bits() == 843445929);  // corner
    static_assert(ymd::math::asin<31>(ymd::math::fixed<31, int32_t>::from_bits(-524287)).to_bits() == -131072);  // corner
    static_assert(ymd::math::acos<31>(ymd::math::fixed<31, int32_t>::from_bits(-524287)).to_bits() == 843445928);  // corner
    static_assert(ymd::math::asin<31>(ymd::math::fixed<31, int32_t>::from_bits(-262145)).to_bits() == -65537);  // corner
    static_assert(ymd::math::acos<31>(ymd::math::fixed<31, int32_t>::from_bits(-262145)).to_bits() == 843380393);  // corner
    static_assert(ymd::math::asin<31>(ymd::math::fixed<31, int32_t>::from_bits(-262144)).to_bits() == -65536);  // corner
    static_assert(ymd::math::acos<31>(ymd::math::fixed<31, int32_t>::from_bits(-262144)).to_bits() == 843380392);  // corner
    static_assert(ymd::math::asin<31>(ymd::math::fixed<31, int32_t>::from_bits(-262143)).to_bits() == -65536);  // corner
    static_assert(ymd::math::acos<31>(ymd::math::fixed<31, int32_t>::from_bits(-262143)).to_bits() == 843380392);  // corner
    static_assert(ymd::math::asin<31>(ymd::math::fixed<31, int32_t>::from_bits(-131073)).to_bits() == -32769);  // corner
    static_assert(ymd::math::acos<31>(ymd::math::fixed<31, int32_t>::from_bits(-131073)).to_bits() == 843347625);  // corner
    static_assert(ymd::math::asin<31>(ymd::math::fixed<31, int32_t>::from_bits(-131072)).to_bits() == -32768);  // corner
    static_assert(ymd::math::acos<31>(ymd::math::fixed<31, int32_t>::from_bits(-131072)).to_bits() == 843347624);  // corner
    static_assert(ymd::math::asin<31>(ymd::math::fixed<31, int32_t>::from_bits(-131071)).to_bits() == -32768);  // corner
    static_assert(ymd::math::acos<31>(ymd::math::fixed<31, int32_t>::from_bits(-131071)).to_bits() == 843347624);  // corner
    static_assert(ymd::math::asin<31>(ymd::math::fixed<31, int32_t>::from_bits(-65537)).to_bits() == -16385);  // corner
    static_assert(ymd::math::acos<31>(ymd::math::fixed<31, int32_t>::from_bits(-65537)).to_bits() == 843331241);  // corner
    static_assert(ymd::math::asin<31>(ymd::math::fixed<31, int32_t>::from_bits(-65536)).to_bits() == -16384);  // corner
    static_assert(ymd::math::acos<31>(ymd::math::fixed<31, int32_t>::from_bits(-65536)).to_bits() == 843331240);  // corner
    static_assert(ymd::math::asin<31>(ymd::math::fixed<31, int32_t>::from_bits(-65535)).to_bits() == -16384);  // corner
    static_assert(ymd::math::acos<31>(ymd::math::fixed<31, int32_t>::from_bits(-65535)).to_bits() == 843331240);  // corner
    static_assert(ymd::math::asin<31>(ymd::math::fixed<31, int32_t>::from_bits(-32769)).to_bits() == -8193);  // corner
    static_assert(ymd::math::acos<31>(ymd::math::fixed<31, int32_t>::from_bits(-32769)).to_bits() == 843323049);  // corner
    static_assert(ymd::math::asin<31>(ymd::math::fixed<31, int32_t>::from_bits(-32768)).to_bits() == -8192);  // corner
    static_assert(ymd::math::acos<31>(ymd::math::fixed<31, int32_t>::from_bits(-32768)).to_bits() == 843323048);  // corner
    static_assert(ymd::math::asin<31>(ymd::math::fixed<31, int32_t>::from_bits(-32767)).to_bits() == -8192);  // corner
    static_assert(ymd::math::acos<31>(ymd::math::fixed<31, int32_t>::from_bits(-32767)).to_bits() == 843323048);  // corner
    static_assert(ymd::math::asin<31>(ymd::math::fixed<31, int32_t>::from_bits(-16385)).to_bits() == -4097);  // corner
    static_assert(ymd::math::acos<31>(ymd::math::fixed<31, int32_t>::from_bits(-16385)).to_bits() == 843318953);  // corner
    static_assert(ymd::math::asin<31>(ymd::math::fixed<31, int32_t>::from_bits(-16384)).to_bits() == -4096);  // corner
    static_assert(ymd::math::acos<31>(ymd::math::fixed<31, int32_t>::from_bits(-16384)).to_bits() == 843318952);  // corner
    static_assert(ymd::math::asin<31>(ymd::math::fixed<31, int32_t>::from_bits(-16383)).to_bits() == -4096);  // corner
    static_assert(ymd::math::acos<31>(ymd::math::fixed<31, int32_t>::from_bits(-16383)).to_bits() == 843318952);  // corner
    static_assert(ymd::math::asin<31>(ymd::math::fixed<31, int32_t>::from_bits(-8193)).to_bits() == -2049);  // corner
    static_assert(ymd::math::acos<31>(ymd::math::fixed<31, int32_t>::from_bits(-8193)).to_bits() == 843316905);  // corner
    static_assert(ymd::math::asin<31>(ymd::math::fixed<31, int32_t>::from_bits(-8192)).to_bits() == -2048);  // corner
    static_assert(ymd::math::acos<31>(ymd::math::fixed<31, int32_t>::from_bits(-8192)).to_bits() == 843316904);  // corner
    static_assert(ymd::math::asin<31>(ymd::math::fixed<31, int32_t>::from_bits(-8191)).to_bits() == -2048);  // corner
    static_assert(ymd::math::acos<31>(ymd::math::fixed<31, int32_t>::from_bits(-8191)).to_bits() == 843316904);  // corner
    static_assert(ymd::math::asin<31>(ymd::math::fixed<31, int32_t>::from_bits(-4097)).to_bits() == -1025);  // corner
    static_assert(ymd::math::acos<31>(ymd::math::fixed<31, int32_t>::from_bits(-4097)).to_bits() == 843315881);  // corner
    static_assert(ymd::math::asin<31>(ymd::math::fixed<31, int32_t>::from_bits(-4096)).to_bits() == -1024);  // corner
    static_assert(ymd::math::acos<31>(ymd::math::fixed<31, int32_t>::from_bits(-4096)).to_bits() == 843315880);  // corner
    static_assert(ymd::math::asin<31>(ymd::math::fixed<31, int32_t>::from_bits(-4095)).to_bits() == -1024);  // corner
    static_assert(ymd::math::acos<31>(ymd::math::fixed<31, int32_t>::from_bits(-4095)).to_bits() == 843315880);  // corner
    static_assert(ymd::math::asin<31>(ymd::math::fixed<31, int32_t>::from_bits(-2049)).to_bits() == -513);  // corner
    static_assert(ymd::math::acos<31>(ymd::math::fixed<31, int32_t>::from_bits(-2049)).to_bits() == 843315369);  // corner
    static_assert(ymd::math::asin<31>(ymd::math::fixed<31, int32_t>::from_bits(-2048)).to_bits() == -512);  // corner
    static_assert(ymd::math::acos<31>(ymd::math::fixed<31, int32_t>::from_bits(-2048)).to_bits() == 843315368);  // corner
    static_assert(ymd::math::asin<31>(ymd::math::fixed<31, int32_t>::from_bits(-2047)).to_bits() == -512);  // corner
    static_assert(ymd::math::acos<31>(ymd::math::fixed<31, int32_t>::from_bits(-2047)).to_bits() == 843315368);  // corner
    static_assert(ymd::math::asin<31>(ymd::math::fixed<31, int32_t>::from_bits(-1025)).to_bits() == -257);  // corner
    static_assert(ymd::math::acos<31>(ymd::math::fixed<31, int32_t>::from_bits(-1025)).to_bits() == 843315113);  // corner
    static_assert(ymd::math::asin<31>(ymd::math::fixed<31, int32_t>::from_bits(-1024)).to_bits() == -256);  // corner
    static_assert(ymd::math::acos<31>(ymd::math::fixed<31, int32_t>::from_bits(-1024)).to_bits() == 843315112);  // corner
    static_assert(ymd::math::asin<31>(ymd::math::fixed<31, int32_t>::from_bits(-1023)).to_bits() == -256);  // corner
    static_assert(ymd::math::acos<31>(ymd::math::fixed<31, int32_t>::from_bits(-1023)).to_bits() == 843315112);  // corner
    static_assert(ymd::math::asin<31>(ymd::math::fixed<31, int32_t>::from_bits(-513)).to_bits() == -129);  // corner
    static_assert(ymd::math::acos<31>(ymd::math::fixed<31, int32_t>::from_bits(-513)).to_bits() == 843314985);  // corner
    static_assert(ymd::math::asin<31>(ymd::math::fixed<31, int32_t>::from_bits(-512)).to_bits() == -128);  // corner
    static_assert(ymd::math::acos<31>(ymd::math::fixed<31, int32_t>::from_bits(-512)).to_bits() == 843314984);  // corner
    static_assert(ymd::math::asin<31>(ymd::math::fixed<31, int32_t>::from_bits(-511)).to_bits() == -128);  // corner
    static_assert(ymd::math::acos<31>(ymd::math::fixed<31, int32_t>::from_bits(-511)).to_bits() == 843314984);  // corner
    static_assert(ymd::math::asin<31>(ymd::math::fixed<31, int32_t>::from_bits(-257)).to_bits() == -65);  // corner
    static_assert(ymd::math::acos<31>(ymd::math::fixed<31, int32_t>::from_bits(-257)).to_bits() == 843314921);  // corner
    static_assert(ymd::math::asin<31>(ymd::math::fixed<31, int32_t>::from_bits(-256)).to_bits() == -64);  // corner
    static_assert(ymd::math::acos<31>(ymd::math::fixed<31, int32_t>::from_bits(-256)).to_bits() == 843314920);  // corner
    static_assert(ymd::math::asin<31>(ymd::math::fixed<31, int32_t>::from_bits(-255)).to_bits() == -64);  // corner
    static_assert(ymd::math::acos<31>(ymd::math::fixed<31, int32_t>::from_bits(-255)).to_bits() == 843314920);  // corner
    static_assert(ymd::math::asin<31>(ymd::math::fixed<31, int32_t>::from_bits(-129)).to_bits() == -33);  // corner
    static_assert(ymd::math::acos<31>(ymd::math::fixed<31, int32_t>::from_bits(-129)).to_bits() == 843314889);  // corner
    static_assert(ymd::math::asin<31>(ymd::math::fixed<31, int32_t>::from_bits(-128)).to_bits() == -32);  // corner
    static_assert(ymd::math::acos<31>(ymd::math::fixed<31, int32_t>::from_bits(-128)).to_bits() == 843314888);  // corner
    static_assert(ymd::math::asin<31>(ymd::math::fixed<31, int32_t>::from_bits(-127)).to_bits() == -32);  // corner
    static_assert(ymd::math::acos<31>(ymd::math::fixed<31, int32_t>::from_bits(-127)).to_bits() == 843314888);  // corner
    static_assert(ymd::math::asin<31>(ymd::math::fixed<31, int32_t>::from_bits(-65)).to_bits() == -17);  // corner
    static_assert(ymd::math::acos<31>(ymd::math::fixed<31, int32_t>::from_bits(-65)).to_bits() == 843314873);  // corner
    static_assert(ymd::math::asin<31>(ymd::math::fixed<31, int32_t>::from_bits(-64)).to_bits() == -16);  // corner
    static_assert(ymd::math::acos<31>(ymd::math::fixed<31, int32_t>::from_bits(-64)).to_bits() == 843314872);  // corner
    static_assert(ymd::math::asin<31>(ymd::math::fixed<31, int32_t>::from_bits(-63)).to_bits() == -16);  // corner
    static_assert(ymd::math::acos<31>(ymd::math::fixed<31, int32_t>::from_bits(-63)).to_bits() == 843314872);  // corner
    static_assert(ymd::math::asin<31>(ymd::math::fixed<31, int32_t>::from_bits(-33)).to_bits() == -9);  // corner
    static_assert(ymd::math::acos<31>(ymd::math::fixed<31, int32_t>::from_bits(-33)).to_bits() == 843314865);  // corner
    static_assert(ymd::math::asin<31>(ymd::math::fixed<31, int32_t>::from_bits(-32)).to_bits() == -8);  // corner
    static_assert(ymd::math::acos<31>(ymd::math::fixed<31, int32_t>::from_bits(-32)).to_bits() == 843314864);  // corner
    static_assert(ymd::math::asin<31>(ymd::math::fixed<31, int32_t>::from_bits(-31)).to_bits() == -8);  // corner
    static_assert(ymd::math::acos<31>(ymd::math::fixed<31, int32_t>::from_bits(-31)).to_bits() == 843314864);  // corner
    static_assert(ymd::math::asin<31>(ymd::math::fixed<31, int32_t>::from_bits(-17)).to_bits() == -5);  // corner
    static_assert(ymd::math::acos<31>(ymd::math::fixed<31, int32_t>::from_bits(-17)).to_bits() == 843314861);  // corner
    static_assert(ymd::math::asin<31>(ymd::math::fixed<31, int32_t>::from_bits(-16)).to_bits() == -4);  // corner
    static_assert(ymd::math::acos<31>(ymd::math::fixed<31, int32_t>::from_bits(-16)).to_bits() == 843314860);  // corner
    static_assert(ymd::math::asin<31>(ymd::math::fixed<31, int32_t>::from_bits(-15)).to_bits() == -4);  // corner
    static_assert(ymd::math::acos<31>(ymd::math::fixed<31, int32_t>::from_bits(-15)).to_bits() == 843314860);  // corner
    static_assert(ymd::math::asin<31>(ymd::math::fixed<31, int32_t>::from_bits(-9)).to_bits() == -3);  // corner
    static_assert(ymd::math::acos<31>(ymd::math::fixed<31, int32_t>::from_bits(-9)).to_bits() == 843314859);  // corner
    static_assert(ymd::math::asin<31>(ymd::math::fixed<31, int32_t>::from_bits(-8)).to_bits() == -2);  // corner
    static_assert(ymd::math::acos<31>(ymd::math::fixed<31, int32_t>::from_bits(-8)).to_bits() == 843314858);  // corner
    static_assert(ymd::math::asin<31>(ymd::math::fixed<31, int32_t>::from_bits(-7)).to_bits() == -2);  // corner
    static_assert(ymd::math::acos<31>(ymd::math::fixed<31, int32_t>::from_bits(-7)).to_bits() == 843314858);  // corner
    static_assert(ymd::math::asin<31>(ymd::math::fixed<31, int32_t>::from_bits(-5)).to_bits() == -2);  // corner
    static_assert(ymd::math::acos<31>(ymd::math::fixed<31, int32_t>::from_bits(-5)).to_bits() == 843314858);  // corner
    static_assert(ymd::math::asin<31>(ymd::math::fixed<31, int32_t>::from_bits(-4)).to_bits() == -1);  // corner
    static_assert(ymd::math::acos<31>(ymd::math::fixed<31, int32_t>::from_bits(-4)).to_bits() == 843314857);  // corner
    static_assert(ymd::math::asin<31>(ymd::math::fixed<31, int32_t>::from_bits(-3)).to_bits() == -1);  // corner
    static_assert(ymd::math::acos<31>(ymd::math::fixed<31, int32_t>::from_bits(-3)).to_bits() == 843314857);  // corner
    static_assert(ymd::math::asin<31>(ymd::math::fixed<31, int32_t>::from_bits(-2)).to_bits() == -1);  // corner
    static_assert(ymd::math::acos<31>(ymd::math::fixed<31, int32_t>::from_bits(-2)).to_bits() == 843314857);  // corner
    static_assert(ymd::math::asin<31>(ymd::math::fixed<31, int32_t>::from_bits(-1)).to_bits() == -1);  // corner
    static_assert(ymd::math::acos<31>(ymd::math::fixed<31, int32_t>::from_bits(-1)).to_bits() == 843314857);  // corner
    static_assert(ymd::math::asin<31>(ymd::math::fixed<31, int32_t>::from_bits(0)).to_bits() == 0);  // corner
    static_assert(ymd::math::acos<31>(ymd::math::fixed<31, int32_t>::from_bits(0)).to_bits() == 843314856);  // corner
    static_assert(ymd::math::asin<31>(ymd::math::fixed<31, int32_t>::from_bits(1)).to_bits() == 0);  // corner
    static_assert(ymd::math::acos<31>(ymd::math::fixed<31, int32_t>::from_bits(1)).to_bits() == 843314856);  // corner
    static_assert(ymd::math::asin<31>(ymd::math::fixed<31, int32_t>::from_bits(2)).to_bits() == 0);  // corner
    static_assert(ymd::math::acos<31>(ymd::math::fixed<31, int32_t>::from_bits(2)).to_bits() == 843314856);  // corner
    static_assert(ymd::math::asin<31>(ymd::math::fixed<31, int32_t>::from_bits(3)).to_bits() == 0);  // corner
    static_assert(ymd::math::acos<31>(ymd::math::fixed<31, int32_t>::from_bits(3)).to_bits() == 843314856);  // corner
    static_assert(ymd::math::asin<31>(ymd::math::fixed<31, int32_t>::from_bits(4)).to_bits() == 0);  // corner
    static_assert(ymd::math::acos<31>(ymd::math::fixed<31, int32_t>::from_bits(4)).to_bits() == 843314856);  // corner
    static_assert(ymd::math::asin<31>(ymd::math::fixed<31, int32_t>::from_bits(5)).to_bits() == 1);  // corner
    static_assert(ymd::math::acos<31>(ymd::math::fixed<31, int32_t>::from_bits(5)).to_bits() == 843314855);  // corner
    static_assert(ymd::math::asin<31>(ymd::math::fixed<31, int32_t>::from_bits(7)).to_bits() == 1);  // corner
    static_assert(ymd::math::acos<31>(ymd::math::fixed<31, int32_t>::from_bits(7)).to_bits() == 843314855);  // corner
    static_assert(ymd::math::asin<31>(ymd::math::fixed<31, int32_t>::from_bits(8)).to_bits() == 1);  // corner
    static_assert(ymd::math::acos<31>(ymd::math::fixed<31, int32_t>::from_bits(8)).to_bits() == 843314855);  // corner
    static_assert(ymd::math::asin<31>(ymd::math::fixed<31, int32_t>::from_bits(9)).to_bits() == 2);  // corner
    static_assert(ymd::math::acos<31>(ymd::math::fixed<31, int32_t>::from_bits(9)).to_bits() == 843314854);  // corner
    static_assert(ymd::math::asin<31>(ymd::math::fixed<31, int32_t>::from_bits(15)).to_bits() == 3);  // corner
    static_assert(ymd::math::acos<31>(ymd::math::fixed<31, int32_t>::from_bits(15)).to_bits() == 843314853);  // corner
    static_assert(ymd::math::asin<31>(ymd::math::fixed<31, int32_t>::from_bits(16)).to_bits() == 3);  // corner
    static_assert(ymd::math::acos<31>(ymd::math::fixed<31, int32_t>::from_bits(16)).to_bits() == 843314853);  // corner
    static_assert(ymd::math::asin<31>(ymd::math::fixed<31, int32_t>::from_bits(17)).to_bits() == 4);  // corner
    static_assert(ymd::math::acos<31>(ymd::math::fixed<31, int32_t>::from_bits(17)).to_bits() == 843314852);  // corner
    static_assert(ymd::math::asin<31>(ymd::math::fixed<31, int32_t>::from_bits(31)).to_bits() == 7);  // corner
    static_assert(ymd::math::acos<31>(ymd::math::fixed<31, int32_t>::from_bits(31)).to_bits() == 843314849);  // corner
    static_assert(ymd::math::asin<31>(ymd::math::fixed<31, int32_t>::from_bits(32)).to_bits() == 7);  // corner
    static_assert(ymd::math::acos<31>(ymd::math::fixed<31, int32_t>::from_bits(32)).to_bits() == 843314849);  // corner
    static_assert(ymd::math::asin<31>(ymd::math::fixed<31, int32_t>::from_bits(33)).to_bits() == 8);  // corner
    static_assert(ymd::math::acos<31>(ymd::math::fixed<31, int32_t>::from_bits(33)).to_bits() == 843314848);  // corner
    static_assert(ymd::math::asin<31>(ymd::math::fixed<31, int32_t>::from_bits(63)).to_bits() == 15);  // corner
    static_assert(ymd::math::acos<31>(ymd::math::fixed<31, int32_t>::from_bits(63)).to_bits() == 843314841);  // corner
    static_assert(ymd::math::asin<31>(ymd::math::fixed<31, int32_t>::from_bits(64)).to_bits() == 15);  // corner
    static_assert(ymd::math::acos<31>(ymd::math::fixed<31, int32_t>::from_bits(64)).to_bits() == 843314841);  // corner
    static_assert(ymd::math::asin<31>(ymd::math::fixed<31, int32_t>::from_bits(65)).to_bits() == 16);  // corner
    static_assert(ymd::math::acos<31>(ymd::math::fixed<31, int32_t>::from_bits(65)).to_bits() == 843314840);  // corner
    static_assert(ymd::math::asin<31>(ymd::math::fixed<31, int32_t>::from_bits(127)).to_bits() == 31);  // corner
    static_assert(ymd::math::acos<31>(ymd::math::fixed<31, int32_t>::from_bits(127)).to_bits() == 843314825);  // corner
    static_assert(ymd::math::asin<31>(ymd::math::fixed<31, int32_t>::from_bits(128)).to_bits() == 31);  // corner
    static_assert(ymd::math::acos<31>(ymd::math::fixed<31, int32_t>::from_bits(128)).to_bits() == 843314825);  // corner
    static_assert(ymd::math::asin<31>(ymd::math::fixed<31, int32_t>::from_bits(129)).to_bits() == 32);  // corner
    static_assert(ymd::math::acos<31>(ymd::math::fixed<31, int32_t>::from_bits(129)).to_bits() == 843314824);  // corner
    static_assert(ymd::math::asin<31>(ymd::math::fixed<31, int32_t>::from_bits(255)).to_bits() == 63);  // corner
    static_assert(ymd::math::acos<31>(ymd::math::fixed<31, int32_t>::from_bits(255)).to_bits() == 843314793);  // corner
    static_assert(ymd::math::asin<31>(ymd::math::fixed<31, int32_t>::from_bits(256)).to_bits() == 63);  // corner
    static_assert(ymd::math::acos<31>(ymd::math::fixed<31, int32_t>::from_bits(256)).to_bits() == 843314793);  // corner
    static_assert(ymd::math::asin<31>(ymd::math::fixed<31, int32_t>::from_bits(257)).to_bits() == 64);  // corner
    static_assert(ymd::math::acos<31>(ymd::math::fixed<31, int32_t>::from_bits(257)).to_bits() == 843314792);  // corner
    static_assert(ymd::math::asin<31>(ymd::math::fixed<31, int32_t>::from_bits(511)).to_bits() == 127);  // corner
    static_assert(ymd::math::acos<31>(ymd::math::fixed<31, int32_t>::from_bits(511)).to_bits() == 843314729);  // corner
    static_assert(ymd::math::asin<31>(ymd::math::fixed<31, int32_t>::from_bits(512)).to_bits() == 127);  // corner
    static_assert(ymd::math::acos<31>(ymd::math::fixed<31, int32_t>::from_bits(512)).to_bits() == 843314729);  // corner
    static_assert(ymd::math::asin<31>(ymd::math::fixed<31, int32_t>::from_bits(513)).to_bits() == 128);  // corner
    static_assert(ymd::math::acos<31>(ymd::math::fixed<31, int32_t>::from_bits(513)).to_bits() == 843314728);  // corner
    static_assert(ymd::math::asin<31>(ymd::math::fixed<31, int32_t>::from_bits(1023)).to_bits() == 255);  // corner
    static_assert(ymd::math::acos<31>(ymd::math::fixed<31, int32_t>::from_bits(1023)).to_bits() == 843314601);  // corner
    static_assert(ymd::math::asin<31>(ymd::math::fixed<31, int32_t>::from_bits(1024)).to_bits() == 255);  // corner
    static_assert(ymd::math::acos<31>(ymd::math::fixed<31, int32_t>::from_bits(1024)).to_bits() == 843314601);  // corner
    static_assert(ymd::math::asin<31>(ymd::math::fixed<31, int32_t>::from_bits(1025)).to_bits() == 256);  // corner
    static_assert(ymd::math::acos<31>(ymd::math::fixed<31, int32_t>::from_bits(1025)).to_bits() == 843314600);  // corner
    static_assert(ymd::math::asin<31>(ymd::math::fixed<31, int32_t>::from_bits(2047)).to_bits() == 511);  // corner
    static_assert(ymd::math::acos<31>(ymd::math::fixed<31, int32_t>::from_bits(2047)).to_bits() == 843314345);  // corner
    static_assert(ymd::math::asin<31>(ymd::math::fixed<31, int32_t>::from_bits(2048)).to_bits() == 511);  // corner
    static_assert(ymd::math::acos<31>(ymd::math::fixed<31, int32_t>::from_bits(2048)).to_bits() == 843314345);  // corner
    static_assert(ymd::math::asin<31>(ymd::math::fixed<31, int32_t>::from_bits(2049)).to_bits() == 512);  // corner
    static_assert(ymd::math::acos<31>(ymd::math::fixed<31, int32_t>::from_bits(2049)).to_bits() == 843314344);  // corner
    static_assert(ymd::math::asin<31>(ymd::math::fixed<31, int32_t>::from_bits(4095)).to_bits() == 1023);  // corner
    static_assert(ymd::math::acos<31>(ymd::math::fixed<31, int32_t>::from_bits(4095)).to_bits() == 843313833);  // corner
    static_assert(ymd::math::asin<31>(ymd::math::fixed<31, int32_t>::from_bits(4096)).to_bits() == 1023);  // corner
    static_assert(ymd::math::acos<31>(ymd::math::fixed<31, int32_t>::from_bits(4096)).to_bits() == 843313833);  // corner
    static_assert(ymd::math::asin<31>(ymd::math::fixed<31, int32_t>::from_bits(4097)).to_bits() == 1024);  // corner
    static_assert(ymd::math::acos<31>(ymd::math::fixed<31, int32_t>::from_bits(4097)).to_bits() == 843313832);  // corner
    static_assert(ymd::math::asin<31>(ymd::math::fixed<31, int32_t>::from_bits(8191)).to_bits() == 2047);  // corner
    static_assert(ymd::math::acos<31>(ymd::math::fixed<31, int32_t>::from_bits(8191)).to_bits() == 843312809);  // corner
    static_assert(ymd::math::asin<31>(ymd::math::fixed<31, int32_t>::from_bits(8192)).to_bits() == 2047);  // corner
    static_assert(ymd::math::acos<31>(ymd::math::fixed<31, int32_t>::from_bits(8192)).to_bits() == 843312809);  // corner
    static_assert(ymd::math::asin<31>(ymd::math::fixed<31, int32_t>::from_bits(8193)).to_bits() == 2048);  // corner
    static_assert(ymd::math::acos<31>(ymd::math::fixed<31, int32_t>::from_bits(8193)).to_bits() == 843312808);  // corner
    static_assert(ymd::math::asin<31>(ymd::math::fixed<31, int32_t>::from_bits(16383)).to_bits() == 4095);  // corner
    static_assert(ymd::math::acos<31>(ymd::math::fixed<31, int32_t>::from_bits(16383)).to_bits() == 843310761);  // corner
    static_assert(ymd::math::asin<31>(ymd::math::fixed<31, int32_t>::from_bits(16384)).to_bits() == 4095);  // corner
    static_assert(ymd::math::acos<31>(ymd::math::fixed<31, int32_t>::from_bits(16384)).to_bits() == 843310761);  // corner
    static_assert(ymd::math::asin<31>(ymd::math::fixed<31, int32_t>::from_bits(16385)).to_bits() == 4096);  // corner
    static_assert(ymd::math::acos<31>(ymd::math::fixed<31, int32_t>::from_bits(16385)).to_bits() == 843310760);  // corner
    static_assert(ymd::math::asin<31>(ymd::math::fixed<31, int32_t>::from_bits(32767)).to_bits() == 8191);  // corner
    static_assert(ymd::math::acos<31>(ymd::math::fixed<31, int32_t>::from_bits(32767)).to_bits() == 843306665);  // corner
    static_assert(ymd::math::asin<31>(ymd::math::fixed<31, int32_t>::from_bits(32768)).to_bits() == 8191);  // corner
    static_assert(ymd::math::acos<31>(ymd::math::fixed<31, int32_t>::from_bits(32768)).to_bits() == 843306665);  // corner
    static_assert(ymd::math::asin<31>(ymd::math::fixed<31, int32_t>::from_bits(32769)).to_bits() == 8192);  // corner
    static_assert(ymd::math::acos<31>(ymd::math::fixed<31, int32_t>::from_bits(32769)).to_bits() == 843306664);  // corner
    static_assert(ymd::math::asin<31>(ymd::math::fixed<31, int32_t>::from_bits(65535)).to_bits() == 16383);  // corner
    static_assert(ymd::math::acos<31>(ymd::math::fixed<31, int32_t>::from_bits(65535)).to_bits() == 843298473);  // corner
    static_assert(ymd::math::asin<31>(ymd::math::fixed<31, int32_t>::from_bits(65536)).to_bits() == 16383);  // corner
    static_assert(ymd::math::acos<31>(ymd::math::fixed<31, int32_t>::from_bits(65536)).to_bits() == 843298473);  // corner
    static_assert(ymd::math::asin<31>(ymd::math::fixed<31, int32_t>::from_bits(65537)).to_bits() == 16384);  // corner
    static_assert(ymd::math::acos<31>(ymd::math::fixed<31, int32_t>::from_bits(65537)).to_bits() == 843298472);  // corner
    static_assert(ymd::math::asin<31>(ymd::math::fixed<31, int32_t>::from_bits(131071)).to_bits() == 32767);  // corner
    static_assert(ymd::math::acos<31>(ymd::math::fixed<31, int32_t>::from_bits(131071)).to_bits() == 843282089);  // corner
    static_assert(ymd::math::asin<31>(ymd::math::fixed<31, int32_t>::from_bits(131072)).to_bits() == 32767);  // corner
    static_assert(ymd::math::acos<31>(ymd::math::fixed<31, int32_t>::from_bits(131072)).to_bits() == 843282089);  // corner
    static_assert(ymd::math::asin<31>(ymd::math::fixed<31, int32_t>::from_bits(131073)).to_bits() == 32768);  // corner
    static_assert(ymd::math::acos<31>(ymd::math::fixed<31, int32_t>::from_bits(131073)).to_bits() == 843282088);  // corner
    static_assert(ymd::math::asin<31>(ymd::math::fixed<31, int32_t>::from_bits(262143)).to_bits() == 65535);  // corner
    static_assert(ymd::math::acos<31>(ymd::math::fixed<31, int32_t>::from_bits(262143)).to_bits() == 843249321);  // corner
    static_assert(ymd::math::asin<31>(ymd::math::fixed<31, int32_t>::from_bits(262144)).to_bits() == 65535);  // corner
    static_assert(ymd::math::acos<31>(ymd::math::fixed<31, int32_t>::from_bits(262144)).to_bits() == 843249321);  // corner
    static_assert(ymd::math::asin<31>(ymd::math::fixed<31, int32_t>::from_bits(262145)).to_bits() == 65536);  // corner
    static_assert(ymd::math::acos<31>(ymd::math::fixed<31, int32_t>::from_bits(262145)).to_bits() == 843249320);  // corner
    static_assert(ymd::math::asin<31>(ymd::math::fixed<31, int32_t>::from_bits(524287)).to_bits() == 131071);  // corner
    static_assert(ymd::math::acos<31>(ymd::math::fixed<31, int32_t>::from_bits(524287)).to_bits() == 843183785);  // corner
    static_assert(ymd::math::asin<31>(ymd::math::fixed<31, int32_t>::from_bits(524288)).to_bits() == 131072);  // corner
    static_assert(ymd::math::acos<31>(ymd::math::fixed<31, int32_t>::from_bits(524288)).to_bits() == 843183784);  // corner
    static_assert(ymd::math::asin<31>(ymd::math::fixed<31, int32_t>::from_bits(524289)).to_bits() == 131072);  // corner
    static_assert(ymd::math::acos<31>(ymd::math::fixed<31, int32_t>::from_bits(524289)).to_bits() == 843183784);  // corner
    static_assert(ymd::math::asin<31>(ymd::math::fixed<31, int32_t>::from_bits(1048575)).to_bits() == 262143);  // corner
    static_assert(ymd::math::acos<31>(ymd::math::fixed<31, int32_t>::from_bits(1048575)).to_bits() == 843052713);  // corner
    static_assert(ymd::math::asin<31>(ymd::math::fixed<31, int32_t>::from_bits(1048576)).to_bits() == 262144);  // corner
    static_assert(ymd::math::acos<31>(ymd::math::fixed<31, int32_t>::from_bits(1048576)).to_bits() == 843052712);  // corner
    static_assert(ymd::math::asin<31>(ymd::math::fixed<31, int32_t>::from_bits(1048577)).to_bits() == 262144);  // corner
    static_assert(ymd::math::acos<31>(ymd::math::fixed<31, int32_t>::from_bits(1048577)).to_bits() == 843052712);  // corner
    static_assert(ymd::math::asin<31>(ymd::math::fixed<31, int32_t>::from_bits(2097151)).to_bits() == 524287);  // corner
    static_assert(ymd::math::acos<31>(ymd::math::fixed<31, int32_t>::from_bits(2097151)).to_bits() == 842790569);  // corner
    static_assert(ymd::math::asin<31>(ymd::math::fixed<31, int32_t>::from_bits(2097152)).to_bits() == 524288);  // corner
    static_assert(ymd::math::acos<31>(ymd::math::fixed<31, int32_t>::from_bits(2097152)).to_bits() == 842790568);  // corner
    static_assert(ymd::math::asin<31>(ymd::math::fixed<31, int32_t>::from_bits(2097153)).to_bits() == 524288);  // corner
    static_assert(ymd::math::acos<31>(ymd::math::fixed<31, int32_t>::from_bits(2097153)).to_bits() == 842790568);  // corner
    static_assert(ymd::math::asin<31>(ymd::math::fixed<31, int32_t>::from_bits(4194303)).to_bits() == 1048576);  // corner
    static_assert(ymd::math::acos<31>(ymd::math::fixed<31, int32_t>::from_bits(4194303)).to_bits() == 842266280);  // corner
    static_assert(ymd::math::asin<31>(ymd::math::fixed<31, int32_t>::from_bits(4194304)).to_bits() == 1048576);  // corner
    static_assert(ymd::math::acos<31>(ymd::math::fixed<31, int32_t>::from_bits(4194304)).to_bits() == 842266280);  // corner
    static_assert(ymd::math::asin<31>(ymd::math::fixed<31, int32_t>::from_bits(4194305)).to_bits() == 1048576);  // corner
    static_assert(ymd::math::acos<31>(ymd::math::fixed<31, int32_t>::from_bits(4194305)).to_bits() == 842266280);  // corner
    static_assert(ymd::math::asin<31>(ymd::math::fixed<31, int32_t>::from_bits(8388607)).to_bits() == 2097157);  // corner
    static_assert(ymd::math::acos<31>(ymd::math::fixed<31, int32_t>::from_bits(8388607)).to_bits() == 841217699);  // corner
    static_assert(ymd::math::asin<31>(ymd::math::fixed<31, int32_t>::from_bits(8388608)).to_bits() == 2097157);  // corner
    static_assert(ymd::math::acos<31>(ymd::math::fixed<31, int32_t>::from_bits(8388608)).to_bits() == 841217699);  // corner
    static_assert(ymd::math::asin<31>(ymd::math::fixed<31, int32_t>::from_bits(8388609)).to_bits() == 2097157);  // corner
    static_assert(ymd::math::acos<31>(ymd::math::fixed<31, int32_t>::from_bits(8388609)).to_bits() == 841217699);  // corner
    static_assert(ymd::math::asin<31>(ymd::math::fixed<31, int32_t>::from_bits(16777215)).to_bits() == 4194346);  // corner
    static_assert(ymd::math::acos<31>(ymd::math::fixed<31, int32_t>::from_bits(16777215)).to_bits() == 839120510);  // corner
    static_assert(ymd::math::asin<31>(ymd::math::fixed<31, int32_t>::from_bits(16777216)).to_bits() == 4194346);  // corner
    static_assert(ymd::math::acos<31>(ymd::math::fixed<31, int32_t>::from_bits(16777216)).to_bits() == 839120510);  // corner
    static_assert(ymd::math::asin<31>(ymd::math::fixed<31, int32_t>::from_bits(16777217)).to_bits() == 4194346);  // corner
    static_assert(ymd::math::acos<31>(ymd::math::fixed<31, int32_t>::from_bits(16777217)).to_bits() == 839120510);  // corner
    static_assert(ymd::math::asin<31>(ymd::math::fixed<31, int32_t>::from_bits(33554431)).to_bits() == 8388949);  // corner
    static_assert(ymd::math::acos<31>(ymd::math::fixed<31, int32_t>::from_bits(33554431)).to_bits() == 834925907);  // corner
    static_assert(ymd::math::asin<31>(ymd::math::fixed<31, int32_t>::from_bits(33554432)).to_bits() == 8388949);  // corner
    static_assert(ymd::math::acos<31>(ymd::math::fixed<31, int32_t>::from_bits(33554432)).to_bits() == 834925907);  // corner
    static_assert(ymd::math::asin<31>(ymd::math::fixed<31, int32_t>::from_bits(33554433)).to_bits() == 8388949);  // corner
    static_assert(ymd::math::acos<31>(ymd::math::fixed<31, int32_t>::from_bits(33554433)).to_bits() == 834925907);  // corner
    static_assert(ymd::math::asin<31>(ymd::math::fixed<31, int32_t>::from_bits(67108863)).to_bits() == 16779947);  // corner
    static_assert(ymd::math::acos<31>(ymd::math::fixed<31, int32_t>::from_bits(67108863)).to_bits() == 826534909);  // corner
    static_assert(ymd::math::asin<31>(ymd::math::fixed<31, int32_t>::from_bits(67108864)).to_bits() == 16779947);  // corner
    static_assert(ymd::math::acos<31>(ymd::math::fixed<31, int32_t>::from_bits(67108864)).to_bits() == 826534909);  // corner
    static_assert(ymd::math::asin<31>(ymd::math::fixed<31, int32_t>::from_bits(67108865)).to_bits() == 16779948);  // corner
    static_assert(ymd::math::acos<31>(ymd::math::fixed<31, int32_t>::from_bits(67108865)).to_bits() == 826534908);  // corner
    static_assert(ymd::math::asin<31>(ymd::math::fixed<31, int32_t>::from_bits(134217727)).to_bits() == 33576315);  // corner
    static_assert(ymd::math::acos<31>(ymd::math::fixed<31, int32_t>::from_bits(134217727)).to_bits() == 809738541);  // corner
    static_assert(ymd::math::asin<31>(ymd::math::fixed<31, int32_t>::from_bits(134217728)).to_bits() == 33576316);  // corner
    static_assert(ymd::math::acos<31>(ymd::math::fixed<31, int32_t>::from_bits(134217728)).to_bits() == 809738540);  // corner
    static_assert(ymd::math::asin<31>(ymd::math::fixed<31, int32_t>::from_bits(134217729)).to_bits() == 33576316);  // corner
    static_assert(ymd::math::acos<31>(ymd::math::fixed<31, int32_t>::from_bits(134217729)).to_bits() == 809738540);  // corner
    static_assert(ymd::math::asin<31>(ymd::math::fixed<31, int32_t>::from_bits(268435455)).to_bits() == 67284867);  // corner
    static_assert(ymd::math::acos<31>(ymd::math::fixed<31, int32_t>::from_bits(268435455)).to_bits() == 776029989);  // corner
    static_assert(ymd::math::asin<31>(ymd::math::fixed<31, int32_t>::from_bits(268435456)).to_bits() == 67284867);  // corner
    static_assert(ymd::math::acos<31>(ymd::math::fixed<31, int32_t>::from_bits(268435456)).to_bits() == 776029989);  // corner
    static_assert(ymd::math::asin<31>(ymd::math::fixed<31, int32_t>::from_bits(268435457)).to_bits() == 67284867);  // corner
    static_assert(ymd::math::acos<31>(ymd::math::fixed<31, int32_t>::from_bits(268435457)).to_bits() == 776029989);  // corner
    static_assert(ymd::math::asin<31>(ymd::math::fixed<31, int32_t>::from_bits(536870911)).to_bits() == 135656678);  // corner
    static_assert(ymd::math::acos<31>(ymd::math::fixed<31, int32_t>::from_bits(536870911)).to_bits() == 707658178);  // corner
    static_assert(ymd::math::asin<31>(ymd::math::fixed<31, int32_t>::from_bits(536870912)).to_bits() == 135656678);  // corner
    static_assert(ymd::math::acos<31>(ymd::math::fixed<31, int32_t>::from_bits(536870912)).to_bits() == 707658178);  // corner
    static_assert(ymd::math::asin<31>(ymd::math::fixed<31, int32_t>::from_bits(536870913)).to_bits() == 135656679);  // corner
    static_assert(ymd::math::acos<31>(ymd::math::fixed<31, int32_t>::from_bits(536870913)).to_bits() == 707658177);  // corner
    static_assert(ymd::math::asin<31>(ymd::math::fixed<31, int32_t>::from_bits(1073741823)).to_bits() == 281104951);  // corner
    static_assert(ymd::math::acos<31>(ymd::math::fixed<31, int32_t>::from_bits(1073741823)).to_bits() == 562209905);  // corner
    static_assert(ymd::math::asin<31>(ymd::math::fixed<31, int32_t>::from_bits(1073741824)).to_bits() == 281104952);  // corner
    static_assert(ymd::math::acos<31>(ymd::math::fixed<31, int32_t>::from_bits(1073741824)).to_bits() == 562209904);  // corner
    static_assert(ymd::math::asin<31>(ymd::math::fixed<31, int32_t>::from_bits(1073741825)).to_bits() == 281104954);  // corner
    static_assert(ymd::math::acos<31>(ymd::math::fixed<31, int32_t>::from_bits(1073741825)).to_bits() == 562209902);  // corner
    static_assert(ymd::math::asin<31>(ymd::math::fixed<31, int32_t>::from_bits(2139095040)).to_bits() == 795846264);  // corner
    static_assert(ymd::math::acos<31>(ymd::math::fixed<31, int32_t>::from_bits(2139095040)).to_bits() == 47468592);  // corner
    static_assert(ymd::math::asin<31>(ymd::math::fixed<31, int32_t>::from_bits(2146959360)).to_bits() == 831451332);  // corner
    static_assert(ymd::math::acos<31>(ymd::math::fixed<31, int32_t>::from_bits(2146959360)).to_bits() == 11863524);  // corner
    static_assert(ymd::math::asin<31>(ymd::math::fixed<31, int32_t>::from_bits(2147481600)).to_bits() == 842573402);  // corner
    static_assert(ymd::math::acos<31>(ymd::math::fixed<31, int32_t>::from_bits(2147481600)).to_bits() == 741454);  // corner
    static_assert(ymd::math::asin<31>(ymd::math::fixed<31, int32_t>::from_bits(2147483645)).to_bits() == 843286480);  // corner
    static_assert(ymd::math::acos<31>(ymd::math::fixed<31, int32_t>::from_bits(2147483645)).to_bits() == 28376);  // corner
    static_assert(ymd::math::asin<31>(ymd::math::fixed<31, int32_t>::from_bits(2147483646)).to_bits() == 843291686);  // corner
    static_assert(ymd::math::acos<31>(ymd::math::fixed<31, int32_t>::from_bits(2147483646)).to_bits() == 23170);  // corner
    static_assert(ymd::math::asin<31>(ymd::math::fixed<31, int32_t>::from_bits(2147483647)).to_bits() == 843298474);  // corner
    static_assert(ymd::math::acos<31>(ymd::math::fixed<31, int32_t>::from_bits(2147483647)).to_bits() == 16382);  // corner

// ============ asin/acos<32> ============
    static_assert(ymd::math::asin<32>(ymd::math::fixed<32, int32_t>::from_bits(1)).to_bits() == 0);  // corner
    static_assert(ymd::math::acos<32>(ymd::math::fixed<32, int32_t>::from_bits(1)).to_bits() == 843314856);  // corner
    static_assert(ymd::math::asin<32>(ymd::math::fixed<32, int32_t>::from_bits(2)).to_bits() == 0);  // corner
    static_assert(ymd::math::acos<32>(ymd::math::fixed<32, int32_t>::from_bits(2)).to_bits() == 843314856);  // corner
    static_assert(ymd::math::asin<32>(ymd::math::fixed<32, int32_t>::from_bits(3)).to_bits() == 0);  // corner
    static_assert(ymd::math::acos<32>(ymd::math::fixed<32, int32_t>::from_bits(3)).to_bits() == 843314856);  // corner
    static_assert(ymd::math::asin<32>(ymd::math::fixed<32, int32_t>::from_bits(4096)).to_bits() == 511);  // corner
    static_assert(ymd::math::acos<32>(ymd::math::fixed<32, int32_t>::from_bits(4096)).to_bits() == 843314345);  // corner
    static_assert(ymd::math::asin<32>(ymd::math::fixed<32, int32_t>::from_bits(1048576)).to_bits() == 131072);  // corner
    static_assert(ymd::math::acos<32>(ymd::math::fixed<32, int32_t>::from_bits(1048576)).to_bits() == 843183784);  // corner
    static_assert(ymd::math::asin<32>(ymd::math::fixed<32, int32_t>::from_bits(16777216)).to_bits() == 2097157);  // corner
    static_assert(ymd::math::acos<32>(ymd::math::fixed<32, int32_t>::from_bits(16777216)).to_bits() == 841217699);  // corner
    static_assert(ymd::math::asin<32>(ymd::math::fixed<32, int32_t>::from_bits(2147483647)).to_bits() == 281104951);  // corner
    static_assert(ymd::math::acos<32>(ymd::math::fixed<32, int32_t>::from_bits(2147483647)).to_bits() == 562209905);  // corner
    static_assert(ymd::math::asin<32>(ymd::math::fixed<32, int32_t>::from_bits(-2147483648)).to_bits() == -281104953);  // corner
    static_assert(ymd::math::acos<32>(ymd::math::fixed<32, int32_t>::from_bits(-2147483648)).to_bits() == 1124419809);  // corner
    static_assert(ymd::math::asin<32>(ymd::math::fixed<32, int32_t>::from_bits(-2147483647)).to_bits() == -281104952);  // corner
    static_assert(ymd::math::acos<32>(ymd::math::fixed<32, int32_t>::from_bits(-2147483647)).to_bits() == 1124419808);  // corner
    static_assert(ymd::math::asin<32>(ymd::math::fixed<32, int32_t>::from_bits(-1073741825)).to_bits() == -135656679);  // corner
    static_assert(ymd::math::acos<32>(ymd::math::fixed<32, int32_t>::from_bits(-1073741825)).to_bits() == 978971535);  // corner
    static_assert(ymd::math::asin<32>(ymd::math::fixed<32, int32_t>::from_bits(-1073741824)).to_bits() == -135656679);  // corner
    static_assert(ymd::math::acos<32>(ymd::math::fixed<32, int32_t>::from_bits(-1073741824)).to_bits() == 978971535);  // corner
    static_assert(ymd::math::asin<32>(ymd::math::fixed<32, int32_t>::from_bits(-1073741823)).to_bits() == -135656680);  // corner
    static_assert(ymd::math::acos<32>(ymd::math::fixed<32, int32_t>::from_bits(-1073741823)).to_bits() == 978971536);  // corner
    static_assert(ymd::math::asin<32>(ymd::math::fixed<32, int32_t>::from_bits(-536870913)).to_bits() == -67284868);  // corner
    static_assert(ymd::math::acos<32>(ymd::math::fixed<32, int32_t>::from_bits(-536870913)).to_bits() == 910599724);  // corner
    static_assert(ymd::math::asin<32>(ymd::math::fixed<32, int32_t>::from_bits(-536870912)).to_bits() == -67284868);  // corner
    static_assert(ymd::math::acos<32>(ymd::math::fixed<32, int32_t>::from_bits(-536870912)).to_bits() == 910599724);  // corner
    static_assert(ymd::math::asin<32>(ymd::math::fixed<32, int32_t>::from_bits(-536870911)).to_bits() == -67284868);  // corner
    static_assert(ymd::math::acos<32>(ymd::math::fixed<32, int32_t>::from_bits(-536870911)).to_bits() == 910599724);  // corner
    static_assert(ymd::math::asin<32>(ymd::math::fixed<32, int32_t>::from_bits(-268435457)).to_bits() == -33576317);  // corner
    static_assert(ymd::math::acos<32>(ymd::math::fixed<32, int32_t>::from_bits(-268435457)).to_bits() == 876891173);  // corner
    static_assert(ymd::math::asin<32>(ymd::math::fixed<32, int32_t>::from_bits(-268435456)).to_bits() == -33576317);  // corner
    static_assert(ymd::math::acos<32>(ymd::math::fixed<32, int32_t>::from_bits(-268435456)).to_bits() == 876891173);  // corner
    static_assert(ymd::math::asin<32>(ymd::math::fixed<32, int32_t>::from_bits(-268435455)).to_bits() == -33576316);  // corner
    static_assert(ymd::math::acos<32>(ymd::math::fixed<32, int32_t>::from_bits(-268435455)).to_bits() == 876891172);  // corner
    static_assert(ymd::math::asin<32>(ymd::math::fixed<32, int32_t>::from_bits(-134217729)).to_bits() == -16779948);  // corner
    static_assert(ymd::math::acos<32>(ymd::math::fixed<32, int32_t>::from_bits(-134217729)).to_bits() == 860094804);  // corner
    static_assert(ymd::math::asin<32>(ymd::math::fixed<32, int32_t>::from_bits(-134217728)).to_bits() == -16779948);  // corner
    static_assert(ymd::math::acos<32>(ymd::math::fixed<32, int32_t>::from_bits(-134217728)).to_bits() == 860094804);  // corner
    static_assert(ymd::math::asin<32>(ymd::math::fixed<32, int32_t>::from_bits(-134217727)).to_bits() == -16779948);  // corner
    static_assert(ymd::math::acos<32>(ymd::math::fixed<32, int32_t>::from_bits(-134217727)).to_bits() == 860094804);  // corner
    static_assert(ymd::math::asin<32>(ymd::math::fixed<32, int32_t>::from_bits(-67108865)).to_bits() == -8388950);  // corner
    static_assert(ymd::math::acos<32>(ymd::math::fixed<32, int32_t>::from_bits(-67108865)).to_bits() == 851703806);  // corner
    static_assert(ymd::math::asin<32>(ymd::math::fixed<32, int32_t>::from_bits(-67108864)).to_bits() == -8388950);  // corner
    static_assert(ymd::math::acos<32>(ymd::math::fixed<32, int32_t>::from_bits(-67108864)).to_bits() == 851703806);  // corner
    static_assert(ymd::math::asin<32>(ymd::math::fixed<32, int32_t>::from_bits(-67108863)).to_bits() == -8388950);  // corner
    static_assert(ymd::math::acos<32>(ymd::math::fixed<32, int32_t>::from_bits(-67108863)).to_bits() == 851703806);  // corner
    static_assert(ymd::math::asin<32>(ymd::math::fixed<32, int32_t>::from_bits(-33554433)).to_bits() == -4194347);  // corner
    static_assert(ymd::math::acos<32>(ymd::math::fixed<32, int32_t>::from_bits(-33554433)).to_bits() == 847509203);  // corner
    static_assert(ymd::math::asin<32>(ymd::math::fixed<32, int32_t>::from_bits(-33554432)).to_bits() == -4194347);  // corner
    static_assert(ymd::math::acos<32>(ymd::math::fixed<32, int32_t>::from_bits(-33554432)).to_bits() == 847509203);  // corner
    static_assert(ymd::math::asin<32>(ymd::math::fixed<32, int32_t>::from_bits(-33554431)).to_bits() == -4194347);  // corner
    static_assert(ymd::math::acos<32>(ymd::math::fixed<32, int32_t>::from_bits(-33554431)).to_bits() == 847509203);  // corner
    static_assert(ymd::math::asin<32>(ymd::math::fixed<32, int32_t>::from_bits(-16777217)).to_bits() == -2097158);  // corner
    static_assert(ymd::math::acos<32>(ymd::math::fixed<32, int32_t>::from_bits(-16777217)).to_bits() == 845412014);  // corner
    static_assert(ymd::math::asin<32>(ymd::math::fixed<32, int32_t>::from_bits(-16777216)).to_bits() == -2097158);  // corner
    static_assert(ymd::math::acos<32>(ymd::math::fixed<32, int32_t>::from_bits(-16777216)).to_bits() == 845412014);  // corner
    static_assert(ymd::math::asin<32>(ymd::math::fixed<32, int32_t>::from_bits(-16777215)).to_bits() == -2097158);  // corner
    static_assert(ymd::math::acos<32>(ymd::math::fixed<32, int32_t>::from_bits(-16777215)).to_bits() == 845412014);  // corner
    static_assert(ymd::math::asin<32>(ymd::math::fixed<32, int32_t>::from_bits(-8388609)).to_bits() == -1048577);  // corner
    static_assert(ymd::math::acos<32>(ymd::math::fixed<32, int32_t>::from_bits(-8388609)).to_bits() == 844363433);  // corner
    static_assert(ymd::math::asin<32>(ymd::math::fixed<32, int32_t>::from_bits(-8388608)).to_bits() == -1048577);  // corner
    static_assert(ymd::math::acos<32>(ymd::math::fixed<32, int32_t>::from_bits(-8388608)).to_bits() == 844363433);  // corner
    static_assert(ymd::math::asin<32>(ymd::math::fixed<32, int32_t>::from_bits(-8388607)).to_bits() == -1048577);  // corner
    static_assert(ymd::math::acos<32>(ymd::math::fixed<32, int32_t>::from_bits(-8388607)).to_bits() == 844363433);  // corner
    static_assert(ymd::math::asin<32>(ymd::math::fixed<32, int32_t>::from_bits(-4194305)).to_bits() == -524289);  // corner
    static_assert(ymd::math::acos<32>(ymd::math::fixed<32, int32_t>::from_bits(-4194305)).to_bits() == 843839145);  // corner
    static_assert(ymd::math::asin<32>(ymd::math::fixed<32, int32_t>::from_bits(-4194304)).to_bits() == -524289);  // corner
    static_assert(ymd::math::acos<32>(ymd::math::fixed<32, int32_t>::from_bits(-4194304)).to_bits() == 843839145);  // corner
    static_assert(ymd::math::asin<32>(ymd::math::fixed<32, int32_t>::from_bits(-4194303)).to_bits() == -524288);  // corner
    static_assert(ymd::math::acos<32>(ymd::math::fixed<32, int32_t>::from_bits(-4194303)).to_bits() == 843839144);  // corner
    static_assert(ymd::math::asin<32>(ymd::math::fixed<32, int32_t>::from_bits(-2097153)).to_bits() == -262145);  // corner
    static_assert(ymd::math::acos<32>(ymd::math::fixed<32, int32_t>::from_bits(-2097153)).to_bits() == 843577001);  // corner
    static_assert(ymd::math::asin<32>(ymd::math::fixed<32, int32_t>::from_bits(-2097152)).to_bits() == -262145);  // corner
    static_assert(ymd::math::acos<32>(ymd::math::fixed<32, int32_t>::from_bits(-2097152)).to_bits() == 843577001);  // corner
    static_assert(ymd::math::asin<32>(ymd::math::fixed<32, int32_t>::from_bits(-2097151)).to_bits() == -262144);  // corner
    static_assert(ymd::math::acos<32>(ymd::math::fixed<32, int32_t>::from_bits(-2097151)).to_bits() == 843577000);  // corner
    static_assert(ymd::math::asin<32>(ymd::math::fixed<32, int32_t>::from_bits(-1048577)).to_bits() == -131073);  // corner
    static_assert(ymd::math::acos<32>(ymd::math::fixed<32, int32_t>::from_bits(-1048577)).to_bits() == 843445929);  // corner
    static_assert(ymd::math::asin<32>(ymd::math::fixed<32, int32_t>::from_bits(-1048576)).to_bits() == -131073);  // corner
    static_assert(ymd::math::acos<32>(ymd::math::fixed<32, int32_t>::from_bits(-1048576)).to_bits() == 843445929);  // corner
    static_assert(ymd::math::asin<32>(ymd::math::fixed<32, int32_t>::from_bits(-1048575)).to_bits() == -131072);  // corner
    static_assert(ymd::math::acos<32>(ymd::math::fixed<32, int32_t>::from_bits(-1048575)).to_bits() == 843445928);  // corner
    static_assert(ymd::math::asin<32>(ymd::math::fixed<32, int32_t>::from_bits(-524289)).to_bits() == -65537);  // corner
    static_assert(ymd::math::acos<32>(ymd::math::fixed<32, int32_t>::from_bits(-524289)).to_bits() == 843380393);  // corner
    static_assert(ymd::math::asin<32>(ymd::math::fixed<32, int32_t>::from_bits(-524288)).to_bits() == -65536);  // corner
    static_assert(ymd::math::acos<32>(ymd::math::fixed<32, int32_t>::from_bits(-524288)).to_bits() == 843380392);  // corner
    static_assert(ymd::math::asin<32>(ymd::math::fixed<32, int32_t>::from_bits(-524287)).to_bits() == -65536);  // corner
    static_assert(ymd::math::acos<32>(ymd::math::fixed<32, int32_t>::from_bits(-524287)).to_bits() == 843380392);  // corner
    static_assert(ymd::math::asin<32>(ymd::math::fixed<32, int32_t>::from_bits(-262145)).to_bits() == -32769);  // corner
    static_assert(ymd::math::acos<32>(ymd::math::fixed<32, int32_t>::from_bits(-262145)).to_bits() == 843347625);  // corner
    static_assert(ymd::math::asin<32>(ymd::math::fixed<32, int32_t>::from_bits(-262144)).to_bits() == -32768);  // corner
    static_assert(ymd::math::acos<32>(ymd::math::fixed<32, int32_t>::from_bits(-262144)).to_bits() == 843347624);  // corner
    static_assert(ymd::math::asin<32>(ymd::math::fixed<32, int32_t>::from_bits(-262143)).to_bits() == -32768);  // corner
    static_assert(ymd::math::acos<32>(ymd::math::fixed<32, int32_t>::from_bits(-262143)).to_bits() == 843347624);  // corner
    static_assert(ymd::math::asin<32>(ymd::math::fixed<32, int32_t>::from_bits(-131073)).to_bits() == -16385);  // corner
    static_assert(ymd::math::acos<32>(ymd::math::fixed<32, int32_t>::from_bits(-131073)).to_bits() == 843331241);  // corner
    static_assert(ymd::math::asin<32>(ymd::math::fixed<32, int32_t>::from_bits(-131072)).to_bits() == -16384);  // corner
    static_assert(ymd::math::acos<32>(ymd::math::fixed<32, int32_t>::from_bits(-131072)).to_bits() == 843331240);  // corner
    static_assert(ymd::math::asin<32>(ymd::math::fixed<32, int32_t>::from_bits(-131071)).to_bits() == -16384);  // corner
    static_assert(ymd::math::acos<32>(ymd::math::fixed<32, int32_t>::from_bits(-131071)).to_bits() == 843331240);  // corner
    static_assert(ymd::math::asin<32>(ymd::math::fixed<32, int32_t>::from_bits(-65537)).to_bits() == -8193);  // corner
    static_assert(ymd::math::acos<32>(ymd::math::fixed<32, int32_t>::from_bits(-65537)).to_bits() == 843323049);  // corner
    static_assert(ymd::math::asin<32>(ymd::math::fixed<32, int32_t>::from_bits(-65536)).to_bits() == -8192);  // corner
    static_assert(ymd::math::acos<32>(ymd::math::fixed<32, int32_t>::from_bits(-65536)).to_bits() == 843323048);  // corner
    static_assert(ymd::math::asin<32>(ymd::math::fixed<32, int32_t>::from_bits(-65535)).to_bits() == -8192);  // corner
    static_assert(ymd::math::acos<32>(ymd::math::fixed<32, int32_t>::from_bits(-65535)).to_bits() == 843323048);  // corner
    static_assert(ymd::math::asin<32>(ymd::math::fixed<32, int32_t>::from_bits(-32769)).to_bits() == -4097);  // corner
    static_assert(ymd::math::acos<32>(ymd::math::fixed<32, int32_t>::from_bits(-32769)).to_bits() == 843318953);  // corner
    static_assert(ymd::math::asin<32>(ymd::math::fixed<32, int32_t>::from_bits(-32768)).to_bits() == -4096);  // corner
    static_assert(ymd::math::acos<32>(ymd::math::fixed<32, int32_t>::from_bits(-32768)).to_bits() == 843318952);  // corner
    static_assert(ymd::math::asin<32>(ymd::math::fixed<32, int32_t>::from_bits(-32767)).to_bits() == -4096);  // corner
    static_assert(ymd::math::acos<32>(ymd::math::fixed<32, int32_t>::from_bits(-32767)).to_bits() == 843318952);  // corner
    static_assert(ymd::math::asin<32>(ymd::math::fixed<32, int32_t>::from_bits(-16385)).to_bits() == -2049);  // corner
    static_assert(ymd::math::acos<32>(ymd::math::fixed<32, int32_t>::from_bits(-16385)).to_bits() == 843316905);  // corner
    static_assert(ymd::math::asin<32>(ymd::math::fixed<32, int32_t>::from_bits(-16384)).to_bits() == -2048);  // corner
    static_assert(ymd::math::acos<32>(ymd::math::fixed<32, int32_t>::from_bits(-16384)).to_bits() == 843316904);  // corner
    static_assert(ymd::math::asin<32>(ymd::math::fixed<32, int32_t>::from_bits(-16383)).to_bits() == -2048);  // corner
    static_assert(ymd::math::acos<32>(ymd::math::fixed<32, int32_t>::from_bits(-16383)).to_bits() == 843316904);  // corner
    static_assert(ymd::math::asin<32>(ymd::math::fixed<32, int32_t>::from_bits(-8193)).to_bits() == -1025);  // corner
    static_assert(ymd::math::acos<32>(ymd::math::fixed<32, int32_t>::from_bits(-8193)).to_bits() == 843315881);  // corner
    static_assert(ymd::math::asin<32>(ymd::math::fixed<32, int32_t>::from_bits(-8192)).to_bits() == -1024);  // corner
    static_assert(ymd::math::acos<32>(ymd::math::fixed<32, int32_t>::from_bits(-8192)).to_bits() == 843315880);  // corner
    static_assert(ymd::math::asin<32>(ymd::math::fixed<32, int32_t>::from_bits(-8191)).to_bits() == -1024);  // corner
    static_assert(ymd::math::acos<32>(ymd::math::fixed<32, int32_t>::from_bits(-8191)).to_bits() == 843315880);  // corner
    static_assert(ymd::math::asin<32>(ymd::math::fixed<32, int32_t>::from_bits(-4097)).to_bits() == -513);  // corner
    static_assert(ymd::math::acos<32>(ymd::math::fixed<32, int32_t>::from_bits(-4097)).to_bits() == 843315369);  // corner
    static_assert(ymd::math::asin<32>(ymd::math::fixed<32, int32_t>::from_bits(-4096)).to_bits() == -512);  // corner
    static_assert(ymd::math::acos<32>(ymd::math::fixed<32, int32_t>::from_bits(-4096)).to_bits() == 843315368);  // corner
    static_assert(ymd::math::asin<32>(ymd::math::fixed<32, int32_t>::from_bits(-4095)).to_bits() == -512);  // corner
    static_assert(ymd::math::acos<32>(ymd::math::fixed<32, int32_t>::from_bits(-4095)).to_bits() == 843315368);  // corner
    static_assert(ymd::math::asin<32>(ymd::math::fixed<32, int32_t>::from_bits(-2049)).to_bits() == -257);  // corner
    static_assert(ymd::math::acos<32>(ymd::math::fixed<32, int32_t>::from_bits(-2049)).to_bits() == 843315113);  // corner
    static_assert(ymd::math::asin<32>(ymd::math::fixed<32, int32_t>::from_bits(-2048)).to_bits() == -256);  // corner
    static_assert(ymd::math::acos<32>(ymd::math::fixed<32, int32_t>::from_bits(-2048)).to_bits() == 843315112);  // corner
    static_assert(ymd::math::asin<32>(ymd::math::fixed<32, int32_t>::from_bits(-2047)).to_bits() == -256);  // corner
    static_assert(ymd::math::acos<32>(ymd::math::fixed<32, int32_t>::from_bits(-2047)).to_bits() == 843315112);  // corner
    static_assert(ymd::math::asin<32>(ymd::math::fixed<32, int32_t>::from_bits(-1025)).to_bits() == -129);  // corner
    static_assert(ymd::math::acos<32>(ymd::math::fixed<32, int32_t>::from_bits(-1025)).to_bits() == 843314985);  // corner
    static_assert(ymd::math::asin<32>(ymd::math::fixed<32, int32_t>::from_bits(-1024)).to_bits() == -128);  // corner
    static_assert(ymd::math::acos<32>(ymd::math::fixed<32, int32_t>::from_bits(-1024)).to_bits() == 843314984);  // corner
    static_assert(ymd::math::asin<32>(ymd::math::fixed<32, int32_t>::from_bits(-1023)).to_bits() == -128);  // corner
    static_assert(ymd::math::acos<32>(ymd::math::fixed<32, int32_t>::from_bits(-1023)).to_bits() == 843314984);  // corner
    static_assert(ymd::math::asin<32>(ymd::math::fixed<32, int32_t>::from_bits(-513)).to_bits() == -65);  // corner
    static_assert(ymd::math::acos<32>(ymd::math::fixed<32, int32_t>::from_bits(-513)).to_bits() == 843314921);  // corner
    static_assert(ymd::math::asin<32>(ymd::math::fixed<32, int32_t>::from_bits(-512)).to_bits() == -64);  // corner
    static_assert(ymd::math::acos<32>(ymd::math::fixed<32, int32_t>::from_bits(-512)).to_bits() == 843314920);  // corner
    static_assert(ymd::math::asin<32>(ymd::math::fixed<32, int32_t>::from_bits(-511)).to_bits() == -64);  // corner
    static_assert(ymd::math::acos<32>(ymd::math::fixed<32, int32_t>::from_bits(-511)).to_bits() == 843314920);  // corner
    static_assert(ymd::math::asin<32>(ymd::math::fixed<32, int32_t>::from_bits(-257)).to_bits() == -33);  // corner
    static_assert(ymd::math::acos<32>(ymd::math::fixed<32, int32_t>::from_bits(-257)).to_bits() == 843314889);  // corner
    static_assert(ymd::math::asin<32>(ymd::math::fixed<32, int32_t>::from_bits(-256)).to_bits() == -32);  // corner
    static_assert(ymd::math::acos<32>(ymd::math::fixed<32, int32_t>::from_bits(-256)).to_bits() == 843314888);  // corner
    static_assert(ymd::math::asin<32>(ymd::math::fixed<32, int32_t>::from_bits(-255)).to_bits() == -32);  // corner
    static_assert(ymd::math::acos<32>(ymd::math::fixed<32, int32_t>::from_bits(-255)).to_bits() == 843314888);  // corner
    static_assert(ymd::math::asin<32>(ymd::math::fixed<32, int32_t>::from_bits(-129)).to_bits() == -17);  // corner
    static_assert(ymd::math::acos<32>(ymd::math::fixed<32, int32_t>::from_bits(-129)).to_bits() == 843314873);  // corner
    static_assert(ymd::math::asin<32>(ymd::math::fixed<32, int32_t>::from_bits(-128)).to_bits() == -16);  // corner
    static_assert(ymd::math::acos<32>(ymd::math::fixed<32, int32_t>::from_bits(-128)).to_bits() == 843314872);  // corner
    static_assert(ymd::math::asin<32>(ymd::math::fixed<32, int32_t>::from_bits(-127)).to_bits() == -16);  // corner
    static_assert(ymd::math::acos<32>(ymd::math::fixed<32, int32_t>::from_bits(-127)).to_bits() == 843314872);  // corner
    static_assert(ymd::math::asin<32>(ymd::math::fixed<32, int32_t>::from_bits(-65)).to_bits() == -9);  // corner
    static_assert(ymd::math::acos<32>(ymd::math::fixed<32, int32_t>::from_bits(-65)).to_bits() == 843314865);  // corner
    static_assert(ymd::math::asin<32>(ymd::math::fixed<32, int32_t>::from_bits(-64)).to_bits() == -8);  // corner
    static_assert(ymd::math::acos<32>(ymd::math::fixed<32, int32_t>::from_bits(-64)).to_bits() == 843314864);  // corner
    static_assert(ymd::math::asin<32>(ymd::math::fixed<32, int32_t>::from_bits(-63)).to_bits() == -8);  // corner
    static_assert(ymd::math::acos<32>(ymd::math::fixed<32, int32_t>::from_bits(-63)).to_bits() == 843314864);  // corner
    static_assert(ymd::math::asin<32>(ymd::math::fixed<32, int32_t>::from_bits(-33)).to_bits() == -5);  // corner
    static_assert(ymd::math::acos<32>(ymd::math::fixed<32, int32_t>::from_bits(-33)).to_bits() == 843314861);  // corner
    static_assert(ymd::math::asin<32>(ymd::math::fixed<32, int32_t>::from_bits(-32)).to_bits() == -4);  // corner
    static_assert(ymd::math::acos<32>(ymd::math::fixed<32, int32_t>::from_bits(-32)).to_bits() == 843314860);  // corner
    static_assert(ymd::math::asin<32>(ymd::math::fixed<32, int32_t>::from_bits(-31)).to_bits() == -4);  // corner
    static_assert(ymd::math::acos<32>(ymd::math::fixed<32, int32_t>::from_bits(-31)).to_bits() == 843314860);  // corner
    static_assert(ymd::math::asin<32>(ymd::math::fixed<32, int32_t>::from_bits(-17)).to_bits() == -3);  // corner
    static_assert(ymd::math::acos<32>(ymd::math::fixed<32, int32_t>::from_bits(-17)).to_bits() == 843314859);  // corner
    static_assert(ymd::math::asin<32>(ymd::math::fixed<32, int32_t>::from_bits(-16)).to_bits() == -2);  // corner
    static_assert(ymd::math::acos<32>(ymd::math::fixed<32, int32_t>::from_bits(-16)).to_bits() == 843314858);  // corner
    static_assert(ymd::math::asin<32>(ymd::math::fixed<32, int32_t>::from_bits(-15)).to_bits() == -2);  // corner
    static_assert(ymd::math::acos<32>(ymd::math::fixed<32, int32_t>::from_bits(-15)).to_bits() == 843314858);  // corner
    static_assert(ymd::math::asin<32>(ymd::math::fixed<32, int32_t>::from_bits(-9)).to_bits() == -2);  // corner
    static_assert(ymd::math::acos<32>(ymd::math::fixed<32, int32_t>::from_bits(-9)).to_bits() == 843314858);  // corner
    static_assert(ymd::math::asin<32>(ymd::math::fixed<32, int32_t>::from_bits(-8)).to_bits() == -1);  // corner
    static_assert(ymd::math::acos<32>(ymd::math::fixed<32, int32_t>::from_bits(-8)).to_bits() == 843314857);  // corner
    static_assert(ymd::math::asin<32>(ymd::math::fixed<32, int32_t>::from_bits(-7)).to_bits() == -1);  // corner
    static_assert(ymd::math::acos<32>(ymd::math::fixed<32, int32_t>::from_bits(-7)).to_bits() == 843314857);  // corner
    static_assert(ymd::math::asin<32>(ymd::math::fixed<32, int32_t>::from_bits(-5)).to_bits() == -1);  // corner
    static_assert(ymd::math::acos<32>(ymd::math::fixed<32, int32_t>::from_bits(-5)).to_bits() == 843314857);  // corner
    static_assert(ymd::math::asin<32>(ymd::math::fixed<32, int32_t>::from_bits(-4)).to_bits() == -1);  // corner
    static_assert(ymd::math::acos<32>(ymd::math::fixed<32, int32_t>::from_bits(-4)).to_bits() == 843314857);  // corner
    static_assert(ymd::math::asin<32>(ymd::math::fixed<32, int32_t>::from_bits(-3)).to_bits() == -1);  // corner
    static_assert(ymd::math::acos<32>(ymd::math::fixed<32, int32_t>::from_bits(-3)).to_bits() == 843314857);  // corner
    static_assert(ymd::math::asin<32>(ymd::math::fixed<32, int32_t>::from_bits(-2)).to_bits() == -1);  // corner
    static_assert(ymd::math::acos<32>(ymd::math::fixed<32, int32_t>::from_bits(-2)).to_bits() == 843314857);  // corner
    static_assert(ymd::math::asin<32>(ymd::math::fixed<32, int32_t>::from_bits(-1)).to_bits() == -1);  // corner
    static_assert(ymd::math::acos<32>(ymd::math::fixed<32, int32_t>::from_bits(-1)).to_bits() == 843314857);  // corner
    static_assert(ymd::math::asin<32>(ymd::math::fixed<32, int32_t>::from_bits(0)).to_bits() == 0);  // corner
    static_assert(ymd::math::acos<32>(ymd::math::fixed<32, int32_t>::from_bits(0)).to_bits() == 843314856);  // corner
    static_assert(ymd::math::asin<32>(ymd::math::fixed<32, int32_t>::from_bits(1)).to_bits() == 0);  // corner
    static_assert(ymd::math::acos<32>(ymd::math::fixed<32, int32_t>::from_bits(1)).to_bits() == 843314856);  // corner
    static_assert(ymd::math::asin<32>(ymd::math::fixed<32, int32_t>::from_bits(2)).to_bits() == 0);  // corner
    static_assert(ymd::math::acos<32>(ymd::math::fixed<32, int32_t>::from_bits(2)).to_bits() == 843314856);  // corner
    static_assert(ymd::math::asin<32>(ymd::math::fixed<32, int32_t>::from_bits(3)).to_bits() == 0);  // corner
    static_assert(ymd::math::acos<32>(ymd::math::fixed<32, int32_t>::from_bits(3)).to_bits() == 843314856);  // corner
    static_assert(ymd::math::asin<32>(ymd::math::fixed<32, int32_t>::from_bits(4)).to_bits() == 0);  // corner
    static_assert(ymd::math::acos<32>(ymd::math::fixed<32, int32_t>::from_bits(4)).to_bits() == 843314856);  // corner
    static_assert(ymd::math::asin<32>(ymd::math::fixed<32, int32_t>::from_bits(5)).to_bits() == 0);  // corner
    static_assert(ymd::math::acos<32>(ymd::math::fixed<32, int32_t>::from_bits(5)).to_bits() == 843314856);  // corner
    static_assert(ymd::math::asin<32>(ymd::math::fixed<32, int32_t>::from_bits(7)).to_bits() == 0);  // corner
    static_assert(ymd::math::acos<32>(ymd::math::fixed<32, int32_t>::from_bits(7)).to_bits() == 843314856);  // corner
    static_assert(ymd::math::asin<32>(ymd::math::fixed<32, int32_t>::from_bits(8)).to_bits() == 0);  // corner
    static_assert(ymd::math::acos<32>(ymd::math::fixed<32, int32_t>::from_bits(8)).to_bits() == 843314856);  // corner
    static_assert(ymd::math::asin<32>(ymd::math::fixed<32, int32_t>::from_bits(9)).to_bits() == 1);  // corner
    static_assert(ymd::math::acos<32>(ymd::math::fixed<32, int32_t>::from_bits(9)).to_bits() == 843314855);  // corner
    static_assert(ymd::math::asin<32>(ymd::math::fixed<32, int32_t>::from_bits(15)).to_bits() == 1);  // corner
    static_assert(ymd::math::acos<32>(ymd::math::fixed<32, int32_t>::from_bits(15)).to_bits() == 843314855);  // corner
    static_assert(ymd::math::asin<32>(ymd::math::fixed<32, int32_t>::from_bits(16)).to_bits() == 1);  // corner
    static_assert(ymd::math::acos<32>(ymd::math::fixed<32, int32_t>::from_bits(16)).to_bits() == 843314855);  // corner
    static_assert(ymd::math::asin<32>(ymd::math::fixed<32, int32_t>::from_bits(17)).to_bits() == 2);  // corner
    static_assert(ymd::math::acos<32>(ymd::math::fixed<32, int32_t>::from_bits(17)).to_bits() == 843314854);  // corner
    static_assert(ymd::math::asin<32>(ymd::math::fixed<32, int32_t>::from_bits(31)).to_bits() == 3);  // corner
    static_assert(ymd::math::acos<32>(ymd::math::fixed<32, int32_t>::from_bits(31)).to_bits() == 843314853);  // corner
    static_assert(ymd::math::asin<32>(ymd::math::fixed<32, int32_t>::from_bits(32)).to_bits() == 3);  // corner
    static_assert(ymd::math::acos<32>(ymd::math::fixed<32, int32_t>::from_bits(32)).to_bits() == 843314853);  // corner
    static_assert(ymd::math::asin<32>(ymd::math::fixed<32, int32_t>::from_bits(33)).to_bits() == 4);  // corner
    static_assert(ymd::math::acos<32>(ymd::math::fixed<32, int32_t>::from_bits(33)).to_bits() == 843314852);  // corner
    static_assert(ymd::math::asin<32>(ymd::math::fixed<32, int32_t>::from_bits(63)).to_bits() == 7);  // corner
    static_assert(ymd::math::acos<32>(ymd::math::fixed<32, int32_t>::from_bits(63)).to_bits() == 843314849);  // corner
    static_assert(ymd::math::asin<32>(ymd::math::fixed<32, int32_t>::from_bits(64)).to_bits() == 7);  // corner
    static_assert(ymd::math::acos<32>(ymd::math::fixed<32, int32_t>::from_bits(64)).to_bits() == 843314849);  // corner
    static_assert(ymd::math::asin<32>(ymd::math::fixed<32, int32_t>::from_bits(65)).to_bits() == 8);  // corner
    static_assert(ymd::math::acos<32>(ymd::math::fixed<32, int32_t>::from_bits(65)).to_bits() == 843314848);  // corner
    static_assert(ymd::math::asin<32>(ymd::math::fixed<32, int32_t>::from_bits(127)).to_bits() == 15);  // corner
    static_assert(ymd::math::acos<32>(ymd::math::fixed<32, int32_t>::from_bits(127)).to_bits() == 843314841);  // corner
    static_assert(ymd::math::asin<32>(ymd::math::fixed<32, int32_t>::from_bits(128)).to_bits() == 15);  // corner
    static_assert(ymd::math::acos<32>(ymd::math::fixed<32, int32_t>::from_bits(128)).to_bits() == 843314841);  // corner
    static_assert(ymd::math::asin<32>(ymd::math::fixed<32, int32_t>::from_bits(129)).to_bits() == 16);  // corner
    static_assert(ymd::math::acos<32>(ymd::math::fixed<32, int32_t>::from_bits(129)).to_bits() == 843314840);  // corner
    static_assert(ymd::math::asin<32>(ymd::math::fixed<32, int32_t>::from_bits(255)).to_bits() == 31);  // corner
    static_assert(ymd::math::acos<32>(ymd::math::fixed<32, int32_t>::from_bits(255)).to_bits() == 843314825);  // corner
    static_assert(ymd::math::asin<32>(ymd::math::fixed<32, int32_t>::from_bits(256)).to_bits() == 31);  // corner
    static_assert(ymd::math::acos<32>(ymd::math::fixed<32, int32_t>::from_bits(256)).to_bits() == 843314825);  // corner
    static_assert(ymd::math::asin<32>(ymd::math::fixed<32, int32_t>::from_bits(257)).to_bits() == 32);  // corner
    static_assert(ymd::math::acos<32>(ymd::math::fixed<32, int32_t>::from_bits(257)).to_bits() == 843314824);  // corner
    static_assert(ymd::math::asin<32>(ymd::math::fixed<32, int32_t>::from_bits(511)).to_bits() == 63);  // corner
    static_assert(ymd::math::acos<32>(ymd::math::fixed<32, int32_t>::from_bits(511)).to_bits() == 843314793);  // corner
    static_assert(ymd::math::asin<32>(ymd::math::fixed<32, int32_t>::from_bits(512)).to_bits() == 63);  // corner
    static_assert(ymd::math::acos<32>(ymd::math::fixed<32, int32_t>::from_bits(512)).to_bits() == 843314793);  // corner
    static_assert(ymd::math::asin<32>(ymd::math::fixed<32, int32_t>::from_bits(513)).to_bits() == 64);  // corner
    static_assert(ymd::math::acos<32>(ymd::math::fixed<32, int32_t>::from_bits(513)).to_bits() == 843314792);  // corner
    static_assert(ymd::math::asin<32>(ymd::math::fixed<32, int32_t>::from_bits(1023)).to_bits() == 127);  // corner
    static_assert(ymd::math::acos<32>(ymd::math::fixed<32, int32_t>::from_bits(1023)).to_bits() == 843314729);  // corner
    static_assert(ymd::math::asin<32>(ymd::math::fixed<32, int32_t>::from_bits(1024)).to_bits() == 127);  // corner
    static_assert(ymd::math::acos<32>(ymd::math::fixed<32, int32_t>::from_bits(1024)).to_bits() == 843314729);  // corner
    static_assert(ymd::math::asin<32>(ymd::math::fixed<32, int32_t>::from_bits(1025)).to_bits() == 128);  // corner
    static_assert(ymd::math::acos<32>(ymd::math::fixed<32, int32_t>::from_bits(1025)).to_bits() == 843314728);  // corner
    static_assert(ymd::math::asin<32>(ymd::math::fixed<32, int32_t>::from_bits(2047)).to_bits() == 255);  // corner
    static_assert(ymd::math::acos<32>(ymd::math::fixed<32, int32_t>::from_bits(2047)).to_bits() == 843314601);  // corner
    static_assert(ymd::math::asin<32>(ymd::math::fixed<32, int32_t>::from_bits(2048)).to_bits() == 255);  // corner
    static_assert(ymd::math::acos<32>(ymd::math::fixed<32, int32_t>::from_bits(2048)).to_bits() == 843314601);  // corner
    static_assert(ymd::math::asin<32>(ymd::math::fixed<32, int32_t>::from_bits(2049)).to_bits() == 256);  // corner
    static_assert(ymd::math::acos<32>(ymd::math::fixed<32, int32_t>::from_bits(2049)).to_bits() == 843314600);  // corner
    static_assert(ymd::math::asin<32>(ymd::math::fixed<32, int32_t>::from_bits(4095)).to_bits() == 511);  // corner
    static_assert(ymd::math::acos<32>(ymd::math::fixed<32, int32_t>::from_bits(4095)).to_bits() == 843314345);  // corner
    static_assert(ymd::math::asin<32>(ymd::math::fixed<32, int32_t>::from_bits(4096)).to_bits() == 511);  // corner
    static_assert(ymd::math::acos<32>(ymd::math::fixed<32, int32_t>::from_bits(4096)).to_bits() == 843314345);  // corner
    static_assert(ymd::math::asin<32>(ymd::math::fixed<32, int32_t>::from_bits(4097)).to_bits() == 512);  // corner
    static_assert(ymd::math::acos<32>(ymd::math::fixed<32, int32_t>::from_bits(4097)).to_bits() == 843314344);  // corner
    static_assert(ymd::math::asin<32>(ymd::math::fixed<32, int32_t>::from_bits(8191)).to_bits() == 1023);  // corner
    static_assert(ymd::math::acos<32>(ymd::math::fixed<32, int32_t>::from_bits(8191)).to_bits() == 843313833);  // corner
    static_assert(ymd::math::asin<32>(ymd::math::fixed<32, int32_t>::from_bits(8192)).to_bits() == 1023);  // corner
    static_assert(ymd::math::acos<32>(ymd::math::fixed<32, int32_t>::from_bits(8192)).to_bits() == 843313833);  // corner
    static_assert(ymd::math::asin<32>(ymd::math::fixed<32, int32_t>::from_bits(8193)).to_bits() == 1024);  // corner
    static_assert(ymd::math::acos<32>(ymd::math::fixed<32, int32_t>::from_bits(8193)).to_bits() == 843313832);  // corner
    static_assert(ymd::math::asin<32>(ymd::math::fixed<32, int32_t>::from_bits(16383)).to_bits() == 2047);  // corner
    static_assert(ymd::math::acos<32>(ymd::math::fixed<32, int32_t>::from_bits(16383)).to_bits() == 843312809);  // corner
    static_assert(ymd::math::asin<32>(ymd::math::fixed<32, int32_t>::from_bits(16384)).to_bits() == 2047);  // corner
    static_assert(ymd::math::acos<32>(ymd::math::fixed<32, int32_t>::from_bits(16384)).to_bits() == 843312809);  // corner
    static_assert(ymd::math::asin<32>(ymd::math::fixed<32, int32_t>::from_bits(16385)).to_bits() == 2048);  // corner
    static_assert(ymd::math::acos<32>(ymd::math::fixed<32, int32_t>::from_bits(16385)).to_bits() == 843312808);  // corner
    static_assert(ymd::math::asin<32>(ymd::math::fixed<32, int32_t>::from_bits(32767)).to_bits() == 4095);  // corner
    static_assert(ymd::math::acos<32>(ymd::math::fixed<32, int32_t>::from_bits(32767)).to_bits() == 843310761);  // corner
    static_assert(ymd::math::asin<32>(ymd::math::fixed<32, int32_t>::from_bits(32768)).to_bits() == 4095);  // corner
    static_assert(ymd::math::acos<32>(ymd::math::fixed<32, int32_t>::from_bits(32768)).to_bits() == 843310761);  // corner
    static_assert(ymd::math::asin<32>(ymd::math::fixed<32, int32_t>::from_bits(32769)).to_bits() == 4096);  // corner
    static_assert(ymd::math::acos<32>(ymd::math::fixed<32, int32_t>::from_bits(32769)).to_bits() == 843310760);  // corner
    static_assert(ymd::math::asin<32>(ymd::math::fixed<32, int32_t>::from_bits(65535)).to_bits() == 8191);  // corner
    static_assert(ymd::math::acos<32>(ymd::math::fixed<32, int32_t>::from_bits(65535)).to_bits() == 843306665);  // corner
    static_assert(ymd::math::asin<32>(ymd::math::fixed<32, int32_t>::from_bits(65536)).to_bits() == 8191);  // corner
    static_assert(ymd::math::acos<32>(ymd::math::fixed<32, int32_t>::from_bits(65536)).to_bits() == 843306665);  // corner
    static_assert(ymd::math::asin<32>(ymd::math::fixed<32, int32_t>::from_bits(65537)).to_bits() == 8192);  // corner
    static_assert(ymd::math::acos<32>(ymd::math::fixed<32, int32_t>::from_bits(65537)).to_bits() == 843306664);  // corner
    static_assert(ymd::math::asin<32>(ymd::math::fixed<32, int32_t>::from_bits(131071)).to_bits() == 16383);  // corner
    static_assert(ymd::math::acos<32>(ymd::math::fixed<32, int32_t>::from_bits(131071)).to_bits() == 843298473);  // corner
    static_assert(ymd::math::asin<32>(ymd::math::fixed<32, int32_t>::from_bits(131072)).to_bits() == 16383);  // corner
    static_assert(ymd::math::acos<32>(ymd::math::fixed<32, int32_t>::from_bits(131072)).to_bits() == 843298473);  // corner
    static_assert(ymd::math::asin<32>(ymd::math::fixed<32, int32_t>::from_bits(131073)).to_bits() == 16384);  // corner
    static_assert(ymd::math::acos<32>(ymd::math::fixed<32, int32_t>::from_bits(131073)).to_bits() == 843298472);  // corner
    static_assert(ymd::math::asin<32>(ymd::math::fixed<32, int32_t>::from_bits(262143)).to_bits() == 32767);  // corner
    static_assert(ymd::math::acos<32>(ymd::math::fixed<32, int32_t>::from_bits(262143)).to_bits() == 843282089);  // corner
    static_assert(ymd::math::asin<32>(ymd::math::fixed<32, int32_t>::from_bits(262144)).to_bits() == 32767);  // corner
    static_assert(ymd::math::acos<32>(ymd::math::fixed<32, int32_t>::from_bits(262144)).to_bits() == 843282089);  // corner
    static_assert(ymd::math::asin<32>(ymd::math::fixed<32, int32_t>::from_bits(262145)).to_bits() == 32768);  // corner
    static_assert(ymd::math::acos<32>(ymd::math::fixed<32, int32_t>::from_bits(262145)).to_bits() == 843282088);  // corner
    static_assert(ymd::math::asin<32>(ymd::math::fixed<32, int32_t>::from_bits(524287)).to_bits() == 65535);  // corner
    static_assert(ymd::math::acos<32>(ymd::math::fixed<32, int32_t>::from_bits(524287)).to_bits() == 843249321);  // corner
    static_assert(ymd::math::asin<32>(ymd::math::fixed<32, int32_t>::from_bits(524288)).to_bits() == 65535);  // corner
    static_assert(ymd::math::acos<32>(ymd::math::fixed<32, int32_t>::from_bits(524288)).to_bits() == 843249321);  // corner
    static_assert(ymd::math::asin<32>(ymd::math::fixed<32, int32_t>::from_bits(524289)).to_bits() == 65536);  // corner
    static_assert(ymd::math::acos<32>(ymd::math::fixed<32, int32_t>::from_bits(524289)).to_bits() == 843249320);  // corner
    static_assert(ymd::math::asin<32>(ymd::math::fixed<32, int32_t>::from_bits(1048575)).to_bits() == 131071);  // corner
    static_assert(ymd::math::acos<32>(ymd::math::fixed<32, int32_t>::from_bits(1048575)).to_bits() == 843183785);  // corner
    static_assert(ymd::math::asin<32>(ymd::math::fixed<32, int32_t>::from_bits(1048576)).to_bits() == 131072);  // corner
    static_assert(ymd::math::acos<32>(ymd::math::fixed<32, int32_t>::from_bits(1048576)).to_bits() == 843183784);  // corner
    static_assert(ymd::math::asin<32>(ymd::math::fixed<32, int32_t>::from_bits(1048577)).to_bits() == 131072);  // corner
    static_assert(ymd::math::acos<32>(ymd::math::fixed<32, int32_t>::from_bits(1048577)).to_bits() == 843183784);  // corner
    static_assert(ymd::math::asin<32>(ymd::math::fixed<32, int32_t>::from_bits(2097151)).to_bits() == 262143);  // corner
    static_assert(ymd::math::acos<32>(ymd::math::fixed<32, int32_t>::from_bits(2097151)).to_bits() == 843052713);  // corner
    static_assert(ymd::math::asin<32>(ymd::math::fixed<32, int32_t>::from_bits(2097152)).to_bits() == 262144);  // corner
    static_assert(ymd::math::acos<32>(ymd::math::fixed<32, int32_t>::from_bits(2097152)).to_bits() == 843052712);  // corner
    static_assert(ymd::math::asin<32>(ymd::math::fixed<32, int32_t>::from_bits(2097153)).to_bits() == 262144);  // corner
    static_assert(ymd::math::acos<32>(ymd::math::fixed<32, int32_t>::from_bits(2097153)).to_bits() == 843052712);  // corner
    static_assert(ymd::math::asin<32>(ymd::math::fixed<32, int32_t>::from_bits(4194303)).to_bits() == 524287);  // corner
    static_assert(ymd::math::acos<32>(ymd::math::fixed<32, int32_t>::from_bits(4194303)).to_bits() == 842790569);  // corner
    static_assert(ymd::math::asin<32>(ymd::math::fixed<32, int32_t>::from_bits(4194304)).to_bits() == 524288);  // corner
    static_assert(ymd::math::acos<32>(ymd::math::fixed<32, int32_t>::from_bits(4194304)).to_bits() == 842790568);  // corner
    static_assert(ymd::math::asin<32>(ymd::math::fixed<32, int32_t>::from_bits(4194305)).to_bits() == 524288);  // corner
    static_assert(ymd::math::acos<32>(ymd::math::fixed<32, int32_t>::from_bits(4194305)).to_bits() == 842790568);  // corner
    static_assert(ymd::math::asin<32>(ymd::math::fixed<32, int32_t>::from_bits(8388607)).to_bits() == 1048576);  // corner
    static_assert(ymd::math::acos<32>(ymd::math::fixed<32, int32_t>::from_bits(8388607)).to_bits() == 842266280);  // corner
    static_assert(ymd::math::asin<32>(ymd::math::fixed<32, int32_t>::from_bits(8388608)).to_bits() == 1048576);  // corner
    static_assert(ymd::math::acos<32>(ymd::math::fixed<32, int32_t>::from_bits(8388608)).to_bits() == 842266280);  // corner
    static_assert(ymd::math::asin<32>(ymd::math::fixed<32, int32_t>::from_bits(8388609)).to_bits() == 1048576);  // corner
    static_assert(ymd::math::acos<32>(ymd::math::fixed<32, int32_t>::from_bits(8388609)).to_bits() == 842266280);  // corner
    static_assert(ymd::math::asin<32>(ymd::math::fixed<32, int32_t>::from_bits(16777215)).to_bits() == 2097157);  // corner
    static_assert(ymd::math::acos<32>(ymd::math::fixed<32, int32_t>::from_bits(16777215)).to_bits() == 841217699);  // corner
    static_assert(ymd::math::asin<32>(ymd::math::fixed<32, int32_t>::from_bits(16777216)).to_bits() == 2097157);  // corner
    static_assert(ymd::math::acos<32>(ymd::math::fixed<32, int32_t>::from_bits(16777216)).to_bits() == 841217699);  // corner
    static_assert(ymd::math::asin<32>(ymd::math::fixed<32, int32_t>::from_bits(16777217)).to_bits() == 2097157);  // corner
    static_assert(ymd::math::acos<32>(ymd::math::fixed<32, int32_t>::from_bits(16777217)).to_bits() == 841217699);  // corner
    static_assert(ymd::math::asin<32>(ymd::math::fixed<32, int32_t>::from_bits(33554431)).to_bits() == 4194346);  // corner
    static_assert(ymd::math::acos<32>(ymd::math::fixed<32, int32_t>::from_bits(33554431)).to_bits() == 839120510);  // corner
    static_assert(ymd::math::asin<32>(ymd::math::fixed<32, int32_t>::from_bits(33554432)).to_bits() == 4194346);  // corner
    static_assert(ymd::math::acos<32>(ymd::math::fixed<32, int32_t>::from_bits(33554432)).to_bits() == 839120510);  // corner
    static_assert(ymd::math::asin<32>(ymd::math::fixed<32, int32_t>::from_bits(33554433)).to_bits() == 4194346);  // corner
    static_assert(ymd::math::acos<32>(ymd::math::fixed<32, int32_t>::from_bits(33554433)).to_bits() == 839120510);  // corner
    static_assert(ymd::math::asin<32>(ymd::math::fixed<32, int32_t>::from_bits(67108863)).to_bits() == 8388949);  // corner
    static_assert(ymd::math::acos<32>(ymd::math::fixed<32, int32_t>::from_bits(67108863)).to_bits() == 834925907);  // corner
    static_assert(ymd::math::asin<32>(ymd::math::fixed<32, int32_t>::from_bits(67108864)).to_bits() == 8388949);  // corner
    static_assert(ymd::math::acos<32>(ymd::math::fixed<32, int32_t>::from_bits(67108864)).to_bits() == 834925907);  // corner
    static_assert(ymd::math::asin<32>(ymd::math::fixed<32, int32_t>::from_bits(67108865)).to_bits() == 8388949);  // corner
    static_assert(ymd::math::acos<32>(ymd::math::fixed<32, int32_t>::from_bits(67108865)).to_bits() == 834925907);  // corner
    static_assert(ymd::math::asin<32>(ymd::math::fixed<32, int32_t>::from_bits(134217727)).to_bits() == 16779947);  // corner
    static_assert(ymd::math::acos<32>(ymd::math::fixed<32, int32_t>::from_bits(134217727)).to_bits() == 826534909);  // corner
    static_assert(ymd::math::asin<32>(ymd::math::fixed<32, int32_t>::from_bits(134217728)).to_bits() == 16779947);  // corner
    static_assert(ymd::math::acos<32>(ymd::math::fixed<32, int32_t>::from_bits(134217728)).to_bits() == 826534909);  // corner
    static_assert(ymd::math::asin<32>(ymd::math::fixed<32, int32_t>::from_bits(134217729)).to_bits() == 16779947);  // corner
    static_assert(ymd::math::acos<32>(ymd::math::fixed<32, int32_t>::from_bits(134217729)).to_bits() == 826534909);  // corner
    static_assert(ymd::math::asin<32>(ymd::math::fixed<32, int32_t>::from_bits(268435455)).to_bits() == 33576315);  // corner
    static_assert(ymd::math::acos<32>(ymd::math::fixed<32, int32_t>::from_bits(268435455)).to_bits() == 809738541);  // corner
    static_assert(ymd::math::asin<32>(ymd::math::fixed<32, int32_t>::from_bits(268435456)).to_bits() == 33576316);  // corner
    static_assert(ymd::math::acos<32>(ymd::math::fixed<32, int32_t>::from_bits(268435456)).to_bits() == 809738540);  // corner
    static_assert(ymd::math::asin<32>(ymd::math::fixed<32, int32_t>::from_bits(268435457)).to_bits() == 33576316);  // corner
    static_assert(ymd::math::acos<32>(ymd::math::fixed<32, int32_t>::from_bits(268435457)).to_bits() == 809738540);  // corner
    static_assert(ymd::math::asin<32>(ymd::math::fixed<32, int32_t>::from_bits(536870911)).to_bits() == 67284867);  // corner
    static_assert(ymd::math::acos<32>(ymd::math::fixed<32, int32_t>::from_bits(536870911)).to_bits() == 776029989);  // corner
    static_assert(ymd::math::asin<32>(ymd::math::fixed<32, int32_t>::from_bits(536870912)).to_bits() == 67284867);  // corner
    static_assert(ymd::math::acos<32>(ymd::math::fixed<32, int32_t>::from_bits(536870912)).to_bits() == 776029989);  // corner
    static_assert(ymd::math::asin<32>(ymd::math::fixed<32, int32_t>::from_bits(536870913)).to_bits() == 67284867);  // corner
    static_assert(ymd::math::acos<32>(ymd::math::fixed<32, int32_t>::from_bits(536870913)).to_bits() == 776029989);  // corner
    static_assert(ymd::math::asin<32>(ymd::math::fixed<32, int32_t>::from_bits(1073741823)).to_bits() == 135656679);  // corner
    static_assert(ymd::math::acos<32>(ymd::math::fixed<32, int32_t>::from_bits(1073741823)).to_bits() == 707658177);  // corner
    static_assert(ymd::math::asin<32>(ymd::math::fixed<32, int32_t>::from_bits(1073741824)).to_bits() == 135656678);  // corner
    static_assert(ymd::math::acos<32>(ymd::math::fixed<32, int32_t>::from_bits(1073741824)).to_bits() == 707658178);  // corner
    static_assert(ymd::math::asin<32>(ymd::math::fixed<32, int32_t>::from_bits(1073741825)).to_bits() == 135656678);  // corner
    static_assert(ymd::math::acos<32>(ymd::math::fixed<32, int32_t>::from_bits(1073741825)).to_bits() == 707658178);  // corner
    static_assert(ymd::math::asin<32>(ymd::math::fixed<32, int32_t>::from_bits(2147483647)).to_bits() == 281104951);  // corner
    static_assert(ymd::math::acos<32>(ymd::math::fixed<32, int32_t>::from_bits(2147483647)).to_bits() == 562209905);  // corner
    static_assert(ymd::math::asin<32>(ymd::math::fixed<32, int32_t>::from_bits(-2147483648)).to_bits() == -281104953);  // corner
    static_assert(ymd::math::acos<32>(ymd::math::fixed<32, int32_t>::from_bits(-2147483648)).to_bits() == 1124419809);  // corner
    static_assert(ymd::math::asin<32>(ymd::math::fixed<32, int32_t>::from_bits(-2147483647)).to_bits() == -281104952);  // corner
    static_assert(ymd::math::acos<32>(ymd::math::fixed<32, int32_t>::from_bits(-2147483647)).to_bits() == 1124419808);  // corner
    static_assert(ymd::math::asin<32>(ymd::math::fixed<32, int32_t>::from_bits(-16777216)).to_bits() == -2097158);  // corner
    static_assert(ymd::math::acos<32>(ymd::math::fixed<32, int32_t>::from_bits(-16777216)).to_bits() == 845412014);  // corner
    static_assert(ymd::math::asin<32>(ymd::math::fixed<32, int32_t>::from_bits(-1048576)).to_bits() == -131073);  // corner
    static_assert(ymd::math::acos<32>(ymd::math::fixed<32, int32_t>::from_bits(-1048576)).to_bits() == 843445929);  // corner
    static_assert(ymd::math::asin<32>(ymd::math::fixed<32, int32_t>::from_bits(-4096)).to_bits() == -512);  // corner
    static_assert(ymd::math::acos<32>(ymd::math::fixed<32, int32_t>::from_bits(-4096)).to_bits() == 843315368);  // corner
    static_assert(ymd::math::asin<32>(ymd::math::fixed<32, int32_t>::from_bits(-3)).to_bits() == -1);  // corner
    static_assert(ymd::math::acos<32>(ymd::math::fixed<32, int32_t>::from_bits(-3)).to_bits() == 843314857);  // corner
    static_assert(ymd::math::asin<32>(ymd::math::fixed<32, int32_t>::from_bits(-2)).to_bits() == -1);  // corner
    static_assert(ymd::math::acos<32>(ymd::math::fixed<32, int32_t>::from_bits(-2)).to_bits() == 843314857);  // corner
    static_assert(ymd::math::asin<32>(ymd::math::fixed<32, int32_t>::from_bits(-1)).to_bits() == -1);  // corner
    static_assert(ymd::math::acos<32>(ymd::math::fixed<32, int32_t>::from_bits(-1)).to_bits() == 843314857);  // corner


// ============ asin<16> bomb（128 点）============
constexpr bool ln_bomb_q16() {
    return true
        && ymd::math::asin<16>(ymd::math::fixed<16, int32_t>::from_bits(1101268699)).to_bits() == 843314856
        && ymd::math::asin<16>(ymd::math::fixed<16, int32_t>::from_bits(344325131)).to_bits() == 843314856
        && ymd::math::asin<16>(ymd::math::fixed<16, int32_t>::from_bits(-1915901124)).to_bits() == -843314857
        && ymd::math::asin<16>(ymd::math::fixed<16, int32_t>::from_bits(487283955)).to_bits() == 843314856
        && ymd::math::asin<16>(ymd::math::fixed<16, int32_t>::from_bits(985217184)).to_bits() == 843314856
        && ymd::math::asin<16>(ymd::math::fixed<16, int32_t>::from_bits(-1427366880)).to_bits() == -843314857
        && ymd::math::asin<16>(ymd::math::fixed<16, int32_t>::from_bits(-1700865831)).to_bits() == -843314857
        && ymd::math::asin<16>(ymd::math::fixed<16, int32_t>::from_bits(-1294305952)).to_bits() == -843314857
        && ymd::math::asin<16>(ymd::math::fixed<16, int32_t>::from_bits(1118809653)).to_bits() == 843314856
        && ymd::math::asin<16>(ymd::math::fixed<16, int32_t>::from_bits(546814267)).to_bits() == 843314856
        && ymd::math::asin<16>(ymd::math::fixed<16, int32_t>::from_bits(633097039)).to_bits() == 843314856
        && ymd::math::asin<16>(ymd::math::fixed<16, int32_t>::from_bits(2078196554)).to_bits() == 843314856
        && ymd::math::asin<16>(ymd::math::fixed<16, int32_t>::from_bits(-708181001)).to_bits() == -843314857
        && ymd::math::asin<16>(ymd::math::fixed<16, int32_t>::from_bits(-899264495)).to_bits() == -843314857
        && ymd::math::asin<16>(ymd::math::fixed<16, int32_t>::from_bits(1468837963)).to_bits() == 843314856
        && ymd::math::asin<16>(ymd::math::fixed<16, int32_t>::from_bits(-1424262874)).to_bits() == -843314857
        && ymd::math::asin<16>(ymd::math::fixed<16, int32_t>::from_bits(792740201)).to_bits() == 843314856
        && ymd::math::asin<16>(ymd::math::fixed<16, int32_t>::from_bits(487866205)).to_bits() == 843314856
        && ymd::math::asin<16>(ymd::math::fixed<16, int32_t>::from_bits(-1221225423)).to_bits() == -843314857
        && ymd::math::asin<16>(ymd::math::fixed<16, int32_t>::from_bits(-1160240178)).to_bits() == -843314857
        && ymd::math::asin<16>(ymd::math::fixed<16, int32_t>::from_bits(-277235279)).to_bits() == -843314857
        && ymd::math::asin<16>(ymd::math::fixed<16, int32_t>::from_bits(-1050205631)).to_bits() == -843314857
        && ymd::math::asin<16>(ymd::math::fixed<16, int32_t>::from_bits(-739967585)).to_bits() == -843314857
        && ymd::math::asin<16>(ymd::math::fixed<16, int32_t>::from_bits(496195469)).to_bits() == 843314856
        && ymd::math::asin<16>(ymd::math::fixed<16, int32_t>::from_bits(480753109)).to_bits() == 843314856
        && ymd::math::asin<16>(ymd::math::fixed<16, int32_t>::from_bits(-307942661)).to_bits() == -843314857
        && ymd::math::asin<16>(ymd::math::fixed<16, int32_t>::from_bits(927432934)).to_bits() == 843314856
        && ymd::math::asin<16>(ymd::math::fixed<16, int32_t>::from_bits(-1760766811)).to_bits() == -843314857
        && ymd::math::asin<16>(ymd::math::fixed<16, int32_t>::from_bits(-1514012386)).to_bits() == -843314857
        && ymd::math::asin<16>(ymd::math::fixed<16, int32_t>::from_bits(-1332021309)).to_bits() == -843314857
        && ymd::math::asin<16>(ymd::math::fixed<16, int32_t>::from_bits(-1662764227)).to_bits() == -843314857
        && ymd::math::asin<16>(ymd::math::fixed<16, int32_t>::from_bits(769270019)).to_bits() == 843314856
        && ymd::math::asin<16>(ymd::math::fixed<16, int32_t>::from_bits(2037355237)).to_bits() == 843314856
        && ymd::math::asin<16>(ymd::math::fixed<16, int32_t>::from_bits(1852575790)).to_bits() == 843314856
        && ymd::math::asin<16>(ymd::math::fixed<16, int32_t>::from_bits(972530306)).to_bits() == 843314856
        && ymd::math::asin<16>(ymd::math::fixed<16, int32_t>::from_bits(-1028695243)).to_bits() == -843314857
        && ymd::math::asin<16>(ymd::math::fixed<16, int32_t>::from_bits(-1724939165)).to_bits() == -843314857
        && ymd::math::asin<16>(ymd::math::fixed<16, int32_t>::from_bits(-439442734)).to_bits() == -843314857
        && ymd::math::asin<16>(ymd::math::fixed<16, int32_t>::from_bits(-1196677841)).to_bits() == -843314857
        && ymd::math::asin<16>(ymd::math::fixed<16, int32_t>::from_bits(1229532475)).to_bits() == 843314856
        && ymd::math::asin<16>(ymd::math::fixed<16, int32_t>::from_bits(1826017000)).to_bits() == 843314856
        && ymd::math::asin<16>(ymd::math::fixed<16, int32_t>::from_bits(1092708167)).to_bits() == 843314856
        && ymd::math::asin<16>(ymd::math::fixed<16, int32_t>::from_bits(873699972)).to_bits() == 843314856
        && ymd::math::asin<16>(ymd::math::fixed<16, int32_t>::from_bits(1565760667)).to_bits() == 843314856
        && ymd::math::asin<16>(ymd::math::fixed<16, int32_t>::from_bits(-1088484787)).to_bits() == -843314857
        && ymd::math::asin<16>(ymd::math::fixed<16, int32_t>::from_bits(1285580675)).to_bits() == 843314856
        && ymd::math::asin<16>(ymd::math::fixed<16, int32_t>::from_bits(-721530258)).to_bits() == -843314857
        && ymd::math::asin<16>(ymd::math::fixed<16, int32_t>::from_bits(-838901907)).to_bits() == -843314857
        && ymd::math::asin<16>(ymd::math::fixed<16, int32_t>::from_bits(-971906865)).to_bits() == -843314857
        && ymd::math::asin<16>(ymd::math::fixed<16, int32_t>::from_bits(395240121)).to_bits() == 843314856
        && ymd::math::asin<16>(ymd::math::fixed<16, int32_t>::from_bits(-373912201)).to_bits() == -843314857
        && ymd::math::asin<16>(ymd::math::fixed<16, int32_t>::from_bits(689329308)).to_bits() == 843314856
        && ymd::math::asin<16>(ymd::math::fixed<16, int32_t>::from_bits(-2030916182)).to_bits() == -843314857
        && ymd::math::asin<16>(ymd::math::fixed<16, int32_t>::from_bits(-531699969)).to_bits() == -843314857
        && ymd::math::asin<16>(ymd::math::fixed<16, int32_t>::from_bits(-2108259389)).to_bits() == -843314857
        && ymd::math::asin<16>(ymd::math::fixed<16, int32_t>::from_bits(-1929937372)).to_bits() == -843314857
        && ymd::math::asin<16>(ymd::math::fixed<16, int32_t>::from_bits(-1566610597)).to_bits() == -843314857
        && ymd::math::asin<16>(ymd::math::fixed<16, int32_t>::from_bits(-819804297)).to_bits() == -843314857
        && ymd::math::asin<16>(ymd::math::fixed<16, int32_t>::from_bits(-1143972227)).to_bits() == -843314857
        && ymd::math::asin<16>(ymd::math::fixed<16, int32_t>::from_bits(-824818642)).to_bits() == -843314857
        && ymd::math::asin<16>(ymd::math::fixed<16, int32_t>::from_bits(-1913851172)).to_bits() == -843314857
        && ymd::math::asin<16>(ymd::math::fixed<16, int32_t>::from_bits(-1566207790)).to_bits() == -843314857
        && ymd::math::asin<16>(ymd::math::fixed<16, int32_t>::from_bits(180021183)).to_bits() == 843314856
        && ymd::math::asin<16>(ymd::math::fixed<16, int32_t>::from_bits(947919976)).to_bits() == 843314856
        && ymd::math::asin<16>(ymd::math::fixed<16, int32_t>::from_bits(-1811134995)).to_bits() == -843314857
        && ymd::math::asin<16>(ymd::math::fixed<16, int32_t>::from_bits(588186895)).to_bits() == 843314856
        && ymd::math::asin<16>(ymd::math::fixed<16, int32_t>::from_bits(-1871825571)).to_bits() == -843314857
        && ymd::math::asin<16>(ymd::math::fixed<16, int32_t>::from_bits(592178371)).to_bits() == 843314856
        && ymd::math::asin<16>(ymd::math::fixed<16, int32_t>::from_bits(-796031329)).to_bits() == -843314857
        && ymd::math::asin<16>(ymd::math::fixed<16, int32_t>::from_bits(-926859005)).to_bits() == -843314857
        && ymd::math::asin<16>(ymd::math::fixed<16, int32_t>::from_bits(1775288267)).to_bits() == 843314856
        && ymd::math::asin<16>(ymd::math::fixed<16, int32_t>::from_bits(-1263200745)).to_bits() == -843314857
        && ymd::math::asin<16>(ymd::math::fixed<16, int32_t>::from_bits(-2026106738)).to_bits() == -843314857
        && ymd::math::asin<16>(ymd::math::fixed<16, int32_t>::from_bits(-1712071946)).to_bits() == -843314857
        && ymd::math::asin<16>(ymd::math::fixed<16, int32_t>::from_bits(1072438191)).to_bits() == 843314856
        && ymd::math::asin<16>(ymd::math::fixed<16, int32_t>::from_bits(-77092466)).to_bits() == -843314857
        && ymd::math::asin<16>(ymd::math::fixed<16, int32_t>::from_bits(-331736510)).to_bits() == -843314857
        && ymd::math::asin<16>(ymd::math::fixed<16, int32_t>::from_bits(100482367)).to_bits() == 843314856
        && ymd::math::asin<16>(ymd::math::fixed<16, int32_t>::from_bits(-1730878497)).to_bits() == -843314857
        && ymd::math::asin<16>(ymd::math::fixed<16, int32_t>::from_bits(191080234)).to_bits() == 843314856
        && ymd::math::asin<16>(ymd::math::fixed<16, int32_t>::from_bits(1795718585)).to_bits() == 843314856
        && ymd::math::asin<16>(ymd::math::fixed<16, int32_t>::from_bits(553428582)).to_bits() == 843314856
        && ymd::math::asin<16>(ymd::math::fixed<16, int32_t>::from_bits(-1589485631)).to_bits() == -843314857
        && ymd::math::asin<16>(ymd::math::fixed<16, int32_t>::from_bits(151461123)).to_bits() == 843314856
        && ymd::math::asin<16>(ymd::math::fixed<16, int32_t>::from_bits(-2004384048)).to_bits() == -843314857
        && ymd::math::asin<16>(ymd::math::fixed<16, int32_t>::from_bits(-548096734)).to_bits() == -843314857
        && ymd::math::asin<16>(ymd::math::fixed<16, int32_t>::from_bits(309862451)).to_bits() == 843314856
        && ymd::math::asin<16>(ymd::math::fixed<16, int32_t>::from_bits(-947552590)).to_bits() == -843314857
        && ymd::math::asin<16>(ymd::math::fixed<16, int32_t>::from_bits(306684621)).to_bits() == 843314856
        && ymd::math::asin<16>(ymd::math::fixed<16, int32_t>::from_bits(376471857)).to_bits() == 843314856
        && ymd::math::asin<16>(ymd::math::fixed<16, int32_t>::from_bits(1848845258)).to_bits() == 843314856
        && ymd::math::asin<16>(ymd::math::fixed<16, int32_t>::from_bits(1458308556)).to_bits() == 843314856
        && ymd::math::asin<16>(ymd::math::fixed<16, int32_t>::from_bits(-1856496819)).to_bits() == -843314857
        && ymd::math::asin<16>(ymd::math::fixed<16, int32_t>::from_bits(-982045002)).to_bits() == -843314857
        && ymd::math::asin<16>(ymd::math::fixed<16, int32_t>::from_bits(-1867263190)).to_bits() == -843314857
        && ymd::math::asin<16>(ymd::math::fixed<16, int32_t>::from_bits(-1805912796)).to_bits() == -843314857
        && ymd::math::asin<16>(ymd::math::fixed<16, int32_t>::from_bits(-1294745590)).to_bits() == -843314857
        && ymd::math::asin<16>(ymd::math::fixed<16, int32_t>::from_bits(-780637127)).to_bits() == -843314857
        && ymd::math::asin<16>(ymd::math::fixed<16, int32_t>::from_bits(1139545963)).to_bits() == 843314856
        && ymd::math::asin<16>(ymd::math::fixed<16, int32_t>::from_bits(-2034284535)).to_bits() == -843314857
        && ymd::math::asin<16>(ymd::math::fixed<16, int32_t>::from_bits(-1256086529)).to_bits() == -843314857
        && ymd::math::asin<16>(ymd::math::fixed<16, int32_t>::from_bits(-1775093333)).to_bits() == -843314857
        && ymd::math::asin<16>(ymd::math::fixed<16, int32_t>::from_bits(1603723164)).to_bits() == 843314856
        && ymd::math::asin<16>(ymd::math::fixed<16, int32_t>::from_bits(-462887992)).to_bits() == -843314857
        && ymd::math::asin<16>(ymd::math::fixed<16, int32_t>::from_bits(1808371805)).to_bits() == 843314856
        && ymd::math::asin<16>(ymd::math::fixed<16, int32_t>::from_bits(-178863487)).to_bits() == -843314857
        && ymd::math::asin<16>(ymd::math::fixed<16, int32_t>::from_bits(-733828353)).to_bits() == -843314857
        && ymd::math::asin<16>(ymd::math::fixed<16, int32_t>::from_bits(-80573743)).to_bits() == -843314857
        && ymd::math::asin<16>(ymd::math::fixed<16, int32_t>::from_bits(-1524492502)).to_bits() == -843314857
        && ymd::math::asin<16>(ymd::math::fixed<16, int32_t>::from_bits(-309490766)).to_bits() == -843314857
        && ymd::math::asin<16>(ymd::math::fixed<16, int32_t>::from_bits(-1491925244)).to_bits() == -843314857
        && ymd::math::asin<16>(ymd::math::fixed<16, int32_t>::from_bits(1780135636)).to_bits() == 843314856
        && ymd::math::asin<16>(ymd::math::fixed<16, int32_t>::from_bits(-56178333)).to_bits() == -843314857
        && ymd::math::asin<16>(ymd::math::fixed<16, int32_t>::from_bits(-1546952798)).to_bits() == -843314857
        && ymd::math::asin<16>(ymd::math::fixed<16, int32_t>::from_bits(-244081499)).to_bits() == -843314857
        && ymd::math::asin<16>(ymd::math::fixed<16, int32_t>::from_bits(1818663804)).to_bits() == 843314856
        && ymd::math::asin<16>(ymd::math::fixed<16, int32_t>::from_bits(-564081105)).to_bits() == -843314857
        && ymd::math::asin<16>(ymd::math::fixed<16, int32_t>::from_bits(-1518804715)).to_bits() == -843314857
        && ymd::math::asin<16>(ymd::math::fixed<16, int32_t>::from_bits(1748184190)).to_bits() == 843314856
        && ymd::math::asin<16>(ymd::math::fixed<16, int32_t>::from_bits(-61545049)).to_bits() == -843314857
        && ymd::math::asin<16>(ymd::math::fixed<16, int32_t>::from_bits(1229199556)).to_bits() == 843314856
        && ymd::math::asin<16>(ymd::math::fixed<16, int32_t>::from_bits(544160011)).to_bits() == 843314856
        && ymd::math::asin<16>(ymd::math::fixed<16, int32_t>::from_bits(-1032764746)).to_bits() == -843314857
        && ymd::math::asin<16>(ymd::math::fixed<16, int32_t>::from_bits(-1202322934)).to_bits() == -843314857
        && ymd::math::asin<16>(ymd::math::fixed<16, int32_t>::from_bits(270672260)).to_bits() == 843314856
        && ymd::math::asin<16>(ymd::math::fixed<16, int32_t>::from_bits(240043005)).to_bits() == 843314856
        && ymd::math::asin<16>(ymd::math::fixed<16, int32_t>::from_bits(-341342292)).to_bits() == -843314857
        && ymd::math::asin<16>(ymd::math::fixed<16, int32_t>::from_bits(824757712)).to_bits() == 843314856
        ;
}
static_assert(ln_bomb_q16());

// ============ asin<24> bomb（128 点）============
constexpr bool ln_bomb_q24() {
    return true
        && ymd::math::asin<24>(ymd::math::fixed<24, int32_t>::from_bits(-1499059570)).to_bits() == -843314857
        && ymd::math::asin<24>(ymd::math::fixed<24, int32_t>::from_bits(-1923777724)).to_bits() == -843314857
        && ymd::math::asin<24>(ymd::math::fixed<24, int32_t>::from_bits(-2101362357)).to_bits() == -843314857
        && ymd::math::asin<24>(ymd::math::fixed<24, int32_t>::from_bits(-1529218191)).to_bits() == -843314857
        && ymd::math::asin<24>(ymd::math::fixed<24, int32_t>::from_bits(1483701852)).to_bits() == 843314856
        && ymd::math::asin<24>(ymd::math::fixed<24, int32_t>::from_bits(1346784778)).to_bits() == 843314856
        && ymd::math::asin<24>(ymd::math::fixed<24, int32_t>::from_bits(38614144)).to_bits() == 843314856
        && ymd::math::asin<24>(ymd::math::fixed<24, int32_t>::from_bits(-30642917)).to_bits() == -843314857
        && ymd::math::asin<24>(ymd::math::fixed<24, int32_t>::from_bits(-1435367372)).to_bits() == -843314857
        && ymd::math::asin<24>(ymd::math::fixed<24, int32_t>::from_bits(-1772710376)).to_bits() == -843314857
        && ymd::math::asin<24>(ymd::math::fixed<24, int32_t>::from_bits(1451343674)).to_bits() == 843314856
        && ymd::math::asin<24>(ymd::math::fixed<24, int32_t>::from_bits(-977867564)).to_bits() == -843314857
        && ymd::math::asin<24>(ymd::math::fixed<24, int32_t>::from_bits(1270590617)).to_bits() == 843314856
        && ymd::math::asin<24>(ymd::math::fixed<24, int32_t>::from_bits(-149379731)).to_bits() == -843314857
        && ymd::math::asin<24>(ymd::math::fixed<24, int32_t>::from_bits(958058198)).to_bits() == 843314856
        && ymd::math::asin<24>(ymd::math::fixed<24, int32_t>::from_bits(-684289962)).to_bits() == -843314857
        && ymd::math::asin<24>(ymd::math::fixed<24, int32_t>::from_bits(502292598)).to_bits() == 843314856
        && ymd::math::asin<24>(ymd::math::fixed<24, int32_t>::from_bits(556369212)).to_bits() == 843314856
        && ymd::math::asin<24>(ymd::math::fixed<24, int32_t>::from_bits(1056743764)).to_bits() == 843314856
        && ymd::math::asin<24>(ymd::math::fixed<24, int32_t>::from_bits(-835365619)).to_bits() == -843314857
        && ymd::math::asin<24>(ymd::math::fixed<24, int32_t>::from_bits(-571663802)).to_bits() == -843314857
        && ymd::math::asin<24>(ymd::math::fixed<24, int32_t>::from_bits(-1307726256)).to_bits() == -843314857
        && ymd::math::asin<24>(ymd::math::fixed<24, int32_t>::from_bits(1695924826)).to_bits() == 843314856
        && ymd::math::asin<24>(ymd::math::fixed<24, int32_t>::from_bits(-1169414030)).to_bits() == -843314857
        && ymd::math::asin<24>(ymd::math::fixed<24, int32_t>::from_bits(-1137539533)).to_bits() == -843314857
        && ymd::math::asin<24>(ymd::math::fixed<24, int32_t>::from_bits(1301717135)).to_bits() == 843314856
        && ymd::math::asin<24>(ymd::math::fixed<24, int32_t>::from_bits(-901151348)).to_bits() == -843314857
        && ymd::math::asin<24>(ymd::math::fixed<24, int32_t>::from_bits(2099577181)).to_bits() == 843314856
        && ymd::math::asin<24>(ymd::math::fixed<24, int32_t>::from_bits(-1142326943)).to_bits() == -843314857
        && ymd::math::asin<24>(ymd::math::fixed<24, int32_t>::from_bits(-212431310)).to_bits() == -843314857
        && ymd::math::asin<24>(ymd::math::fixed<24, int32_t>::from_bits(-1819365392)).to_bits() == -843314857
        && ymd::math::asin<24>(ymd::math::fixed<24, int32_t>::from_bits(-1275670582)).to_bits() == -843314857
        && ymd::math::asin<24>(ymd::math::fixed<24, int32_t>::from_bits(480805091)).to_bits() == 843314856
        && ymd::math::asin<24>(ymd::math::fixed<24, int32_t>::from_bits(-986419208)).to_bits() == -843314857
        && ymd::math::asin<24>(ymd::math::fixed<24, int32_t>::from_bits(1065675586)).to_bits() == 843314856
        && ymd::math::asin<24>(ymd::math::fixed<24, int32_t>::from_bits(1622037841)).to_bits() == 843314856
        && ymd::math::asin<24>(ymd::math::fixed<24, int32_t>::from_bits(-1496321800)).to_bits() == -843314857
        && ymd::math::asin<24>(ymd::math::fixed<24, int32_t>::from_bits(-1440764962)).to_bits() == -843314857
        && ymd::math::asin<24>(ymd::math::fixed<24, int32_t>::from_bits(1368101948)).to_bits() == 843314856
        && ymd::math::asin<24>(ymd::math::fixed<24, int32_t>::from_bits(-913961450)).to_bits() == -843314857
        && ymd::math::asin<24>(ymd::math::fixed<24, int32_t>::from_bits(-1447806825)).to_bits() == -843314857
        && ymd::math::asin<24>(ymd::math::fixed<24, int32_t>::from_bits(-2146990531)).to_bits() == -843314857
        && ymd::math::asin<24>(ymd::math::fixed<24, int32_t>::from_bits(-1985083075)).to_bits() == -843314857
        && ymd::math::asin<24>(ymd::math::fixed<24, int32_t>::from_bits(-691304368)).to_bits() == -843314857
        && ymd::math::asin<24>(ymd::math::fixed<24, int32_t>::from_bits(1738476898)).to_bits() == 843314856
        && ymd::math::asin<24>(ymd::math::fixed<24, int32_t>::from_bits(953409712)).to_bits() == 843314856
        && ymd::math::asin<24>(ymd::math::fixed<24, int32_t>::from_bits(2037844491)).to_bits() == 843314856
        && ymd::math::asin<24>(ymd::math::fixed<24, int32_t>::from_bits(177664837)).to_bits() == 843314856
        && ymd::math::asin<24>(ymd::math::fixed<24, int32_t>::from_bits(-455236144)).to_bits() == -843314857
        && ymd::math::asin<24>(ymd::math::fixed<24, int32_t>::from_bits(-802486087)).to_bits() == -843314857
        && ymd::math::asin<24>(ymd::math::fixed<24, int32_t>::from_bits(-1375808502)).to_bits() == -843314857
        && ymd::math::asin<24>(ymd::math::fixed<24, int32_t>::from_bits(-1594519391)).to_bits() == -843314857
        && ymd::math::asin<24>(ymd::math::fixed<24, int32_t>::from_bits(-936079824)).to_bits() == -843314857
        && ymd::math::asin<24>(ymd::math::fixed<24, int32_t>::from_bits(-1544390388)).to_bits() == -843314857
        && ymd::math::asin<24>(ymd::math::fixed<24, int32_t>::from_bits(2045812329)).to_bits() == 843314856
        && ymd::math::asin<24>(ymd::math::fixed<24, int32_t>::from_bits(-797841445)).to_bits() == -843314857
        && ymd::math::asin<24>(ymd::math::fixed<24, int32_t>::from_bits(-239774578)).to_bits() == -843314857
        && ymd::math::asin<24>(ymd::math::fixed<24, int32_t>::from_bits(1143272470)).to_bits() == 843314856
        && ymd::math::asin<24>(ymd::math::fixed<24, int32_t>::from_bits(-665436405)).to_bits() == -843314857
        && ymd::math::asin<24>(ymd::math::fixed<24, int32_t>::from_bits(-1785440363)).to_bits() == -843314857
        && ymd::math::asin<24>(ymd::math::fixed<24, int32_t>::from_bits(599036207)).to_bits() == 843314856
        && ymd::math::asin<24>(ymd::math::fixed<24, int32_t>::from_bits(1432614479)).to_bits() == 843314856
        && ymd::math::asin<24>(ymd::math::fixed<24, int32_t>::from_bits(-207955790)).to_bits() == -843314857
        && ymd::math::asin<24>(ymd::math::fixed<24, int32_t>::from_bits(-1248067907)).to_bits() == -843314857
        && ymd::math::asin<24>(ymd::math::fixed<24, int32_t>::from_bits(561601144)).to_bits() == 843314856
        && ymd::math::asin<24>(ymd::math::fixed<24, int32_t>::from_bits(1244823124)).to_bits() == 843314856
        && ymd::math::asin<24>(ymd::math::fixed<24, int32_t>::from_bits(-425589327)).to_bits() == -843314857
        && ymd::math::asin<24>(ymd::math::fixed<24, int32_t>::from_bits(1571141845)).to_bits() == 843314856
        && ymd::math::asin<24>(ymd::math::fixed<24, int32_t>::from_bits(-688737499)).to_bits() == -843314857
        && ymd::math::asin<24>(ymd::math::fixed<24, int32_t>::from_bits(-1978555251)).to_bits() == -843314857
        && ymd::math::asin<24>(ymd::math::fixed<24, int32_t>::from_bits(1549972927)).to_bits() == 843314856
        && ymd::math::asin<24>(ymd::math::fixed<24, int32_t>::from_bits(-2025921193)).to_bits() == -843314857
        && ymd::math::asin<24>(ymd::math::fixed<24, int32_t>::from_bits(-1408825734)).to_bits() == -843314857
        && ymd::math::asin<24>(ymd::math::fixed<24, int32_t>::from_bits(-236641476)).to_bits() == -843314857
        && ymd::math::asin<24>(ymd::math::fixed<24, int32_t>::from_bits(1196488178)).to_bits() == 843314856
        && ymd::math::asin<24>(ymd::math::fixed<24, int32_t>::from_bits(-1250831964)).to_bits() == -843314857
        && ymd::math::asin<24>(ymd::math::fixed<24, int32_t>::from_bits(-1346296821)).to_bits() == -843314857
        && ymd::math::asin<24>(ymd::math::fixed<24, int32_t>::from_bits(-980299768)).to_bits() == -843314857
        && ymd::math::asin<24>(ymd::math::fixed<24, int32_t>::from_bits(-1436293423)).to_bits() == -843314857
        && ymd::math::asin<24>(ymd::math::fixed<24, int32_t>::from_bits(-560082874)).to_bits() == -843314857
        && ymd::math::asin<24>(ymd::math::fixed<24, int32_t>::from_bits(-1630344456)).to_bits() == -843314857
        && ymd::math::asin<24>(ymd::math::fixed<24, int32_t>::from_bits(-20060455)).to_bits() == -843314857
        && ymd::math::asin<24>(ymd::math::fixed<24, int32_t>::from_bits(-1974317908)).to_bits() == -843314857
        && ymd::math::asin<24>(ymd::math::fixed<24, int32_t>::from_bits(-851637979)).to_bits() == -843314857
        && ymd::math::asin<24>(ymd::math::fixed<24, int32_t>::from_bits(-2058613019)).to_bits() == -843314857
        && ymd::math::asin<24>(ymd::math::fixed<24, int32_t>::from_bits(-2026161343)).to_bits() == -843314857
        && ymd::math::asin<24>(ymd::math::fixed<24, int32_t>::from_bits(-1713247561)).to_bits() == -843314857
        && ymd::math::asin<24>(ymd::math::fixed<24, int32_t>::from_bits(-2087781995)).to_bits() == -843314857
        && ymd::math::asin<24>(ymd::math::fixed<24, int32_t>::from_bits(524158838)).to_bits() == 843314856
        && ymd::math::asin<24>(ymd::math::fixed<24, int32_t>::from_bits(1502374238)).to_bits() == 843314856
        && ymd::math::asin<24>(ymd::math::fixed<24, int32_t>::from_bits(-110247231)).to_bits() == -843314857
        && ymd::math::asin<24>(ymd::math::fixed<24, int32_t>::from_bits(-898210840)).to_bits() == -843314857
        && ymd::math::asin<24>(ymd::math::fixed<24, int32_t>::from_bits(-847790434)).to_bits() == -843314857
        && ymd::math::asin<24>(ymd::math::fixed<24, int32_t>::from_bits(1049449070)).to_bits() == 843314856
        && ymd::math::asin<24>(ymd::math::fixed<24, int32_t>::from_bits(122969296)).to_bits() == 843314856
        && ymd::math::asin<24>(ymd::math::fixed<24, int32_t>::from_bits(146568105)).to_bits() == 843314856
        && ymd::math::asin<24>(ymd::math::fixed<24, int32_t>::from_bits(329086028)).to_bits() == 843314856
        && ymd::math::asin<24>(ymd::math::fixed<24, int32_t>::from_bits(-675039223)).to_bits() == -843314857
        && ymd::math::asin<24>(ymd::math::fixed<24, int32_t>::from_bits(1371136289)).to_bits() == 843314856
        && ymd::math::asin<24>(ymd::math::fixed<24, int32_t>::from_bits(1029408586)).to_bits() == 843314856
        && ymd::math::asin<24>(ymd::math::fixed<24, int32_t>::from_bits(772197716)).to_bits() == 843314856
        && ymd::math::asin<24>(ymd::math::fixed<24, int32_t>::from_bits(-826264043)).to_bits() == -843314857
        && ymd::math::asin<24>(ymd::math::fixed<24, int32_t>::from_bits(805168823)).to_bits() == 843314856
        && ymd::math::asin<24>(ymd::math::fixed<24, int32_t>::from_bits(1885410429)).to_bits() == 843314856
        && ymd::math::asin<24>(ymd::math::fixed<24, int32_t>::from_bits(-684143376)).to_bits() == -843314857
        && ymd::math::asin<24>(ymd::math::fixed<24, int32_t>::from_bits(-1172536817)).to_bits() == -843314857
        && ymd::math::asin<24>(ymd::math::fixed<24, int32_t>::from_bits(1476180736)).to_bits() == 843314856
        && ymd::math::asin<24>(ymd::math::fixed<24, int32_t>::from_bits(224355401)).to_bits() == 843314856
        && ymd::math::asin<24>(ymd::math::fixed<24, int32_t>::from_bits(-1256487879)).to_bits() == -843314857
        && ymd::math::asin<24>(ymd::math::fixed<24, int32_t>::from_bits(-1307041129)).to_bits() == -843314857
        && ymd::math::asin<24>(ymd::math::fixed<24, int32_t>::from_bits(1125054805)).to_bits() == 843314856
        && ymd::math::asin<24>(ymd::math::fixed<24, int32_t>::from_bits(-858909804)).to_bits() == -843314857
        && ymd::math::asin<24>(ymd::math::fixed<24, int32_t>::from_bits(1974931660)).to_bits() == 843314856
        && ymd::math::asin<24>(ymd::math::fixed<24, int32_t>::from_bits(722835739)).to_bits() == 843314856
        && ymd::math::asin<24>(ymd::math::fixed<24, int32_t>::from_bits(1482842566)).to_bits() == 843314856
        && ymd::math::asin<24>(ymd::math::fixed<24, int32_t>::from_bits(-1361032838)).to_bits() == -843314857
        && ymd::math::asin<24>(ymd::math::fixed<24, int32_t>::from_bits(1873850163)).to_bits() == 843314856
        && ymd::math::asin<24>(ymd::math::fixed<24, int32_t>::from_bits(349802322)).to_bits() == 843314856
        && ymd::math::asin<24>(ymd::math::fixed<24, int32_t>::from_bits(-1931713903)).to_bits() == -843314857
        && ymd::math::asin<24>(ymd::math::fixed<24, int32_t>::from_bits(-561575677)).to_bits() == -843314857
        && ymd::math::asin<24>(ymd::math::fixed<24, int32_t>::from_bits(1669945775)).to_bits() == 843314856
        && ymd::math::asin<24>(ymd::math::fixed<24, int32_t>::from_bits(-11001315)).to_bits() == -383942381
        && ymd::math::asin<24>(ymd::math::fixed<24, int32_t>::from_bits(-564418427)).to_bits() == -843314857
        && ymd::math::asin<24>(ymd::math::fixed<24, int32_t>::from_bits(1525305708)).to_bits() == 843314856
        && ymd::math::asin<24>(ymd::math::fixed<24, int32_t>::from_bits(-554182926)).to_bits() == -843314857
        && ymd::math::asin<24>(ymd::math::fixed<24, int32_t>::from_bits(1634864179)).to_bits() == 843314856
        && ymd::math::asin<24>(ymd::math::fixed<24, int32_t>::from_bits(-1618792029)).to_bits() == -843314857
        && ymd::math::asin<24>(ymd::math::fixed<24, int32_t>::from_bits(-631146993)).to_bits() == -843314857
        ;
}
static_assert(ln_bomb_q24());

// ============ asin<30> bomb（128 点）============
constexpr bool ln_bomb_q30() {
    return true
        && ymd::math::asin<30>(ymd::math::fixed<30, int32_t>::from_bits(1895413586)).to_bits() == 843314856
        && ymd::math::asin<30>(ymd::math::fixed<30, int32_t>::from_bits(-1676933126)).to_bits() == -843314857
        && ymd::math::asin<30>(ymd::math::fixed<30, int32_t>::from_bits(-1805226512)).to_bits() == -843314857
        && ymd::math::asin<30>(ymd::math::fixed<30, int32_t>::from_bits(-1732688075)).to_bits() == -843314857
        && ymd::math::asin<30>(ymd::math::fixed<30, int32_t>::from_bits(1819505447)).to_bits() == 843314856
        && ymd::math::asin<30>(ymd::math::fixed<30, int32_t>::from_bits(1369340682)).to_bits() == 843314856
        && ymd::math::asin<30>(ymd::math::fixed<30, int32_t>::from_bits(489295625)).to_bits() == 254020222
        && ymd::math::asin<30>(ymd::math::fixed<30, int32_t>::from_bits(1157329888)).to_bits() == 843314856
        && ymd::math::asin<30>(ymd::math::fixed<30, int32_t>::from_bits(1695073981)).to_bits() == 843314856
        && ymd::math::asin<30>(ymd::math::fixed<30, int32_t>::from_bits(976070663)).to_bits() == 612551682
        && ymd::math::asin<30>(ymd::math::fixed<30, int32_t>::from_bits(1201243146)).to_bits() == 843314856
        && ymd::math::asin<30>(ymd::math::fixed<30, int32_t>::from_bits(563468787)).to_bits() == 296592354
        && ymd::math::asin<30>(ymd::math::fixed<30, int32_t>::from_bits(-333828866)).to_bits() == -169727603
        && ymd::math::asin<30>(ymd::math::fixed<30, int32_t>::from_bits(799073414)).to_bits() == 450611348
        && ymd::math::asin<30>(ymd::math::fixed<30, int32_t>::from_bits(-781193514)).to_bits() == -437407007
        && ymd::math::asin<30>(ymd::math::fixed<30, int32_t>::from_bits(-439878048)).to_bits() == -226608102
        && ymd::math::asin<30>(ymd::math::fixed<30, int32_t>::from_bits(1236814553)).to_bits() == 843314856
        && ymd::math::asin<30>(ymd::math::fixed<30, int32_t>::from_bits(28181831)).to_bits() == 14092533
        && ymd::math::asin<30>(ymd::math::fixed<30, int32_t>::from_bits(695928776)).to_bits() == 378564736
        && ymd::math::asin<30>(ymd::math::fixed<30, int32_t>::from_bits(-2116083020)).to_bits() == -843314857
        && ymd::math::asin<30>(ymd::math::fixed<30, int32_t>::from_bits(1740108420)).to_bits() == 843314856
        && ymd::math::asin<30>(ymd::math::fixed<30, int32_t>::from_bits(-998655287)).to_bits() == -641348095
        && ymd::math::asin<30>(ymd::math::fixed<30, int32_t>::from_bits(2054510430)).to_bits() == 843314856
        && ymd::math::asin<30>(ymd::math::fixed<30, int32_t>::from_bits(134636057)).to_bits() == 67495690
        && ymd::math::asin<30>(ymd::math::fixed<30, int32_t>::from_bits(-1342571376)).to_bits() == -843314857
        && ymd::math::asin<30>(ymd::math::fixed<30, int32_t>::from_bits(-425224383)).to_bits() == -218602865
        && ymd::math::asin<30>(ymd::math::fixed<30, int32_t>::from_bits(-771500955)).to_bits() == -430391503
        && ymd::math::asin<30>(ymd::math::fixed<30, int32_t>::from_bits(1141184247)).to_bits() == 843314856
        && ymd::math::asin<30>(ymd::math::fixed<30, int32_t>::from_bits(-426005149)).to_bits() == -219028080
        && ymd::math::asin<30>(ymd::math::fixed<30, int32_t>::from_bits(-1226517572)).to_bits() == -843314857
        && ymd::math::asin<30>(ymd::math::fixed<30, int32_t>::from_bits(2113612904)).to_bits() == 843314856
        && ymd::math::asin<30>(ymd::math::fixed<30, int32_t>::from_bits(-508134091)).to_bits() == -264656630
        && ymd::math::asin<30>(ymd::math::fixed<30, int32_t>::from_bits(-598533086)).to_bits() == -317443107
        && ymd::math::asin<30>(ymd::math::fixed<30, int32_t>::from_bits(-1255644379)).to_bits() == -843314857
        && ymd::math::asin<30>(ymd::math::fixed<30, int32_t>::from_bits(599495271)).to_bits() == 318022788
        && ymd::math::asin<30>(ymd::math::fixed<30, int32_t>::from_bits(-2007319605)).to_bits() == -843314857
        && ymd::math::asin<30>(ymd::math::fixed<30, int32_t>::from_bits(-2109736803)).to_bits() == -843314857
        && ymd::math::asin<30>(ymd::math::fixed<30, int32_t>::from_bits(1656101676)).to_bits() == 843314856
        && ymd::math::asin<30>(ymd::math::fixed<30, int32_t>::from_bits(-1972099278)).to_bits() == -843314857
        && ymd::math::asin<30>(ymd::math::fixed<30, int32_t>::from_bits(-1479675851)).to_bits() == -843314857
        && ymd::math::asin<30>(ymd::math::fixed<30, int32_t>::from_bits(1820339394)).to_bits() == 843314856
        && ymd::math::asin<30>(ymd::math::fixed<30, int32_t>::from_bits(-1545365700)).to_bits() == -843314857
        && ymd::math::asin<30>(ymd::math::fixed<30, int32_t>::from_bits(1776258088)).to_bits() == 843314856
        && ymd::math::asin<30>(ymd::math::fixed<30, int32_t>::from_bits(-776159992)).to_bits() == -433751757
        && ymd::math::asin<30>(ymd::math::fixed<30, int32_t>::from_bits(1278982675)).to_bits() == 843314856
        && ymd::math::asin<30>(ymd::math::fixed<30, int32_t>::from_bits(1042288319)).to_bits() == 713047572
        && ymd::math::asin<30>(ymd::math::fixed<30, int32_t>::from_bits(1491152550)).to_bits() == 843314856
        && ymd::math::asin<30>(ymd::math::fixed<30, int32_t>::from_bits(-893821480)).to_bits() == -528006985
        && ymd::math::asin<30>(ymd::math::fixed<30, int32_t>::from_bits(-359934219)).to_bits() == -183520344
        && ymd::math::asin<30>(ymd::math::fixed<30, int32_t>::from_bits(-471120289)).to_bits() == -243859551
        && ymd::math::asin<30>(ymd::math::fixed<30, int32_t>::from_bits(-1575041452)).to_bits() == -843314857
        && ymd::math::asin<30>(ymd::math::fixed<30, int32_t>::from_bits(776855966)).to_bits() == 434255604
        && ymd::math::asin<30>(ymd::math::fixed<30, int32_t>::from_bits(605854550)).to_bits() == 321864704
        && ymd::math::asin<30>(ymd::math::fixed<30, int32_t>::from_bits(-2085239418)).to_bits() == -843314857
        && ymd::math::asin<30>(ymd::math::fixed<30, int32_t>::from_bits(-967857544)).to_bits() == -602886373
        && ymd::math::asin<30>(ymd::math::fixed<30, int32_t>::from_bits(442447314)).to_bits() == 228017159
        && ymd::math::asin<30>(ymd::math::fixed<30, int32_t>::from_bits(1764592112)).to_bits() == 843314856
        && ymd::math::asin<30>(ymd::math::fixed<30, int32_t>::from_bits(-1978199352)).to_bits() == -843314857
        && ymd::math::asin<30>(ymd::math::fixed<30, int32_t>::from_bits(-1183888003)).to_bits() == -843314857
        && ymd::math::asin<30>(ymd::math::fixed<30, int32_t>::from_bits(1463423419)).to_bits() == 843314856
        && ymd::math::asin<30>(ymd::math::fixed<30, int32_t>::from_bits(1284501839)).to_bits() == 843314856
        && ymd::math::asin<30>(ymd::math::fixed<30, int32_t>::from_bits(-1241418601)).to_bits() == -843314857
        && ymd::math::asin<30>(ymd::math::fixed<30, int32_t>::from_bits(787183254)).to_bits() == 441791344
        && ymd::math::asin<30>(ymd::math::fixed<30, int32_t>::from_bits(-1241497196)).to_bits() == -843314857
        && ymd::math::asin<30>(ymd::math::fixed<30, int32_t>::from_bits(-847710770)).to_bits() == -488542419
        && ymd::math::asin<30>(ymd::math::fixed<30, int32_t>::from_bits(-944397885)).to_bits() == -577078593
        && ymd::math::asin<30>(ymd::math::fixed<30, int32_t>::from_bits(-968583607)).to_bits() == -603726125
        && ymd::math::asin<30>(ymd::math::fixed<30, int32_t>::from_bits(-681866063)).to_bits() == -369397657
        && ymd::math::asin<30>(ymd::math::fixed<30, int32_t>::from_bits(1790001491)).to_bits() == 843314856
        && ymd::math::asin<30>(ymd::math::fixed<30, int32_t>::from_bits(1579953835)).to_bits() == 843314856
        && ymd::math::asin<30>(ymd::math::fixed<30, int32_t>::from_bits(1531649014)).to_bits() == 843314856
        && ymd::math::asin<30>(ymd::math::fixed<30, int32_t>::from_bits(101505)).to_bits() == 50752
        && ymd::math::asin<30>(ymd::math::fixed<30, int32_t>::from_bits(1950877047)).to_bits() == 843314856
        && ymd::math::asin<30>(ymd::math::fixed<30, int32_t>::from_bits(-379592283)).to_bits() == -193989976
        && ymd::math::asin<30>(ymd::math::fixed<30, int32_t>::from_bits(1299423465)).to_bits() == 843314856
        && ymd::math::asin<30>(ymd::math::fixed<30, int32_t>::from_bits(249646432)).to_bits() == 125976078
        && ymd::math::asin<30>(ymd::math::fixed<30, int32_t>::from_bits(-1081783843)).to_bits() == -843314857
        && ymd::math::asin<30>(ymd::math::fixed<30, int32_t>::from_bits(-1822371038)).to_bits() == -843314857
        && ymd::math::asin<30>(ymd::math::fixed<30, int32_t>::from_bits(125424317)).to_bits() == 62855656
        && ymd::math::asin<30>(ymd::math::fixed<30, int32_t>::from_bits(1348207351)).to_bits() == 843314856
        && ymd::math::asin<30>(ymd::math::fixed<30, int32_t>::from_bits(-913355347)).to_bits() == -546094061
        && ymd::math::asin<30>(ymd::math::fixed<30, int32_t>::from_bits(-455058455)).to_bits() == -234958050
        && ymd::math::asin<30>(ymd::math::fixed<30, int32_t>::from_bits(1999123788)).to_bits() == 843314856
        && ymd::math::asin<30>(ymd::math::fixed<30, int32_t>::from_bits(1555064131)).to_bits() == 843314856
        && ymd::math::asin<30>(ymd::math::fixed<30, int32_t>::from_bits(403369856)).to_bits() == 206758047
        && ymd::math::asin<30>(ymd::math::fixed<30, int32_t>::from_bits(37551891)).to_bits() == 18779775
        && ymd::math::asin<30>(ymd::math::fixed<30, int32_t>::from_bits(-536234278)).to_bits() == -280737464
        && ymd::math::asin<30>(ymd::math::fixed<30, int32_t>::from_bits(-727372530)).to_bits() == -399564831
        && ymd::math::asin<30>(ymd::math::fixed<30, int32_t>::from_bits(629213954)).to_bits() == 336142950
        && ymd::math::asin<30>(ymd::math::fixed<30, int32_t>::from_bits(-1942668033)).to_bits() == -843314857
        && ymd::math::asin<30>(ymd::math::fixed<30, int32_t>::from_bits(794368814)).to_bits() == 447102492
        && ymd::math::asin<30>(ymd::math::fixed<30, int32_t>::from_bits(-1195024637)).to_bits() == -843314857
        && ymd::math::asin<30>(ymd::math::fixed<30, int32_t>::from_bits(38581186)).to_bits() == 19294746
        && ymd::math::asin<30>(ymd::math::fixed<30, int32_t>::from_bits(2086651571)).to_bits() == 843314856
        && ymd::math::asin<30>(ymd::math::fixed<30, int32_t>::from_bits(-1390703229)).to_bits() == -843314857
        && ymd::math::asin<30>(ymd::math::fixed<30, int32_t>::from_bits(1917562190)).to_bits() == 843314856
        && ymd::math::asin<30>(ymd::math::fixed<30, int32_t>::from_bits(-61468806)).to_bits() == -30751216
        && ymd::math::asin<30>(ymd::math::fixed<30, int32_t>::from_bits(176704776)).to_bits() == 88756136
        && ymd::math::asin<30>(ymd::math::fixed<30, int32_t>::from_bits(-2071361778)).to_bits() == -843314857
        && ymd::math::asin<30>(ymd::math::fixed<30, int32_t>::from_bits(-125622724)).to_bits() == -62955545
        && ymd::math::asin<30>(ymd::math::fixed<30, int32_t>::from_bits(547394263)).to_bits() == 287200724
        && ymd::math::asin<30>(ymd::math::fixed<30, int32_t>::from_bits(1888346263)).to_bits() == 843314856
        && ymd::math::asin<30>(ymd::math::fixed<30, int32_t>::from_bits(-1838930260)).to_bits() == -843314857
        && ymd::math::asin<30>(ymd::math::fixed<30, int32_t>::from_bits(-348123084)).to_bits() == -177264932
        && ymd::math::asin<30>(ymd::math::fixed<30, int32_t>::from_bits(1191774116)).to_bits() == 843314856
        && ymd::math::asin<30>(ymd::math::fixed<30, int32_t>::from_bits(-34219520)).to_bits() == -17112658
        && ymd::math::asin<30>(ymd::math::fixed<30, int32_t>::from_bits(1174736127)).to_bits() == 843314856
        && ymd::math::asin<30>(ymd::math::fixed<30, int32_t>::from_bits(988558794)).to_bits() == 628024128
        && ymd::math::asin<30>(ymd::math::fixed<30, int32_t>::from_bits(-277739598)).to_bits() == -140466946
        && ymd::math::asin<30>(ymd::math::fixed<30, int32_t>::from_bits(-1277207740)).to_bits() == -843314857
        && ymd::math::asin<30>(ymd::math::fixed<30, int32_t>::from_bits(300259304)).to_bits() == 152158517
        && ymd::math::asin<30>(ymd::math::fixed<30, int32_t>::from_bits(1180158356)).to_bits() == 843314856
        && ymd::math::asin<30>(ymd::math::fixed<30, int32_t>::from_bits(-1205653920)).to_bits() == -843314857
        && ymd::math::asin<30>(ymd::math::fixed<30, int32_t>::from_bits(354575664)).to_bits() == 180679189
        && ymd::math::asin<30>(ymd::math::fixed<30, int32_t>::from_bits(-588669301)).to_bits() == -311524467
        && ymd::math::asin<30>(ymd::math::fixed<30, int32_t>::from_bits(-1176916328)).to_bits() == -843314857
        && ymd::math::asin<30>(ymd::math::fixed<30, int32_t>::from_bits(-1007732654)).to_bits() == -654085957
        && ymd::math::asin<30>(ymd::math::fixed<30, int32_t>::from_bits(-2027183898)).to_bits() == -843314857
        && ymd::math::asin<30>(ymd::math::fixed<30, int32_t>::from_bits(-787695374)).to_bits() == -442167993
        && ymd::math::asin<30>(ymd::math::fixed<30, int32_t>::from_bits(1937206710)).to_bits() == 843314856
        && ymd::math::asin<30>(ymd::math::fixed<30, int32_t>::from_bits(-1703524772)).to_bits() == -843314857
        && ymd::math::asin<30>(ymd::math::fixed<30, int32_t>::from_bits(-1387656012)).to_bits() == -843314857
        && ymd::math::asin<30>(ymd::math::fixed<30, int32_t>::from_bits(1110102974)).to_bits() == 843314856
        && ymd::math::asin<30>(ymd::math::fixed<30, int32_t>::from_bits(932341077)).to_bits() == 564673082
        && ymd::math::asin<30>(ymd::math::fixed<30, int32_t>::from_bits(890780733)).to_bits() == 525273668
        && ymd::math::asin<30>(ymd::math::fixed<30, int32_t>::from_bits(-555568744)).to_bits() == -291964299
        && ymd::math::asin<30>(ymd::math::fixed<30, int32_t>::from_bits(-1891079224)).to_bits() == -843314857
        && ymd::math::asin<30>(ymd::math::fixed<30, int32_t>::from_bits(-684411768)).to_bits() == -371047489
        ;
}
static_assert(ln_bomb_q30());

// ============ asin<31> bomb（128 点）============
constexpr bool ln_bomb_q31() {
    return true
        && ymd::math::asin<31>(ymd::math::fixed<31, int32_t>::from_bits(-1855868688)).to_bits() == -560262667
        && ymd::math::asin<31>(ymd::math::fixed<31, int32_t>::from_bits(1951467246)).to_bits() == 612147614
        && ymd::math::asin<31>(ymd::math::fixed<31, int32_t>::from_bits(761947541)).to_bits() == 194728594
        && ymd::math::asin<31>(ymd::math::fixed<31, int32_t>::from_bits(-1694829104)).to_bits() == -488301175
        && ymd::math::asin<31>(ymd::math::fixed<31, int32_t>::from_bits(1025387827)).to_bits() == 267248056
        && ymd::math::asin<31>(ymd::math::fixed<31, int32_t>::from_bits(60302534)).to_bits() == 15077615
        && ymd::math::asin<31>(ymd::math::fixed<31, int32_t>::from_bits(-131908139)).to_bits() == -32997807
        && ymd::math::asin<31>(ymd::math::fixed<31, int32_t>::from_bits(845317494)).to_bits() == 217206608
        && ymd::math::asin<31>(ymd::math::fixed<31, int32_t>::from_bits(-937171702)).to_bits() == -242450241
        && ymd::math::asin<31>(ymd::math::fixed<31, int32_t>::from_bits(-2124135702)).to_bits() == -764075937
        && ymd::math::asin<31>(ymd::math::fixed<31, int32_t>::from_bits(1399495495)).to_bits() == 381077196
        && ymd::math::asin<31>(ymd::math::fixed<31, int32_t>::from_bits(-352254844)).to_bits() == -88463483
        && ymd::math::asin<31>(ymd::math::fixed<31, int32_t>::from_bits(-861798074)).to_bits() == -221696685
        && ymd::math::asin<31>(ymd::math::fixed<31, int32_t>::from_bits(-1708540404)).to_bits() == -493920803
        && ymd::math::asin<31>(ymd::math::fixed<31, int32_t>::from_bits(-1607341822)).to_bits() == -454065185
        && ymd::math::asin<31>(ymd::math::fixed<31, int32_t>::from_bits(-1499346677)).to_bits() == -414927623
        && ymd::math::asin<31>(ymd::math::fixed<31, int32_t>::from_bits(1224782700)).to_bits() == 325833550
        && ymd::math::asin<31>(ymd::math::fixed<31, int32_t>::from_bits(-1147611714)).to_bits() == -302685551
        && ymd::math::asin<31>(ymd::math::fixed<31, int32_t>::from_bits(1988737397)).to_bits() == 635592130
        && ymd::math::asin<31>(ymd::math::fixed<31, int32_t>::from_bits(2044686496)).to_bits() == 676529350
        && ymd::math::asin<31>(ymd::math::fixed<31, int32_t>::from_bits(-905684888)).to_bits() == -233735403
        && ymd::math::asin<31>(ymd::math::fixed<31, int32_t>::from_bits(1381714856)).to_bits() == 375243730
        && ymd::math::asin<31>(ymd::math::fixed<31, int32_t>::from_bits(-619685653)).to_bits() == -157156236
        && ymd::math::asin<31>(ymd::math::fixed<31, int32_t>::from_bits(2088917349)).to_bits() == 717643642
        && ymd::math::asin<31>(ymd::math::fixed<31, int32_t>::from_bits(-1690715323)).to_bits() == -486629837
        && ymd::math::asin<31>(ymd::math::fixed<31, int32_t>::from_bits(168181772)).to_bits() == 42088542
        && ymd::math::asin<31>(ymd::math::fixed<31, int32_t>::from_bits(916435514)).to_bits() == 236703400
        && ymd::math::asin<31>(ymd::math::fixed<31, int32_t>::from_bits(1683960652)).to_bits() == 483899874
        && ymd::math::asin<31>(ymd::math::fixed<31, int32_t>::from_bits(2116464063)).to_bits() == 751953594
        && ymd::math::asin<31>(ymd::math::fixed<31, int32_t>::from_bits(-1777349180)).to_bits() == -523392527
        && ymd::math::asin<31>(ymd::math::fixed<31, int32_t>::from_bits(-778796378)).to_bits() == -199241178
        && ymd::math::asin<31>(ymd::math::fixed<31, int32_t>::from_bits(-1484391284)).to_bits() == -409729605
        && ymd::math::asin<31>(ymd::math::fixed<31, int32_t>::from_bits(-1002219292)).to_bits() == -260677589
        && ymd::math::asin<31>(ymd::math::fixed<31, int32_t>::from_bits(-1495261824)).to_bits() == -413503019
        && ymd::math::asin<31>(ymd::math::fixed<31, int32_t>::from_bits(1022009907)).to_bits() == 266287402
        && ymd::math::asin<31>(ymd::math::fixed<31, int32_t>::from_bits(252795693)).to_bits() == 63345802
        && ymd::math::asin<31>(ymd::math::fixed<31, int32_t>::from_bits(1614717475)).to_bits() == 456853862
        && ymd::math::asin<31>(ymd::math::fixed<31, int32_t>::from_bits(-555009605)).to_bits() == -140345415
        && ymd::math::asin<31>(ymd::math::fixed<31, int32_t>::from_bits(1937503729)).to_bits() == 603921120
        && ymd::math::asin<31>(ymd::math::fixed<31, int32_t>::from_bits(1787979287)).to_bits() == 528158756
        && ymd::math::asin<31>(ymd::math::fixed<31, int32_t>::from_bits(2095772028)).to_bits() == 725258500
        && ymd::math::asin<31>(ymd::math::fixed<31, int32_t>::from_bits(370397529)).to_bits() == 93064767
        && ymd::math::asin<31>(ymd::math::fixed<31, int32_t>::from_bits(-2041809083)).to_bits() == -674191973
        && ymd::math::asin<31>(ymd::math::fixed<31, int32_t>::from_bits(1018082499)).to_bits() == 265171645
        && ymd::math::asin<31>(ymd::math::fixed<31, int32_t>::from_bits(-999105378)).to_bits() == -259797754
        && ymd::math::asin<31>(ymd::math::fixed<31, int32_t>::from_bits(303244922)).to_bits() == 76065465
        && ymd::math::asin<31>(ymd::math::fixed<31, int32_t>::from_bits(-1537525285)).to_bits() == -428426651
        && ymd::math::asin<31>(ymd::math::fixed<31, int32_t>::from_bits(1843733334)).to_bits() == 554289774
        && ymd::math::asin<31>(ymd::math::fixed<31, int32_t>::from_bits(1365693124)).to_bits() == 370032608
        && ymd::math::asin<31>(ymd::math::fixed<31, int32_t>::from_bits(19155979)).to_bits() == 4789058
        && ymd::math::asin<31>(ymd::math::fixed<31, int32_t>::from_bits(1185942796)).to_bits() == 314100566
        && ymd::math::asin<31>(ymd::math::fixed<31, int32_t>::from_bits(-1666948976)).to_bits() == -477100789
        && ymd::math::asin<31>(ymd::math::fixed<31, int32_t>::from_bits(1581369439)).to_bits() == 444372280
        && ymd::math::asin<31>(ymd::math::fixed<31, int32_t>::from_bits(-1940813423)).to_bits() == -605846903
        && ymd::math::asin<31>(ymd::math::fixed<31, int32_t>::from_bits(-1874654250)).to_bits() == -569741073
        && ymd::math::asin<31>(ymd::math::fixed<31, int32_t>::from_bits(733718981)).to_bits() == 187200140
        && ymd::math::asin<31>(ymd::math::fixed<31, int32_t>::from_bits(141393922)).to_bits() == 35374070
        && ymd::math::asin<31>(ymd::math::fixed<31, int32_t>::from_bits(873244778)).to_bits() == 224824985
        && ymd::math::asin<31>(ymd::math::fixed<31, int32_t>::from_bits(302779371)).to_bits() == 75947901
        && ymd::math::asin<31>(ymd::math::fixed<31, int32_t>::from_bits(1849289572)).to_bits() == 557010522
        && ymd::math::asin<31>(ymd::math::fixed<31, int32_t>::from_bits(563538113)).to_bits() == 142553748
        && ymd::math::asin<31>(ymd::math::fixed<31, int32_t>::from_bits(-1313539196)).to_bits() == -353348403
        && ymd::math::asin<31>(ymd::math::fixed<31, int32_t>::from_bits(-308222278)).to_bits() == -77322611
        && ymd::math::asin<31>(ymd::math::fixed<31, int32_t>::from_bits(-59675717)).to_bits() == -14920850
        && ymd::math::asin<31>(ymd::math::fixed<31, int32_t>::from_bits(-2012584747)).to_bits() == -652010783
        && ymd::math::asin<31>(ymd::math::fixed<31, int32_t>::from_bits(-1818084629)).to_bits() == -542017407
        && ymd::math::asin<31>(ymd::math::fixed<31, int32_t>::from_bits(2066807440)).to_bits() == 695689228
        && ymd::math::asin<31>(ymd::math::fixed<31, int32_t>::from_bits(-934180229)).to_bits() == -241619357
        && ymd::math::asin<31>(ymd::math::fixed<31, int32_t>::from_bits(-1721062372)).to_bits() == -499121319
        && ymd::math::asin<31>(ymd::math::fixed<31, int32_t>::from_bits(-367244947)).to_bits() == -92264735
        && ymd::math::asin<31>(ymd::math::fixed<31, int32_t>::from_bits(-839517574)).to_bits() == -215630278
        && ymd::math::asin<31>(ymd::math::fixed<31, int32_t>::from_bits(-1343435130)).to_bits() == -362861439
        && ymd::math::asin<31>(ymd::math::fixed<31, int32_t>::from_bits(997759974)).to_bits() == 259417845
        && ymd::math::asin<31>(ymd::math::fixed<31, int32_t>::from_bits(-1977181536)).to_bits() == -628065089
        && ymd::math::asin<31>(ymd::math::fixed<31, int32_t>::from_bits(1542160561)).to_bits() == 430089170
        && ymd::math::asin<31>(ymd::math::fixed<31, int32_t>::from_bits(-1366012616)).to_bits() == -370136115
        && ymd::math::asin<31>(ymd::math::fixed<31, int32_t>::from_bits(231808291)).to_bits() == 58065209
        && ymd::math::asin<31>(ymd::math::fixed<31, int32_t>::from_bits(-2104974808)).to_bits() == -736316139
        && ymd::math::asin<31>(ymd::math::fixed<31, int32_t>::from_bits(-1063453307)).to_bits() == -278139627
        && ymd::math::asin<31>(ymd::math::fixed<31, int32_t>::from_bits(1337084509)).to_bits() == 360829468
        && ymd::math::asin<31>(ymd::math::fixed<31, int32_t>::from_bits(438651126)).to_bits() == 110440047
        && ymd::math::asin<31>(ymd::math::fixed<31, int32_t>::from_bits(-1086592988)).to_bits() == -284822225
        && ymd::math::asin<31>(ymd::math::fixed<31, int32_t>::from_bits(-1830727862)).to_bits() == -548009739
        && ymd::math::asin<31>(ymd::math::fixed<31, int32_t>::from_bits(-606481331)).to_bits() == -153711797
        && ymd::math::asin<31>(ymd::math::fixed<31, int32_t>::from_bits(108858800)).to_bits() == 27226368
        && ymd::math::asin<31>(ymd::math::fixed<31, int32_t>::from_bits(1484714549)).to_bits() == 409841450
        && ymd::math::asin<31>(ymd::math::fixed<31, int32_t>::from_bits(242587418)).to_bits() == 60776584
        && ymd::math::asin<31>(ymd::math::fixed<31, int32_t>::from_bits(-1355715031)).to_bits() == -366808189
        && ymd::math::asin<31>(ymd::math::fixed<31, int32_t>::from_bits(-1086931055)).to_bits() == -284920217
        && ymd::math::asin<31>(ymd::math::fixed<31, int32_t>::from_bits(58161516)).to_bits() == 14542157
        && ymd::math::asin<31>(ymd::math::fixed<31, int32_t>::from_bits(1039924101)).to_bits() == 271392804
        && ymd::math::asin<31>(ymd::math::fixed<31, int32_t>::from_bits(-449462966)).to_bits() == -113202720
        && ymd::math::asin<31>(ymd::math::fixed<31, int32_t>::from_bits(-341861887)).to_bits() == -85830631
        && ymd::math::asin<31>(ymd::math::fixed<31, int32_t>::from_bits(-128079550)).to_bits() == -32038902
        && ymd::math::asin<31>(ymd::math::fixed<31, int32_t>::from_bits(-1772640261)).to_bits() == -521301035
        && ymd::math::asin<31>(ymd::math::fixed<31, int32_t>::from_bits(-851120809)).to_bits() == -218785849
        && ymd::math::asin<31>(ymd::math::fixed<31, int32_t>::from_bits(262937056)).to_bits() == 65899624
        && ymd::math::asin<31>(ymd::math::fixed<31, int32_t>::from_bits(1981447013)).to_bits() == 630814032
        && ymd::math::asin<31>(ymd::math::fixed<31, int32_t>::from_bits(424788587)).to_bits() == 106902176
        && ymd::math::asin<31>(ymd::math::fixed<31, int32_t>::from_bits(-1065256180)).to_bits() == -278658568
        && ymd::math::asin<31>(ymd::math::fixed<31, int32_t>::from_bits(1391743053)).to_bits() == 378527150
        && ymd::math::asin<31>(ymd::math::fixed<31, int32_t>::from_bits(-315885458)).to_bits() == -79258960
        && ymd::math::asin<31>(ymd::math::fixed<31, int32_t>::from_bits(-928649502)).to_bits() == -240084827
        && ymd::math::asin<31>(ymd::math::fixed<31, int32_t>::from_bits(2079990533)).to_bits() == 708358378
        && ymd::math::asin<31>(ymd::math::fixed<31, int32_t>::from_bits(1767257823)).to_bits() == 518924892
        && ymd::math::asin<31>(ymd::math::fixed<31, int32_t>::from_bits(673894661)).to_bits() == 171368958
        && ymd::math::asin<31>(ymd::math::fixed<31, int32_t>::from_bits(-1241950950)).to_bits() == -331076631
        && ymd::math::asin<31>(ymd::math::fixed<31, int32_t>::from_bits(-2086416468)).to_bits() == -714975921
        && ymd::math::asin<31>(ymd::math::fixed<31, int32_t>::from_bits(-926504616)).to_bits() == -239490283
        && ymd::math::asin<31>(ymd::math::fixed<31, int32_t>::from_bits(258283985)).to_bits() == 64727694
        && ymd::math::asin<31>(ymd::math::fixed<31, int32_t>::from_bits(496485410)).to_bits() == 125254555
        && ymd::math::asin<31>(ymd::math::fixed<31, int32_t>::from_bits(-450095348)).to_bits() == -113364401
        && ymd::math::asin<31>(ymd::math::fixed<31, int32_t>::from_bits(1453853196)).to_bits() == 399261800
        && ymd::math::asin<31>(ymd::math::fixed<31, int32_t>::from_bits(1667422402)).to_bits() == 477288564
        && ymd::math::asin<31>(ymd::math::fixed<31, int32_t>::from_bits(17796118)).to_bits() == 4449080
        && ymd::math::asin<31>(ymd::math::fixed<31, int32_t>::from_bits(712999704)).to_bits() == 181698801
        && ymd::math::asin<31>(ymd::math::fixed<31, int32_t>::from_bits(-541773436)).to_bits() == -136922892
        && ymd::math::asin<31>(ymd::math::fixed<31, int32_t>::from_bits(-1074150367)).to_bits() == -281222897
        && ymd::math::asin<31>(ymd::math::fixed<31, int32_t>::from_bits(1732586898)).to_bits() == 503967952
        && ymd::math::asin<31>(ymd::math::fixed<31, int32_t>::from_bits(-176878630)).to_bits() == -44269810
        && ymd::math::asin<31>(ymd::math::fixed<31, int32_t>::from_bits(-2007492237)).to_bits() == -648393871
        && ymd::math::asin<31>(ymd::math::fixed<31, int32_t>::from_bits(955354195)).to_bits() == 247513990
        && ymd::math::asin<31>(ymd::math::fixed<31, int32_t>::from_bits(310140615)).to_bits() == 77807243
        && ymd::math::asin<31>(ymd::math::fixed<31, int32_t>::from_bits(2049343955)).to_bits() == 680381408
        && ymd::math::asin<31>(ymd::math::fixed<31, int32_t>::from_bits(-520195953)).to_bits() == -131355626
        && ymd::math::asin<31>(ymd::math::fixed<31, int32_t>::from_bits(1677785094)).to_bits() == 481419230
        && ymd::math::asin<31>(ymd::math::fixed<31, int32_t>::from_bits(-1749244386)).to_bits() == -511080887
        && ymd::math::asin<31>(ymd::math::fixed<31, int32_t>::from_bits(964674843)).to_bits() == 250118945
        ;
}
static_assert(ln_bomb_q31());

// ============ asin<32> bomb（128 点）============
constexpr bool ln_bomb_q32() {
    return true
        && ymd::math::asin<32>(ymd::math::fixed<32, int32_t>::from_bits(714399822)).to_bits() == 89716968
        && ymd::math::asin<32>(ymd::math::fixed<32, int32_t>::from_bits(2100015405)).to_bits() == 274278374
        && ymd::math::asin<32>(ymd::math::fixed<32, int32_t>::from_bits(2141888896)).to_bits() == 280297769
        && ymd::math::asin<32>(ymd::math::fixed<32, int32_t>::from_bits(567881729)).to_bits() == 71193689
        && ymd::math::asin<32>(ymd::math::fixed<32, int32_t>::from_bits(1738189128)).to_bits() == 223689831
        && ymd::math::asin<32>(ymd::math::fixed<32, int32_t>::from_bits(1448092826)).to_bits() == 184629389
        && ymd::math::asin<32>(ymd::math::fixed<32, int32_t>::from_bits(889574264)).to_bits() == 112007568
        && ymd::math::asin<32>(ymd::math::fixed<32, int32_t>::from_bits(1616989630)).to_bits() == 207231585
        && ymd::math::asin<32>(ymd::math::fixed<32, int32_t>::from_bits(1453099477)).to_bits() == 185294292
        && ymd::math::asin<32>(ymd::math::fixed<32, int32_t>::from_bits(-1080855406)).to_bits() == -136575242
        && ymd::math::asin<32>(ymd::math::fixed<32, int32_t>::from_bits(911398423)).to_bits() == 114797602
        && ymd::math::asin<32>(ymd::math::fixed<32, int32_t>::from_bits(-1416669736)).to_bits() == -180462959
        && ymd::math::asin<32>(ymd::math::fixed<32, int32_t>::from_bits(-583923985)).to_bits() == -73217247
        && ymd::math::asin<32>(ymd::math::fixed<32, int32_t>::from_bits(-1640245)).to_bits() == -205031
        && ymd::math::asin<32>(ymd::math::fixed<32, int32_t>::from_bits(771128190)).to_bits() == 96916551
        && ymd::math::asin<32>(ymd::math::fixed<32, int32_t>::from_bits(1985631977)).to_bits() == 258022994
        && ymd::math::asin<32>(ymd::math::fixed<32, int32_t>::from_bits(-719088482)).to_bits() == -90311387
        && ymd::math::asin<32>(ymd::math::fixed<32, int32_t>::from_bits(1193810016)).to_bits() == 151217818
        && ymd::math::asin<32>(ymd::math::fixed<32, int32_t>::from_bits(1564053829)).to_bits() == 200108081
        && ymd::math::asin<32>(ymd::math::fixed<32, int32_t>::from_bits(-1535304154)).to_bits() == -196254798
        && ymd::math::asin<32>(ymd::math::fixed<32, int32_t>::from_bits(-1582555093)).to_bits() == -202593501
        && ymd::math::asin<32>(ymd::math::fixed<32, int32_t>::from_bits(-876737446)).to_bits() == -110367928
        && ymd::math::asin<32>(ymd::math::fixed<32, int32_t>::from_bits(-694851514)).to_bits() == -87239865
        && ymd::math::asin<32>(ymd::math::fixed<32, int32_t>::from_bits(1680994979)).to_bits() == 215896465
        && ymd::math::asin<32>(ymd::math::fixed<32, int32_t>::from_bits(785226883)).to_bits() == 98708547
        && ymd::math::asin<32>(ymd::math::fixed<32, int32_t>::from_bits(-1822818191)).to_bits() == -235314766
        && ymd::math::asin<32>(ymd::math::fixed<32, int32_t>::from_bits(275534978)).to_bits() == 34465541
        && ymd::math::asin<32>(ymd::math::fixed<32, int32_t>::from_bits(-232159752)).to_bits() == -29034120
        && ymd::math::asin<32>(ymd::math::fixed<32, int32_t>::from_bits(-886740466)).to_bits() == -111645518
        && ymd::math::asin<32>(ymd::math::fixed<32, int32_t>::from_bits(1039654129)).to_bits() == 131260574
        && ymd::math::asin<32>(ymd::math::fixed<32, int32_t>::from_bits(-219894804)).to_bits() == -27498873
        && ymd::math::asin<32>(ymd::math::fixed<32, int32_t>::from_bits(-356960132)).to_bits() == -44671546
        && ymd::math::asin<32>(ymd::math::fixed<32, int32_t>::from_bits(1259552806)).to_bits() == 159792966
        && ymd::math::asin<32>(ymd::math::fixed<32, int32_t>::from_bits(2126852925)).to_bits() == 278131901
        && ymd::math::asin<32>(ymd::math::fixed<32, int32_t>::from_bits(1432543329)).to_bits() == 182566230
        && ymd::math::asin<32>(ymd::math::fixed<32, int32_t>::from_bits(71289020)).to_bits() == 8911536
        && ymd::math::asin<32>(ymd::math::fixed<32, int32_t>::from_bits(-1421359747)).to_bits() == -181084091
        && ymd::math::asin<32>(ymd::math::fixed<32, int32_t>::from_bits(-763620081)).to_bits() == -95962690
        && ymd::math::asin<32>(ymd::math::fixed<32, int32_t>::from_bits(-611656114)).to_bits() == -76717843
        && ymd::math::asin<32>(ymd::math::fixed<32, int32_t>::from_bits(-740904055)).to_bits() == -93078600
        && ymd::math::asin<32>(ymd::math::fixed<32, int32_t>::from_bits(499471437)).to_bits() == 62575518
        && ymd::math::asin<32>(ymd::math::fixed<32, int32_t>::from_bits(-1300400873)).to_bits() == -165142064
        && ymd::math::asin<32>(ymd::math::fixed<32, int32_t>::from_bits(-253438613)).to_bits() == -31698241
        && ymd::math::asin<32>(ymd::math::fixed<32, int32_t>::from_bits(1860033271)).to_bits() == 240463948
        && ymd::math::asin<32>(ymd::math::fixed<32, int32_t>::from_bits(1180066850)).to_bits() == 149430308
        && ymd::math::asin<32>(ymd::math::fixed<32, int32_t>::from_bits(1489103525)).to_bits() == 190084576
        && ymd::math::asin<32>(ymd::math::fixed<32, int32_t>::from_bits(373918261)).to_bits() == 46799028
        && ymd::math::asin<32>(ymd::math::fixed<32, int32_t>::from_bits(288907643)).to_bits() == 36140745
        && ymd::math::asin<32>(ymd::math::fixed<32, int32_t>::from_bits(1670158148)).to_bits() == 214425287
        && ymd::math::asin<32>(ymd::math::fixed<32, int32_t>::from_bits(5075215)).to_bits() == 634402
        && ymd::math::asin<32>(ymd::math::fixed<32, int32_t>::from_bits(1438703384)).to_bits() == 183383230
        && ymd::math::asin<32>(ymd::math::fixed<32, int32_t>::from_bits(1134584275)).to_bits() == 143526580
        && ymd::math::asin<32>(ymd::math::fixed<32, int32_t>::from_bits(155384368)).to_bits() == 19427285
        && ymd::math::asin<32>(ymd::math::fixed<32, int32_t>::from_bits(78777138)).to_bits() == 9847694
        && ymd::math::asin<32>(ymd::math::fixed<32, int32_t>::from_bits(-2147276672)).to_bits() == -281075079
        && ymd::math::asin<32>(ymd::math::fixed<32, int32_t>::from_bits(-335555703)).to_bits() == -41987252
        && ymd::math::asin<32>(ymd::math::fixed<32, int32_t>::from_bits(434187271)).to_bits() == 54366279
        && ymd::math::asin<32>(ymd::math::fixed<32, int32_t>::from_bits(-230395241)).to_bits() == -28813236
        && ymd::math::asin<32>(ymd::math::fixed<32, int32_t>::from_bits(1261876674)).to_bits() == 160096835
        && ymd::math::asin<32>(ymd::math::fixed<32, int32_t>::from_bits(-678890858)).to_bits() == -85218769
        && ymd::math::asin<32>(ymd::math::fixed<32, int32_t>::from_bits(1444477868)).to_bits() == 184149492
        && ymd::math::asin<32>(ymd::math::fixed<32, int32_t>::from_bits(698281228)).to_bits() == 87674330
        && ymd::math::asin<32>(ymd::math::fixed<32, int32_t>::from_bits(16076317)).to_bits() == 2009544
        && ymd::math::asin<32>(ymd::math::fixed<32, int32_t>::from_bits(1266820913)).to_bits() == 160743520
        && ymd::math::asin<32>(ymd::math::fixed<32, int32_t>::from_bits(-156045395)).to_bits() == -19509969
        && ymd::math::asin<32>(ymd::math::fixed<32, int32_t>::from_bits(1308048824)).to_bits() == 166145437
        && ymd::math::asin<32>(ymd::math::fixed<32, int32_t>::from_bits(1437269970)).to_bits() == 183193078
        && ymd::math::asin<32>(ymd::math::fixed<32, int32_t>::from_bits(-1301378328)).to_bits() == -165270268
        && ymd::math::asin<32>(ymd::math::fixed<32, int32_t>::from_bits(-1170572576)).to_bits() == -148196426
        && ymd::math::asin<32>(ymd::math::fixed<32, int32_t>::from_bits(1927228246)).to_bits() == 249822173
        && ymd::math::asin<32>(ymd::math::fixed<32, int32_t>::from_bits(767584203)).to_bits() == 96466269
        && ymd::math::asin<32>(ymd::math::fixed<32, int32_t>::from_bits(1651031524)).to_bits() == 211832846
        && ymd::math::asin<32>(ymd::math::fixed<32, int32_t>::from_bits(-2047286378)).to_bits() == -266751779
        && ymd::math::asin<32>(ymd::math::fixed<32, int32_t>::from_bits(2008061662)).to_bits() == 261189788
        && ymd::math::asin<32>(ymd::math::fixed<32, int32_t>::from_bits(1121296723)).to_bits() == 141805214
        && ymd::math::asin<32>(ymd::math::fixed<32, int32_t>::from_bits(1646801630)).to_bits() == 211260228
        && ymd::math::asin<32>(ymd::math::fixed<32, int32_t>::from_bits(1162903005)).to_bits() == 147200269
        && ymd::math::asin<32>(ymd::math::fixed<32, int32_t>::from_bits(-1620111565)).to_bits() == -207652889
        && ymd::math::asin<32>(ymd::math::fixed<32, int32_t>::from_bits(-1037525876)).to_bits() == -130986407
        && ymd::math::asin<32>(ymd::math::fixed<32, int32_t>::from_bits(-1357172252)).to_bits() == -172604694
        && ymd::math::asin<32>(ymd::math::fixed<32, int32_t>::from_bits(-868994490)).to_bits() == -109379429
        && ymd::math::asin<32>(ymd::math::fixed<32, int32_t>::from_bits(-1655587120)).to_bits() == -212449841
        && ymd::math::asin<32>(ymd::math::fixed<32, int32_t>::from_bits(788885191)).to_bits() == 99173713
        && ymd::math::asin<32>(ymd::math::fixed<32, int32_t>::from_bits(-1957764591)).to_bits() == -254101968
        && ymd::math::asin<32>(ymd::math::fixed<32, int32_t>::from_bits(-673956676)).to_bits() == -84594202
        && ymd::math::asin<32>(ymd::math::fixed<32, int32_t>::from_bits(2122272883)).to_bits() == 277473155
        && ymd::math::asin<32>(ymd::math::fixed<32, int32_t>::from_bits(-1925435288)).to_bits() == -249571419
        && ymd::math::asin<32>(ymd::math::fixed<32, int32_t>::from_bits(-2049673452)).to_bits() == -267091265
        && ymd::math::asin<32>(ymd::math::fixed<32, int32_t>::from_bits(715964607)).to_bits() == 89915336
        && ymd::math::asin<32>(ymd::math::fixed<32, int32_t>::from_bits(-688695848)).to_bits() == -86460228
        && ymd::math::asin<32>(ymd::math::fixed<32, int32_t>::from_bits(400580543)).to_bits() == 50145449
        && ymd::math::asin<32>(ymd::math::fixed<32, int32_t>::from_bits(-412279299)).to_bits() == -51614386
        && ymd::math::asin<32>(ymd::math::fixed<32, int32_t>::from_bits(-1533235311)).to_bits() == -195977924
        && ymd::math::asin<32>(ymd::math::fixed<32, int32_t>::from_bits(-1796573017)).to_bits() == -231697313
        && ymd::math::asin<32>(ymd::math::fixed<32, int32_t>::from_bits(-931422509)).to_bits() == -117360284
        && ymd::math::asin<32>(ymd::math::fixed<32, int32_t>::from_bits(833459906)).to_bits() == 104847696
        && ymd::math::asin<32>(ymd::math::fixed<32, int32_t>::from_bits(-82905475)).to_bits() == -10363829
        && ymd::math::asin<32>(ymd::math::fixed<32, int32_t>::from_bits(-1252686153)).to_bits() == -158895390
        && ymd::math::asin<32>(ymd::math::fixed<32, int32_t>::from_bits(2026671268)).to_bits() == 263824749
        && ymd::math::asin<32>(ymd::math::fixed<32, int32_t>::from_bits(1897123806)).to_bits() == 245619618
        && ymd::math::asin<32>(ymd::math::fixed<32, int32_t>::from_bits(2019619249)).to_bits() == 262825434
        && ymd::math::asin<32>(ymd::math::fixed<32, int32_t>::from_bits(681044568)).to_bits() == 85491420
        && ymd::math::asin<32>(ymd::math::fixed<32, int32_t>::from_bits(-357574755)).to_bits() == -44748641
        && ymd::math::asin<32>(ymd::math::fixed<32, int32_t>::from_bits(1903237171)).to_bits() == 246471719
        && ymd::math::asin<32>(ymd::math::fixed<32, int32_t>::from_bits(680945758)).to_bits() == 85478911
        && ymd::math::asin<32>(ymd::math::fixed<32, int32_t>::from_bits(-438938201)).to_bits() == -54963238
        && ymd::math::asin<32>(ymd::math::fixed<32, int32_t>::from_bits(449773502)).to_bits() == 56324957
        && ymd::math::asin<32>(ymd::math::fixed<32, int32_t>::from_bits(766531292)).to_bits() == 96332505
        && ymd::math::asin<32>(ymd::math::fixed<32, int32_t>::from_bits(701114821)).to_bits() == 88033325
        && ymd::math::asin<32>(ymd::math::fixed<32, int32_t>::from_bits(1830152190)).to_bits() == 236327670
        && ymd::math::asin<32>(ymd::math::fixed<32, int32_t>::from_bits(1172629119)).to_bits() == 148463626
        && ymd::math::asin<32>(ymd::math::fixed<32, int32_t>::from_bits(857754689)).to_bits() == 107945175
        && ymd::math::asin<32>(ymd::math::fixed<32, int32_t>::from_bits(-1051887072)).to_bits() == -132837142
        && ymd::math::asin<32>(ymd::math::fixed<32, int32_t>::from_bits(699982867)).to_bits() == 87889911
        && ymd::math::asin<32>(ymd::math::fixed<32, int32_t>::from_bits(1404376469)).to_bits() == 178836062
        && ymd::math::asin<32>(ymd::math::fixed<32, int32_t>::from_bits(1902643794)).to_bits() == 246388982
        && ymd::math::asin<32>(ymd::math::fixed<32, int32_t>::from_bits(-400339968)).to_bits() == -50115246
        && ymd::math::asin<32>(ymd::math::fixed<32, int32_t>::from_bits(110908377)).to_bits() == 13865088
        && ymd::math::asin<32>(ymd::math::fixed<32, int32_t>::from_bits(-512995353)).to_bits() == -64277875
        && ymd::math::asin<32>(ymd::math::fixed<32, int32_t>::from_bits(-169184645)).to_bits() == -21153554
        && ymd::math::asin<32>(ymd::math::fixed<32, int32_t>::from_bits(2068302815)).to_bits() == 269744725
        && ymd::math::asin<32>(ymd::math::fixed<32, int32_t>::from_bits(1356398522)).to_bits() == 172502757
        && ymd::math::asin<32>(ymd::math::fixed<32, int32_t>::from_bits(559550782)).to_bits() == 70143234
        && ymd::math::asin<32>(ymd::math::fixed<32, int32_t>::from_bits(-1825577575)).to_bits() == -235695762
        && ymd::math::asin<32>(ymd::math::fixed<32, int32_t>::from_bits(-1035538012)).to_bits() == -130730355
        && ymd::math::asin<32>(ymd::math::fixed<32, int32_t>::from_bits(-1184973718)).to_bits() == -150068327
        && ymd::math::asin<32>(ymd::math::fixed<32, int32_t>::from_bits(656930465)).to_bits() == 82439908
        && ymd::math::asin<32>(ymd::math::fixed<32, int32_t>::from_bits(-977504720)).to_bits() == -123268327
        ;
}
static_assert(ln_bomb_q32());


}
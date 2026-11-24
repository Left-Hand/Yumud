#include "setup_test.hpp"
#include "core/math/fixed/fxmath/exp.hpp"

namespace {

// ---- exp<8> 边界与归一化 ----
    static_assert(ymd::math::exp<8>(ymd::math::fixed<8, int32_t>::from_bits(-1419)).to_bits() == 1u);  // x=-1419
    static_assert(ymd::math::exp<8>(ymd::math::fixed<8, int32_t>::from_bits(-1418)).to_bits() == 1u);  // x=-1418
    static_assert(ymd::math::exp<8>(ymd::math::fixed<8, int32_t>::from_bits(-178)).to_bits() == 128u);  // x=-178
    static_assert(ymd::math::exp<8>(ymd::math::fixed<8, int32_t>::from_bits(-177)).to_bits() == 129u);  // x=-177
    static_assert(ymd::math::exp<8>(ymd::math::fixed<8, int32_t>::from_bits(-129)).to_bits() == 155u);  // x=-129
    static_assert(ymd::math::exp<8>(ymd::math::fixed<8, int32_t>::from_bits(-128)).to_bits() == 156u);  // x=-128
    static_assert(ymd::math::exp<8>(ymd::math::fixed<8, int32_t>::from_bits(-2)).to_bits() == 255u);  // x=-2
    static_assert(ymd::math::exp<8>(ymd::math::fixed<8, int32_t>::from_bits(-1)).to_bits() == 256u);  // x=-1
    static_assert(ymd::math::exp<8>(ymd::math::fixed<8, int32_t>::from_bits(0)).to_bits() == 256u);  // x=0
    static_assert(ymd::math::exp<8>(ymd::math::fixed<8, int32_t>::from_bits(1)).to_bits() == 258u);  // x=1
    static_assert(ymd::math::exp<8>(ymd::math::fixed<8, int32_t>::from_bits(2)).to_bits() == 259u);  // x=2
    static_assert(ymd::math::exp<8>(ymd::math::fixed<8, int32_t>::from_bits(128)).to_bits() == 423u);  // x=128
    static_assert(ymd::math::exp<8>(ymd::math::fixed<8, int32_t>::from_bits(129)).to_bits() == 425u);  // x=129
    static_assert(ymd::math::exp<8>(ymd::math::fixed<8, int32_t>::from_bits(177)).to_bits() == 512u);  // x=177
    static_assert(ymd::math::exp<8>(ymd::math::fixed<8, int32_t>::from_bits(178)).to_bits() == 514u);  // x=178
    static_assert(ymd::math::exp<8>(ymd::math::fixed<8, int32_t>::from_bits(4080)).to_bits() == 2137018445u);  // x=4080
    static_assert(ymd::math::exp<8>(ymd::math::fixed<8, int32_t>::from_bits(4081)).to_bits() == 2145382498u);  // x=4081

// ---- exp<16> 边界与归一化 ----
    static_assert(ymd::math::exp<16>(ymd::math::fixed<16, int32_t>::from_bits(-726817)).to_bits() == 1u);  // x=-726817
    static_assert(ymd::math::exp<16>(ymd::math::fixed<16, int32_t>::from_bits(-726816)).to_bits() == 1u);  // x=-726816
    static_assert(ymd::math::exp<16>(ymd::math::fixed<16, int32_t>::from_bits(-45427)).to_bits() == 32768u);  // x=-45427
    static_assert(ymd::math::exp<16>(ymd::math::fixed<16, int32_t>::from_bits(-45426)).to_bits() == 32769u);  // x=-45426
    static_assert(ymd::math::exp<16>(ymd::math::fixed<16, int32_t>::from_bits(-32769)).to_bits() == 39749u);  // x=-32769
    static_assert(ymd::math::exp<16>(ymd::math::fixed<16, int32_t>::from_bits(-32768)).to_bits() == 39750u);  // x=-32768
    static_assert(ymd::math::exp<16>(ymd::math::fixed<16, int32_t>::from_bits(-2)).to_bits() == 65534u);  // x=-2
    static_assert(ymd::math::exp<16>(ymd::math::fixed<16, int32_t>::from_bits(-1)).to_bits() == 65535u);  // x=-1
    static_assert(ymd::math::exp<16>(ymd::math::fixed<16, int32_t>::from_bits(0)).to_bits() == 65536u);  // x=0
    static_assert(ymd::math::exp<16>(ymd::math::fixed<16, int32_t>::from_bits(1)).to_bits() == 65538u);  // x=1
    static_assert(ymd::math::exp<16>(ymd::math::fixed<16, int32_t>::from_bits(2)).to_bits() == 65539u);  // x=2
    static_assert(ymd::math::exp<16>(ymd::math::fixed<16, int32_t>::from_bits(32768)).to_bits() == 108052u);  // x=32768
    static_assert(ymd::math::exp<16>(ymd::math::fixed<16, int32_t>::from_bits(32769)).to_bits() == 108053u);  // x=32769
    static_assert(ymd::math::exp<16>(ymd::math::fixed<16, int32_t>::from_bits(45426)).to_bits() == 131073u);  // x=45426
    static_assert(ymd::math::exp<16>(ymd::math::fixed<16, int32_t>::from_bits(45427)).to_bits() == 131075u);  // x=45427
    static_assert(ymd::math::exp<16>(ymd::math::fixed<16, int32_t>::from_bits(681390)).to_bits() == 2147437630u);  // x=681390
    static_assert(ymd::math::exp<16>(ymd::math::fixed<16, int32_t>::from_bits(681391)).to_bits() == 2147470397u);  // x=681391

// ---- exp<30> 边界与归一化 ----
    static_assert(ymd::math::exp<30>(ymd::math::fixed<30, int32_t>::from_bits(-2147483648)).to_bits() == 145315155u);  // x=-2147483648
    static_assert(ymd::math::exp<30>(ymd::math::fixed<30, int32_t>::from_bits(-2147483647)).to_bits() == 145315155u);  // x=-2147483647
    static_assert(ymd::math::exp<30>(ymd::math::fixed<30, int32_t>::from_bits(-744261118)).to_bits() == 536870913u);  // x=-744261118
    static_assert(ymd::math::exp<30>(ymd::math::fixed<30, int32_t>::from_bits(-744261117)).to_bits() == 536870913u);  // x=-744261117
    static_assert(ymd::math::exp<30>(ymd::math::fixed<30, int32_t>::from_bits(-536870913)).to_bits() == 651257337u);  // x=-536870913
    static_assert(ymd::math::exp<30>(ymd::math::fixed<30, int32_t>::from_bits(-536870912)).to_bits() == 651257337u);  // x=-536870912
    static_assert(ymd::math::exp<30>(ymd::math::fixed<30, int32_t>::from_bits(-2)).to_bits() == 1073741822u);  // x=-2
    static_assert(ymd::math::exp<30>(ymd::math::fixed<30, int32_t>::from_bits(-1)).to_bits() == 1073741823u);  // x=-1
    static_assert(ymd::math::exp<30>(ymd::math::fixed<30, int32_t>::from_bits(0)).to_bits() == 1073741824u);  // x=0
    static_assert(ymd::math::exp<30>(ymd::math::fixed<30, int32_t>::from_bits(1)).to_bits() == 1073741826u);  // x=1
    static_assert(ymd::math::exp<30>(ymd::math::fixed<30, int32_t>::from_bits(2)).to_bits() == 1073741827u);  // x=2
    static_assert(ymd::math::exp<30>(ymd::math::fixed<30, int32_t>::from_bits(536870912)).to_bits() == 1770300985u);  // x=536870912
    static_assert(ymd::math::exp<30>(ymd::math::fixed<30, int32_t>::from_bits(536870913)).to_bits() == 1770300987u);  // x=536870913
    static_assert(ymd::math::exp<30>(ymd::math::fixed<30, int32_t>::from_bits(744261116)).to_bits() == 2147483644u);  // x=744261116
    static_assert(ymd::math::exp<30>(ymd::math::fixed<30, int32_t>::from_bits(744261117)).to_bits() == 2147483646u);  // x=744261117
    static_assert(ymd::math::exp<30>(ymd::math::fixed<30, int32_t>::from_bits(744261118)).to_bits() == 4294967295u);  // x=744261118

// ---- exp<16> 全量扫描最坏 ulp 点 ----
    static_assert(ymd::math::exp<16>(ymd::math::fixed<16, int32_t>::from_bits(12023)).to_bits() == 78734u);  // worst |ulp|=1.500
    static_assert(ymd::math::exp<16>(ymd::math::fixed<16, int32_t>::from_bits(52970)).to_bits() == 147064u);  // worst |ulp|=1.500
    static_assert(ymd::math::exp<16>(ymd::math::fixed<16, int32_t>::from_bits(36802)).to_bits() == 114912u);  // worst |ulp|=1.500

// ---- exp<24> 全量扫描最坏 ulp 点 ----
    static_assert(ymd::math::exp<24>(ymd::math::fixed<24, int32_t>::from_bits(78660217)).to_bits() == 1823542044u);  // worst |ulp|=1.774
    static_assert(ymd::math::exp<24>(ymd::math::fixed<24, int32_t>::from_bits(78719108)).to_bits() == 1829954247u);  // worst |ulp|=1.769
    static_assert(ymd::math::exp<24>(ymd::math::fixed<24, int32_t>::from_bits(78601501)).to_bits() == 1817171264u);  // worst |ulp|=1.764

// ---- exp<30> 全量扫描最坏 ulp 点 ----
    static_assert(ymd::math::exp<30>(ymd::math::fixed<30, int32_t>::from_bits(32768)).to_bits() == 1073774594u);  // worst |ulp|=1.500
    static_assert(ymd::math::exp<30>(ymd::math::fixed<30, int32_t>::from_bits(86695)).to_bits() == 1073828524u);  // worst |ulp|=1.500
    static_assert(ymd::math::exp<30>(ymd::math::fixed<30, int32_t>::from_bits(73271)).to_bits() == 1073815099u);  // worst |ulp|=1.500



// ============ exp<8> ============
    static_assert(ymd::math::exp<8>(ymd::math::fixed<8, int32_t>::from_bits(-1419)).to_bits() == 1u);  // corner
    static_assert(ymd::math::exp<8>(ymd::math::fixed<8, int32_t>::from_bits(-1418)).to_bits() == 1u);  // corner
    static_assert(ymd::math::exp<8>(ymd::math::fixed<8, int32_t>::from_bits(-1417)).to_bits() == 1u);  // corner
    static_assert(ymd::math::exp<8>(ymd::math::fixed<8, int32_t>::from_bits(-178)).to_bits() == 128u);  // corner
    static_assert(ymd::math::exp<8>(ymd::math::fixed<8, int32_t>::from_bits(-177)).to_bits() == 129u);  // corner
    static_assert(ymd::math::exp<8>(ymd::math::fixed<8, int32_t>::from_bits(-176)).to_bits() == 129u);  // corner
    static_assert(ymd::math::exp<8>(ymd::math::fixed<8, int32_t>::from_bits(-129)).to_bits() == 155u);  // corner
    static_assert(ymd::math::exp<8>(ymd::math::fixed<8, int32_t>::from_bits(-128)).to_bits() == 156u);  // corner
    static_assert(ymd::math::exp<8>(ymd::math::fixed<8, int32_t>::from_bits(-127)).to_bits() == 157u);  // corner
    static_assert(ymd::math::exp<8>(ymd::math::fixed<8, int32_t>::from_bits(-65)).to_bits() == 199u);  // corner
    static_assert(ymd::math::exp<8>(ymd::math::fixed<8, int32_t>::from_bits(-64)).to_bits() == 200u);  // corner
    static_assert(ymd::math::exp<8>(ymd::math::fixed<8, int32_t>::from_bits(-63)).to_bits() == 201u);  // corner
    static_assert(ymd::math::exp<8>(ymd::math::fixed<8, int32_t>::from_bits(-33)).to_bits() == 226u);  // corner
    static_assert(ymd::math::exp<8>(ymd::math::fixed<8, int32_t>::from_bits(-32)).to_bits() == 226u);  // corner
    static_assert(ymd::math::exp<8>(ymd::math::fixed<8, int32_t>::from_bits(-31)).to_bits() == 227u);  // corner
    static_assert(ymd::math::exp<8>(ymd::math::fixed<8, int32_t>::from_bits(-17)).to_bits() == 240u);  // corner
    static_assert(ymd::math::exp<8>(ymd::math::fixed<8, int32_t>::from_bits(-16)).to_bits() == 241u);  // corner
    static_assert(ymd::math::exp<8>(ymd::math::fixed<8, int32_t>::from_bits(-15)).to_bits() == 242u);  // corner
    static_assert(ymd::math::exp<8>(ymd::math::fixed<8, int32_t>::from_bits(-9)).to_bits() == 248u);  // corner
    static_assert(ymd::math::exp<8>(ymd::math::fixed<8, int32_t>::from_bits(-8)).to_bits() == 249u);  // corner
    static_assert(ymd::math::exp<8>(ymd::math::fixed<8, int32_t>::from_bits(-7)).to_bits() == 250u);  // corner
    static_assert(ymd::math::exp<8>(ymd::math::fixed<8, int32_t>::from_bits(-5)).to_bits() == 252u);  // corner
    static_assert(ymd::math::exp<8>(ymd::math::fixed<8, int32_t>::from_bits(-4)).to_bits() == 253u);  // corner
    static_assert(ymd::math::exp<8>(ymd::math::fixed<8, int32_t>::from_bits(-3)).to_bits() == 254u);  // corner
    static_assert(ymd::math::exp<8>(ymd::math::fixed<8, int32_t>::from_bits(-2)).to_bits() == 255u);  // corner
    static_assert(ymd::math::exp<8>(ymd::math::fixed<8, int32_t>::from_bits(-1)).to_bits() == 256u);  // corner
    static_assert(ymd::math::exp<8>(ymd::math::fixed<8, int32_t>::from_bits(0)).to_bits() == 256u);  // corner
    static_assert(ymd::math::exp<8>(ymd::math::fixed<8, int32_t>::from_bits(1)).to_bits() == 258u);  // corner
    static_assert(ymd::math::exp<8>(ymd::math::fixed<8, int32_t>::from_bits(2)).to_bits() == 259u);  // corner
    static_assert(ymd::math::exp<8>(ymd::math::fixed<8, int32_t>::from_bits(3)).to_bits() == 260u);  // corner
    static_assert(ymd::math::exp<8>(ymd::math::fixed<8, int32_t>::from_bits(4)).to_bits() == 261u);  // corner
    static_assert(ymd::math::exp<8>(ymd::math::fixed<8, int32_t>::from_bits(5)).to_bits() == 262u);  // corner
    static_assert(ymd::math::exp<8>(ymd::math::fixed<8, int32_t>::from_bits(7)).to_bits() == 264u);  // corner
    static_assert(ymd::math::exp<8>(ymd::math::fixed<8, int32_t>::from_bits(8)).to_bits() == 265u);  // corner
    static_assert(ymd::math::exp<8>(ymd::math::fixed<8, int32_t>::from_bits(9)).to_bits() == 266u);  // corner
    static_assert(ymd::math::exp<8>(ymd::math::fixed<8, int32_t>::from_bits(15)).to_bits() == 272u);  // corner
    static_assert(ymd::math::exp<8>(ymd::math::fixed<8, int32_t>::from_bits(16)).to_bits() == 274u);  // corner
    static_assert(ymd::math::exp<8>(ymd::math::fixed<8, int32_t>::from_bits(17)).to_bits() == 275u);  // corner
    static_assert(ymd::math::exp<8>(ymd::math::fixed<8, int32_t>::from_bits(31)).to_bits() == 290u);  // corner
    static_assert(ymd::math::exp<8>(ymd::math::fixed<8, int32_t>::from_bits(32)).to_bits() == 291u);  // corner
    static_assert(ymd::math::exp<8>(ymd::math::fixed<8, int32_t>::from_bits(33)).to_bits() == 292u);  // corner
    static_assert(ymd::math::exp<8>(ymd::math::fixed<8, int32_t>::from_bits(63)).to_bits() == 328u);  // corner
    static_assert(ymd::math::exp<8>(ymd::math::fixed<8, int32_t>::from_bits(64)).to_bits() == 330u);  // corner
    static_assert(ymd::math::exp<8>(ymd::math::fixed<8, int32_t>::from_bits(65)).to_bits() == 331u);  // corner
    static_assert(ymd::math::exp<8>(ymd::math::fixed<8, int32_t>::from_bits(127)).to_bits() == 421u);  // corner
    static_assert(ymd::math::exp<8>(ymd::math::fixed<8, int32_t>::from_bits(128)).to_bits() == 423u);  // corner
    static_assert(ymd::math::exp<8>(ymd::math::fixed<8, int32_t>::from_bits(129)).to_bits() == 425u);  // corner
    static_assert(ymd::math::exp<8>(ymd::math::fixed<8, int32_t>::from_bits(176)).to_bits() == 510u);  // corner
    static_assert(ymd::math::exp<8>(ymd::math::fixed<8, int32_t>::from_bits(177)).to_bits() == 512u);  // corner
    static_assert(ymd::math::exp<8>(ymd::math::fixed<8, int32_t>::from_bits(178)).to_bits() == 514u);  // corner
    static_assert(ymd::math::exp<8>(ymd::math::fixed<8, int32_t>::from_bits(4079)).to_bits() == 2128686999u);  // corner
    static_assert(ymd::math::exp<8>(ymd::math::fixed<8, int32_t>::from_bits(4080)).to_bits() == 2137018445u);  // corner
    static_assert(ymd::math::exp<8>(ymd::math::fixed<8, int32_t>::from_bits(4081)).to_bits() == 2145382498u);  // corner

// ============ exp<12> ============
    static_assert(ymd::math::exp<12>(ymd::math::fixed<12, int32_t>::from_bits(-34069)).to_bits() == 1u);  // corner
    static_assert(ymd::math::exp<12>(ymd::math::fixed<12, int32_t>::from_bits(-34068)).to_bits() == 1u);  // corner
    static_assert(ymd::math::exp<12>(ymd::math::fixed<12, int32_t>::from_bits(-34067)).to_bits() == 1u);  // corner
    static_assert(ymd::math::exp<12>(ymd::math::fixed<12, int32_t>::from_bits(-2840)).to_bits() == 2048u);  // corner
    static_assert(ymd::math::exp<12>(ymd::math::fixed<12, int32_t>::from_bits(-2839)).to_bits() == 2049u);  // corner
    static_assert(ymd::math::exp<12>(ymd::math::fixed<12, int32_t>::from_bits(-2838)).to_bits() == 2049u);  // corner
    static_assert(ymd::math::exp<12>(ymd::math::fixed<12, int32_t>::from_bits(-2049)).to_bits() == 2484u);  // corner
    static_assert(ymd::math::exp<12>(ymd::math::fixed<12, int32_t>::from_bits(-2048)).to_bits() == 2485u);  // corner
    static_assert(ymd::math::exp<12>(ymd::math::fixed<12, int32_t>::from_bits(-2047)).to_bits() == 2485u);  // corner
    static_assert(ymd::math::exp<12>(ymd::math::fixed<12, int32_t>::from_bits(-1025)).to_bits() == 3189u);  // corner
    static_assert(ymd::math::exp<12>(ymd::math::fixed<12, int32_t>::from_bits(-1024)).to_bits() == 3190u);  // corner
    static_assert(ymd::math::exp<12>(ymd::math::fixed<12, int32_t>::from_bits(-1023)).to_bits() == 3191u);  // corner
    static_assert(ymd::math::exp<12>(ymd::math::fixed<12, int32_t>::from_bits(-513)).to_bits() == 3614u);  // corner
    static_assert(ymd::math::exp<12>(ymd::math::fixed<12, int32_t>::from_bits(-512)).to_bits() == 3615u);  // corner
    static_assert(ymd::math::exp<12>(ymd::math::fixed<12, int32_t>::from_bits(-511)).to_bits() == 3616u);  // corner
    static_assert(ymd::math::exp<12>(ymd::math::fixed<12, int32_t>::from_bits(-257)).to_bits() == 3847u);  // corner
    static_assert(ymd::math::exp<12>(ymd::math::fixed<12, int32_t>::from_bits(-256)).to_bits() == 3848u);  // corner
    static_assert(ymd::math::exp<12>(ymd::math::fixed<12, int32_t>::from_bits(-255)).to_bits() == 3849u);  // corner
    static_assert(ymd::math::exp<12>(ymd::math::fixed<12, int32_t>::from_bits(-129)).to_bits() == 3969u);  // corner
    static_assert(ymd::math::exp<12>(ymd::math::fixed<12, int32_t>::from_bits(-128)).to_bits() == 3970u);  // corner
    static_assert(ymd::math::exp<12>(ymd::math::fixed<12, int32_t>::from_bits(-127)).to_bits() == 3971u);  // corner
    static_assert(ymd::math::exp<12>(ymd::math::fixed<12, int32_t>::from_bits(-65)).to_bits() == 4032u);  // corner
    static_assert(ymd::math::exp<12>(ymd::math::fixed<12, int32_t>::from_bits(-64)).to_bits() == 4033u);  // corner
    static_assert(ymd::math::exp<12>(ymd::math::fixed<12, int32_t>::from_bits(-63)).to_bits() == 4034u);  // corner
    static_assert(ymd::math::exp<12>(ymd::math::fixed<12, int32_t>::from_bits(-33)).to_bits() == 4063u);  // corner
    static_assert(ymd::math::exp<12>(ymd::math::fixed<12, int32_t>::from_bits(-32)).to_bits() == 4064u);  // corner
    static_assert(ymd::math::exp<12>(ymd::math::fixed<12, int32_t>::from_bits(-31)).to_bits() == 4065u);  // corner
    static_assert(ymd::math::exp<12>(ymd::math::fixed<12, int32_t>::from_bits(-17)).to_bits() == 4079u);  // corner
    static_assert(ymd::math::exp<12>(ymd::math::fixed<12, int32_t>::from_bits(-16)).to_bits() == 4080u);  // corner
    static_assert(ymd::math::exp<12>(ymd::math::fixed<12, int32_t>::from_bits(-15)).to_bits() == 4081u);  // corner
    static_assert(ymd::math::exp<12>(ymd::math::fixed<12, int32_t>::from_bits(-9)).to_bits() == 4087u);  // corner
    static_assert(ymd::math::exp<12>(ymd::math::fixed<12, int32_t>::from_bits(-8)).to_bits() == 4088u);  // corner
    static_assert(ymd::math::exp<12>(ymd::math::fixed<12, int32_t>::from_bits(-7)).to_bits() == 4089u);  // corner
    static_assert(ymd::math::exp<12>(ymd::math::fixed<12, int32_t>::from_bits(-5)).to_bits() == 4091u);  // corner
    static_assert(ymd::math::exp<12>(ymd::math::fixed<12, int32_t>::from_bits(-4)).to_bits() == 4092u);  // corner
    static_assert(ymd::math::exp<12>(ymd::math::fixed<12, int32_t>::from_bits(-3)).to_bits() == 4093u);  // corner
    static_assert(ymd::math::exp<12>(ymd::math::fixed<12, int32_t>::from_bits(-2)).to_bits() == 4094u);  // corner
    static_assert(ymd::math::exp<12>(ymd::math::fixed<12, int32_t>::from_bits(-1)).to_bits() == 4095u);  // corner
    static_assert(ymd::math::exp<12>(ymd::math::fixed<12, int32_t>::from_bits(0)).to_bits() == 4096u);  // corner
    static_assert(ymd::math::exp<12>(ymd::math::fixed<12, int32_t>::from_bits(1)).to_bits() == 4098u);  // corner
    static_assert(ymd::math::exp<12>(ymd::math::fixed<12, int32_t>::from_bits(2)).to_bits() == 4099u);  // corner
    static_assert(ymd::math::exp<12>(ymd::math::fixed<12, int32_t>::from_bits(3)).to_bits() == 4100u);  // corner
    static_assert(ymd::math::exp<12>(ymd::math::fixed<12, int32_t>::from_bits(4)).to_bits() == 4101u);  // corner
    static_assert(ymd::math::exp<12>(ymd::math::fixed<12, int32_t>::from_bits(5)).to_bits() == 4102u);  // corner
    static_assert(ymd::math::exp<12>(ymd::math::fixed<12, int32_t>::from_bits(7)).to_bits() == 4104u);  // corner
    static_assert(ymd::math::exp<12>(ymd::math::fixed<12, int32_t>::from_bits(8)).to_bits() == 4105u);  // corner
    static_assert(ymd::math::exp<12>(ymd::math::fixed<12, int32_t>::from_bits(9)).to_bits() == 4106u);  // corner
    static_assert(ymd::math::exp<12>(ymd::math::fixed<12, int32_t>::from_bits(15)).to_bits() == 4112u);  // corner
    static_assert(ymd::math::exp<12>(ymd::math::fixed<12, int32_t>::from_bits(16)).to_bits() == 4113u);  // corner
    static_assert(ymd::math::exp<12>(ymd::math::fixed<12, int32_t>::from_bits(17)).to_bits() == 4114u);  // corner
    static_assert(ymd::math::exp<12>(ymd::math::fixed<12, int32_t>::from_bits(31)).to_bits() == 4128u);  // corner
    static_assert(ymd::math::exp<12>(ymd::math::fixed<12, int32_t>::from_bits(32)).to_bits() == 4129u);  // corner
    static_assert(ymd::math::exp<12>(ymd::math::fixed<12, int32_t>::from_bits(33)).to_bits() == 4130u);  // corner
    static_assert(ymd::math::exp<12>(ymd::math::fixed<12, int32_t>::from_bits(63)).to_bits() == 4160u);  // corner
    static_assert(ymd::math::exp<12>(ymd::math::fixed<12, int32_t>::from_bits(64)).to_bits() == 4162u);  // corner
    static_assert(ymd::math::exp<12>(ymd::math::fixed<12, int32_t>::from_bits(65)).to_bits() == 4163u);  // corner
    static_assert(ymd::math::exp<12>(ymd::math::fixed<12, int32_t>::from_bits(127)).to_bits() == 4226u);  // corner
    static_assert(ymd::math::exp<12>(ymd::math::fixed<12, int32_t>::from_bits(128)).to_bits() == 4227u);  // corner
    static_assert(ymd::math::exp<12>(ymd::math::fixed<12, int32_t>::from_bits(129)).to_bits() == 4228u);  // corner
    static_assert(ymd::math::exp<12>(ymd::math::fixed<12, int32_t>::from_bits(255)).to_bits() == 4360u);  // corner
    static_assert(ymd::math::exp<12>(ymd::math::fixed<12, int32_t>::from_bits(256)).to_bits() == 4361u);  // corner
    static_assert(ymd::math::exp<12>(ymd::math::fixed<12, int32_t>::from_bits(257)).to_bits() == 4362u);  // corner
    static_assert(ymd::math::exp<12>(ymd::math::fixed<12, int32_t>::from_bits(511)).to_bits() == 4641u);  // corner
    static_assert(ymd::math::exp<12>(ymd::math::fixed<12, int32_t>::from_bits(512)).to_bits() == 4642u);  // corner
    static_assert(ymd::math::exp<12>(ymd::math::fixed<12, int32_t>::from_bits(513)).to_bits() == 4644u);  // corner
    static_assert(ymd::math::exp<12>(ymd::math::fixed<12, int32_t>::from_bits(1023)).to_bits() == 5259u);  // corner
    static_assert(ymd::math::exp<12>(ymd::math::fixed<12, int32_t>::from_bits(1024)).to_bits() == 5260u);  // corner
    static_assert(ymd::math::exp<12>(ymd::math::fixed<12, int32_t>::from_bits(1025)).to_bits() == 5262u);  // corner
    static_assert(ymd::math::exp<12>(ymd::math::fixed<12, int32_t>::from_bits(2047)).to_bits() == 6753u);  // corner
    static_assert(ymd::math::exp<12>(ymd::math::fixed<12, int32_t>::from_bits(2048)).to_bits() == 6754u);  // corner
    static_assert(ymd::math::exp<12>(ymd::math::fixed<12, int32_t>::from_bits(2049)).to_bits() == 6756u);  // corner
    static_assert(ymd::math::exp<12>(ymd::math::fixed<12, int32_t>::from_bits(2838)).to_bits() == 8191u);  // corner
    static_assert(ymd::math::exp<12>(ymd::math::fixed<12, int32_t>::from_bits(2839)).to_bits() == 8193u);  // corner
    static_assert(ymd::math::exp<12>(ymd::math::fixed<12, int32_t>::from_bits(2840)).to_bits() == 8195u);  // corner
    static_assert(ymd::math::exp<12>(ymd::math::fixed<12, int32_t>::from_bits(53941)).to_bits() == 2146180570u);  // corner
    static_assert(ymd::math::exp<12>(ymd::math::fixed<12, int32_t>::from_bits(53942)).to_bits() == 2146704603u);  // corner
    static_assert(ymd::math::exp<12>(ymd::math::fixed<12, int32_t>::from_bits(53943)).to_bits() == 2147228765u);  // corner

// ============ exp<16> ============
    static_assert(ymd::math::exp<16>(ymd::math::fixed<16, int32_t>::from_bits(-726817)).to_bits() == 1u);  // corner
    static_assert(ymd::math::exp<16>(ymd::math::fixed<16, int32_t>::from_bits(-726816)).to_bits() == 1u);  // corner
    static_assert(ymd::math::exp<16>(ymd::math::fixed<16, int32_t>::from_bits(-726815)).to_bits() == 1u);  // corner
    static_assert(ymd::math::exp<16>(ymd::math::fixed<16, int32_t>::from_bits(-45427)).to_bits() == 32768u);  // corner
    static_assert(ymd::math::exp<16>(ymd::math::fixed<16, int32_t>::from_bits(-45426)).to_bits() == 32769u);  // corner
    static_assert(ymd::math::exp<16>(ymd::math::fixed<16, int32_t>::from_bits(-45425)).to_bits() == 32769u);  // corner
    static_assert(ymd::math::exp<16>(ymd::math::fixed<16, int32_t>::from_bits(-32769)).to_bits() == 39749u);  // corner
    static_assert(ymd::math::exp<16>(ymd::math::fixed<16, int32_t>::from_bits(-32768)).to_bits() == 39750u);  // corner
    static_assert(ymd::math::exp<16>(ymd::math::fixed<16, int32_t>::from_bits(-32767)).to_bits() == 39751u);  // corner
    static_assert(ymd::math::exp<16>(ymd::math::fixed<16, int32_t>::from_bits(-16385)).to_bits() == 51039u);  // corner
    static_assert(ymd::math::exp<16>(ymd::math::fixed<16, int32_t>::from_bits(-16384)).to_bits() == 51040u);  // corner
    static_assert(ymd::math::exp<16>(ymd::math::fixed<16, int32_t>::from_bits(-16383)).to_bits() == 51041u);  // corner
    static_assert(ymd::math::exp<16>(ymd::math::fixed<16, int32_t>::from_bits(-8193)).to_bits() == 57835u);  // corner
    static_assert(ymd::math::exp<16>(ymd::math::fixed<16, int32_t>::from_bits(-8192)).to_bits() == 57835u);  // corner
    static_assert(ymd::math::exp<16>(ymd::math::fixed<16, int32_t>::from_bits(-8191)).to_bits() == 57836u);  // corner
    static_assert(ymd::math::exp<16>(ymd::math::fixed<16, int32_t>::from_bits(-4097)).to_bits() == 61565u);  // corner
    static_assert(ymd::math::exp<16>(ymd::math::fixed<16, int32_t>::from_bits(-4096)).to_bits() == 61565u);  // corner
    static_assert(ymd::math::exp<16>(ymd::math::fixed<16, int32_t>::from_bits(-4095)).to_bits() == 61566u);  // corner
    static_assert(ymd::math::exp<16>(ymd::math::fixed<16, int32_t>::from_bits(-2049)).to_bits() == 63519u);  // corner
    static_assert(ymd::math::exp<16>(ymd::math::fixed<16, int32_t>::from_bits(-2048)).to_bits() == 63520u);  // corner
    static_assert(ymd::math::exp<16>(ymd::math::fixed<16, int32_t>::from_bits(-2047)).to_bits() == 63521u);  // corner
    static_assert(ymd::math::exp<16>(ymd::math::fixed<16, int32_t>::from_bits(-1025)).to_bits() == 64519u);  // corner
    static_assert(ymd::math::exp<16>(ymd::math::fixed<16, int32_t>::from_bits(-1024)).to_bits() == 64520u);  // corner
    static_assert(ymd::math::exp<16>(ymd::math::fixed<16, int32_t>::from_bits(-1023)).to_bits() == 64521u);  // corner
    static_assert(ymd::math::exp<16>(ymd::math::fixed<16, int32_t>::from_bits(-513)).to_bits() == 65025u);  // corner
    static_assert(ymd::math::exp<16>(ymd::math::fixed<16, int32_t>::from_bits(-512)).to_bits() == 65026u);  // corner
    static_assert(ymd::math::exp<16>(ymd::math::fixed<16, int32_t>::from_bits(-511)).to_bits() == 65027u);  // corner
    static_assert(ymd::math::exp<16>(ymd::math::fixed<16, int32_t>::from_bits(-257)).to_bits() == 65280u);  // corner
    static_assert(ymd::math::exp<16>(ymd::math::fixed<16, int32_t>::from_bits(-256)).to_bits() == 65281u);  // corner
    static_assert(ymd::math::exp<16>(ymd::math::fixed<16, int32_t>::from_bits(-255)).to_bits() == 65282u);  // corner
    static_assert(ymd::math::exp<16>(ymd::math::fixed<16, int32_t>::from_bits(-129)).to_bits() == 65407u);  // corner
    static_assert(ymd::math::exp<16>(ymd::math::fixed<16, int32_t>::from_bits(-128)).to_bits() == 65408u);  // corner
    static_assert(ymd::math::exp<16>(ymd::math::fixed<16, int32_t>::from_bits(-127)).to_bits() == 65409u);  // corner
    static_assert(ymd::math::exp<16>(ymd::math::fixed<16, int32_t>::from_bits(-65)).to_bits() == 65471u);  // corner
    static_assert(ymd::math::exp<16>(ymd::math::fixed<16, int32_t>::from_bits(-64)).to_bits() == 65472u);  // corner
    static_assert(ymd::math::exp<16>(ymd::math::fixed<16, int32_t>::from_bits(-63)).to_bits() == 65473u);  // corner
    static_assert(ymd::math::exp<16>(ymd::math::fixed<16, int32_t>::from_bits(-33)).to_bits() == 65503u);  // corner
    static_assert(ymd::math::exp<16>(ymd::math::fixed<16, int32_t>::from_bits(-32)).to_bits() == 65504u);  // corner
    static_assert(ymd::math::exp<16>(ymd::math::fixed<16, int32_t>::from_bits(-31)).to_bits() == 65505u);  // corner
    static_assert(ymd::math::exp<16>(ymd::math::fixed<16, int32_t>::from_bits(-17)).to_bits() == 65519u);  // corner
    static_assert(ymd::math::exp<16>(ymd::math::fixed<16, int32_t>::from_bits(-16)).to_bits() == 65520u);  // corner
    static_assert(ymd::math::exp<16>(ymd::math::fixed<16, int32_t>::from_bits(-15)).to_bits() == 65521u);  // corner
    static_assert(ymd::math::exp<16>(ymd::math::fixed<16, int32_t>::from_bits(-9)).to_bits() == 65527u);  // corner
    static_assert(ymd::math::exp<16>(ymd::math::fixed<16, int32_t>::from_bits(-8)).to_bits() == 65528u);  // corner
    static_assert(ymd::math::exp<16>(ymd::math::fixed<16, int32_t>::from_bits(-7)).to_bits() == 65529u);  // corner
    static_assert(ymd::math::exp<16>(ymd::math::fixed<16, int32_t>::from_bits(-5)).to_bits() == 65531u);  // corner
    static_assert(ymd::math::exp<16>(ymd::math::fixed<16, int32_t>::from_bits(-4)).to_bits() == 65532u);  // corner
    static_assert(ymd::math::exp<16>(ymd::math::fixed<16, int32_t>::from_bits(-3)).to_bits() == 65533u);  // corner
    static_assert(ymd::math::exp<16>(ymd::math::fixed<16, int32_t>::from_bits(-2)).to_bits() == 65534u);  // corner
    static_assert(ymd::math::exp<16>(ymd::math::fixed<16, int32_t>::from_bits(-1)).to_bits() == 65535u);  // corner
    static_assert(ymd::math::exp<16>(ymd::math::fixed<16, int32_t>::from_bits(0)).to_bits() == 65536u);  // corner
    static_assert(ymd::math::exp<16>(ymd::math::fixed<16, int32_t>::from_bits(1)).to_bits() == 65538u);  // corner
    static_assert(ymd::math::exp<16>(ymd::math::fixed<16, int32_t>::from_bits(2)).to_bits() == 65539u);  // corner
    static_assert(ymd::math::exp<16>(ymd::math::fixed<16, int32_t>::from_bits(3)).to_bits() == 65540u);  // corner
    static_assert(ymd::math::exp<16>(ymd::math::fixed<16, int32_t>::from_bits(4)).to_bits() == 65541u);  // corner
    static_assert(ymd::math::exp<16>(ymd::math::fixed<16, int32_t>::from_bits(5)).to_bits() == 65542u);  // corner
    static_assert(ymd::math::exp<16>(ymd::math::fixed<16, int32_t>::from_bits(7)).to_bits() == 65544u);  // corner
    static_assert(ymd::math::exp<16>(ymd::math::fixed<16, int32_t>::from_bits(8)).to_bits() == 65545u);  // corner
    static_assert(ymd::math::exp<16>(ymd::math::fixed<16, int32_t>::from_bits(9)).to_bits() == 65546u);  // corner
    static_assert(ymd::math::exp<16>(ymd::math::fixed<16, int32_t>::from_bits(15)).to_bits() == 65552u);  // corner
    static_assert(ymd::math::exp<16>(ymd::math::fixed<16, int32_t>::from_bits(16)).to_bits() == 65553u);  // corner
    static_assert(ymd::math::exp<16>(ymd::math::fixed<16, int32_t>::from_bits(17)).to_bits() == 65554u);  // corner
    static_assert(ymd::math::exp<16>(ymd::math::fixed<16, int32_t>::from_bits(31)).to_bits() == 65568u);  // corner
    static_assert(ymd::math::exp<16>(ymd::math::fixed<16, int32_t>::from_bits(32)).to_bits() == 65569u);  // corner
    static_assert(ymd::math::exp<16>(ymd::math::fixed<16, int32_t>::from_bits(33)).to_bits() == 65570u);  // corner
    static_assert(ymd::math::exp<16>(ymd::math::fixed<16, int32_t>::from_bits(63)).to_bits() == 65600u);  // corner
    static_assert(ymd::math::exp<16>(ymd::math::fixed<16, int32_t>::from_bits(64)).to_bits() == 65601u);  // corner
    static_assert(ymd::math::exp<16>(ymd::math::fixed<16, int32_t>::from_bits(65)).to_bits() == 65602u);  // corner
    static_assert(ymd::math::exp<16>(ymd::math::fixed<16, int32_t>::from_bits(127)).to_bits() == 65664u);  // corner
    static_assert(ymd::math::exp<16>(ymd::math::fixed<16, int32_t>::from_bits(128)).to_bits() == 65665u);  // corner
    static_assert(ymd::math::exp<16>(ymd::math::fixed<16, int32_t>::from_bits(129)).to_bits() == 65666u);  // corner
    static_assert(ymd::math::exp<16>(ymd::math::fixed<16, int32_t>::from_bits(255)).to_bits() == 65792u);  // corner
    static_assert(ymd::math::exp<16>(ymd::math::fixed<16, int32_t>::from_bits(256)).to_bits() == 65794u);  // corner
    static_assert(ymd::math::exp<16>(ymd::math::fixed<16, int32_t>::from_bits(257)).to_bits() == 65795u);  // corner
    static_assert(ymd::math::exp<16>(ymd::math::fixed<16, int32_t>::from_bits(511)).to_bits() == 66050u);  // corner
    static_assert(ymd::math::exp<16>(ymd::math::fixed<16, int32_t>::from_bits(512)).to_bits() == 66051u);  // corner
    static_assert(ymd::math::exp<16>(ymd::math::fixed<16, int32_t>::from_bits(513)).to_bits() == 66052u);  // corner
    static_assert(ymd::math::exp<16>(ymd::math::fixed<16, int32_t>::from_bits(1023)).to_bits() == 66568u);  // corner
    static_assert(ymd::math::exp<16>(ymd::math::fixed<16, int32_t>::from_bits(1024)).to_bits() == 66569u);  // corner
    static_assert(ymd::math::exp<16>(ymd::math::fixed<16, int32_t>::from_bits(1025)).to_bits() == 66570u);  // corner
    static_assert(ymd::math::exp<16>(ymd::math::fixed<16, int32_t>::from_bits(2047)).to_bits() == 67616u);  // corner
    static_assert(ymd::math::exp<16>(ymd::math::fixed<16, int32_t>::from_bits(2048)).to_bits() == 67617u);  // corner
    static_assert(ymd::math::exp<16>(ymd::math::fixed<16, int32_t>::from_bits(2049)).to_bits() == 67618u);  // corner
    static_assert(ymd::math::exp<16>(ymd::math::fixed<16, int32_t>::from_bits(4095)).to_bits() == 69763u);  // corner
    static_assert(ymd::math::exp<16>(ymd::math::fixed<16, int32_t>::from_bits(4096)).to_bits() == 69764u);  // corner
    static_assert(ymd::math::exp<16>(ymd::math::fixed<16, int32_t>::from_bits(4097)).to_bits() == 69765u);  // corner
    static_assert(ymd::math::exp<16>(ymd::math::fixed<16, int32_t>::from_bits(8191)).to_bits() == 74262u);  // corner
    static_assert(ymd::math::exp<16>(ymd::math::fixed<16, int32_t>::from_bits(8192)).to_bits() == 74263u);  // corner
    static_assert(ymd::math::exp<16>(ymd::math::fixed<16, int32_t>::from_bits(8193)).to_bits() == 74264u);  // corner
    static_assert(ymd::math::exp<16>(ymd::math::fixed<16, int32_t>::from_bits(16383)).to_bits() == 84150u);  // corner
    static_assert(ymd::math::exp<16>(ymd::math::fixed<16, int32_t>::from_bits(16384)).to_bits() == 84151u);  // corner
    static_assert(ymd::math::exp<16>(ymd::math::fixed<16, int32_t>::from_bits(16385)).to_bits() == 84152u);  // corner
    static_assert(ymd::math::exp<16>(ymd::math::fixed<16, int32_t>::from_bits(32767)).to_bits() == 108050u);  // corner
    static_assert(ymd::math::exp<16>(ymd::math::fixed<16, int32_t>::from_bits(32768)).to_bits() == 108052u);  // corner
    static_assert(ymd::math::exp<16>(ymd::math::fixed<16, int32_t>::from_bits(32769)).to_bits() == 108053u);  // corner
    static_assert(ymd::math::exp<16>(ymd::math::fixed<16, int32_t>::from_bits(45425)).to_bits() == 131071u);  // corner
    static_assert(ymd::math::exp<16>(ymd::math::fixed<16, int32_t>::from_bits(45426)).to_bits() == 131073u);  // corner
    static_assert(ymd::math::exp<16>(ymd::math::fixed<16, int32_t>::from_bits(45427)).to_bits() == 131075u);  // corner
    static_assert(ymd::math::exp<16>(ymd::math::fixed<16, int32_t>::from_bits(681389)).to_bits() == 2147404863u);  // corner
    static_assert(ymd::math::exp<16>(ymd::math::fixed<16, int32_t>::from_bits(681390)).to_bits() == 2147437630u);  // corner
    static_assert(ymd::math::exp<16>(ymd::math::fixed<16, int32_t>::from_bits(681391)).to_bits() == 2147470397u);  // corner

// ============ exp<20> ============
    static_assert(ymd::math::exp<20>(ymd::math::fixed<20, int32_t>::from_bits(-14536349)).to_bits() == 1u);  // corner
    static_assert(ymd::math::exp<20>(ymd::math::fixed<20, int32_t>::from_bits(-14536348)).to_bits() == 1u);  // corner
    static_assert(ymd::math::exp<20>(ymd::math::fixed<20, int32_t>::from_bits(-14536347)).to_bits() == 1u);  // corner
    static_assert(ymd::math::exp<20>(ymd::math::fixed<20, int32_t>::from_bits(-726818)).to_bits() == 524289u);  // corner
    static_assert(ymd::math::exp<20>(ymd::math::fixed<20, int32_t>::from_bits(-726817)).to_bits() == 524289u);  // corner
    static_assert(ymd::math::exp<20>(ymd::math::fixed<20, int32_t>::from_bits(-726816)).to_bits() == 524290u);  // corner
    static_assert(ymd::math::exp<20>(ymd::math::fixed<20, int32_t>::from_bits(-524289)).to_bits() == 635994u);  // corner
    static_assert(ymd::math::exp<20>(ymd::math::fixed<20, int32_t>::from_bits(-524288)).to_bits() == 635994u);  // corner
    static_assert(ymd::math::exp<20>(ymd::math::fixed<20, int32_t>::from_bits(-524287)).to_bits() == 635995u);  // corner
    static_assert(ymd::math::exp<20>(ymd::math::fixed<20, int32_t>::from_bits(-262145)).to_bits() == 816632u);  // corner
    static_assert(ymd::math::exp<20>(ymd::math::fixed<20, int32_t>::from_bits(-262144)).to_bits() == 816633u);  // corner
    static_assert(ymd::math::exp<20>(ymd::math::fixed<20, int32_t>::from_bits(-262143)).to_bits() == 816633u);  // corner
    static_assert(ymd::math::exp<20>(ymd::math::fixed<20, int32_t>::from_bits(-131073)).to_bits() == 925365u);  // corner
    static_assert(ymd::math::exp<20>(ymd::math::fixed<20, int32_t>::from_bits(-131072)).to_bits() == 925366u);  // corner
    static_assert(ymd::math::exp<20>(ymd::math::fixed<20, int32_t>::from_bits(-131071)).to_bits() == 925367u);  // corner
    static_assert(ymd::math::exp<20>(ymd::math::fixed<20, int32_t>::from_bits(-65537)).to_bits() == 985046u);  // corner
    static_assert(ymd::math::exp<20>(ymd::math::fixed<20, int32_t>::from_bits(-65536)).to_bits() == 985047u);  // corner
    static_assert(ymd::math::exp<20>(ymd::math::fixed<20, int32_t>::from_bits(-65535)).to_bits() == 985048u);  // corner
    static_assert(ymd::math::exp<20>(ymd::math::fixed<20, int32_t>::from_bits(-32769)).to_bits() == 1016315u);  // corner
    static_assert(ymd::math::exp<20>(ymd::math::fixed<20, int32_t>::from_bits(-32768)).to_bits() == 1016316u);  // corner
    static_assert(ymd::math::exp<20>(ymd::math::fixed<20, int32_t>::from_bits(-32767)).to_bits() == 1016317u);  // corner
    static_assert(ymd::math::exp<20>(ymd::math::fixed<20, int32_t>::from_bits(-16385)).to_bits() == 1032319u);  // corner
    static_assert(ymd::math::exp<20>(ymd::math::fixed<20, int32_t>::from_bits(-16384)).to_bits() == 1032320u);  // corner
    static_assert(ymd::math::exp<20>(ymd::math::fixed<20, int32_t>::from_bits(-16383)).to_bits() == 1032321u);  // corner
    static_assert(ymd::math::exp<20>(ymd::math::fixed<20, int32_t>::from_bits(-8193)).to_bits() == 1040416u);  // corner
    static_assert(ymd::math::exp<20>(ymd::math::fixed<20, int32_t>::from_bits(-8192)).to_bits() == 1040417u);  // corner
    static_assert(ymd::math::exp<20>(ymd::math::fixed<20, int32_t>::from_bits(-8191)).to_bits() == 1040418u);  // corner
    static_assert(ymd::math::exp<20>(ymd::math::fixed<20, int32_t>::from_bits(-4097)).to_bits() == 1044488u);  // corner
    static_assert(ymd::math::exp<20>(ymd::math::fixed<20, int32_t>::from_bits(-4096)).to_bits() == 1044489u);  // corner
    static_assert(ymd::math::exp<20>(ymd::math::fixed<20, int32_t>::from_bits(-4095)).to_bits() == 1044490u);  // corner
    static_assert(ymd::math::exp<20>(ymd::math::fixed<20, int32_t>::from_bits(-2049)).to_bits() == 1046530u);  // corner
    static_assert(ymd::math::exp<20>(ymd::math::fixed<20, int32_t>::from_bits(-2048)).to_bits() == 1046531u);  // corner
    static_assert(ymd::math::exp<20>(ymd::math::fixed<20, int32_t>::from_bits(-2047)).to_bits() == 1046532u);  // corner
    static_assert(ymd::math::exp<20>(ymd::math::fixed<20, int32_t>::from_bits(-1025)).to_bits() == 1047552u);  // corner
    static_assert(ymd::math::exp<20>(ymd::math::fixed<20, int32_t>::from_bits(-1024)).to_bits() == 1047553u);  // corner
    static_assert(ymd::math::exp<20>(ymd::math::fixed<20, int32_t>::from_bits(-1023)).to_bits() == 1047554u);  // corner
    static_assert(ymd::math::exp<20>(ymd::math::fixed<20, int32_t>::from_bits(-513)).to_bits() == 1048064u);  // corner
    static_assert(ymd::math::exp<20>(ymd::math::fixed<20, int32_t>::from_bits(-512)).to_bits() == 1048065u);  // corner
    static_assert(ymd::math::exp<20>(ymd::math::fixed<20, int32_t>::from_bits(-511)).to_bits() == 1048066u);  // corner
    static_assert(ymd::math::exp<20>(ymd::math::fixed<20, int32_t>::from_bits(-257)).to_bits() == 1048320u);  // corner
    static_assert(ymd::math::exp<20>(ymd::math::fixed<20, int32_t>::from_bits(-256)).to_bits() == 1048321u);  // corner
    static_assert(ymd::math::exp<20>(ymd::math::fixed<20, int32_t>::from_bits(-255)).to_bits() == 1048322u);  // corner
    static_assert(ymd::math::exp<20>(ymd::math::fixed<20, int32_t>::from_bits(-129)).to_bits() == 1048448u);  // corner
    static_assert(ymd::math::exp<20>(ymd::math::fixed<20, int32_t>::from_bits(-128)).to_bits() == 1048449u);  // corner
    static_assert(ymd::math::exp<20>(ymd::math::fixed<20, int32_t>::from_bits(-127)).to_bits() == 1048450u);  // corner
    static_assert(ymd::math::exp<20>(ymd::math::fixed<20, int32_t>::from_bits(-65)).to_bits() == 1048512u);  // corner
    static_assert(ymd::math::exp<20>(ymd::math::fixed<20, int32_t>::from_bits(-64)).to_bits() == 1048513u);  // corner
    static_assert(ymd::math::exp<20>(ymd::math::fixed<20, int32_t>::from_bits(-63)).to_bits() == 1048514u);  // corner
    static_assert(ymd::math::exp<20>(ymd::math::fixed<20, int32_t>::from_bits(-33)).to_bits() == 1048544u);  // corner
    static_assert(ymd::math::exp<20>(ymd::math::fixed<20, int32_t>::from_bits(-32)).to_bits() == 1048545u);  // corner
    static_assert(ymd::math::exp<20>(ymd::math::fixed<20, int32_t>::from_bits(-31)).to_bits() == 1048546u);  // corner
    static_assert(ymd::math::exp<20>(ymd::math::fixed<20, int32_t>::from_bits(-17)).to_bits() == 1048560u);  // corner
    static_assert(ymd::math::exp<20>(ymd::math::fixed<20, int32_t>::from_bits(-16)).to_bits() == 1048561u);  // corner
    static_assert(ymd::math::exp<20>(ymd::math::fixed<20, int32_t>::from_bits(-15)).to_bits() == 1048562u);  // corner
    static_assert(ymd::math::exp<20>(ymd::math::fixed<20, int32_t>::from_bits(-9)).to_bits() == 1048568u);  // corner
    static_assert(ymd::math::exp<20>(ymd::math::fixed<20, int32_t>::from_bits(-8)).to_bits() == 1048569u);  // corner
    static_assert(ymd::math::exp<20>(ymd::math::fixed<20, int32_t>::from_bits(-7)).to_bits() == 1048570u);  // corner
    static_assert(ymd::math::exp<20>(ymd::math::fixed<20, int32_t>::from_bits(-5)).to_bits() == 1048572u);  // corner
    static_assert(ymd::math::exp<20>(ymd::math::fixed<20, int32_t>::from_bits(-4)).to_bits() == 1048573u);  // corner
    static_assert(ymd::math::exp<20>(ymd::math::fixed<20, int32_t>::from_bits(-3)).to_bits() == 1048574u);  // corner
    static_assert(ymd::math::exp<20>(ymd::math::fixed<20, int32_t>::from_bits(-2)).to_bits() == 1048575u);  // corner
    static_assert(ymd::math::exp<20>(ymd::math::fixed<20, int32_t>::from_bits(-1)).to_bits() == 1048576u);  // corner
    static_assert(ymd::math::exp<20>(ymd::math::fixed<20, int32_t>::from_bits(0)).to_bits() == 1048576u);  // corner
    static_assert(ymd::math::exp<20>(ymd::math::fixed<20, int32_t>::from_bits(1)).to_bits() == 1048578u);  // corner
    static_assert(ymd::math::exp<20>(ymd::math::fixed<20, int32_t>::from_bits(2)).to_bits() == 1048579u);  // corner
    static_assert(ymd::math::exp<20>(ymd::math::fixed<20, int32_t>::from_bits(3)).to_bits() == 1048580u);  // corner
    static_assert(ymd::math::exp<20>(ymd::math::fixed<20, int32_t>::from_bits(4)).to_bits() == 1048581u);  // corner
    static_assert(ymd::math::exp<20>(ymd::math::fixed<20, int32_t>::from_bits(5)).to_bits() == 1048582u);  // corner
    static_assert(ymd::math::exp<20>(ymd::math::fixed<20, int32_t>::from_bits(7)).to_bits() == 1048584u);  // corner
    static_assert(ymd::math::exp<20>(ymd::math::fixed<20, int32_t>::from_bits(8)).to_bits() == 1048585u);  // corner
    static_assert(ymd::math::exp<20>(ymd::math::fixed<20, int32_t>::from_bits(9)).to_bits() == 1048586u);  // corner
    static_assert(ymd::math::exp<20>(ymd::math::fixed<20, int32_t>::from_bits(15)).to_bits() == 1048592u);  // corner
    static_assert(ymd::math::exp<20>(ymd::math::fixed<20, int32_t>::from_bits(16)).to_bits() == 1048593u);  // corner
    static_assert(ymd::math::exp<20>(ymd::math::fixed<20, int32_t>::from_bits(17)).to_bits() == 1048594u);  // corner
    static_assert(ymd::math::exp<20>(ymd::math::fixed<20, int32_t>::from_bits(31)).to_bits() == 1048608u);  // corner
    static_assert(ymd::math::exp<20>(ymd::math::fixed<20, int32_t>::from_bits(32)).to_bits() == 1048609u);  // corner
    static_assert(ymd::math::exp<20>(ymd::math::fixed<20, int32_t>::from_bits(33)).to_bits() == 1048610u);  // corner
    static_assert(ymd::math::exp<20>(ymd::math::fixed<20, int32_t>::from_bits(63)).to_bits() == 1048640u);  // corner
    static_assert(ymd::math::exp<20>(ymd::math::fixed<20, int32_t>::from_bits(64)).to_bits() == 1048641u);  // corner
    static_assert(ymd::math::exp<20>(ymd::math::fixed<20, int32_t>::from_bits(65)).to_bits() == 1048642u);  // corner
    static_assert(ymd::math::exp<20>(ymd::math::fixed<20, int32_t>::from_bits(127)).to_bits() == 1048704u);  // corner
    static_assert(ymd::math::exp<20>(ymd::math::fixed<20, int32_t>::from_bits(128)).to_bits() == 1048705u);  // corner
    static_assert(ymd::math::exp<20>(ymd::math::fixed<20, int32_t>::from_bits(129)).to_bits() == 1048706u);  // corner
    static_assert(ymd::math::exp<20>(ymd::math::fixed<20, int32_t>::from_bits(255)).to_bits() == 1048832u);  // corner
    static_assert(ymd::math::exp<20>(ymd::math::fixed<20, int32_t>::from_bits(256)).to_bits() == 1048833u);  // corner
    static_assert(ymd::math::exp<20>(ymd::math::fixed<20, int32_t>::from_bits(257)).to_bits() == 1048834u);  // corner
    static_assert(ymd::math::exp<20>(ymd::math::fixed<20, int32_t>::from_bits(511)).to_bits() == 1049088u);  // corner
    static_assert(ymd::math::exp<20>(ymd::math::fixed<20, int32_t>::from_bits(512)).to_bits() == 1049089u);  // corner
    static_assert(ymd::math::exp<20>(ymd::math::fixed<20, int32_t>::from_bits(513)).to_bits() == 1049090u);  // corner
    static_assert(ymd::math::exp<20>(ymd::math::fixed<20, int32_t>::from_bits(1023)).to_bits() == 1049600u);  // corner
    static_assert(ymd::math::exp<20>(ymd::math::fixed<20, int32_t>::from_bits(1024)).to_bits() == 1049602u);  // corner
    static_assert(ymd::math::exp<20>(ymd::math::fixed<20, int32_t>::from_bits(1025)).to_bits() == 1049603u);  // corner
    static_assert(ymd::math::exp<20>(ymd::math::fixed<20, int32_t>::from_bits(2047)).to_bits() == 1050626u);  // corner
    static_assert(ymd::math::exp<20>(ymd::math::fixed<20, int32_t>::from_bits(2048)).to_bits() == 1050627u);  // corner
    static_assert(ymd::math::exp<20>(ymd::math::fixed<20, int32_t>::from_bits(2049)).to_bits() == 1050628u);  // corner
    static_assert(ymd::math::exp<20>(ymd::math::fixed<20, int32_t>::from_bits(4095)).to_bits() == 1052680u);  // corner
    static_assert(ymd::math::exp<20>(ymd::math::fixed<20, int32_t>::from_bits(4096)).to_bits() == 1052681u);  // corner
    static_assert(ymd::math::exp<20>(ymd::math::fixed<20, int32_t>::from_bits(4097)).to_bits() == 1052682u);  // corner
    static_assert(ymd::math::exp<20>(ymd::math::fixed<20, int32_t>::from_bits(8191)).to_bits() == 1056800u);  // corner
    static_assert(ymd::math::exp<20>(ymd::math::fixed<20, int32_t>::from_bits(8192)).to_bits() == 1056801u);  // corner
    static_assert(ymd::math::exp<20>(ymd::math::fixed<20, int32_t>::from_bits(8193)).to_bits() == 1056802u);  // corner
    static_assert(ymd::math::exp<20>(ymd::math::fixed<20, int32_t>::from_bits(16383)).to_bits() == 1065089u);  // corner
    static_assert(ymd::math::exp<20>(ymd::math::fixed<20, int32_t>::from_bits(16384)).to_bits() == 1065090u);  // corner
    static_assert(ymd::math::exp<20>(ymd::math::fixed<20, int32_t>::from_bits(16385)).to_bits() == 1065091u);  // corner
    static_assert(ymd::math::exp<20>(ymd::math::fixed<20, int32_t>::from_bits(32767)).to_bits() == 1081861u);  // corner
    static_assert(ymd::math::exp<20>(ymd::math::fixed<20, int32_t>::from_bits(32768)).to_bits() == 1081862u);  // corner
    static_assert(ymd::math::exp<20>(ymd::math::fixed<20, int32_t>::from_bits(32769)).to_bits() == 1081863u);  // corner
    static_assert(ymd::math::exp<20>(ymd::math::fixed<20, int32_t>::from_bits(65535)).to_bits() == 1116203u);  // corner
    static_assert(ymd::math::exp<20>(ymd::math::fixed<20, int32_t>::from_bits(65536)).to_bits() == 1116204u);  // corner
    static_assert(ymd::math::exp<20>(ymd::math::fixed<20, int32_t>::from_bits(65537)).to_bits() == 1116205u);  // corner
    static_assert(ymd::math::exp<20>(ymd::math::fixed<20, int32_t>::from_bits(131071)).to_bits() == 1188192u);  // corner
    static_assert(ymd::math::exp<20>(ymd::math::fixed<20, int32_t>::from_bits(131072)).to_bits() == 1188193u);  // corner
    static_assert(ymd::math::exp<20>(ymd::math::fixed<20, int32_t>::from_bits(131073)).to_bits() == 1188194u);  // corner
    static_assert(ymd::math::exp<20>(ymd::math::fixed<20, int32_t>::from_bits(262143)).to_bits() == 1346398u);  // corner
    static_assert(ymd::math::exp<20>(ymd::math::fixed<20, int32_t>::from_bits(262144)).to_bits() == 1346399u);  // corner
    static_assert(ymd::math::exp<20>(ymd::math::fixed<20, int32_t>::from_bits(262145)).to_bits() == 1346401u);  // corner
    static_assert(ymd::math::exp<20>(ymd::math::fixed<20, int32_t>::from_bits(524287)).to_bits() == 1728809u);  // corner
    static_assert(ymd::math::exp<20>(ymd::math::fixed<20, int32_t>::from_bits(524288)).to_bits() == 1728811u);  // corner
    static_assert(ymd::math::exp<20>(ymd::math::fixed<20, int32_t>::from_bits(524289)).to_bits() == 1728812u);  // corner
    static_assert(ymd::math::exp<20>(ymd::math::fixed<20, int32_t>::from_bits(726816)).to_bits() == 2097150u);  // corner
    static_assert(ymd::math::exp<20>(ymd::math::fixed<20, int32_t>::from_bits(726817)).to_bits() == 2097152u);  // corner
    static_assert(ymd::math::exp<20>(ymd::math::fixed<20, int32_t>::from_bits(726818)).to_bits() == 2097154u);  // corner
    static_assert(ymd::math::exp<20>(ymd::math::fixed<20, int32_t>::from_bits(7994990)).to_bits() == 2147478573u);  // corner
    static_assert(ymd::math::exp<20>(ymd::math::fixed<20, int32_t>::from_bits(7994991)).to_bits() == 2147480621u);  // corner
    static_assert(ymd::math::exp<20>(ymd::math::fixed<20, int32_t>::from_bits(7994992)).to_bits() == 2147482669u);  // corner

// ============ exp<24> ============
    static_assert(ymd::math::exp<24>(ymd::math::fixed<24, int32_t>::from_bits(-279097919)).to_bits() == 1u);  // corner
    static_assert(ymd::math::exp<24>(ymd::math::fixed<24, int32_t>::from_bits(-279097918)).to_bits() == 1u);  // corner
    static_assert(ymd::math::exp<24>(ymd::math::fixed<24, int32_t>::from_bits(-279097917)).to_bits() == 1u);  // corner
    static_assert(ymd::math::exp<24>(ymd::math::fixed<24, int32_t>::from_bits(-11629080)).to_bits() == 8388609u);  // corner
    static_assert(ymd::math::exp<24>(ymd::math::fixed<24, int32_t>::from_bits(-11629079)).to_bits() == 8388609u);  // corner
    static_assert(ymd::math::exp<24>(ymd::math::fixed<24, int32_t>::from_bits(-11629078)).to_bits() == 8388610u);  // corner
    static_assert(ymd::math::exp<24>(ymd::math::fixed<24, int32_t>::from_bits(-8388609)).to_bits() == 10175896u);  // corner
    static_assert(ymd::math::exp<24>(ymd::math::fixed<24, int32_t>::from_bits(-8388608)).to_bits() == 10175896u);  // corner
    static_assert(ymd::math::exp<24>(ymd::math::fixed<24, int32_t>::from_bits(-8388607)).to_bits() == 10175897u);  // corner
    static_assert(ymd::math::exp<24>(ymd::math::fixed<24, int32_t>::from_bits(-4194305)).to_bits() == 13066108u);  // corner
    static_assert(ymd::math::exp<24>(ymd::math::fixed<24, int32_t>::from_bits(-4194304)).to_bits() == 13066109u);  // corner
    static_assert(ymd::math::exp<24>(ymd::math::fixed<24, int32_t>::from_bits(-4194303)).to_bits() == 13066110u);  // corner
    static_assert(ymd::math::exp<24>(ymd::math::fixed<24, int32_t>::from_bits(-2097153)).to_bits() == 14805840u);  // corner
    static_assert(ymd::math::exp<24>(ymd::math::fixed<24, int32_t>::from_bits(-2097152)).to_bits() == 14805841u);  // corner
    static_assert(ymd::math::exp<24>(ymd::math::fixed<24, int32_t>::from_bits(-2097151)).to_bits() == 14805842u);  // corner
    static_assert(ymd::math::exp<24>(ymd::math::fixed<24, int32_t>::from_bits(-1048577)).to_bits() == 15760735u);  // corner
    static_assert(ymd::math::exp<24>(ymd::math::fixed<24, int32_t>::from_bits(-1048576)).to_bits() == 15760736u);  // corner
    static_assert(ymd::math::exp<24>(ymd::math::fixed<24, int32_t>::from_bits(-1048575)).to_bits() == 15760737u);  // corner
    static_assert(ymd::math::exp<24>(ymd::math::fixed<24, int32_t>::from_bits(-524289)).to_bits() == 16261034u);  // corner
    static_assert(ymd::math::exp<24>(ymd::math::fixed<24, int32_t>::from_bits(-524288)).to_bits() == 16261035u);  // corner
    static_assert(ymd::math::exp<24>(ymd::math::fixed<24, int32_t>::from_bits(-524287)).to_bits() == 16261036u);  // corner
    static_assert(ymd::math::exp<24>(ymd::math::fixed<24, int32_t>::from_bits(-262145)).to_bits() == 16517108u);  // corner
    static_assert(ymd::math::exp<24>(ymd::math::fixed<24, int32_t>::from_bits(-262144)).to_bits() == 16517109u);  // corner
    static_assert(ymd::math::exp<24>(ymd::math::fixed<24, int32_t>::from_bits(-262143)).to_bits() == 16517110u);  // corner
    static_assert(ymd::math::exp<24>(ymd::math::fixed<24, int32_t>::from_bits(-131073)).to_bits() == 16646654u);  // corner
    static_assert(ymd::math::exp<24>(ymd::math::fixed<24, int32_t>::from_bits(-131072)).to_bits() == 16646655u);  // corner
    static_assert(ymd::math::exp<24>(ymd::math::fixed<24, int32_t>::from_bits(-131071)).to_bits() == 16646656u);  // corner
    static_assert(ymd::math::exp<24>(ymd::math::fixed<24, int32_t>::from_bits(-65537)).to_bits() == 16711807u);  // corner
    static_assert(ymd::math::exp<24>(ymd::math::fixed<24, int32_t>::from_bits(-65536)).to_bits() == 16711808u);  // corner
    static_assert(ymd::math::exp<24>(ymd::math::fixed<24, int32_t>::from_bits(-65535)).to_bits() == 16711809u);  // corner
    static_assert(ymd::math::exp<24>(ymd::math::fixed<24, int32_t>::from_bits(-32769)).to_bits() == 16744479u);  // corner
    static_assert(ymd::math::exp<24>(ymd::math::fixed<24, int32_t>::from_bits(-32768)).to_bits() == 16744480u);  // corner
    static_assert(ymd::math::exp<24>(ymd::math::fixed<24, int32_t>::from_bits(-32767)).to_bits() == 16744481u);  // corner
    static_assert(ymd::math::exp<24>(ymd::math::fixed<24, int32_t>::from_bits(-16385)).to_bits() == 16760839u);  // corner
    static_assert(ymd::math::exp<24>(ymd::math::fixed<24, int32_t>::from_bits(-16384)).to_bits() == 16760840u);  // corner
    static_assert(ymd::math::exp<24>(ymd::math::fixed<24, int32_t>::from_bits(-16383)).to_bits() == 16760841u);  // corner
    static_assert(ymd::math::exp<24>(ymd::math::fixed<24, int32_t>::from_bits(-8193)).to_bits() == 16769025u);  // corner
    static_assert(ymd::math::exp<24>(ymd::math::fixed<24, int32_t>::from_bits(-8192)).to_bits() == 16769026u);  // corner
    static_assert(ymd::math::exp<24>(ymd::math::fixed<24, int32_t>::from_bits(-8191)).to_bits() == 16769027u);  // corner
    static_assert(ymd::math::exp<24>(ymd::math::fixed<24, int32_t>::from_bits(-4097)).to_bits() == 16773120u);  // corner
    static_assert(ymd::math::exp<24>(ymd::math::fixed<24, int32_t>::from_bits(-4096)).to_bits() == 16773121u);  // corner
    static_assert(ymd::math::exp<24>(ymd::math::fixed<24, int32_t>::from_bits(-4095)).to_bits() == 16773122u);  // corner
    static_assert(ymd::math::exp<24>(ymd::math::fixed<24, int32_t>::from_bits(-2049)).to_bits() == 16775167u);  // corner
    static_assert(ymd::math::exp<24>(ymd::math::fixed<24, int32_t>::from_bits(-2048)).to_bits() == 16775168u);  // corner
    static_assert(ymd::math::exp<24>(ymd::math::fixed<24, int32_t>::from_bits(-2047)).to_bits() == 16775169u);  // corner
    static_assert(ymd::math::exp<24>(ymd::math::fixed<24, int32_t>::from_bits(-1025)).to_bits() == 16776191u);  // corner
    static_assert(ymd::math::exp<24>(ymd::math::fixed<24, int32_t>::from_bits(-1024)).to_bits() == 16776192u);  // corner
    static_assert(ymd::math::exp<24>(ymd::math::fixed<24, int32_t>::from_bits(-1023)).to_bits() == 16776193u);  // corner
    static_assert(ymd::math::exp<24>(ymd::math::fixed<24, int32_t>::from_bits(-513)).to_bits() == 16776703u);  // corner
    static_assert(ymd::math::exp<24>(ymd::math::fixed<24, int32_t>::from_bits(-512)).to_bits() == 16776704u);  // corner
    static_assert(ymd::math::exp<24>(ymd::math::fixed<24, int32_t>::from_bits(-511)).to_bits() == 16776705u);  // corner
    static_assert(ymd::math::exp<24>(ymd::math::fixed<24, int32_t>::from_bits(-257)).to_bits() == 16776959u);  // corner
    static_assert(ymd::math::exp<24>(ymd::math::fixed<24, int32_t>::from_bits(-256)).to_bits() == 16776960u);  // corner
    static_assert(ymd::math::exp<24>(ymd::math::fixed<24, int32_t>::from_bits(-255)).to_bits() == 16776961u);  // corner
    static_assert(ymd::math::exp<24>(ymd::math::fixed<24, int32_t>::from_bits(-129)).to_bits() == 16777087u);  // corner
    static_assert(ymd::math::exp<24>(ymd::math::fixed<24, int32_t>::from_bits(-128)).to_bits() == 16777088u);  // corner
    static_assert(ymd::math::exp<24>(ymd::math::fixed<24, int32_t>::from_bits(-127)).to_bits() == 16777089u);  // corner
    static_assert(ymd::math::exp<24>(ymd::math::fixed<24, int32_t>::from_bits(-65)).to_bits() == 16777151u);  // corner
    static_assert(ymd::math::exp<24>(ymd::math::fixed<24, int32_t>::from_bits(-64)).to_bits() == 16777152u);  // corner
    static_assert(ymd::math::exp<24>(ymd::math::fixed<24, int32_t>::from_bits(-63)).to_bits() == 16777153u);  // corner
    static_assert(ymd::math::exp<24>(ymd::math::fixed<24, int32_t>::from_bits(-33)).to_bits() == 16777183u);  // corner
    static_assert(ymd::math::exp<24>(ymd::math::fixed<24, int32_t>::from_bits(-32)).to_bits() == 16777184u);  // corner
    static_assert(ymd::math::exp<24>(ymd::math::fixed<24, int32_t>::from_bits(-31)).to_bits() == 16777185u);  // corner
    static_assert(ymd::math::exp<24>(ymd::math::fixed<24, int32_t>::from_bits(-17)).to_bits() == 16777199u);  // corner
    static_assert(ymd::math::exp<24>(ymd::math::fixed<24, int32_t>::from_bits(-16)).to_bits() == 16777200u);  // corner
    static_assert(ymd::math::exp<24>(ymd::math::fixed<24, int32_t>::from_bits(-15)).to_bits() == 16777201u);  // corner
    static_assert(ymd::math::exp<24>(ymd::math::fixed<24, int32_t>::from_bits(-9)).to_bits() == 16777207u);  // corner
    static_assert(ymd::math::exp<24>(ymd::math::fixed<24, int32_t>::from_bits(-8)).to_bits() == 16777208u);  // corner
    static_assert(ymd::math::exp<24>(ymd::math::fixed<24, int32_t>::from_bits(-7)).to_bits() == 16777209u);  // corner
    static_assert(ymd::math::exp<24>(ymd::math::fixed<24, int32_t>::from_bits(-5)).to_bits() == 16777211u);  // corner
    static_assert(ymd::math::exp<24>(ymd::math::fixed<24, int32_t>::from_bits(-4)).to_bits() == 16777212u);  // corner
    static_assert(ymd::math::exp<24>(ymd::math::fixed<24, int32_t>::from_bits(-3)).to_bits() == 16777213u);  // corner
    static_assert(ymd::math::exp<24>(ymd::math::fixed<24, int32_t>::from_bits(-2)).to_bits() == 16777214u);  // corner
    static_assert(ymd::math::exp<24>(ymd::math::fixed<24, int32_t>::from_bits(-1)).to_bits() == 16777215u);  // corner
    static_assert(ymd::math::exp<24>(ymd::math::fixed<24, int32_t>::from_bits(0)).to_bits() == 16777216u);  // corner
    static_assert(ymd::math::exp<24>(ymd::math::fixed<24, int32_t>::from_bits(1)).to_bits() == 16777218u);  // corner
    static_assert(ymd::math::exp<24>(ymd::math::fixed<24, int32_t>::from_bits(2)).to_bits() == 16777219u);  // corner
    static_assert(ymd::math::exp<24>(ymd::math::fixed<24, int32_t>::from_bits(3)).to_bits() == 16777220u);  // corner
    static_assert(ymd::math::exp<24>(ymd::math::fixed<24, int32_t>::from_bits(4)).to_bits() == 16777221u);  // corner
    static_assert(ymd::math::exp<24>(ymd::math::fixed<24, int32_t>::from_bits(5)).to_bits() == 16777222u);  // corner
    static_assert(ymd::math::exp<24>(ymd::math::fixed<24, int32_t>::from_bits(7)).to_bits() == 16777224u);  // corner
    static_assert(ymd::math::exp<24>(ymd::math::fixed<24, int32_t>::from_bits(8)).to_bits() == 16777225u);  // corner
    static_assert(ymd::math::exp<24>(ymd::math::fixed<24, int32_t>::from_bits(9)).to_bits() == 16777226u);  // corner
    static_assert(ymd::math::exp<24>(ymd::math::fixed<24, int32_t>::from_bits(15)).to_bits() == 16777232u);  // corner
    static_assert(ymd::math::exp<24>(ymd::math::fixed<24, int32_t>::from_bits(16)).to_bits() == 16777233u);  // corner
    static_assert(ymd::math::exp<24>(ymd::math::fixed<24, int32_t>::from_bits(17)).to_bits() == 16777234u);  // corner
    static_assert(ymd::math::exp<24>(ymd::math::fixed<24, int32_t>::from_bits(31)).to_bits() == 16777248u);  // corner
    static_assert(ymd::math::exp<24>(ymd::math::fixed<24, int32_t>::from_bits(32)).to_bits() == 16777249u);  // corner
    static_assert(ymd::math::exp<24>(ymd::math::fixed<24, int32_t>::from_bits(33)).to_bits() == 16777250u);  // corner
    static_assert(ymd::math::exp<24>(ymd::math::fixed<24, int32_t>::from_bits(63)).to_bits() == 16777280u);  // corner
    static_assert(ymd::math::exp<24>(ymd::math::fixed<24, int32_t>::from_bits(64)).to_bits() == 16777281u);  // corner
    static_assert(ymd::math::exp<24>(ymd::math::fixed<24, int32_t>::from_bits(65)).to_bits() == 16777282u);  // corner
    static_assert(ymd::math::exp<24>(ymd::math::fixed<24, int32_t>::from_bits(127)).to_bits() == 16777344u);  // corner
    static_assert(ymd::math::exp<24>(ymd::math::fixed<24, int32_t>::from_bits(128)).to_bits() == 16777345u);  // corner
    static_assert(ymd::math::exp<24>(ymd::math::fixed<24, int32_t>::from_bits(129)).to_bits() == 16777346u);  // corner
    static_assert(ymd::math::exp<24>(ymd::math::fixed<24, int32_t>::from_bits(255)).to_bits() == 16777472u);  // corner
    static_assert(ymd::math::exp<24>(ymd::math::fixed<24, int32_t>::from_bits(256)).to_bits() == 16777473u);  // corner
    static_assert(ymd::math::exp<24>(ymd::math::fixed<24, int32_t>::from_bits(257)).to_bits() == 16777474u);  // corner
    static_assert(ymd::math::exp<24>(ymd::math::fixed<24, int32_t>::from_bits(511)).to_bits() == 16777728u);  // corner
    static_assert(ymd::math::exp<24>(ymd::math::fixed<24, int32_t>::from_bits(512)).to_bits() == 16777729u);  // corner
    static_assert(ymd::math::exp<24>(ymd::math::fixed<24, int32_t>::from_bits(513)).to_bits() == 16777730u);  // corner
    static_assert(ymd::math::exp<24>(ymd::math::fixed<24, int32_t>::from_bits(1023)).to_bits() == 16778240u);  // corner
    static_assert(ymd::math::exp<24>(ymd::math::fixed<24, int32_t>::from_bits(1024)).to_bits() == 16778241u);  // corner
    static_assert(ymd::math::exp<24>(ymd::math::fixed<24, int32_t>::from_bits(1025)).to_bits() == 16778242u);  // corner
    static_assert(ymd::math::exp<24>(ymd::math::fixed<24, int32_t>::from_bits(2047)).to_bits() == 16779264u);  // corner
    static_assert(ymd::math::exp<24>(ymd::math::fixed<24, int32_t>::from_bits(2048)).to_bits() == 16779265u);  // corner
    static_assert(ymd::math::exp<24>(ymd::math::fixed<24, int32_t>::from_bits(2049)).to_bits() == 16779266u);  // corner
    static_assert(ymd::math::exp<24>(ymd::math::fixed<24, int32_t>::from_bits(4095)).to_bits() == 16781312u);  // corner
    static_assert(ymd::math::exp<24>(ymd::math::fixed<24, int32_t>::from_bits(4096)).to_bits() == 16781314u);  // corner
    static_assert(ymd::math::exp<24>(ymd::math::fixed<24, int32_t>::from_bits(4097)).to_bits() == 16781315u);  // corner
    static_assert(ymd::math::exp<24>(ymd::math::fixed<24, int32_t>::from_bits(8191)).to_bits() == 16785410u);  // corner
    static_assert(ymd::math::exp<24>(ymd::math::fixed<24, int32_t>::from_bits(8192)).to_bits() == 16785411u);  // corner
    static_assert(ymd::math::exp<24>(ymd::math::fixed<24, int32_t>::from_bits(8193)).to_bits() == 16785412u);  // corner
    static_assert(ymd::math::exp<24>(ymd::math::fixed<24, int32_t>::from_bits(16383)).to_bits() == 16793608u);  // corner
    static_assert(ymd::math::exp<24>(ymd::math::fixed<24, int32_t>::from_bits(16384)).to_bits() == 16793609u);  // corner
    static_assert(ymd::math::exp<24>(ymd::math::fixed<24, int32_t>::from_bits(16385)).to_bits() == 16793610u);  // corner
    static_assert(ymd::math::exp<24>(ymd::math::fixed<24, int32_t>::from_bits(32767)).to_bits() == 16810016u);  // corner
    static_assert(ymd::math::exp<24>(ymd::math::fixed<24, int32_t>::from_bits(32768)).to_bits() == 16810017u);  // corner
    static_assert(ymd::math::exp<24>(ymd::math::fixed<24, int32_t>::from_bits(32769)).to_bits() == 16810018u);  // corner
    static_assert(ymd::math::exp<24>(ymd::math::fixed<24, int32_t>::from_bits(65535)).to_bits() == 16842880u);  // corner
    static_assert(ymd::math::exp<24>(ymd::math::fixed<24, int32_t>::from_bits(65536)).to_bits() == 16842881u);  // corner
    static_assert(ymd::math::exp<24>(ymd::math::fixed<24, int32_t>::from_bits(65537)).to_bits() == 16842882u);  // corner
    static_assert(ymd::math::exp<24>(ymd::math::fixed<24, int32_t>::from_bits(131071)).to_bits() == 16908801u);  // corner
    static_assert(ymd::math::exp<24>(ymd::math::fixed<24, int32_t>::from_bits(131072)).to_bits() == 16908802u);  // corner
    static_assert(ymd::math::exp<24>(ymd::math::fixed<24, int32_t>::from_bits(131073)).to_bits() == 16908803u);  // corner
    static_assert(ymd::math::exp<24>(ymd::math::fixed<24, int32_t>::from_bits(262143)).to_bits() == 17041419u);  // corner
    static_assert(ymd::math::exp<24>(ymd::math::fixed<24, int32_t>::from_bits(262144)).to_bits() == 17041420u);  // corner
    static_assert(ymd::math::exp<24>(ymd::math::fixed<24, int32_t>::from_bits(262145)).to_bits() == 17041421u);  // corner
    static_assert(ymd::math::exp<24>(ymd::math::fixed<24, int32_t>::from_bits(524287)).to_bits() == 17309782u);  // corner
    static_assert(ymd::math::exp<24>(ymd::math::fixed<24, int32_t>::from_bits(524288)).to_bits() == 17309783u);  // corner
    static_assert(ymd::math::exp<24>(ymd::math::fixed<24, int32_t>::from_bits(524289)).to_bits() == 17309784u);  // corner
    static_assert(ymd::math::exp<24>(ymd::math::fixed<24, int32_t>::from_bits(1048575)).to_bits() == 17859253u);  // corner
    static_assert(ymd::math::exp<24>(ymd::math::fixed<24, int32_t>::from_bits(1048576)).to_bits() == 17859254u);  // corner
    static_assert(ymd::math::exp<24>(ymd::math::fixed<24, int32_t>::from_bits(1048577)).to_bits() == 17859256u);  // corner
    static_assert(ymd::math::exp<24>(ymd::math::fixed<24, int32_t>::from_bits(2097151)).to_bits() == 19011076u);  // corner
    static_assert(ymd::math::exp<24>(ymd::math::fixed<24, int32_t>::from_bits(2097152)).to_bits() == 19011077u);  // corner
    static_assert(ymd::math::exp<24>(ymd::math::fixed<24, int32_t>::from_bits(2097153)).to_bits() == 19011078u);  // corner
    static_assert(ymd::math::exp<24>(ymd::math::fixed<24, int32_t>::from_bits(4194303)).to_bits() == 21542371u);  // corner
    static_assert(ymd::math::exp<24>(ymd::math::fixed<24, int32_t>::from_bits(4194304)).to_bits() == 21542373u);  // corner
    static_assert(ymd::math::exp<24>(ymd::math::fixed<24, int32_t>::from_bits(4194305)).to_bits() == 21542374u);  // corner
    static_assert(ymd::math::exp<24>(ymd::math::fixed<24, int32_t>::from_bits(8388607)).to_bits() == 27660952u);  // corner
    static_assert(ymd::math::exp<24>(ymd::math::fixed<24, int32_t>::from_bits(8388608)).to_bits() == 27660954u);  // corner
    static_assert(ymd::math::exp<24>(ymd::math::fixed<24, int32_t>::from_bits(8388609)).to_bits() == 27660956u);  // corner
    static_assert(ymd::math::exp<24>(ymd::math::fixed<24, int32_t>::from_bits(11629078)).to_bits() == 33554429u);  // corner
    static_assert(ymd::math::exp<24>(ymd::math::fixed<24, int32_t>::from_bits(11629079)).to_bits() == 33554431u);  // corner
    static_assert(ymd::math::exp<24>(ymd::math::fixed<24, int32_t>::from_bits(11629080)).to_bits() == 33554433u);  // corner
    static_assert(ymd::math::exp<24>(ymd::math::fixed<24, int32_t>::from_bits(81403557)).to_bits() == 2147483293u);  // corner
    static_assert(ymd::math::exp<24>(ymd::math::fixed<24, int32_t>::from_bits(81403558)).to_bits() == 2147483420u);  // corner
    static_assert(ymd::math::exp<24>(ymd::math::fixed<24, int32_t>::from_bits(81403559)).to_bits() == 2147483548u);  // corner

// ============ exp<30> ============
    static_assert(ymd::math::exp<30>(ymd::math::fixed<30, int32_t>::from_bits(-2147483648)).to_bits() == 145315155u);  // corner
    static_assert(ymd::math::exp<30>(ymd::math::fixed<30, int32_t>::from_bits(-2147483647)).to_bits() == 145315155u);  // corner
    static_assert(ymd::math::exp<30>(ymd::math::fixed<30, int32_t>::from_bits(-2147483646)).to_bits() == 145315155u);  // corner
    static_assert(ymd::math::exp<30>(ymd::math::fixed<30, int32_t>::from_bits(-744261118)).to_bits() == 536870913u);  // corner
    static_assert(ymd::math::exp<30>(ymd::math::fixed<30, int32_t>::from_bits(-744261117)).to_bits() == 536870913u);  // corner
    static_assert(ymd::math::exp<30>(ymd::math::fixed<30, int32_t>::from_bits(-744261116)).to_bits() == 536870914u);  // corner
    static_assert(ymd::math::exp<30>(ymd::math::fixed<30, int32_t>::from_bits(-536870913)).to_bits() == 651257337u);  // corner
    static_assert(ymd::math::exp<30>(ymd::math::fixed<30, int32_t>::from_bits(-536870912)).to_bits() == 651257337u);  // corner
    static_assert(ymd::math::exp<30>(ymd::math::fixed<30, int32_t>::from_bits(-536870911)).to_bits() == 651257338u);  // corner
    static_assert(ymd::math::exp<30>(ymd::math::fixed<30, int32_t>::from_bits(-268435457)).to_bits() == 836230973u);  // corner
    static_assert(ymd::math::exp<30>(ymd::math::fixed<30, int32_t>::from_bits(-268435456)).to_bits() == 836230974u);  // corner
    static_assert(ymd::math::exp<30>(ymd::math::fixed<30, int32_t>::from_bits(-268435455)).to_bits() == 836230975u);  // corner
    static_assert(ymd::math::exp<30>(ymd::math::fixed<30, int32_t>::from_bits(-134217729)).to_bits() == 947573833u);  // corner
    static_assert(ymd::math::exp<30>(ymd::math::fixed<30, int32_t>::from_bits(-134217728)).to_bits() == 947573834u);  // corner
    static_assert(ymd::math::exp<30>(ymd::math::fixed<30, int32_t>::from_bits(-134217727)).to_bits() == 947573835u);  // corner
    static_assert(ymd::math::exp<30>(ymd::math::fixed<30, int32_t>::from_bits(-67108865)).to_bits() == 1008687095u);  // corner
    static_assert(ymd::math::exp<30>(ymd::math::fixed<30, int32_t>::from_bits(-67108864)).to_bits() == 1008687096u);  // corner
    static_assert(ymd::math::exp<30>(ymd::math::fixed<30, int32_t>::from_bits(-67108863)).to_bits() == 1008687097u);  // corner
    static_assert(ymd::math::exp<30>(ymd::math::fixed<30, int32_t>::from_bits(-33554433)).to_bits() == 1040706260u);  // corner
    static_assert(ymd::math::exp<30>(ymd::math::fixed<30, int32_t>::from_bits(-33554432)).to_bits() == 1040706261u);  // corner
    static_assert(ymd::math::exp<30>(ymd::math::fixed<30, int32_t>::from_bits(-33554431)).to_bits() == 1040706262u);  // corner
    static_assert(ymd::math::exp<30>(ymd::math::fixed<30, int32_t>::from_bits(-16777217)).to_bits() == 1057094999u);  // corner
    static_assert(ymd::math::exp<30>(ymd::math::fixed<30, int32_t>::from_bits(-16777216)).to_bits() == 1057095000u);  // corner
    static_assert(ymd::math::exp<30>(ymd::math::fixed<30, int32_t>::from_bits(-16777215)).to_bits() == 1057095001u);  // corner
    static_assert(ymd::math::exp<30>(ymd::math::fixed<30, int32_t>::from_bits(-8388609)).to_bits() == 1065385898u);  // corner
    static_assert(ymd::math::exp<30>(ymd::math::fixed<30, int32_t>::from_bits(-8388608)).to_bits() == 1065385899u);  // corner
    static_assert(ymd::math::exp<30>(ymd::math::fixed<30, int32_t>::from_bits(-8388607)).to_bits() == 1065385900u);  // corner
    static_assert(ymd::math::exp<30>(ymd::math::fixed<30, int32_t>::from_bits(-4194305)).to_bits() == 1069555701u);  // corner
    static_assert(ymd::math::exp<30>(ymd::math::fixed<30, int32_t>::from_bits(-4194304)).to_bits() == 1069555702u);  // corner
    static_assert(ymd::math::exp<30>(ymd::math::fixed<30, int32_t>::from_bits(-4194303)).to_bits() == 1069555702u);  // corner
    static_assert(ymd::math::exp<30>(ymd::math::fixed<30, int32_t>::from_bits(-2097153)).to_bits() == 1071646718u);  // corner
    static_assert(ymd::math::exp<30>(ymd::math::fixed<30, int32_t>::from_bits(-2097152)).to_bits() == 1071646719u);  // corner
    static_assert(ymd::math::exp<30>(ymd::math::fixed<30, int32_t>::from_bits(-2097151)).to_bits() == 1071646720u);  // corner
    static_assert(ymd::math::exp<30>(ymd::math::fixed<30, int32_t>::from_bits(-1048577)).to_bits() == 1072693759u);  // corner
    static_assert(ymd::math::exp<30>(ymd::math::fixed<30, int32_t>::from_bits(-1048576)).to_bits() == 1072693760u);  // corner
    static_assert(ymd::math::exp<30>(ymd::math::fixed<30, int32_t>::from_bits(-1048575)).to_bits() == 1072693761u);  // corner
    static_assert(ymd::math::exp<30>(ymd::math::fixed<30, int32_t>::from_bits(-524289)).to_bits() == 1073217663u);  // corner
    static_assert(ymd::math::exp<30>(ymd::math::fixed<30, int32_t>::from_bits(-524288)).to_bits() == 1073217664u);  // corner
    static_assert(ymd::math::exp<30>(ymd::math::fixed<30, int32_t>::from_bits(-524287)).to_bits() == 1073217665u);  // corner
    static_assert(ymd::math::exp<30>(ymd::math::fixed<30, int32_t>::from_bits(-262145)).to_bits() == 1073479711u);  // corner
    static_assert(ymd::math::exp<30>(ymd::math::fixed<30, int32_t>::from_bits(-262144)).to_bits() == 1073479712u);  // corner
    static_assert(ymd::math::exp<30>(ymd::math::fixed<30, int32_t>::from_bits(-262143)).to_bits() == 1073479713u);  // corner
    static_assert(ymd::math::exp<30>(ymd::math::fixed<30, int32_t>::from_bits(-131073)).to_bits() == 1073610759u);  // corner
    static_assert(ymd::math::exp<30>(ymd::math::fixed<30, int32_t>::from_bits(-131072)).to_bits() == 1073610760u);  // corner
    static_assert(ymd::math::exp<30>(ymd::math::fixed<30, int32_t>::from_bits(-131071)).to_bits() == 1073610761u);  // corner
    static_assert(ymd::math::exp<30>(ymd::math::fixed<30, int32_t>::from_bits(-65537)).to_bits() == 1073676289u);  // corner
    static_assert(ymd::math::exp<30>(ymd::math::fixed<30, int32_t>::from_bits(-65536)).to_bits() == 1073676290u);  // corner
    static_assert(ymd::math::exp<30>(ymd::math::fixed<30, int32_t>::from_bits(-65535)).to_bits() == 1073676291u);  // corner
    static_assert(ymd::math::exp<30>(ymd::math::fixed<30, int32_t>::from_bits(-32769)).to_bits() == 1073709056u);  // corner
    static_assert(ymd::math::exp<30>(ymd::math::fixed<30, int32_t>::from_bits(-32768)).to_bits() == 1073709057u);  // corner
    static_assert(ymd::math::exp<30>(ymd::math::fixed<30, int32_t>::from_bits(-32767)).to_bits() == 1073709058u);  // corner
    static_assert(ymd::math::exp<30>(ymd::math::fixed<30, int32_t>::from_bits(-16385)).to_bits() == 1073725439u);  // corner
    static_assert(ymd::math::exp<30>(ymd::math::fixed<30, int32_t>::from_bits(-16384)).to_bits() == 1073725440u);  // corner
    static_assert(ymd::math::exp<30>(ymd::math::fixed<30, int32_t>::from_bits(-16383)).to_bits() == 1073725441u);  // corner
    static_assert(ymd::math::exp<30>(ymd::math::fixed<30, int32_t>::from_bits(-8193)).to_bits() == 1073733631u);  // corner
    static_assert(ymd::math::exp<30>(ymd::math::fixed<30, int32_t>::from_bits(-8192)).to_bits() == 1073733632u);  // corner
    static_assert(ymd::math::exp<30>(ymd::math::fixed<30, int32_t>::from_bits(-8191)).to_bits() == 1073733633u);  // corner
    static_assert(ymd::math::exp<30>(ymd::math::fixed<30, int32_t>::from_bits(-4097)).to_bits() == 1073737727u);  // corner
    static_assert(ymd::math::exp<30>(ymd::math::fixed<30, int32_t>::from_bits(-4096)).to_bits() == 1073737728u);  // corner
    static_assert(ymd::math::exp<30>(ymd::math::fixed<30, int32_t>::from_bits(-4095)).to_bits() == 1073737729u);  // corner
    static_assert(ymd::math::exp<30>(ymd::math::fixed<30, int32_t>::from_bits(-2049)).to_bits() == 1073739775u);  // corner
    static_assert(ymd::math::exp<30>(ymd::math::fixed<30, int32_t>::from_bits(-2048)).to_bits() == 1073739776u);  // corner
    static_assert(ymd::math::exp<30>(ymd::math::fixed<30, int32_t>::from_bits(-2047)).to_bits() == 1073739777u);  // corner
    static_assert(ymd::math::exp<30>(ymd::math::fixed<30, int32_t>::from_bits(-1025)).to_bits() == 1073740799u);  // corner
    static_assert(ymd::math::exp<30>(ymd::math::fixed<30, int32_t>::from_bits(-1024)).to_bits() == 1073740800u);  // corner
    static_assert(ymd::math::exp<30>(ymd::math::fixed<30, int32_t>::from_bits(-1023)).to_bits() == 1073740801u);  // corner
    static_assert(ymd::math::exp<30>(ymd::math::fixed<30, int32_t>::from_bits(-513)).to_bits() == 1073741311u);  // corner
    static_assert(ymd::math::exp<30>(ymd::math::fixed<30, int32_t>::from_bits(-512)).to_bits() == 1073741312u);  // corner
    static_assert(ymd::math::exp<30>(ymd::math::fixed<30, int32_t>::from_bits(-511)).to_bits() == 1073741313u);  // corner
    static_assert(ymd::math::exp<30>(ymd::math::fixed<30, int32_t>::from_bits(-257)).to_bits() == 1073741567u);  // corner
    static_assert(ymd::math::exp<30>(ymd::math::fixed<30, int32_t>::from_bits(-256)).to_bits() == 1073741568u);  // corner
    static_assert(ymd::math::exp<30>(ymd::math::fixed<30, int32_t>::from_bits(-255)).to_bits() == 1073741569u);  // corner
    static_assert(ymd::math::exp<30>(ymd::math::fixed<30, int32_t>::from_bits(-129)).to_bits() == 1073741695u);  // corner
    static_assert(ymd::math::exp<30>(ymd::math::fixed<30, int32_t>::from_bits(-128)).to_bits() == 1073741696u);  // corner
    static_assert(ymd::math::exp<30>(ymd::math::fixed<30, int32_t>::from_bits(-127)).to_bits() == 1073741697u);  // corner
    static_assert(ymd::math::exp<30>(ymd::math::fixed<30, int32_t>::from_bits(-65)).to_bits() == 1073741759u);  // corner
    static_assert(ymd::math::exp<30>(ymd::math::fixed<30, int32_t>::from_bits(-64)).to_bits() == 1073741760u);  // corner
    static_assert(ymd::math::exp<30>(ymd::math::fixed<30, int32_t>::from_bits(-63)).to_bits() == 1073741761u);  // corner
    static_assert(ymd::math::exp<30>(ymd::math::fixed<30, int32_t>::from_bits(-33)).to_bits() == 1073741791u);  // corner
    static_assert(ymd::math::exp<30>(ymd::math::fixed<30, int32_t>::from_bits(-32)).to_bits() == 1073741792u);  // corner
    static_assert(ymd::math::exp<30>(ymd::math::fixed<30, int32_t>::from_bits(-31)).to_bits() == 1073741793u);  // corner
    static_assert(ymd::math::exp<30>(ymd::math::fixed<30, int32_t>::from_bits(-17)).to_bits() == 1073741807u);  // corner
    static_assert(ymd::math::exp<30>(ymd::math::fixed<30, int32_t>::from_bits(-16)).to_bits() == 1073741808u);  // corner
    static_assert(ymd::math::exp<30>(ymd::math::fixed<30, int32_t>::from_bits(-15)).to_bits() == 1073741809u);  // corner
    static_assert(ymd::math::exp<30>(ymd::math::fixed<30, int32_t>::from_bits(-9)).to_bits() == 1073741815u);  // corner
    static_assert(ymd::math::exp<30>(ymd::math::fixed<30, int32_t>::from_bits(-8)).to_bits() == 1073741816u);  // corner
    static_assert(ymd::math::exp<30>(ymd::math::fixed<30, int32_t>::from_bits(-7)).to_bits() == 1073741817u);  // corner
    static_assert(ymd::math::exp<30>(ymd::math::fixed<30, int32_t>::from_bits(-5)).to_bits() == 1073741819u);  // corner
    static_assert(ymd::math::exp<30>(ymd::math::fixed<30, int32_t>::from_bits(-4)).to_bits() == 1073741820u);  // corner
    static_assert(ymd::math::exp<30>(ymd::math::fixed<30, int32_t>::from_bits(-3)).to_bits() == 1073741821u);  // corner
    static_assert(ymd::math::exp<30>(ymd::math::fixed<30, int32_t>::from_bits(-2)).to_bits() == 1073741822u);  // corner
    static_assert(ymd::math::exp<30>(ymd::math::fixed<30, int32_t>::from_bits(-1)).to_bits() == 1073741823u);  // corner
    static_assert(ymd::math::exp<30>(ymd::math::fixed<30, int32_t>::from_bits(0)).to_bits() == 1073741824u);  // corner
    static_assert(ymd::math::exp<30>(ymd::math::fixed<30, int32_t>::from_bits(1)).to_bits() == 1073741826u);  // corner
    static_assert(ymd::math::exp<30>(ymd::math::fixed<30, int32_t>::from_bits(2)).to_bits() == 1073741827u);  // corner
    static_assert(ymd::math::exp<30>(ymd::math::fixed<30, int32_t>::from_bits(3)).to_bits() == 1073741828u);  // corner
    static_assert(ymd::math::exp<30>(ymd::math::fixed<30, int32_t>::from_bits(4)).to_bits() == 1073741829u);  // corner
    static_assert(ymd::math::exp<30>(ymd::math::fixed<30, int32_t>::from_bits(5)).to_bits() == 1073741830u);  // corner
    static_assert(ymd::math::exp<30>(ymd::math::fixed<30, int32_t>::from_bits(7)).to_bits() == 1073741832u);  // corner
    static_assert(ymd::math::exp<30>(ymd::math::fixed<30, int32_t>::from_bits(8)).to_bits() == 1073741833u);  // corner
    static_assert(ymd::math::exp<30>(ymd::math::fixed<30, int32_t>::from_bits(9)).to_bits() == 1073741834u);  // corner
    static_assert(ymd::math::exp<30>(ymd::math::fixed<30, int32_t>::from_bits(15)).to_bits() == 1073741840u);  // corner
    static_assert(ymd::math::exp<30>(ymd::math::fixed<30, int32_t>::from_bits(16)).to_bits() == 1073741841u);  // corner
    static_assert(ymd::math::exp<30>(ymd::math::fixed<30, int32_t>::from_bits(17)).to_bits() == 1073741842u);  // corner
    static_assert(ymd::math::exp<30>(ymd::math::fixed<30, int32_t>::from_bits(31)).to_bits() == 1073741856u);  // corner
    static_assert(ymd::math::exp<30>(ymd::math::fixed<30, int32_t>::from_bits(32)).to_bits() == 1073741857u);  // corner
    static_assert(ymd::math::exp<30>(ymd::math::fixed<30, int32_t>::from_bits(33)).to_bits() == 1073741858u);  // corner
    static_assert(ymd::math::exp<30>(ymd::math::fixed<30, int32_t>::from_bits(63)).to_bits() == 1073741888u);  // corner
    static_assert(ymd::math::exp<30>(ymd::math::fixed<30, int32_t>::from_bits(64)).to_bits() == 1073741889u);  // corner
    static_assert(ymd::math::exp<30>(ymd::math::fixed<30, int32_t>::from_bits(65)).to_bits() == 1073741890u);  // corner
    static_assert(ymd::math::exp<30>(ymd::math::fixed<30, int32_t>::from_bits(127)).to_bits() == 1073741952u);  // corner
    static_assert(ymd::math::exp<30>(ymd::math::fixed<30, int32_t>::from_bits(128)).to_bits() == 1073741953u);  // corner
    static_assert(ymd::math::exp<30>(ymd::math::fixed<30, int32_t>::from_bits(129)).to_bits() == 1073741954u);  // corner
    static_assert(ymd::math::exp<30>(ymd::math::fixed<30, int32_t>::from_bits(255)).to_bits() == 1073742080u);  // corner
    static_assert(ymd::math::exp<30>(ymd::math::fixed<30, int32_t>::from_bits(256)).to_bits() == 1073742081u);  // corner
    static_assert(ymd::math::exp<30>(ymd::math::fixed<30, int32_t>::from_bits(257)).to_bits() == 1073742082u);  // corner
    static_assert(ymd::math::exp<30>(ymd::math::fixed<30, int32_t>::from_bits(511)).to_bits() == 1073742336u);  // corner
    static_assert(ymd::math::exp<30>(ymd::math::fixed<30, int32_t>::from_bits(512)).to_bits() == 1073742337u);  // corner
    static_assert(ymd::math::exp<30>(ymd::math::fixed<30, int32_t>::from_bits(513)).to_bits() == 1073742338u);  // corner
    static_assert(ymd::math::exp<30>(ymd::math::fixed<30, int32_t>::from_bits(1023)).to_bits() == 1073742848u);  // corner
    static_assert(ymd::math::exp<30>(ymd::math::fixed<30, int32_t>::from_bits(1024)).to_bits() == 1073742849u);  // corner
    static_assert(ymd::math::exp<30>(ymd::math::fixed<30, int32_t>::from_bits(1025)).to_bits() == 1073742850u);  // corner
    static_assert(ymd::math::exp<30>(ymd::math::fixed<30, int32_t>::from_bits(2047)).to_bits() == 1073743872u);  // corner
    static_assert(ymd::math::exp<30>(ymd::math::fixed<30, int32_t>::from_bits(2048)).to_bits() == 1073743873u);  // corner
    static_assert(ymd::math::exp<30>(ymd::math::fixed<30, int32_t>::from_bits(2049)).to_bits() == 1073743874u);  // corner
    static_assert(ymd::math::exp<30>(ymd::math::fixed<30, int32_t>::from_bits(4095)).to_bits() == 1073745920u);  // corner
    static_assert(ymd::math::exp<30>(ymd::math::fixed<30, int32_t>::from_bits(4096)).to_bits() == 1073745921u);  // corner
    static_assert(ymd::math::exp<30>(ymd::math::fixed<30, int32_t>::from_bits(4097)).to_bits() == 1073745922u);  // corner
    static_assert(ymd::math::exp<30>(ymd::math::fixed<30, int32_t>::from_bits(8191)).to_bits() == 1073750016u);  // corner
    static_assert(ymd::math::exp<30>(ymd::math::fixed<30, int32_t>::from_bits(8192)).to_bits() == 1073750017u);  // corner
    static_assert(ymd::math::exp<30>(ymd::math::fixed<30, int32_t>::from_bits(8193)).to_bits() == 1073750018u);  // corner
    static_assert(ymd::math::exp<30>(ymd::math::fixed<30, int32_t>::from_bits(16383)).to_bits() == 1073758208u);  // corner
    static_assert(ymd::math::exp<30>(ymd::math::fixed<30, int32_t>::from_bits(16384)).to_bits() == 1073758209u);  // corner
    static_assert(ymd::math::exp<30>(ymd::math::fixed<30, int32_t>::from_bits(16385)).to_bits() == 1073758210u);  // corner
    static_assert(ymd::math::exp<30>(ymd::math::fixed<30, int32_t>::from_bits(32767)).to_bits() == 1073774592u);  // corner
    static_assert(ymd::math::exp<30>(ymd::math::fixed<30, int32_t>::from_bits(32768)).to_bits() == 1073774594u);  // corner
    static_assert(ymd::math::exp<30>(ymd::math::fixed<30, int32_t>::from_bits(32769)).to_bits() == 1073774595u);  // corner
    static_assert(ymd::math::exp<30>(ymd::math::fixed<30, int32_t>::from_bits(65535)).to_bits() == 1073807362u);  // corner
    static_assert(ymd::math::exp<30>(ymd::math::fixed<30, int32_t>::from_bits(65536)).to_bits() == 1073807363u);  // corner
    static_assert(ymd::math::exp<30>(ymd::math::fixed<30, int32_t>::from_bits(65537)).to_bits() == 1073807364u);  // corner
    static_assert(ymd::math::exp<30>(ymd::math::fixed<30, int32_t>::from_bits(131071)).to_bits() == 1073872904u);  // corner
    static_assert(ymd::math::exp<30>(ymd::math::fixed<30, int32_t>::from_bits(131072)).to_bits() == 1073872905u);  // corner
    static_assert(ymd::math::exp<30>(ymd::math::fixed<30, int32_t>::from_bits(131073)).to_bits() == 1073872906u);  // corner
    static_assert(ymd::math::exp<30>(ymd::math::fixed<30, int32_t>::from_bits(262143)).to_bits() == 1074004000u);  // corner
    static_assert(ymd::math::exp<30>(ymd::math::fixed<30, int32_t>::from_bits(262144)).to_bits() == 1074004001u);  // corner
    static_assert(ymd::math::exp<30>(ymd::math::fixed<30, int32_t>::from_bits(262145)).to_bits() == 1074004002u);  // corner
    static_assert(ymd::math::exp<30>(ymd::math::fixed<30, int32_t>::from_bits(524287)).to_bits() == 1074266240u);  // corner
    static_assert(ymd::math::exp<30>(ymd::math::fixed<30, int32_t>::from_bits(524288)).to_bits() == 1074266241u);  // corner
    static_assert(ymd::math::exp<30>(ymd::math::fixed<30, int32_t>::from_bits(524289)).to_bits() == 1074266242u);  // corner
    static_assert(ymd::math::exp<30>(ymd::math::fixed<30, int32_t>::from_bits(1048575)).to_bits() == 1074790912u);  // corner
    static_assert(ymd::math::exp<30>(ymd::math::fixed<30, int32_t>::from_bits(1048576)).to_bits() == 1074790913u);  // corner
    static_assert(ymd::math::exp<30>(ymd::math::fixed<30, int32_t>::from_bits(1048577)).to_bits() == 1074790914u);  // corner
    static_assert(ymd::math::exp<30>(ymd::math::fixed<30, int32_t>::from_bits(2097151)).to_bits() == 1075841025u);  // corner
    static_assert(ymd::math::exp<30>(ymd::math::fixed<30, int32_t>::from_bits(2097152)).to_bits() == 1075841026u);  // corner
    static_assert(ymd::math::exp<30>(ymd::math::fixed<30, int32_t>::from_bits(2097153)).to_bits() == 1075841027u);  // corner
    static_assert(ymd::math::exp<30>(ymd::math::fixed<30, int32_t>::from_bits(4194303)).to_bits() == 1077944331u);  // corner
    static_assert(ymd::math::exp<30>(ymd::math::fixed<30, int32_t>::from_bits(4194304)).to_bits() == 1077944332u);  // corner
    static_assert(ymd::math::exp<30>(ymd::math::fixed<30, int32_t>::from_bits(4194305)).to_bits() == 1077944333u);  // corner
    static_assert(ymd::math::exp<30>(ymd::math::fixed<30, int32_t>::from_bits(8388607)).to_bits() == 1082163285u);  // corner
    static_assert(ymd::math::exp<30>(ymd::math::fixed<30, int32_t>::from_bits(8388608)).to_bits() == 1082163287u);  // corner
    static_assert(ymd::math::exp<30>(ymd::math::fixed<30, int32_t>::from_bits(8388609)).to_bits() == 1082163288u);  // corner
    static_assert(ymd::math::exp<30>(ymd::math::fixed<30, int32_t>::from_bits(16777215)).to_bits() == 1090650797u);  // corner
    static_assert(ymd::math::exp<30>(ymd::math::fixed<30, int32_t>::from_bits(16777216)).to_bits() == 1090650798u);  // corner
    static_assert(ymd::math::exp<30>(ymd::math::fixed<30, int32_t>::from_bits(16777217)).to_bits() == 1090650799u);  // corner
    static_assert(ymd::math::exp<30>(ymd::math::fixed<30, int32_t>::from_bits(33554431)).to_bits() == 1107826048u);  // corner
    static_assert(ymd::math::exp<30>(ymd::math::fixed<30, int32_t>::from_bits(33554432)).to_bits() == 1107826049u);  // corner
    static_assert(ymd::math::exp<30>(ymd::math::fixed<30, int32_t>::from_bits(33554433)).to_bits() == 1107826050u);  // corner
    static_assert(ymd::math::exp<30>(ymd::math::fixed<30, int32_t>::from_bits(67108863)).to_bits() == 1142992222u);  // corner
    static_assert(ymd::math::exp<30>(ymd::math::fixed<30, int32_t>::from_bits(67108864)).to_bits() == 1142992223u);  // corner
    static_assert(ymd::math::exp<30>(ymd::math::fixed<30, int32_t>::from_bits(67108865)).to_bits() == 1142992224u);  // corner
    static_assert(ymd::math::exp<30>(ymd::math::fixed<30, int32_t>::from_bits(134217727)).to_bits() == 1216708887u);  // corner
    static_assert(ymd::math::exp<30>(ymd::math::fixed<30, int32_t>::from_bits(134217728)).to_bits() == 1216708888u);  // corner
    static_assert(ymd::math::exp<30>(ymd::math::fixed<30, int32_t>::from_bits(134217729)).to_bits() == 1216708889u);  // corner
    static_assert(ymd::math::exp<30>(ymd::math::fixed<30, int32_t>::from_bits(268435455)).to_bits() == 1378711793u);  // corner
    static_assert(ymd::math::exp<30>(ymd::math::fixed<30, int32_t>::from_bits(268435456)).to_bits() == 1378711794u);  // corner
    static_assert(ymd::math::exp<30>(ymd::math::fixed<30, int32_t>::from_bits(268435457)).to_bits() == 1378711795u);  // corner
    static_assert(ymd::math::exp<30>(ymd::math::fixed<30, int32_t>::from_bits(536870911)).to_bits() == 1770300983u);  // corner
    static_assert(ymd::math::exp<30>(ymd::math::fixed<30, int32_t>::from_bits(536870912)).to_bits() == 1770300985u);  // corner
    static_assert(ymd::math::exp<30>(ymd::math::fixed<30, int32_t>::from_bits(536870913)).to_bits() == 1770300987u);  // corner
    static_assert(ymd::math::exp<30>(ymd::math::fixed<30, int32_t>::from_bits(744261115)).to_bits() == 2147483642u);  // corner
    static_assert(ymd::math::exp<30>(ymd::math::fixed<30, int32_t>::from_bits(744261116)).to_bits() == 2147483644u);  // corner
    static_assert(ymd::math::exp<30>(ymd::math::fixed<30, int32_t>::from_bits(744261117)).to_bits() == 2147483646u);  // corner
    static_assert(ymd::math::exp<30>(ymd::math::fixed<30, int32_t>::from_bits(744261118)).to_bits() == 4294967295u);  // corner



// ============ exp<8> bomb（128 点）============
constexpr bool exp_bomb_q8() {
    return true
        && ymd::math::exp<8>(ymd::math::fixed<8, int32_t>::from_bits(-472655215)).to_bits() == 0u
        && ymd::math::exp<8>(ymd::math::fixed<8, int32_t>::from_bits(-2116347691)).to_bits() == 0u
        && ymd::math::exp<8>(ymd::math::fixed<8, int32_t>::from_bits(1944037702)).to_bits() == 4294967295u
        && ymd::math::exp<8>(ymd::math::fixed<8, int32_t>::from_bits(1606058289)).to_bits() == 4294967295u
        && ymd::math::exp<8>(ymd::math::fixed<8, int32_t>::from_bits(818699728)).to_bits() == 4294967295u
        && ymd::math::exp<8>(ymd::math::fixed<8, int32_t>::from_bits(-1878274358)).to_bits() == 0u
        && ymd::math::exp<8>(ymd::math::fixed<8, int32_t>::from_bits(-1496233223)).to_bits() == 0u
        && ymd::math::exp<8>(ymd::math::fixed<8, int32_t>::from_bits(554370998)).to_bits() == 4294967295u
        && ymd::math::exp<8>(ymd::math::fixed<8, int32_t>::from_bits(-1661522489)).to_bits() == 0u
        && ymd::math::exp<8>(ymd::math::fixed<8, int32_t>::from_bits(-398067765)).to_bits() == 0u
        && ymd::math::exp<8>(ymd::math::fixed<8, int32_t>::from_bits(-1692986027)).to_bits() == 0u
        && ymd::math::exp<8>(ymd::math::fixed<8, int32_t>::from_bits(-1723916468)).to_bits() == 0u
        && ymd::math::exp<8>(ymd::math::fixed<8, int32_t>::from_bits(298112435)).to_bits() == 4294967295u
        && ymd::math::exp<8>(ymd::math::fixed<8, int32_t>::from_bits(1410887847)).to_bits() == 4294967295u
        && ymd::math::exp<8>(ymd::math::fixed<8, int32_t>::from_bits(-2113914870)).to_bits() == 0u
        && ymd::math::exp<8>(ymd::math::fixed<8, int32_t>::from_bits(1293814461)).to_bits() == 4294967295u
        && ymd::math::exp<8>(ymd::math::fixed<8, int32_t>::from_bits(-98013909)).to_bits() == 0u
        && ymd::math::exp<8>(ymd::math::fixed<8, int32_t>::from_bits(-35481016)).to_bits() == 0u
        && ymd::math::exp<8>(ymd::math::fixed<8, int32_t>::from_bits(162800315)).to_bits() == 4294967295u
        && ymd::math::exp<8>(ymd::math::fixed<8, int32_t>::from_bits(-1033657303)).to_bits() == 0u
        && ymd::math::exp<8>(ymd::math::fixed<8, int32_t>::from_bits(943099043)).to_bits() == 4294967295u
        && ymd::math::exp<8>(ymd::math::fixed<8, int32_t>::from_bits(1771367819)).to_bits() == 4294967295u
        && ymd::math::exp<8>(ymd::math::fixed<8, int32_t>::from_bits(-1585101306)).to_bits() == 0u
        && ymd::math::exp<8>(ymd::math::fixed<8, int32_t>::from_bits(688769838)).to_bits() == 4294967295u
        && ymd::math::exp<8>(ymd::math::fixed<8, int32_t>::from_bits(-1300205047)).to_bits() == 0u
        && ymd::math::exp<8>(ymd::math::fixed<8, int32_t>::from_bits(-2045474981)).to_bits() == 0u
        && ymd::math::exp<8>(ymd::math::fixed<8, int32_t>::from_bits(-431596998)).to_bits() == 0u
        && ymd::math::exp<8>(ymd::math::fixed<8, int32_t>::from_bits(1710632841)).to_bits() == 4294967295u
        && ymd::math::exp<8>(ymd::math::fixed<8, int32_t>::from_bits(1181001299)).to_bits() == 4294967295u
        && ymd::math::exp<8>(ymd::math::fixed<8, int32_t>::from_bits(651120313)).to_bits() == 4294967295u
        && ymd::math::exp<8>(ymd::math::fixed<8, int32_t>::from_bits(-1234479165)).to_bits() == 0u
        && ymd::math::exp<8>(ymd::math::fixed<8, int32_t>::from_bits(-1241392800)).to_bits() == 0u
        && ymd::math::exp<8>(ymd::math::fixed<8, int32_t>::from_bits(-1069956592)).to_bits() == 0u
        && ymd::math::exp<8>(ymd::math::fixed<8, int32_t>::from_bits(1305408239)).to_bits() == 4294967295u
        && ymd::math::exp<8>(ymd::math::fixed<8, int32_t>::from_bits(-171516338)).to_bits() == 0u
        && ymd::math::exp<8>(ymd::math::fixed<8, int32_t>::from_bits(1161709497)).to_bits() == 4294967295u
        && ymd::math::exp<8>(ymd::math::fixed<8, int32_t>::from_bits(1702365847)).to_bits() == 4294967295u
        && ymd::math::exp<8>(ymd::math::fixed<8, int32_t>::from_bits(-2037946743)).to_bits() == 0u
        && ymd::math::exp<8>(ymd::math::fixed<8, int32_t>::from_bits(455073633)).to_bits() == 4294967295u
        && ymd::math::exp<8>(ymd::math::fixed<8, int32_t>::from_bits(-106085667)).to_bits() == 0u
        && ymd::math::exp<8>(ymd::math::fixed<8, int32_t>::from_bits(-1371169167)).to_bits() == 0u
        && ymd::math::exp<8>(ymd::math::fixed<8, int32_t>::from_bits(-831207162)).to_bits() == 0u
        && ymd::math::exp<8>(ymd::math::fixed<8, int32_t>::from_bits(2049494952)).to_bits() == 4294967295u
        && ymd::math::exp<8>(ymd::math::fixed<8, int32_t>::from_bits(-140485636)).to_bits() == 0u
        && ymd::math::exp<8>(ymd::math::fixed<8, int32_t>::from_bits(-1318679391)).to_bits() == 0u
        && ymd::math::exp<8>(ymd::math::fixed<8, int32_t>::from_bits(-1002201329)).to_bits() == 0u
        && ymd::math::exp<8>(ymd::math::fixed<8, int32_t>::from_bits(489267897)).to_bits() == 4294967295u
        && ymd::math::exp<8>(ymd::math::fixed<8, int32_t>::from_bits(1819247710)).to_bits() == 4294967295u
        && ymd::math::exp<8>(ymd::math::fixed<8, int32_t>::from_bits(804052022)).to_bits() == 4294967295u
        && ymd::math::exp<8>(ymd::math::fixed<8, int32_t>::from_bits(-89310427)).to_bits() == 0u
        && ymd::math::exp<8>(ymd::math::fixed<8, int32_t>::from_bits(1899045153)).to_bits() == 4294967295u
        && ymd::math::exp<8>(ymd::math::fixed<8, int32_t>::from_bits(-1710606859)).to_bits() == 0u
        && ymd::math::exp<8>(ymd::math::fixed<8, int32_t>::from_bits(-1032921705)).to_bits() == 0u
        && ymd::math::exp<8>(ymd::math::fixed<8, int32_t>::from_bits(157967112)).to_bits() == 4294967295u
        && ymd::math::exp<8>(ymd::math::fixed<8, int32_t>::from_bits(-1199047721)).to_bits() == 0u
        && ymd::math::exp<8>(ymd::math::fixed<8, int32_t>::from_bits(750869484)).to_bits() == 4294967295u
        && ymd::math::exp<8>(ymd::math::fixed<8, int32_t>::from_bits(-1473503191)).to_bits() == 0u
        && ymd::math::exp<8>(ymd::math::fixed<8, int32_t>::from_bits(323122143)).to_bits() == 4294967295u
        && ymd::math::exp<8>(ymd::math::fixed<8, int32_t>::from_bits(-1692244585)).to_bits() == 0u
        && ymd::math::exp<8>(ymd::math::fixed<8, int32_t>::from_bits(-1727464015)).to_bits() == 0u
        && ymd::math::exp<8>(ymd::math::fixed<8, int32_t>::from_bits(-1264441617)).to_bits() == 0u
        && ymd::math::exp<8>(ymd::math::fixed<8, int32_t>::from_bits(-1600883245)).to_bits() == 0u
        && ymd::math::exp<8>(ymd::math::fixed<8, int32_t>::from_bits(1630710457)).to_bits() == 4294967295u
        && ymd::math::exp<8>(ymd::math::fixed<8, int32_t>::from_bits(-1132173981)).to_bits() == 0u
        && ymd::math::exp<8>(ymd::math::fixed<8, int32_t>::from_bits(6148096)).to_bits() == 4294967295u
        && ymd::math::exp<8>(ymd::math::fixed<8, int32_t>::from_bits(1615130162)).to_bits() == 4294967295u
        && ymd::math::exp<8>(ymd::math::fixed<8, int32_t>::from_bits(1321129455)).to_bits() == 4294967295u
        && ymd::math::exp<8>(ymd::math::fixed<8, int32_t>::from_bits(-1822023064)).to_bits() == 0u
        && ymd::math::exp<8>(ymd::math::fixed<8, int32_t>::from_bits(1076829987)).to_bits() == 4294967295u
        && ymd::math::exp<8>(ymd::math::fixed<8, int32_t>::from_bits(1976427110)).to_bits() == 4294967295u
        && ymd::math::exp<8>(ymd::math::fixed<8, int32_t>::from_bits(430915452)).to_bits() == 4294967295u
        && ymd::math::exp<8>(ymd::math::fixed<8, int32_t>::from_bits(-1942384943)).to_bits() == 0u
        && ymd::math::exp<8>(ymd::math::fixed<8, int32_t>::from_bits(-501346809)).to_bits() == 0u
        && ymd::math::exp<8>(ymd::math::fixed<8, int32_t>::from_bits(-828765129)).to_bits() == 0u
        && ymd::math::exp<8>(ymd::math::fixed<8, int32_t>::from_bits(1254119699)).to_bits() == 4294967295u
        && ymd::math::exp<8>(ymd::math::fixed<8, int32_t>::from_bits(-870779248)).to_bits() == 0u
        && ymd::math::exp<8>(ymd::math::fixed<8, int32_t>::from_bits(-1747632249)).to_bits() == 0u
        && ymd::math::exp<8>(ymd::math::fixed<8, int32_t>::from_bits(2001166546)).to_bits() == 4294967295u
        && ymd::math::exp<8>(ymd::math::fixed<8, int32_t>::from_bits(1519096416)).to_bits() == 4294967295u
        && ymd::math::exp<8>(ymd::math::fixed<8, int32_t>::from_bits(-1097883000)).to_bits() == 0u
        && ymd::math::exp<8>(ymd::math::fixed<8, int32_t>::from_bits(-1521692744)).to_bits() == 0u
        && ymd::math::exp<8>(ymd::math::fixed<8, int32_t>::from_bits(-125929584)).to_bits() == 0u
        && ymd::math::exp<8>(ymd::math::fixed<8, int32_t>::from_bits(224596848)).to_bits() == 4294967295u
        && ymd::math::exp<8>(ymd::math::fixed<8, int32_t>::from_bits(1284043475)).to_bits() == 4294967295u
        && ymd::math::exp<8>(ymd::math::fixed<8, int32_t>::from_bits(-448759695)).to_bits() == 0u
        && ymd::math::exp<8>(ymd::math::fixed<8, int32_t>::from_bits(2078041935)).to_bits() == 4294967295u
        && ymd::math::exp<8>(ymd::math::fixed<8, int32_t>::from_bits(-994466832)).to_bits() == 0u
        && ymd::math::exp<8>(ymd::math::fixed<8, int32_t>::from_bits(768989989)).to_bits() == 4294967295u
        && ymd::math::exp<8>(ymd::math::fixed<8, int32_t>::from_bits(-1282670035)).to_bits() == 0u
        && ymd::math::exp<8>(ymd::math::fixed<8, int32_t>::from_bits(-1343990611)).to_bits() == 0u
        && ymd::math::exp<8>(ymd::math::fixed<8, int32_t>::from_bits(1389476587)).to_bits() == 4294967295u
        && ymd::math::exp<8>(ymd::math::fixed<8, int32_t>::from_bits(924944552)).to_bits() == 4294967295u
        && ymd::math::exp<8>(ymd::math::fixed<8, int32_t>::from_bits(1247795905)).to_bits() == 4294967295u
        && ymd::math::exp<8>(ymd::math::fixed<8, int32_t>::from_bits(371238608)).to_bits() == 4294967295u
        && ymd::math::exp<8>(ymd::math::fixed<8, int32_t>::from_bits(-1358219554)).to_bits() == 0u
        && ymd::math::exp<8>(ymd::math::fixed<8, int32_t>::from_bits(-2030799078)).to_bits() == 0u
        && ymd::math::exp<8>(ymd::math::fixed<8, int32_t>::from_bits(108503205)).to_bits() == 4294967295u
        && ymd::math::exp<8>(ymd::math::fixed<8, int32_t>::from_bits(-1639353743)).to_bits() == 0u
        && ymd::math::exp<8>(ymd::math::fixed<8, int32_t>::from_bits(1698648651)).to_bits() == 4294967295u
        && ymd::math::exp<8>(ymd::math::fixed<8, int32_t>::from_bits(-1538667420)).to_bits() == 0u
        && ymd::math::exp<8>(ymd::math::fixed<8, int32_t>::from_bits(-704953950)).to_bits() == 0u
        && ymd::math::exp<8>(ymd::math::fixed<8, int32_t>::from_bits(1900293589)).to_bits() == 4294967295u
        && ymd::math::exp<8>(ymd::math::fixed<8, int32_t>::from_bits(-1640517383)).to_bits() == 0u
        && ymd::math::exp<8>(ymd::math::fixed<8, int32_t>::from_bits(22360381)).to_bits() == 4294967295u
        && ymd::math::exp<8>(ymd::math::fixed<8, int32_t>::from_bits(-1805699949)).to_bits() == 0u
        && ymd::math::exp<8>(ymd::math::fixed<8, int32_t>::from_bits(897618128)).to_bits() == 4294967295u
        && ymd::math::exp<8>(ymd::math::fixed<8, int32_t>::from_bits(760042174)).to_bits() == 4294967295u
        && ymd::math::exp<8>(ymd::math::fixed<8, int32_t>::from_bits(23849452)).to_bits() == 4294967295u
        && ymd::math::exp<8>(ymd::math::fixed<8, int32_t>::from_bits(-234358097)).to_bits() == 0u
        && ymd::math::exp<8>(ymd::math::fixed<8, int32_t>::from_bits(561035002)).to_bits() == 4294967295u
        && ymd::math::exp<8>(ymd::math::fixed<8, int32_t>::from_bits(-1544121183)).to_bits() == 0u
        && ymd::math::exp<8>(ymd::math::fixed<8, int32_t>::from_bits(1095147950)).to_bits() == 4294967295u
        && ymd::math::exp<8>(ymd::math::fixed<8, int32_t>::from_bits(1503123424)).to_bits() == 4294967295u
        && ymd::math::exp<8>(ymd::math::fixed<8, int32_t>::from_bits(1829836136)).to_bits() == 4294967295u
        && ymd::math::exp<8>(ymd::math::fixed<8, int32_t>::from_bits(-158889967)).to_bits() == 0u
        && ymd::math::exp<8>(ymd::math::fixed<8, int32_t>::from_bits(-1676510306)).to_bits() == 0u
        && ymd::math::exp<8>(ymd::math::fixed<8, int32_t>::from_bits(-1897607130)).to_bits() == 0u
        && ymd::math::exp<8>(ymd::math::fixed<8, int32_t>::from_bits(-282531611)).to_bits() == 0u
        && ymd::math::exp<8>(ymd::math::fixed<8, int32_t>::from_bits(-922667298)).to_bits() == 0u
        && ymd::math::exp<8>(ymd::math::fixed<8, int32_t>::from_bits(-975114139)).to_bits() == 0u
        && ymd::math::exp<8>(ymd::math::fixed<8, int32_t>::from_bits(1681682380)).to_bits() == 4294967295u
        && ymd::math::exp<8>(ymd::math::fixed<8, int32_t>::from_bits(972762872)).to_bits() == 4294967295u
        && ymd::math::exp<8>(ymd::math::fixed<8, int32_t>::from_bits(1011358553)).to_bits() == 4294967295u
        && ymd::math::exp<8>(ymd::math::fixed<8, int32_t>::from_bits(1014032272)).to_bits() == 4294967295u
        && ymd::math::exp<8>(ymd::math::fixed<8, int32_t>::from_bits(1857731493)).to_bits() == 4294967295u
        && ymd::math::exp<8>(ymd::math::fixed<8, int32_t>::from_bits(-309098926)).to_bits() == 0u
        && ymd::math::exp<8>(ymd::math::fixed<8, int32_t>::from_bits(945678903)).to_bits() == 4294967295u
        && ymd::math::exp<8>(ymd::math::fixed<8, int32_t>::from_bits(-1325390548)).to_bits() == 0u
        ;
}
static_assert(exp_bomb_q8());

// ============ exp<12> bomb（128 点）============
constexpr bool exp_bomb_q12() {
    return true
        && ymd::math::exp<12>(ymd::math::fixed<12, int32_t>::from_bits(981819489)).to_bits() == 4294967295u
        && ymd::math::exp<12>(ymd::math::fixed<12, int32_t>::from_bits(-1181189989)).to_bits() == 0u
        && ymd::math::exp<12>(ymd::math::fixed<12, int32_t>::from_bits(1542718225)).to_bits() == 4294967295u
        && ymd::math::exp<12>(ymd::math::fixed<12, int32_t>::from_bits(-1606472042)).to_bits() == 0u
        && ymd::math::exp<12>(ymd::math::fixed<12, int32_t>::from_bits(-1011235831)).to_bits() == 0u
        && ymd::math::exp<12>(ymd::math::fixed<12, int32_t>::from_bits(1618654538)).to_bits() == 4294967295u
        && ymd::math::exp<12>(ymd::math::fixed<12, int32_t>::from_bits(-1340191503)).to_bits() == 0u
        && ymd::math::exp<12>(ymd::math::fixed<12, int32_t>::from_bits(-556204826)).to_bits() == 0u
        && ymd::math::exp<12>(ymd::math::fixed<12, int32_t>::from_bits(410845606)).to_bits() == 4294967295u
        && ymd::math::exp<12>(ymd::math::fixed<12, int32_t>::from_bits(-1686955082)).to_bits() == 0u
        && ymd::math::exp<12>(ymd::math::fixed<12, int32_t>::from_bits(-877393928)).to_bits() == 0u
        && ymd::math::exp<12>(ymd::math::fixed<12, int32_t>::from_bits(-332456277)).to_bits() == 0u
        && ymd::math::exp<12>(ymd::math::fixed<12, int32_t>::from_bits(-1201288204)).to_bits() == 0u
        && ymd::math::exp<12>(ymd::math::fixed<12, int32_t>::from_bits(-716691457)).to_bits() == 0u
        && ymd::math::exp<12>(ymd::math::fixed<12, int32_t>::from_bits(-1479216957)).to_bits() == 0u
        && ymd::math::exp<12>(ymd::math::fixed<12, int32_t>::from_bits(-1732457974)).to_bits() == 0u
        && ymd::math::exp<12>(ymd::math::fixed<12, int32_t>::from_bits(-381822400)).to_bits() == 0u
        && ymd::math::exp<12>(ymd::math::fixed<12, int32_t>::from_bits(264150080)).to_bits() == 4294967295u
        && ymd::math::exp<12>(ymd::math::fixed<12, int32_t>::from_bits(-1606062279)).to_bits() == 0u
        && ymd::math::exp<12>(ymd::math::fixed<12, int32_t>::from_bits(-1077041538)).to_bits() == 0u
        && ymd::math::exp<12>(ymd::math::fixed<12, int32_t>::from_bits(-731540868)).to_bits() == 0u
        && ymd::math::exp<12>(ymd::math::fixed<12, int32_t>::from_bits(1198234095)).to_bits() == 4294967295u
        && ymd::math::exp<12>(ymd::math::fixed<12, int32_t>::from_bits(1860183486)).to_bits() == 4294967295u
        && ymd::math::exp<12>(ymd::math::fixed<12, int32_t>::from_bits(1086059410)).to_bits() == 4294967295u
        && ymd::math::exp<12>(ymd::math::fixed<12, int32_t>::from_bits(2027865960)).to_bits() == 4294967295u
        && ymd::math::exp<12>(ymd::math::fixed<12, int32_t>::from_bits(2095017534)).to_bits() == 4294967295u
        && ymd::math::exp<12>(ymd::math::fixed<12, int32_t>::from_bits(-251761137)).to_bits() == 0u
        && ymd::math::exp<12>(ymd::math::fixed<12, int32_t>::from_bits(122484137)).to_bits() == 4294967295u
        && ymd::math::exp<12>(ymd::math::fixed<12, int32_t>::from_bits(-828134376)).to_bits() == 0u
        && ymd::math::exp<12>(ymd::math::fixed<12, int32_t>::from_bits(821217519)).to_bits() == 4294967295u
        && ymd::math::exp<12>(ymd::math::fixed<12, int32_t>::from_bits(1617519048)).to_bits() == 4294967295u
        && ymd::math::exp<12>(ymd::math::fixed<12, int32_t>::from_bits(1573957980)).to_bits() == 4294967295u
        && ymd::math::exp<12>(ymd::math::fixed<12, int32_t>::from_bits(-2051936097)).to_bits() == 0u
        && ymd::math::exp<12>(ymd::math::fixed<12, int32_t>::from_bits(1490913709)).to_bits() == 4294967295u
        && ymd::math::exp<12>(ymd::math::fixed<12, int32_t>::from_bits(-1825432428)).to_bits() == 0u
        && ymd::math::exp<12>(ymd::math::fixed<12, int32_t>::from_bits(309791473)).to_bits() == 4294967295u
        && ymd::math::exp<12>(ymd::math::fixed<12, int32_t>::from_bits(-310385794)).to_bits() == 0u
        && ymd::math::exp<12>(ymd::math::fixed<12, int32_t>::from_bits(1289052348)).to_bits() == 4294967295u
        && ymd::math::exp<12>(ymd::math::fixed<12, int32_t>::from_bits(652809045)).to_bits() == 4294967295u
        && ymd::math::exp<12>(ymd::math::fixed<12, int32_t>::from_bits(-655812278)).to_bits() == 0u
        && ymd::math::exp<12>(ymd::math::fixed<12, int32_t>::from_bits(-988899385)).to_bits() == 0u
        && ymd::math::exp<12>(ymd::math::fixed<12, int32_t>::from_bits(-855303890)).to_bits() == 0u
        && ymd::math::exp<12>(ymd::math::fixed<12, int32_t>::from_bits(2134868951)).to_bits() == 4294967295u
        && ymd::math::exp<12>(ymd::math::fixed<12, int32_t>::from_bits(-140251262)).to_bits() == 0u
        && ymd::math::exp<12>(ymd::math::fixed<12, int32_t>::from_bits(-1352015644)).to_bits() == 0u
        && ymd::math::exp<12>(ymd::math::fixed<12, int32_t>::from_bits(833325924)).to_bits() == 4294967295u
        && ymd::math::exp<12>(ymd::math::fixed<12, int32_t>::from_bits(-1429796299)).to_bits() == 0u
        && ymd::math::exp<12>(ymd::math::fixed<12, int32_t>::from_bits(-817429444)).to_bits() == 0u
        && ymd::math::exp<12>(ymd::math::fixed<12, int32_t>::from_bits(-2103416800)).to_bits() == 0u
        && ymd::math::exp<12>(ymd::math::fixed<12, int32_t>::from_bits(-1594213022)).to_bits() == 0u
        && ymd::math::exp<12>(ymd::math::fixed<12, int32_t>::from_bits(-1899924450)).to_bits() == 0u
        && ymd::math::exp<12>(ymd::math::fixed<12, int32_t>::from_bits(-2131297507)).to_bits() == 0u
        && ymd::math::exp<12>(ymd::math::fixed<12, int32_t>::from_bits(-517751010)).to_bits() == 0u
        && ymd::math::exp<12>(ymd::math::fixed<12, int32_t>::from_bits(-933117627)).to_bits() == 0u
        && ymd::math::exp<12>(ymd::math::fixed<12, int32_t>::from_bits(1095705243)).to_bits() == 4294967295u
        && ymd::math::exp<12>(ymd::math::fixed<12, int32_t>::from_bits(-912686663)).to_bits() == 0u
        && ymd::math::exp<12>(ymd::math::fixed<12, int32_t>::from_bits(1500133838)).to_bits() == 4294967295u
        && ymd::math::exp<12>(ymd::math::fixed<12, int32_t>::from_bits(337635007)).to_bits() == 4294967295u
        && ymd::math::exp<12>(ymd::math::fixed<12, int32_t>::from_bits(-1837718071)).to_bits() == 0u
        && ymd::math::exp<12>(ymd::math::fixed<12, int32_t>::from_bits(-321653761)).to_bits() == 0u
        && ymd::math::exp<12>(ymd::math::fixed<12, int32_t>::from_bits(-179397275)).to_bits() == 0u
        && ymd::math::exp<12>(ymd::math::fixed<12, int32_t>::from_bits(-681730373)).to_bits() == 0u
        && ymd::math::exp<12>(ymd::math::fixed<12, int32_t>::from_bits(-411408170)).to_bits() == 0u
        && ymd::math::exp<12>(ymd::math::fixed<12, int32_t>::from_bits(-662683150)).to_bits() == 0u
        && ymd::math::exp<12>(ymd::math::fixed<12, int32_t>::from_bits(375293192)).to_bits() == 4294967295u
        && ymd::math::exp<12>(ymd::math::fixed<12, int32_t>::from_bits(-262151316)).to_bits() == 0u
        && ymd::math::exp<12>(ymd::math::fixed<12, int32_t>::from_bits(-397653296)).to_bits() == 0u
        && ymd::math::exp<12>(ymd::math::fixed<12, int32_t>::from_bits(190955177)).to_bits() == 4294967295u
        && ymd::math::exp<12>(ymd::math::fixed<12, int32_t>::from_bits(-810788523)).to_bits() == 0u
        && ymd::math::exp<12>(ymd::math::fixed<12, int32_t>::from_bits(534370542)).to_bits() == 4294967295u
        && ymd::math::exp<12>(ymd::math::fixed<12, int32_t>::from_bits(2094274810)).to_bits() == 4294967295u
        && ymd::math::exp<12>(ymd::math::fixed<12, int32_t>::from_bits(-1983480533)).to_bits() == 0u
        && ymd::math::exp<12>(ymd::math::fixed<12, int32_t>::from_bits(-887060946)).to_bits() == 0u
        && ymd::math::exp<12>(ymd::math::fixed<12, int32_t>::from_bits(-1107020768)).to_bits() == 0u
        && ymd::math::exp<12>(ymd::math::fixed<12, int32_t>::from_bits(1509673617)).to_bits() == 4294967295u
        && ymd::math::exp<12>(ymd::math::fixed<12, int32_t>::from_bits(-1189581849)).to_bits() == 0u
        && ymd::math::exp<12>(ymd::math::fixed<12, int32_t>::from_bits(1679324887)).to_bits() == 4294967295u
        && ymd::math::exp<12>(ymd::math::fixed<12, int32_t>::from_bits(655515104)).to_bits() == 4294967295u
        && ymd::math::exp<12>(ymd::math::fixed<12, int32_t>::from_bits(156022961)).to_bits() == 4294967295u
        && ymd::math::exp<12>(ymd::math::fixed<12, int32_t>::from_bits(806281862)).to_bits() == 4294967295u
        && ymd::math::exp<12>(ymd::math::fixed<12, int32_t>::from_bits(1592916423)).to_bits() == 4294967295u
        && ymd::math::exp<12>(ymd::math::fixed<12, int32_t>::from_bits(-1000373299)).to_bits() == 0u
        && ymd::math::exp<12>(ymd::math::fixed<12, int32_t>::from_bits(-1972619833)).to_bits() == 0u
        && ymd::math::exp<12>(ymd::math::fixed<12, int32_t>::from_bits(1457339409)).to_bits() == 4294967295u
        && ymd::math::exp<12>(ymd::math::fixed<12, int32_t>::from_bits(154244767)).to_bits() == 4294967295u
        && ymd::math::exp<12>(ymd::math::fixed<12, int32_t>::from_bits(-1396920093)).to_bits() == 0u
        && ymd::math::exp<12>(ymd::math::fixed<12, int32_t>::from_bits(-1037296929)).to_bits() == 0u
        && ymd::math::exp<12>(ymd::math::fixed<12, int32_t>::from_bits(-1461311559)).to_bits() == 0u
        && ymd::math::exp<12>(ymd::math::fixed<12, int32_t>::from_bits(-173808889)).to_bits() == 0u
        && ymd::math::exp<12>(ymd::math::fixed<12, int32_t>::from_bits(1145145876)).to_bits() == 4294967295u
        && ymd::math::exp<12>(ymd::math::fixed<12, int32_t>::from_bits(2053768919)).to_bits() == 4294967295u
        && ymd::math::exp<12>(ymd::math::fixed<12, int32_t>::from_bits(826289486)).to_bits() == 4294967295u
        && ymd::math::exp<12>(ymd::math::fixed<12, int32_t>::from_bits(-100949831)).to_bits() == 0u
        && ymd::math::exp<12>(ymd::math::fixed<12, int32_t>::from_bits(769525830)).to_bits() == 4294967295u
        && ymd::math::exp<12>(ymd::math::fixed<12, int32_t>::from_bits(721647912)).to_bits() == 4294967295u
        && ymd::math::exp<12>(ymd::math::fixed<12, int32_t>::from_bits(-1540434696)).to_bits() == 0u
        && ymd::math::exp<12>(ymd::math::fixed<12, int32_t>::from_bits(-2015401019)).to_bits() == 0u
        && ymd::math::exp<12>(ymd::math::fixed<12, int32_t>::from_bits(-1735219759)).to_bits() == 0u
        && ymd::math::exp<12>(ymd::math::fixed<12, int32_t>::from_bits(463502318)).to_bits() == 4294967295u
        && ymd::math::exp<12>(ymd::math::fixed<12, int32_t>::from_bits(203711018)).to_bits() == 4294967295u
        && ymd::math::exp<12>(ymd::math::fixed<12, int32_t>::from_bits(-544415593)).to_bits() == 0u
        && ymd::math::exp<12>(ymd::math::fixed<12, int32_t>::from_bits(980359109)).to_bits() == 4294967295u
        && ymd::math::exp<12>(ymd::math::fixed<12, int32_t>::from_bits(-63106378)).to_bits() == 0u
        && ymd::math::exp<12>(ymd::math::fixed<12, int32_t>::from_bits(1686917239)).to_bits() == 4294967295u
        && ymd::math::exp<12>(ymd::math::fixed<12, int32_t>::from_bits(993274895)).to_bits() == 4294967295u
        && ymd::math::exp<12>(ymd::math::fixed<12, int32_t>::from_bits(-1116340811)).to_bits() == 0u
        && ymd::math::exp<12>(ymd::math::fixed<12, int32_t>::from_bits(-417476512)).to_bits() == 0u
        && ymd::math::exp<12>(ymd::math::fixed<12, int32_t>::from_bits(-797512664)).to_bits() == 0u
        && ymd::math::exp<12>(ymd::math::fixed<12, int32_t>::from_bits(1623906626)).to_bits() == 4294967295u
        && ymd::math::exp<12>(ymd::math::fixed<12, int32_t>::from_bits(1417524977)).to_bits() == 4294967295u
        && ymd::math::exp<12>(ymd::math::fixed<12, int32_t>::from_bits(187053631)).to_bits() == 4294967295u
        && ymd::math::exp<12>(ymd::math::fixed<12, int32_t>::from_bits(-1384847125)).to_bits() == 0u
        && ymd::math::exp<12>(ymd::math::fixed<12, int32_t>::from_bits(4704111)).to_bits() == 4294967295u
        && ymd::math::exp<12>(ymd::math::fixed<12, int32_t>::from_bits(-1853614442)).to_bits() == 0u
        && ymd::math::exp<12>(ymd::math::fixed<12, int32_t>::from_bits(206805502)).to_bits() == 4294967295u
        && ymd::math::exp<12>(ymd::math::fixed<12, int32_t>::from_bits(997910903)).to_bits() == 4294967295u
        && ymd::math::exp<12>(ymd::math::fixed<12, int32_t>::from_bits(-1654380574)).to_bits() == 0u
        && ymd::math::exp<12>(ymd::math::fixed<12, int32_t>::from_bits(-99004266)).to_bits() == 0u
        && ymd::math::exp<12>(ymd::math::fixed<12, int32_t>::from_bits(-946437460)).to_bits() == 0u
        && ymd::math::exp<12>(ymd::math::fixed<12, int32_t>::from_bits(-1514366183)).to_bits() == 0u
        && ymd::math::exp<12>(ymd::math::fixed<12, int32_t>::from_bits(1773062432)).to_bits() == 4294967295u
        && ymd::math::exp<12>(ymd::math::fixed<12, int32_t>::from_bits(-325545199)).to_bits() == 0u
        && ymd::math::exp<12>(ymd::math::fixed<12, int32_t>::from_bits(617264626)).to_bits() == 4294967295u
        && ymd::math::exp<12>(ymd::math::fixed<12, int32_t>::from_bits(751116330)).to_bits() == 4294967295u
        && ymd::math::exp<12>(ymd::math::fixed<12, int32_t>::from_bits(-898739903)).to_bits() == 0u
        && ymd::math::exp<12>(ymd::math::fixed<12, int32_t>::from_bits(-536399016)).to_bits() == 0u
        && ymd::math::exp<12>(ymd::math::fixed<12, int32_t>::from_bits(1986352215)).to_bits() == 4294967295u
        && ymd::math::exp<12>(ymd::math::fixed<12, int32_t>::from_bits(-1228907328)).to_bits() == 0u
        ;
}
static_assert(exp_bomb_q12());

// ============ exp<16> bomb（128 点）============
constexpr bool exp_bomb_q16() {
    return true
        && ymd::math::exp<16>(ymd::math::fixed<16, int32_t>::from_bits(1101268699)).to_bits() == 4294967295u
        && ymd::math::exp<16>(ymd::math::fixed<16, int32_t>::from_bits(344325131)).to_bits() == 4294967295u
        && ymd::math::exp<16>(ymd::math::fixed<16, int32_t>::from_bits(-1915901124)).to_bits() == 0u
        && ymd::math::exp<16>(ymd::math::fixed<16, int32_t>::from_bits(487283955)).to_bits() == 4294967295u
        && ymd::math::exp<16>(ymd::math::fixed<16, int32_t>::from_bits(985217184)).to_bits() == 4294967295u
        && ymd::math::exp<16>(ymd::math::fixed<16, int32_t>::from_bits(-1427366880)).to_bits() == 0u
        && ymd::math::exp<16>(ymd::math::fixed<16, int32_t>::from_bits(-1700865831)).to_bits() == 0u
        && ymd::math::exp<16>(ymd::math::fixed<16, int32_t>::from_bits(-1294305952)).to_bits() == 0u
        && ymd::math::exp<16>(ymd::math::fixed<16, int32_t>::from_bits(1118809653)).to_bits() == 4294967295u
        && ymd::math::exp<16>(ymd::math::fixed<16, int32_t>::from_bits(546814267)).to_bits() == 4294967295u
        && ymd::math::exp<16>(ymd::math::fixed<16, int32_t>::from_bits(633097039)).to_bits() == 4294967295u
        && ymd::math::exp<16>(ymd::math::fixed<16, int32_t>::from_bits(2078196554)).to_bits() == 4294967295u
        && ymd::math::exp<16>(ymd::math::fixed<16, int32_t>::from_bits(-708181001)).to_bits() == 0u
        && ymd::math::exp<16>(ymd::math::fixed<16, int32_t>::from_bits(-899264495)).to_bits() == 0u
        && ymd::math::exp<16>(ymd::math::fixed<16, int32_t>::from_bits(1468837963)).to_bits() == 4294967295u
        && ymd::math::exp<16>(ymd::math::fixed<16, int32_t>::from_bits(-1424262874)).to_bits() == 0u
        && ymd::math::exp<16>(ymd::math::fixed<16, int32_t>::from_bits(792740201)).to_bits() == 4294967295u
        && ymd::math::exp<16>(ymd::math::fixed<16, int32_t>::from_bits(487866205)).to_bits() == 4294967295u
        && ymd::math::exp<16>(ymd::math::fixed<16, int32_t>::from_bits(-1221225423)).to_bits() == 0u
        && ymd::math::exp<16>(ymd::math::fixed<16, int32_t>::from_bits(-1160240178)).to_bits() == 0u
        && ymd::math::exp<16>(ymd::math::fixed<16, int32_t>::from_bits(-277235279)).to_bits() == 0u
        && ymd::math::exp<16>(ymd::math::fixed<16, int32_t>::from_bits(-1050205631)).to_bits() == 0u
        && ymd::math::exp<16>(ymd::math::fixed<16, int32_t>::from_bits(-739967585)).to_bits() == 0u
        && ymd::math::exp<16>(ymd::math::fixed<16, int32_t>::from_bits(496195469)).to_bits() == 4294967295u
        && ymd::math::exp<16>(ymd::math::fixed<16, int32_t>::from_bits(480753109)).to_bits() == 4294967295u
        && ymd::math::exp<16>(ymd::math::fixed<16, int32_t>::from_bits(-307942661)).to_bits() == 0u
        && ymd::math::exp<16>(ymd::math::fixed<16, int32_t>::from_bits(927432934)).to_bits() == 4294967295u
        && ymd::math::exp<16>(ymd::math::fixed<16, int32_t>::from_bits(-1760766811)).to_bits() == 0u
        && ymd::math::exp<16>(ymd::math::fixed<16, int32_t>::from_bits(-1514012386)).to_bits() == 0u
        && ymd::math::exp<16>(ymd::math::fixed<16, int32_t>::from_bits(-1332021309)).to_bits() == 0u
        && ymd::math::exp<16>(ymd::math::fixed<16, int32_t>::from_bits(-1662764227)).to_bits() == 0u
        && ymd::math::exp<16>(ymd::math::fixed<16, int32_t>::from_bits(769270019)).to_bits() == 4294967295u
        && ymd::math::exp<16>(ymd::math::fixed<16, int32_t>::from_bits(2037355237)).to_bits() == 4294967295u
        && ymd::math::exp<16>(ymd::math::fixed<16, int32_t>::from_bits(1852575790)).to_bits() == 4294967295u
        && ymd::math::exp<16>(ymd::math::fixed<16, int32_t>::from_bits(972530306)).to_bits() == 4294967295u
        && ymd::math::exp<16>(ymd::math::fixed<16, int32_t>::from_bits(-1028695243)).to_bits() == 0u
        && ymd::math::exp<16>(ymd::math::fixed<16, int32_t>::from_bits(-1724939165)).to_bits() == 0u
        && ymd::math::exp<16>(ymd::math::fixed<16, int32_t>::from_bits(-439442734)).to_bits() == 0u
        && ymd::math::exp<16>(ymd::math::fixed<16, int32_t>::from_bits(-1196677841)).to_bits() == 0u
        && ymd::math::exp<16>(ymd::math::fixed<16, int32_t>::from_bits(1229532475)).to_bits() == 4294967295u
        && ymd::math::exp<16>(ymd::math::fixed<16, int32_t>::from_bits(1826017000)).to_bits() == 4294967295u
        && ymd::math::exp<16>(ymd::math::fixed<16, int32_t>::from_bits(1092708167)).to_bits() == 4294967295u
        && ymd::math::exp<16>(ymd::math::fixed<16, int32_t>::from_bits(873699972)).to_bits() == 4294967295u
        && ymd::math::exp<16>(ymd::math::fixed<16, int32_t>::from_bits(1565760667)).to_bits() == 4294967295u
        && ymd::math::exp<16>(ymd::math::fixed<16, int32_t>::from_bits(-1088484787)).to_bits() == 0u
        && ymd::math::exp<16>(ymd::math::fixed<16, int32_t>::from_bits(1285580675)).to_bits() == 4294967295u
        && ymd::math::exp<16>(ymd::math::fixed<16, int32_t>::from_bits(-721530258)).to_bits() == 0u
        && ymd::math::exp<16>(ymd::math::fixed<16, int32_t>::from_bits(-838901907)).to_bits() == 0u
        && ymd::math::exp<16>(ymd::math::fixed<16, int32_t>::from_bits(-971906865)).to_bits() == 0u
        && ymd::math::exp<16>(ymd::math::fixed<16, int32_t>::from_bits(395240121)).to_bits() == 4294967295u
        && ymd::math::exp<16>(ymd::math::fixed<16, int32_t>::from_bits(-373912201)).to_bits() == 0u
        && ymd::math::exp<16>(ymd::math::fixed<16, int32_t>::from_bits(689329308)).to_bits() == 4294967295u
        && ymd::math::exp<16>(ymd::math::fixed<16, int32_t>::from_bits(-2030916182)).to_bits() == 0u
        && ymd::math::exp<16>(ymd::math::fixed<16, int32_t>::from_bits(-531699969)).to_bits() == 0u
        && ymd::math::exp<16>(ymd::math::fixed<16, int32_t>::from_bits(-2108259389)).to_bits() == 0u
        && ymd::math::exp<16>(ymd::math::fixed<16, int32_t>::from_bits(-1929937372)).to_bits() == 0u
        && ymd::math::exp<16>(ymd::math::fixed<16, int32_t>::from_bits(-1566610597)).to_bits() == 0u
        && ymd::math::exp<16>(ymd::math::fixed<16, int32_t>::from_bits(-819804297)).to_bits() == 0u
        && ymd::math::exp<16>(ymd::math::fixed<16, int32_t>::from_bits(-1143972227)).to_bits() == 0u
        && ymd::math::exp<16>(ymd::math::fixed<16, int32_t>::from_bits(-824818642)).to_bits() == 0u
        && ymd::math::exp<16>(ymd::math::fixed<16, int32_t>::from_bits(-1913851172)).to_bits() == 0u
        && ymd::math::exp<16>(ymd::math::fixed<16, int32_t>::from_bits(-1566207790)).to_bits() == 0u
        && ymd::math::exp<16>(ymd::math::fixed<16, int32_t>::from_bits(180021183)).to_bits() == 4294967295u
        && ymd::math::exp<16>(ymd::math::fixed<16, int32_t>::from_bits(947919976)).to_bits() == 4294967295u
        && ymd::math::exp<16>(ymd::math::fixed<16, int32_t>::from_bits(-1811134995)).to_bits() == 0u
        && ymd::math::exp<16>(ymd::math::fixed<16, int32_t>::from_bits(588186895)).to_bits() == 4294967295u
        && ymd::math::exp<16>(ymd::math::fixed<16, int32_t>::from_bits(-1871825571)).to_bits() == 0u
        && ymd::math::exp<16>(ymd::math::fixed<16, int32_t>::from_bits(592178371)).to_bits() == 4294967295u
        && ymd::math::exp<16>(ymd::math::fixed<16, int32_t>::from_bits(-796031329)).to_bits() == 0u
        && ymd::math::exp<16>(ymd::math::fixed<16, int32_t>::from_bits(-926859005)).to_bits() == 0u
        && ymd::math::exp<16>(ymd::math::fixed<16, int32_t>::from_bits(1775288267)).to_bits() == 4294967295u
        && ymd::math::exp<16>(ymd::math::fixed<16, int32_t>::from_bits(-1263200745)).to_bits() == 0u
        && ymd::math::exp<16>(ymd::math::fixed<16, int32_t>::from_bits(-2026106738)).to_bits() == 0u
        && ymd::math::exp<16>(ymd::math::fixed<16, int32_t>::from_bits(-1712071946)).to_bits() == 0u
        && ymd::math::exp<16>(ymd::math::fixed<16, int32_t>::from_bits(1072438191)).to_bits() == 4294967295u
        && ymd::math::exp<16>(ymd::math::fixed<16, int32_t>::from_bits(-77092466)).to_bits() == 0u
        && ymd::math::exp<16>(ymd::math::fixed<16, int32_t>::from_bits(-331736510)).to_bits() == 0u
        && ymd::math::exp<16>(ymd::math::fixed<16, int32_t>::from_bits(100482367)).to_bits() == 4294967295u
        && ymd::math::exp<16>(ymd::math::fixed<16, int32_t>::from_bits(-1730878497)).to_bits() == 0u
        && ymd::math::exp<16>(ymd::math::fixed<16, int32_t>::from_bits(191080234)).to_bits() == 4294967295u
        && ymd::math::exp<16>(ymd::math::fixed<16, int32_t>::from_bits(1795718585)).to_bits() == 4294967295u
        && ymd::math::exp<16>(ymd::math::fixed<16, int32_t>::from_bits(553428582)).to_bits() == 4294967295u
        && ymd::math::exp<16>(ymd::math::fixed<16, int32_t>::from_bits(-1589485631)).to_bits() == 0u
        && ymd::math::exp<16>(ymd::math::fixed<16, int32_t>::from_bits(151461123)).to_bits() == 4294967295u
        && ymd::math::exp<16>(ymd::math::fixed<16, int32_t>::from_bits(-2004384048)).to_bits() == 0u
        && ymd::math::exp<16>(ymd::math::fixed<16, int32_t>::from_bits(-548096734)).to_bits() == 0u
        && ymd::math::exp<16>(ymd::math::fixed<16, int32_t>::from_bits(309862451)).to_bits() == 4294967295u
        && ymd::math::exp<16>(ymd::math::fixed<16, int32_t>::from_bits(-947552590)).to_bits() == 0u
        && ymd::math::exp<16>(ymd::math::fixed<16, int32_t>::from_bits(306684621)).to_bits() == 4294967295u
        && ymd::math::exp<16>(ymd::math::fixed<16, int32_t>::from_bits(376471857)).to_bits() == 4294967295u
        && ymd::math::exp<16>(ymd::math::fixed<16, int32_t>::from_bits(1848845258)).to_bits() == 4294967295u
        && ymd::math::exp<16>(ymd::math::fixed<16, int32_t>::from_bits(1458308556)).to_bits() == 4294967295u
        && ymd::math::exp<16>(ymd::math::fixed<16, int32_t>::from_bits(-1856496819)).to_bits() == 0u
        && ymd::math::exp<16>(ymd::math::fixed<16, int32_t>::from_bits(-982045002)).to_bits() == 0u
        && ymd::math::exp<16>(ymd::math::fixed<16, int32_t>::from_bits(-1867263190)).to_bits() == 0u
        && ymd::math::exp<16>(ymd::math::fixed<16, int32_t>::from_bits(-1805912796)).to_bits() == 0u
        && ymd::math::exp<16>(ymd::math::fixed<16, int32_t>::from_bits(-1294745590)).to_bits() == 0u
        && ymd::math::exp<16>(ymd::math::fixed<16, int32_t>::from_bits(-780637127)).to_bits() == 0u
        && ymd::math::exp<16>(ymd::math::fixed<16, int32_t>::from_bits(1139545963)).to_bits() == 4294967295u
        && ymd::math::exp<16>(ymd::math::fixed<16, int32_t>::from_bits(-2034284535)).to_bits() == 0u
        && ymd::math::exp<16>(ymd::math::fixed<16, int32_t>::from_bits(-1256086529)).to_bits() == 0u
        && ymd::math::exp<16>(ymd::math::fixed<16, int32_t>::from_bits(-1775093333)).to_bits() == 0u
        && ymd::math::exp<16>(ymd::math::fixed<16, int32_t>::from_bits(1603723164)).to_bits() == 4294967295u
        && ymd::math::exp<16>(ymd::math::fixed<16, int32_t>::from_bits(-462887992)).to_bits() == 0u
        && ymd::math::exp<16>(ymd::math::fixed<16, int32_t>::from_bits(1808371805)).to_bits() == 4294967295u
        && ymd::math::exp<16>(ymd::math::fixed<16, int32_t>::from_bits(-178863487)).to_bits() == 0u
        && ymd::math::exp<16>(ymd::math::fixed<16, int32_t>::from_bits(-733828353)).to_bits() == 0u
        && ymd::math::exp<16>(ymd::math::fixed<16, int32_t>::from_bits(-80573743)).to_bits() == 0u
        && ymd::math::exp<16>(ymd::math::fixed<16, int32_t>::from_bits(-1524492502)).to_bits() == 0u
        && ymd::math::exp<16>(ymd::math::fixed<16, int32_t>::from_bits(-309490766)).to_bits() == 0u
        && ymd::math::exp<16>(ymd::math::fixed<16, int32_t>::from_bits(-1491925244)).to_bits() == 0u
        && ymd::math::exp<16>(ymd::math::fixed<16, int32_t>::from_bits(1780135636)).to_bits() == 4294967295u
        && ymd::math::exp<16>(ymd::math::fixed<16, int32_t>::from_bits(-56178333)).to_bits() == 0u
        && ymd::math::exp<16>(ymd::math::fixed<16, int32_t>::from_bits(-1546952798)).to_bits() == 0u
        && ymd::math::exp<16>(ymd::math::fixed<16, int32_t>::from_bits(-244081499)).to_bits() == 0u
        && ymd::math::exp<16>(ymd::math::fixed<16, int32_t>::from_bits(1818663804)).to_bits() == 4294967295u
        && ymd::math::exp<16>(ymd::math::fixed<16, int32_t>::from_bits(-564081105)).to_bits() == 0u
        && ymd::math::exp<16>(ymd::math::fixed<16, int32_t>::from_bits(-1518804715)).to_bits() == 0u
        && ymd::math::exp<16>(ymd::math::fixed<16, int32_t>::from_bits(1748184190)).to_bits() == 4294967295u
        && ymd::math::exp<16>(ymd::math::fixed<16, int32_t>::from_bits(-61545049)).to_bits() == 0u
        && ymd::math::exp<16>(ymd::math::fixed<16, int32_t>::from_bits(1229199556)).to_bits() == 4294967295u
        && ymd::math::exp<16>(ymd::math::fixed<16, int32_t>::from_bits(544160011)).to_bits() == 4294967295u
        && ymd::math::exp<16>(ymd::math::fixed<16, int32_t>::from_bits(-1032764746)).to_bits() == 0u
        && ymd::math::exp<16>(ymd::math::fixed<16, int32_t>::from_bits(-1202322934)).to_bits() == 0u
        && ymd::math::exp<16>(ymd::math::fixed<16, int32_t>::from_bits(270672260)).to_bits() == 4294967295u
        && ymd::math::exp<16>(ymd::math::fixed<16, int32_t>::from_bits(240043005)).to_bits() == 4294967295u
        && ymd::math::exp<16>(ymd::math::fixed<16, int32_t>::from_bits(-341342292)).to_bits() == 0u
        && ymd::math::exp<16>(ymd::math::fixed<16, int32_t>::from_bits(824757712)).to_bits() == 4294967295u
        ;
}
static_assert(exp_bomb_q16());

// ============ exp<20> bomb（128 点）============
constexpr bool exp_bomb_q20() {
    return true
        && ymd::math::exp<20>(ymd::math::fixed<20, int32_t>::from_bits(894032969)).to_bits() == 4294967295u
        && ymd::math::exp<20>(ymd::math::fixed<20, int32_t>::from_bits(775161082)).to_bits() == 4294967295u
        && ymd::math::exp<20>(ymd::math::fixed<20, int32_t>::from_bits(1568996120)).to_bits() == 4294967295u
        && ymd::math::exp<20>(ymd::math::fixed<20, int32_t>::from_bits(-537222946)).to_bits() == 0u
        && ymd::math::exp<20>(ymd::math::fixed<20, int32_t>::from_bits(-287820598)).to_bits() == 0u
        && ymd::math::exp<20>(ymd::math::fixed<20, int32_t>::from_bits(-557813866)).to_bits() == 0u
        && ymd::math::exp<20>(ymd::math::fixed<20, int32_t>::from_bits(147282098)).to_bits() == 4294967295u
        && ymd::math::exp<20>(ymd::math::fixed<20, int32_t>::from_bits(-1876523090)).to_bits() == 0u
        && ymd::math::exp<20>(ymd::math::fixed<20, int32_t>::from_bits(2005057414)).to_bits() == 4294967295u
        && ymd::math::exp<20>(ymd::math::fixed<20, int32_t>::from_bits(-1276700988)).to_bits() == 0u
        && ymd::math::exp<20>(ymd::math::fixed<20, int32_t>::from_bits(658002185)).to_bits() == 4294967295u
        && ymd::math::exp<20>(ymd::math::fixed<20, int32_t>::from_bits(1214912449)).to_bits() == 4294967295u
        && ymd::math::exp<20>(ymd::math::fixed<20, int32_t>::from_bits(632967096)).to_bits() == 4294967295u
        && ymd::math::exp<20>(ymd::math::fixed<20, int32_t>::from_bits(-1504748920)).to_bits() == 0u
        && ymd::math::exp<20>(ymd::math::fixed<20, int32_t>::from_bits(-1243217718)).to_bits() == 0u
        && ymd::math::exp<20>(ymd::math::fixed<20, int32_t>::from_bits(-214314197)).to_bits() == 0u
        && ymd::math::exp<20>(ymd::math::fixed<20, int32_t>::from_bits(-899895819)).to_bits() == 0u
        && ymd::math::exp<20>(ymd::math::fixed<20, int32_t>::from_bits(-710709873)).to_bits() == 0u
        && ymd::math::exp<20>(ymd::math::fixed<20, int32_t>::from_bits(-1311799183)).to_bits() == 0u
        && ymd::math::exp<20>(ymd::math::fixed<20, int32_t>::from_bits(665798546)).to_bits() == 4294967295u
        && ymd::math::exp<20>(ymd::math::fixed<20, int32_t>::from_bits(661479564)).to_bits() == 4294967295u
        && ymd::math::exp<20>(ymd::math::fixed<20, int32_t>::from_bits(1899348974)).to_bits() == 4294967295u
        && ymd::math::exp<20>(ymd::math::fixed<20, int32_t>::from_bits(717434457)).to_bits() == 4294967295u
        && ymd::math::exp<20>(ymd::math::fixed<20, int32_t>::from_bits(2049883516)).to_bits() == 4294967295u
        && ymd::math::exp<20>(ymd::math::fixed<20, int32_t>::from_bits(1844857140)).to_bits() == 4294967295u
        && ymd::math::exp<20>(ymd::math::fixed<20, int32_t>::from_bits(-172863015)).to_bits() == 0u
        && ymd::math::exp<20>(ymd::math::fixed<20, int32_t>::from_bits(-681576248)).to_bits() == 0u
        && ymd::math::exp<20>(ymd::math::fixed<20, int32_t>::from_bits(86386103)).to_bits() == 4294967295u
        && ymd::math::exp<20>(ymd::math::fixed<20, int32_t>::from_bits(-1377842559)).to_bits() == 0u
        && ymd::math::exp<20>(ymd::math::fixed<20, int32_t>::from_bits(851510490)).to_bits() == 4294967295u
        && ymd::math::exp<20>(ymd::math::fixed<20, int32_t>::from_bits(1636301340)).to_bits() == 4294967295u
        && ymd::math::exp<20>(ymd::math::fixed<20, int32_t>::from_bits(1292549281)).to_bits() == 4294967295u
        && ymd::math::exp<20>(ymd::math::fixed<20, int32_t>::from_bits(238276994)).to_bits() == 4294967295u
        && ymd::math::exp<20>(ymd::math::fixed<20, int32_t>::from_bits(803794430)).to_bits() == 4294967295u
        && ymd::math::exp<20>(ymd::math::fixed<20, int32_t>::from_bits(-2027915833)).to_bits() == 0u
        && ymd::math::exp<20>(ymd::math::fixed<20, int32_t>::from_bits(338199346)).to_bits() == 4294967295u
        && ymd::math::exp<20>(ymd::math::fixed<20, int32_t>::from_bits(487877508)).to_bits() == 4294967295u
        && ymd::math::exp<20>(ymd::math::fixed<20, int32_t>::from_bits(-1765981170)).to_bits() == 0u
        && ymd::math::exp<20>(ymd::math::fixed<20, int32_t>::from_bits(-2095497574)).to_bits() == 0u
        && ymd::math::exp<20>(ymd::math::fixed<20, int32_t>::from_bits(2127212645)).to_bits() == 4294967295u
        && ymd::math::exp<20>(ymd::math::fixed<20, int32_t>::from_bits(-1653320379)).to_bits() == 0u
        && ymd::math::exp<20>(ymd::math::fixed<20, int32_t>::from_bits(1113888756)).to_bits() == 4294967295u
        && ymd::math::exp<20>(ymd::math::fixed<20, int32_t>::from_bits(-583193551)).to_bits() == 0u
        && ymd::math::exp<20>(ymd::math::fixed<20, int32_t>::from_bits(1586044818)).to_bits() == 4294967295u
        && ymd::math::exp<20>(ymd::math::fixed<20, int32_t>::from_bits(1493295563)).to_bits() == 4294967295u
        && ymd::math::exp<20>(ymd::math::fixed<20, int32_t>::from_bits(285176097)).to_bits() == 4294967295u
        && ymd::math::exp<20>(ymd::math::fixed<20, int32_t>::from_bits(778142372)).to_bits() == 4294967295u
        && ymd::math::exp<20>(ymd::math::fixed<20, int32_t>::from_bits(651388999)).to_bits() == 4294967295u
        && ymd::math::exp<20>(ymd::math::fixed<20, int32_t>::from_bits(1997802342)).to_bits() == 4294967295u
        && ymd::math::exp<20>(ymd::math::fixed<20, int32_t>::from_bits(-1900069753)).to_bits() == 0u
        && ymd::math::exp<20>(ymd::math::fixed<20, int32_t>::from_bits(-2111353303)).to_bits() == 0u
        && ymd::math::exp<20>(ymd::math::fixed<20, int32_t>::from_bits(1610025811)).to_bits() == 4294967295u
        && ymd::math::exp<20>(ymd::math::fixed<20, int32_t>::from_bits(-1765673803)).to_bits() == 0u
        && ymd::math::exp<20>(ymd::math::fixed<20, int32_t>::from_bits(-1826385887)).to_bits() == 0u
        && ymd::math::exp<20>(ymd::math::fixed<20, int32_t>::from_bits(-357250358)).to_bits() == 0u
        && ymd::math::exp<20>(ymd::math::fixed<20, int32_t>::from_bits(1766391128)).to_bits() == 4294967295u
        && ymd::math::exp<20>(ymd::math::fixed<20, int32_t>::from_bits(-1941626625)).to_bits() == 0u
        && ymd::math::exp<20>(ymd::math::fixed<20, int32_t>::from_bits(-3873608)).to_bits() == 26077u
        && ymd::math::exp<20>(ymd::math::fixed<20, int32_t>::from_bits(-1504321388)).to_bits() == 0u
        && ymd::math::exp<20>(ymd::math::fixed<20, int32_t>::from_bits(1933841080)).to_bits() == 4294967295u
        && ymd::math::exp<20>(ymd::math::fixed<20, int32_t>::from_bits(-413111002)).to_bits() == 0u
        && ymd::math::exp<20>(ymd::math::fixed<20, int32_t>::from_bits(-1351756311)).to_bits() == 0u
        && ymd::math::exp<20>(ymd::math::fixed<20, int32_t>::from_bits(980294974)).to_bits() == 4294967295u
        && ymd::math::exp<20>(ymd::math::fixed<20, int32_t>::from_bits(1420890000)).to_bits() == 4294967295u
        && ymd::math::exp<20>(ymd::math::fixed<20, int32_t>::from_bits(726372743)).to_bits() == 4294967295u
        && ymd::math::exp<20>(ymd::math::fixed<20, int32_t>::from_bits(-1333189675)).to_bits() == 0u
        && ymd::math::exp<20>(ymd::math::fixed<20, int32_t>::from_bits(1232323992)).to_bits() == 4294967295u
        && ymd::math::exp<20>(ymd::math::fixed<20, int32_t>::from_bits(-363638193)).to_bits() == 0u
        && ymd::math::exp<20>(ymd::math::fixed<20, int32_t>::from_bits(2033511123)).to_bits() == 4294967295u
        && ymd::math::exp<20>(ymd::math::fixed<20, int32_t>::from_bits(1508656374)).to_bits() == 4294967295u
        && ymd::math::exp<20>(ymd::math::fixed<20, int32_t>::from_bits(-1215624557)).to_bits() == 0u
        && ymd::math::exp<20>(ymd::math::fixed<20, int32_t>::from_bits(-839027807)).to_bits() == 0u
        && ymd::math::exp<20>(ymd::math::fixed<20, int32_t>::from_bits(1797872122)).to_bits() == 4294967295u
        && ymd::math::exp<20>(ymd::math::fixed<20, int32_t>::from_bits(72246133)).to_bits() == 4294967295u
        && ymd::math::exp<20>(ymd::math::fixed<20, int32_t>::from_bits(-1705310966)).to_bits() == 0u
        && ymd::math::exp<20>(ymd::math::fixed<20, int32_t>::from_bits(595965701)).to_bits() == 4294967295u
        && ymd::math::exp<20>(ymd::math::fixed<20, int32_t>::from_bits(20635041)).to_bits() == 4294967295u
        && ymd::math::exp<20>(ymd::math::fixed<20, int32_t>::from_bits(1351806668)).to_bits() == 4294967295u
        && ymd::math::exp<20>(ymd::math::fixed<20, int32_t>::from_bits(-2127565152)).to_bits() == 0u
        && ymd::math::exp<20>(ymd::math::fixed<20, int32_t>::from_bits(-1893052320)).to_bits() == 0u
        && ymd::math::exp<20>(ymd::math::fixed<20, int32_t>::from_bits(-941311925)).to_bits() == 0u
        && ymd::math::exp<20>(ymd::math::fixed<20, int32_t>::from_bits(1656723216)).to_bits() == 4294967295u
        && ymd::math::exp<20>(ymd::math::fixed<20, int32_t>::from_bits(1463110671)).to_bits() == 4294967295u
        && ymd::math::exp<20>(ymd::math::fixed<20, int32_t>::from_bits(1816783494)).to_bits() == 4294967295u
        && ymd::math::exp<20>(ymd::math::fixed<20, int32_t>::from_bits(-1423382313)).to_bits() == 0u
        && ymd::math::exp<20>(ymd::math::fixed<20, int32_t>::from_bits(428079028)).to_bits() == 4294967295u
        && ymd::math::exp<20>(ymd::math::fixed<20, int32_t>::from_bits(1803949055)).to_bits() == 4294967295u
        && ymd::math::exp<20>(ymd::math::fixed<20, int32_t>::from_bits(-556516358)).to_bits() == 0u
        && ymd::math::exp<20>(ymd::math::fixed<20, int32_t>::from_bits(-1756568745)).to_bits() == 0u
        && ymd::math::exp<20>(ymd::math::fixed<20, int32_t>::from_bits(1758689882)).to_bits() == 4294967295u
        && ymd::math::exp<20>(ymd::math::fixed<20, int32_t>::from_bits(330119287)).to_bits() == 4294967295u
        && ymd::math::exp<20>(ymd::math::fixed<20, int32_t>::from_bits(196145611)).to_bits() == 4294967295u
        && ymd::math::exp<20>(ymd::math::fixed<20, int32_t>::from_bits(437702614)).to_bits() == 4294967295u
        && ymd::math::exp<20>(ymd::math::fixed<20, int32_t>::from_bits(-980419675)).to_bits() == 0u
        && ymd::math::exp<20>(ymd::math::fixed<20, int32_t>::from_bits(-158372076)).to_bits() == 0u
        && ymd::math::exp<20>(ymd::math::fixed<20, int32_t>::from_bits(788845325)).to_bits() == 4294967295u
        && ymd::math::exp<20>(ymd::math::fixed<20, int32_t>::from_bits(-467684953)).to_bits() == 0u
        && ymd::math::exp<20>(ymd::math::fixed<20, int32_t>::from_bits(-466188219)).to_bits() == 0u
        && ymd::math::exp<20>(ymd::math::fixed<20, int32_t>::from_bits(1108575324)).to_bits() == 4294967295u
        && ymd::math::exp<20>(ymd::math::fixed<20, int32_t>::from_bits(2039694516)).to_bits() == 4294967295u
        && ymd::math::exp<20>(ymd::math::fixed<20, int32_t>::from_bits(506481007)).to_bits() == 4294967295u
        && ymd::math::exp<20>(ymd::math::fixed<20, int32_t>::from_bits(-1861348345)).to_bits() == 0u
        && ymd::math::exp<20>(ymd::math::fixed<20, int32_t>::from_bits(190552220)).to_bits() == 4294967295u
        && ymd::math::exp<20>(ymd::math::fixed<20, int32_t>::from_bits(-2094940091)).to_bits() == 0u
        && ymd::math::exp<20>(ymd::math::fixed<20, int32_t>::from_bits(-1064331373)).to_bits() == 0u
        && ymd::math::exp<20>(ymd::math::fixed<20, int32_t>::from_bits(-1889498674)).to_bits() == 0u
        && ymd::math::exp<20>(ymd::math::fixed<20, int32_t>::from_bits(-2079491594)).to_bits() == 0u
        && ymd::math::exp<20>(ymd::math::fixed<20, int32_t>::from_bits(-1689876139)).to_bits() == 0u
        && ymd::math::exp<20>(ymd::math::fixed<20, int32_t>::from_bits(350643383)).to_bits() == 4294967295u
        && ymd::math::exp<20>(ymd::math::fixed<20, int32_t>::from_bits(-1949593257)).to_bits() == 0u
        && ymd::math::exp<20>(ymd::math::fixed<20, int32_t>::from_bits(2113277863)).to_bits() == 4294967295u
        && ymd::math::exp<20>(ymd::math::fixed<20, int32_t>::from_bits(1525786757)).to_bits() == 4294967295u
        && ymd::math::exp<20>(ymd::math::fixed<20, int32_t>::from_bits(562981604)).to_bits() == 4294967295u
        && ymd::math::exp<20>(ymd::math::fixed<20, int32_t>::from_bits(-287289764)).to_bits() == 0u
        && ymd::math::exp<20>(ymd::math::fixed<20, int32_t>::from_bits(318451333)).to_bits() == 4294967295u
        && ymd::math::exp<20>(ymd::math::fixed<20, int32_t>::from_bits(-304814165)).to_bits() == 0u
        && ymd::math::exp<20>(ymd::math::fixed<20, int32_t>::from_bits(1395974602)).to_bits() == 4294967295u
        && ymd::math::exp<20>(ymd::math::fixed<20, int32_t>::from_bits(1459453301)).to_bits() == 4294967295u
        && ymd::math::exp<20>(ymd::math::fixed<20, int32_t>::from_bits(-1673609616)).to_bits() == 0u
        && ymd::math::exp<20>(ymd::math::fixed<20, int32_t>::from_bits(2110310002)).to_bits() == 4294967295u
        && ymd::math::exp<20>(ymd::math::fixed<20, int32_t>::from_bits(-697010008)).to_bits() == 0u
        && ymd::math::exp<20>(ymd::math::fixed<20, int32_t>::from_bits(108558979)).to_bits() == 4294967295u
        && ymd::math::exp<20>(ymd::math::fixed<20, int32_t>::from_bits(336061328)).to_bits() == 4294967295u
        && ymd::math::exp<20>(ymd::math::fixed<20, int32_t>::from_bits(-1524509429)).to_bits() == 0u
        && ymd::math::exp<20>(ymd::math::fixed<20, int32_t>::from_bits(621514464)).to_bits() == 4294967295u
        && ymd::math::exp<20>(ymd::math::fixed<20, int32_t>::from_bits(1735508625)).to_bits() == 4294967295u
        && ymd::math::exp<20>(ymd::math::fixed<20, int32_t>::from_bits(2147124766)).to_bits() == 4294967295u
        && ymd::math::exp<20>(ymd::math::fixed<20, int32_t>::from_bits(784255967)).to_bits() == 4294967295u
        ;
}
static_assert(exp_bomb_q20());

// ============ exp<24> bomb（128 点）============
constexpr bool exp_bomb_q24() {
    return true
        && ymd::math::exp<24>(ymd::math::fixed<24, int32_t>::from_bits(-1499059570)).to_bits() == 0u
        && ymd::math::exp<24>(ymd::math::fixed<24, int32_t>::from_bits(-1923777724)).to_bits() == 0u
        && ymd::math::exp<24>(ymd::math::fixed<24, int32_t>::from_bits(-2101362357)).to_bits() == 0u
        && ymd::math::exp<24>(ymd::math::fixed<24, int32_t>::from_bits(-1529218191)).to_bits() == 0u
        && ymd::math::exp<24>(ymd::math::fixed<24, int32_t>::from_bits(1483701852)).to_bits() == 4294967295u
        && ymd::math::exp<24>(ymd::math::fixed<24, int32_t>::from_bits(1346784778)).to_bits() == 4294967295u
        && ymd::math::exp<24>(ymd::math::fixed<24, int32_t>::from_bits(38614144)).to_bits() == 167604010u
        && ymd::math::exp<24>(ymd::math::fixed<24, int32_t>::from_bits(-30642917)).to_bits() == 2700837u
        && ymd::math::exp<24>(ymd::math::fixed<24, int32_t>::from_bits(-1435367372)).to_bits() == 0u
        && ymd::math::exp<24>(ymd::math::fixed<24, int32_t>::from_bits(-1772710376)).to_bits() == 0u
        && ymd::math::exp<24>(ymd::math::fixed<24, int32_t>::from_bits(1451343674)).to_bits() == 4294967295u
        && ymd::math::exp<24>(ymd::math::fixed<24, int32_t>::from_bits(-977867564)).to_bits() == 0u
        && ymd::math::exp<24>(ymd::math::fixed<24, int32_t>::from_bits(1270590617)).to_bits() == 4294967295u
        && ymd::math::exp<24>(ymd::math::fixed<24, int32_t>::from_bits(-149379731)).to_bits() == 2280u
        && ymd::math::exp<24>(ymd::math::fixed<24, int32_t>::from_bits(958058198)).to_bits() == 4294967295u
        && ymd::math::exp<24>(ymd::math::fixed<24, int32_t>::from_bits(-684289962)).to_bits() == 0u
        && ymd::math::exp<24>(ymd::math::fixed<24, int32_t>::from_bits(502292598)).to_bits() == 4294967295u
        && ymd::math::exp<24>(ymd::math::fixed<24, int32_t>::from_bits(556369212)).to_bits() == 4294967295u
        && ymd::math::exp<24>(ymd::math::fixed<24, int32_t>::from_bits(1056743764)).to_bits() == 4294967295u
        && ymd::math::exp<24>(ymd::math::fixed<24, int32_t>::from_bits(-835365619)).to_bits() == 0u
        && ymd::math::exp<24>(ymd::math::fixed<24, int32_t>::from_bits(-571663802)).to_bits() == 0u
        && ymd::math::exp<24>(ymd::math::fixed<24, int32_t>::from_bits(-1307726256)).to_bits() == 0u
        && ymd::math::exp<24>(ymd::math::fixed<24, int32_t>::from_bits(1695924826)).to_bits() == 4294967295u
        && ymd::math::exp<24>(ymd::math::fixed<24, int32_t>::from_bits(-1169414030)).to_bits() == 0u
        && ymd::math::exp<24>(ymd::math::fixed<24, int32_t>::from_bits(-1137539533)).to_bits() == 0u
        && ymd::math::exp<24>(ymd::math::fixed<24, int32_t>::from_bits(1301717135)).to_bits() == 4294967295u
        && ymd::math::exp<24>(ymd::math::fixed<24, int32_t>::from_bits(-901151348)).to_bits() == 0u
        && ymd::math::exp<24>(ymd::math::fixed<24, int32_t>::from_bits(2099577181)).to_bits() == 4294967295u
        && ymd::math::exp<24>(ymd::math::fixed<24, int32_t>::from_bits(-1142326943)).to_bits() == 0u
        && ymd::math::exp<24>(ymd::math::fixed<24, int32_t>::from_bits(-212431310)).to_bits() == 54u
        && ymd::math::exp<24>(ymd::math::fixed<24, int32_t>::from_bits(-1819365392)).to_bits() == 0u
        && ymd::math::exp<24>(ymd::math::fixed<24, int32_t>::from_bits(-1275670582)).to_bits() == 0u
        && ymd::math::exp<24>(ymd::math::fixed<24, int32_t>::from_bits(480805091)).to_bits() == 4294967295u
        && ymd::math::exp<24>(ymd::math::fixed<24, int32_t>::from_bits(-986419208)).to_bits() == 0u
        && ymd::math::exp<24>(ymd::math::fixed<24, int32_t>::from_bits(1065675586)).to_bits() == 4294967295u
        && ymd::math::exp<24>(ymd::math::fixed<24, int32_t>::from_bits(1622037841)).to_bits() == 4294967295u
        && ymd::math::exp<24>(ymd::math::fixed<24, int32_t>::from_bits(-1496321800)).to_bits() == 0u
        && ymd::math::exp<24>(ymd::math::fixed<24, int32_t>::from_bits(-1440764962)).to_bits() == 0u
        && ymd::math::exp<24>(ymd::math::fixed<24, int32_t>::from_bits(1368101948)).to_bits() == 4294967295u
        && ymd::math::exp<24>(ymd::math::fixed<24, int32_t>::from_bits(-913961450)).to_bits() == 0u
        && ymd::math::exp<24>(ymd::math::fixed<24, int32_t>::from_bits(-1447806825)).to_bits() == 0u
        && ymd::math::exp<24>(ymd::math::fixed<24, int32_t>::from_bits(-2146990531)).to_bits() == 0u
        && ymd::math::exp<24>(ymd::math::fixed<24, int32_t>::from_bits(-1985083075)).to_bits() == 0u
        && ymd::math::exp<24>(ymd::math::fixed<24, int32_t>::from_bits(-691304368)).to_bits() == 0u
        && ymd::math::exp<24>(ymd::math::fixed<24, int32_t>::from_bits(1738476898)).to_bits() == 4294967295u
        && ymd::math::exp<24>(ymd::math::fixed<24, int32_t>::from_bits(953409712)).to_bits() == 4294967295u
        && ymd::math::exp<24>(ymd::math::fixed<24, int32_t>::from_bits(2037844491)).to_bits() == 4294967295u
        && ymd::math::exp<24>(ymd::math::fixed<24, int32_t>::from_bits(177664837)).to_bits() == 4294967295u
        && ymd::math::exp<24>(ymd::math::fixed<24, int32_t>::from_bits(-455236144)).to_bits() == 0u
        && ymd::math::exp<24>(ymd::math::fixed<24, int32_t>::from_bits(-802486087)).to_bits() == 0u
        && ymd::math::exp<24>(ymd::math::fixed<24, int32_t>::from_bits(-1375808502)).to_bits() == 0u
        && ymd::math::exp<24>(ymd::math::fixed<24, int32_t>::from_bits(-1594519391)).to_bits() == 0u
        && ymd::math::exp<24>(ymd::math::fixed<24, int32_t>::from_bits(-936079824)).to_bits() == 0u
        && ymd::math::exp<24>(ymd::math::fixed<24, int32_t>::from_bits(-1544390388)).to_bits() == 0u
        && ymd::math::exp<24>(ymd::math::fixed<24, int32_t>::from_bits(2045812329)).to_bits() == 4294967295u
        && ymd::math::exp<24>(ymd::math::fixed<24, int32_t>::from_bits(-797841445)).to_bits() == 0u
        && ymd::math::exp<24>(ymd::math::fixed<24, int32_t>::from_bits(-239774578)).to_bits() == 11u
        && ymd::math::exp<24>(ymd::math::fixed<24, int32_t>::from_bits(1143272470)).to_bits() == 4294967295u
        && ymd::math::exp<24>(ymd::math::fixed<24, int32_t>::from_bits(-665436405)).to_bits() == 0u
        && ymd::math::exp<24>(ymd::math::fixed<24, int32_t>::from_bits(-1785440363)).to_bits() == 0u
        && ymd::math::exp<24>(ymd::math::fixed<24, int32_t>::from_bits(599036207)).to_bits() == 4294967295u
        && ymd::math::exp<24>(ymd::math::fixed<24, int32_t>::from_bits(1432614479)).to_bits() == 4294967295u
        && ymd::math::exp<24>(ymd::math::fixed<24, int32_t>::from_bits(-207955790)).to_bits() == 70u
        && ymd::math::exp<24>(ymd::math::fixed<24, int32_t>::from_bits(-1248067907)).to_bits() == 0u
        && ymd::math::exp<24>(ymd::math::fixed<24, int32_t>::from_bits(561601144)).to_bits() == 4294967295u
        && ymd::math::exp<24>(ymd::math::fixed<24, int32_t>::from_bits(1244823124)).to_bits() == 4294967295u
        && ymd::math::exp<24>(ymd::math::fixed<24, int32_t>::from_bits(-425589327)).to_bits() == 0u
        && ymd::math::exp<24>(ymd::math::fixed<24, int32_t>::from_bits(1571141845)).to_bits() == 4294967295u
        && ymd::math::exp<24>(ymd::math::fixed<24, int32_t>::from_bits(-688737499)).to_bits() == 0u
        && ymd::math::exp<24>(ymd::math::fixed<24, int32_t>::from_bits(-1978555251)).to_bits() == 0u
        && ymd::math::exp<24>(ymd::math::fixed<24, int32_t>::from_bits(1549972927)).to_bits() == 4294967295u
        && ymd::math::exp<24>(ymd::math::fixed<24, int32_t>::from_bits(-2025921193)).to_bits() == 0u
        && ymd::math::exp<24>(ymd::math::fixed<24, int32_t>::from_bits(-1408825734)).to_bits() == 0u
        && ymd::math::exp<24>(ymd::math::fixed<24, int32_t>::from_bits(-236641476)).to_bits() == 13u
        && ymd::math::exp<24>(ymd::math::fixed<24, int32_t>::from_bits(1196488178)).to_bits() == 4294967295u
        && ymd::math::exp<24>(ymd::math::fixed<24, int32_t>::from_bits(-1250831964)).to_bits() == 0u
        && ymd::math::exp<24>(ymd::math::fixed<24, int32_t>::from_bits(-1346296821)).to_bits() == 0u
        && ymd::math::exp<24>(ymd::math::fixed<24, int32_t>::from_bits(-980299768)).to_bits() == 0u
        && ymd::math::exp<24>(ymd::math::fixed<24, int32_t>::from_bits(-1436293423)).to_bits() == 0u
        && ymd::math::exp<24>(ymd::math::fixed<24, int32_t>::from_bits(-560082874)).to_bits() == 0u
        && ymd::math::exp<24>(ymd::math::fixed<24, int32_t>::from_bits(-1630344456)).to_bits() == 0u
        && ymd::math::exp<24>(ymd::math::fixed<24, int32_t>::from_bits(-20060455)).to_bits() == 5074995u
        && ymd::math::exp<24>(ymd::math::fixed<24, int32_t>::from_bits(-1974317908)).to_bits() == 0u
        && ymd::math::exp<24>(ymd::math::fixed<24, int32_t>::from_bits(-851637979)).to_bits() == 0u
        && ymd::math::exp<24>(ymd::math::fixed<24, int32_t>::from_bits(-2058613019)).to_bits() == 0u
        && ymd::math::exp<24>(ymd::math::fixed<24, int32_t>::from_bits(-2026161343)).to_bits() == 0u
        && ymd::math::exp<24>(ymd::math::fixed<24, int32_t>::from_bits(-1713247561)).to_bits() == 0u
        && ymd::math::exp<24>(ymd::math::fixed<24, int32_t>::from_bits(-2087781995)).to_bits() == 0u
        && ymd::math::exp<24>(ymd::math::fixed<24, int32_t>::from_bits(524158838)).to_bits() == 4294967295u
        && ymd::math::exp<24>(ymd::math::fixed<24, int32_t>::from_bits(1502374238)).to_bits() == 4294967295u
        && ymd::math::exp<24>(ymd::math::fixed<24, int32_t>::from_bits(-110247231)).to_bits() == 23489u
        && ymd::math::exp<24>(ymd::math::fixed<24, int32_t>::from_bits(-898210840)).to_bits() == 0u
        && ymd::math::exp<24>(ymd::math::fixed<24, int32_t>::from_bits(-847790434)).to_bits() == 0u
        && ymd::math::exp<24>(ymd::math::fixed<24, int32_t>::from_bits(1049449070)).to_bits() == 4294967295u
        && ymd::math::exp<24>(ymd::math::fixed<24, int32_t>::from_bits(122969296)).to_bits() == 4294967295u
        && ymd::math::exp<24>(ymd::math::fixed<24, int32_t>::from_bits(146568105)).to_bits() == 4294967295u
        && ymd::math::exp<24>(ymd::math::fixed<24, int32_t>::from_bits(329086028)).to_bits() == 4294967295u
        && ymd::math::exp<24>(ymd::math::fixed<24, int32_t>::from_bits(-675039223)).to_bits() == 0u
        && ymd::math::exp<24>(ymd::math::fixed<24, int32_t>::from_bits(1371136289)).to_bits() == 4294967295u
        && ymd::math::exp<24>(ymd::math::fixed<24, int32_t>::from_bits(1029408586)).to_bits() == 4294967295u
        && ymd::math::exp<24>(ymd::math::fixed<24, int32_t>::from_bits(772197716)).to_bits() == 4294967295u
        && ymd::math::exp<24>(ymd::math::fixed<24, int32_t>::from_bits(-826264043)).to_bits() == 0u
        && ymd::math::exp<24>(ymd::math::fixed<24, int32_t>::from_bits(805168823)).to_bits() == 4294967295u
        && ymd::math::exp<24>(ymd::math::fixed<24, int32_t>::from_bits(1885410429)).to_bits() == 4294967295u
        && ymd::math::exp<24>(ymd::math::fixed<24, int32_t>::from_bits(-684143376)).to_bits() == 0u
        && ymd::math::exp<24>(ymd::math::fixed<24, int32_t>::from_bits(-1172536817)).to_bits() == 0u
        && ymd::math::exp<24>(ymd::math::fixed<24, int32_t>::from_bits(1476180736)).to_bits() == 4294967295u
        && ymd::math::exp<24>(ymd::math::fixed<24, int32_t>::from_bits(224355401)).to_bits() == 4294967295u
        && ymd::math::exp<24>(ymd::math::fixed<24, int32_t>::from_bits(-1256487879)).to_bits() == 0u
        && ymd::math::exp<24>(ymd::math::fixed<24, int32_t>::from_bits(-1307041129)).to_bits() == 0u
        && ymd::math::exp<24>(ymd::math::fixed<24, int32_t>::from_bits(1125054805)).to_bits() == 4294967295u
        && ymd::math::exp<24>(ymd::math::fixed<24, int32_t>::from_bits(-858909804)).to_bits() == 0u
        && ymd::math::exp<24>(ymd::math::fixed<24, int32_t>::from_bits(1974931660)).to_bits() == 4294967295u
        && ymd::math::exp<24>(ymd::math::fixed<24, int32_t>::from_bits(722835739)).to_bits() == 4294967295u
        && ymd::math::exp<24>(ymd::math::fixed<24, int32_t>::from_bits(1482842566)).to_bits() == 4294967295u
        && ymd::math::exp<24>(ymd::math::fixed<24, int32_t>::from_bits(-1361032838)).to_bits() == 0u
        && ymd::math::exp<24>(ymd::math::fixed<24, int32_t>::from_bits(1873850163)).to_bits() == 4294967295u
        && ymd::math::exp<24>(ymd::math::fixed<24, int32_t>::from_bits(349802322)).to_bits() == 4294967295u
        && ymd::math::exp<24>(ymd::math::fixed<24, int32_t>::from_bits(-1931713903)).to_bits() == 0u
        && ymd::math::exp<24>(ymd::math::fixed<24, int32_t>::from_bits(-561575677)).to_bits() == 0u
        && ymd::math::exp<24>(ymd::math::fixed<24, int32_t>::from_bits(1669945775)).to_bits() == 4294967295u
        && ymd::math::exp<24>(ymd::math::fixed<24, int32_t>::from_bits(-11001315)).to_bits() == 8708437u
        && ymd::math::exp<24>(ymd::math::fixed<24, int32_t>::from_bits(-564418427)).to_bits() == 0u
        && ymd::math::exp<24>(ymd::math::fixed<24, int32_t>::from_bits(1525305708)).to_bits() == 4294967295u
        && ymd::math::exp<24>(ymd::math::fixed<24, int32_t>::from_bits(-554182926)).to_bits() == 0u
        && ymd::math::exp<24>(ymd::math::fixed<24, int32_t>::from_bits(1634864179)).to_bits() == 4294967295u
        && ymd::math::exp<24>(ymd::math::fixed<24, int32_t>::from_bits(-1618792029)).to_bits() == 0u
        && ymd::math::exp<24>(ymd::math::fixed<24, int32_t>::from_bits(-631146993)).to_bits() == 0u
        ;
}
static_assert(exp_bomb_q24());

// ============ exp<30> bomb（128 点）============
constexpr bool exp_bomb_q30() {
    return true
        && ymd::math::exp<30>(ymd::math::fixed<30, int32_t>::from_bits(1895413586)).to_bits() == 4294967295u
        && ymd::math::exp<30>(ymd::math::fixed<30, int32_t>::from_bits(-1676933126)).to_bits() == 225233847u
        && ymd::math::exp<30>(ymd::math::fixed<30, int32_t>::from_bits(-1805226512)).to_bits() == 199867902u
        && ymd::math::exp<30>(ymd::math::fixed<30, int32_t>::from_bits(-1732688075)).to_bits() == 213836850u
        && ymd::math::exp<30>(ymd::math::fixed<30, int32_t>::from_bits(1819505447)).to_bits() == 4294967295u
        && ymd::math::exp<30>(ymd::math::fixed<30, int32_t>::from_bits(1369340682)).to_bits() == 4294967295u
        && ymd::math::exp<30>(ymd::math::fixed<30, int32_t>::from_bits(489295625)).to_bits() == 1693574936u
        && ymd::math::exp<30>(ymd::math::fixed<30, int32_t>::from_bits(1157329888)).to_bits() == 4294967295u
        && ymd::math::exp<30>(ymd::math::fixed<30, int32_t>::from_bits(1695073981)).to_bits() == 4294967295u
        && ymd::math::exp<30>(ymd::math::fixed<30, int32_t>::from_bits(976070663)).to_bits() == 4294967295u
        && ymd::math::exp<30>(ymd::math::fixed<30, int32_t>::from_bits(1201243146)).to_bits() == 4294967295u
        && ymd::math::exp<30>(ymd::math::fixed<30, int32_t>::from_bits(563468787)).to_bits() == 1814701119u
        && ymd::math::exp<30>(ymd::math::fixed<30, int32_t>::from_bits(-333828866)).to_bits() == 786822356u
        && ymd::math::exp<30>(ymd::math::fixed<30, int32_t>::from_bits(799073414)).to_bits() == 4294967295u
        && ymd::math::exp<30>(ymd::math::fixed<30, int32_t>::from_bits(-781193514)).to_bits() == 518718686u
        && ymd::math::exp<30>(ymd::math::fixed<30, int32_t>::from_bits(-439878048)).to_bits() == 712825395u
        && ymd::math::exp<30>(ymd::math::fixed<30, int32_t>::from_bits(1236814553)).to_bits() == 4294967295u
        && ymd::math::exp<30>(ymd::math::fixed<30, int32_t>::from_bits(28181831)).to_bits() == 1102296748u
        && ymd::math::exp<30>(ymd::math::fixed<30, int32_t>::from_bits(695928776)).to_bits() == 2052962269u
        && ymd::math::exp<30>(ymd::math::fixed<30, int32_t>::from_bits(-2116083020)).to_bits() == 149627516u
        && ymd::math::exp<30>(ymd::math::fixed<30, int32_t>::from_bits(1740108420)).to_bits() == 4294967295u
        && ymd::math::exp<30>(ymd::math::fixed<30, int32_t>::from_bits(-998655287)).to_bits() == 423619077u
        && ymd::math::exp<30>(ymd::math::fixed<30, int32_t>::from_bits(2054510430)).to_bits() == 4294967295u
        && ymd::math::exp<30>(ymd::math::fixed<30, int32_t>::from_bits(134636057)).to_bits() == 1217183009u
        && ymd::math::exp<30>(ymd::math::fixed<30, int32_t>::from_bits(-1342571376)).to_bits() == 307519294u
        && ymd::math::exp<30>(ymd::math::fixed<30, int32_t>::from_bits(-425224383)).to_bits() == 722620214u
        && ymd::math::exp<30>(ymd::math::fixed<30, int32_t>::from_bits(-771500955)).to_bits() == 523422305u
        && ymd::math::exp<30>(ymd::math::fixed<30, int32_t>::from_bits(1141184247)).to_bits() == 4294967295u
        && ymd::math::exp<30>(ymd::math::fixed<30, int32_t>::from_bits(-426005149)).to_bits() == 722094955u
        && ymd::math::exp<30>(ymd::math::fixed<30, int32_t>::from_bits(-1226517572)).to_bits() == 342619793u
        && ymd::math::exp<30>(ymd::math::fixed<30, int32_t>::from_bits(2113612904)).to_bits() == 4294967295u
        && ymd::math::exp<30>(ymd::math::fixed<30, int32_t>::from_bits(-508134091)).to_bits() == 668922434u
        && ymd::math::exp<30>(ymd::math::fixed<30, int32_t>::from_bits(-598533086)).to_bits() == 614910965u
        && ymd::math::exp<30>(ymd::math::fixed<30, int32_t>::from_bits(-1255644379)).to_bits() == 333450658u
        && ymd::math::exp<30>(ymd::math::fixed<30, int32_t>::from_bits(599495271)).to_bits() == 1876621451u
        && ymd::math::exp<30>(ymd::math::fixed<30, int32_t>::from_bits(-2007319605)).to_bits() == 165578069u
        && ymd::math::exp<30>(ymd::math::fixed<30, int32_t>::from_bits(-2109736803)).to_bits() == 150514489u
        && ymd::math::exp<30>(ymd::math::fixed<30, int32_t>::from_bits(1656101676)).to_bits() == 4294967295u
        && ymd::math::exp<30>(ymd::math::fixed<30, int32_t>::from_bits(-1972099278)).to_bits() == 171099333u
        && ymd::math::exp<30>(ymd::math::fixed<30, int32_t>::from_bits(-1479675851)).to_bits() == 270656188u
        && ymd::math::exp<30>(ymd::math::fixed<30, int32_t>::from_bits(1820339394)).to_bits() == 4294967295u
        && ymd::math::exp<30>(ymd::math::fixed<30, int32_t>::from_bits(-1545365700)).to_bits() == 254594198u
        && ymd::math::exp<30>(ymd::math::fixed<30, int32_t>::from_bits(1776258088)).to_bits() == 4294967295u
        && ymd::math::exp<30>(ymd::math::fixed<30, int32_t>::from_bits(-776159992)).to_bits() == 521156061u
        && ymd::math::exp<30>(ymd::math::fixed<30, int32_t>::from_bits(1278982675)).to_bits() == 4294967295u
        && ymd::math::exp<30>(ymd::math::fixed<30, int32_t>::from_bits(1042288319)).to_bits() == 4294967295u
        && ymd::math::exp<30>(ymd::math::fixed<30, int32_t>::from_bits(1491152550)).to_bits() == 4294967295u
        && ymd::math::exp<30>(ymd::math::fixed<30, int32_t>::from_bits(-893821480)).to_bits() == 467065142u
        && ymd::math::exp<30>(ymd::math::fixed<30, int32_t>::from_bits(-359934219)).to_bits() == 767923405u
        && ymd::math::exp<30>(ymd::math::fixed<30, int32_t>::from_bits(-471120289)).to_bits() == 692383435u
        && ymd::math::exp<30>(ymd::math::fixed<30, int32_t>::from_bits(-1575041452)).to_bits() == 247654146u
        && ymd::math::exp<30>(ymd::math::fixed<30, int32_t>::from_bits(776855966)).to_bits() == 4294967295u
        && ymd::math::exp<30>(ymd::math::fixed<30, int32_t>::from_bits(605854550)).to_bits() == 1887768794u
        && ymd::math::exp<30>(ymd::math::fixed<30, int32_t>::from_bits(-2085239418)).to_bits() == 153987945u
        && ymd::math::exp<30>(ymd::math::fixed<30, int32_t>::from_bits(-967857544)).to_bits() == 435945520u
        && ymd::math::exp<30>(ymd::math::fixed<30, int32_t>::from_bits(442447314)).to_bits() == 1621271555u
        && ymd::math::exp<30>(ymd::math::fixed<30, int32_t>::from_bits(1764592112)).to_bits() == 4294967295u
        && ymd::math::exp<30>(ymd::math::fixed<30, int32_t>::from_bits(-1978199352)).to_bits() == 170130051u
        && ymd::math::exp<30>(ymd::math::fixed<30, int32_t>::from_bits(-1183888003)).to_bits() == 356496077u
        && ymd::math::exp<30>(ymd::math::fixed<30, int32_t>::from_bits(1463423419)).to_bits() == 4294967295u
        && ymd::math::exp<30>(ymd::math::fixed<30, int32_t>::from_bits(1284501839)).to_bits() == 4294967295u
        && ymd::math::exp<30>(ymd::math::fixed<30, int32_t>::from_bits(-1241418601)).to_bits() == 337897870u
        && ymd::math::exp<30>(ymd::math::fixed<30, int32_t>::from_bits(787183254)).to_bits() == 4294967295u
        && ymd::math::exp<30>(ymd::math::fixed<30, int32_t>::from_bits(-1241497196)).to_bits() == 337873138u
        && ymd::math::exp<30>(ymd::math::fixed<30, int32_t>::from_bits(-847710770)).to_bits() == 487559670u
        && ymd::math::exp<30>(ymd::math::fixed<30, int32_t>::from_bits(-944397885)).to_bits() == 445575093u
        && ymd::math::exp<30>(ymd::math::fixed<30, int32_t>::from_bits(-968583607)).to_bits() == 435650833u
        && ymd::math::exp<30>(ymd::math::fixed<30, int32_t>::from_bits(-681866063)).to_bits() == 568992699u
        && ymd::math::exp<30>(ymd::math::fixed<30, int32_t>::from_bits(1790001491)).to_bits() == 4294967295u
        && ymd::math::exp<30>(ymd::math::fixed<30, int32_t>::from_bits(1579953835)).to_bits() == 4294967295u
        && ymd::math::exp<30>(ymd::math::fixed<30, int32_t>::from_bits(1531649014)).to_bits() == 4294967295u
        && ymd::math::exp<30>(ymd::math::fixed<30, int32_t>::from_bits(101505)).to_bits() == 1073843335u
        && ymd::math::exp<30>(ymd::math::fixed<30, int32_t>::from_bits(1950877047)).to_bits() == 4294967295u
        && ymd::math::exp<30>(ymd::math::fixed<30, int32_t>::from_bits(-379592283)).to_bits() == 753992180u
        && ymd::math::exp<30>(ymd::math::fixed<30, int32_t>::from_bits(1299423465)).to_bits() == 4294967295u
        && ymd::math::exp<30>(ymd::math::fixed<30, int32_t>::from_bits(249646432)).to_bits() == 1354796066u
        && ymd::math::exp<30>(ymd::math::fixed<30, int32_t>::from_bits(-1081783843)).to_bits() == 392060100u
        && ymd::math::exp<30>(ymd::math::fixed<30, int32_t>::from_bits(-1822371038)).to_bits() == 196701937u
        && ymd::math::exp<30>(ymd::math::fixed<30, int32_t>::from_bits(125424317)).to_bits() == 1206785338u
        && ymd::math::exp<30>(ymd::math::fixed<30, int32_t>::from_bits(1348207351)).to_bits() == 4294967295u
        && ymd::math::exp<30>(ymd::math::fixed<30, int32_t>::from_bits(-913355347)).to_bits() == 458644962u
        && ymd::math::exp<30>(ymd::math::fixed<30, int32_t>::from_bits(-455058455)).to_bits() == 702818478u
        && ymd::math::exp<30>(ymd::math::fixed<30, int32_t>::from_bits(1999123788)).to_bits() == 4294967295u
        && ymd::math::exp<30>(ymd::math::fixed<30, int32_t>::from_bits(1555064131)).to_bits() == 4294967295u
        && ymd::math::exp<30>(ymd::math::fixed<30, int32_t>::from_bits(403369856)).to_bits() == 1563328236u
        && ymd::math::exp<30>(ymd::math::fixed<30, int32_t>::from_bits(37551891)).to_bits() == 1111958088u
        && ymd::math::exp<30>(ymd::math::fixed<30, int32_t>::from_bits(-536234278)).to_bits() == 651643590u
        && ymd::math::exp<30>(ymd::math::fixed<30, int32_t>::from_bits(-727372530)).to_bits() == 545381965u
        && ymd::math::exp<30>(ymd::math::fixed<30, int32_t>::from_bits(629213954)).to_bits() == 1929287453u
        && ymd::math::exp<30>(ymd::math::fixed<30, int32_t>::from_bits(-1942668033)).to_bits() == 175854029u
        && ymd::math::exp<30>(ymd::math::fixed<30, int32_t>::from_bits(794368814)).to_bits() == 4294967295u
        && ymd::math::exp<30>(ymd::math::fixed<30, int32_t>::from_bits(-1195024637)).to_bits() == 352817680u
        && ymd::math::exp<30>(ymd::math::fixed<30, int32_t>::from_bits(38581186)).to_bits() == 1113024528u
        && ymd::math::exp<30>(ymd::math::fixed<30, int32_t>::from_bits(2086651571)).to_bits() == 4294967295u
        && ymd::math::exp<30>(ymd::math::fixed<30, int32_t>::from_bits(-1390703229)).to_bits() == 294038746u
        && ymd::math::exp<30>(ymd::math::fixed<30, int32_t>::from_bits(1917562190)).to_bits() == 4294967295u
        && ymd::math::exp<30>(ymd::math::fixed<30, int32_t>::from_bits(-61468806)).to_bits() == 1013999380u
        && ymd::math::exp<30>(ymd::math::fixed<30, int32_t>::from_bits(176704776)).to_bits() == 1265818220u
        && ymd::math::exp<30>(ymd::math::fixed<30, int32_t>::from_bits(-2071361778)).to_bits() == 155991088u
        && ymd::math::exp<30>(ymd::math::fixed<30, int32_t>::from_bits(-125622724)).to_bits() == 955189338u
        && ymd::math::exp<30>(ymd::math::fixed<30, int32_t>::from_bits(547394263)).to_bits() == 1787736357u
        && ymd::math::exp<30>(ymd::math::fixed<30, int32_t>::from_bits(1888346263)).to_bits() == 4294967295u
        && ymd::math::exp<30>(ymd::math::fixed<30, int32_t>::from_bits(-1838930260)).to_bits() == 193691676u
        && ymd::math::exp<30>(ymd::math::fixed<30, int32_t>::from_bits(-348123084)).to_bits() == 776417175u
        && ymd::math::exp<30>(ymd::math::fixed<30, int32_t>::from_bits(1191774116)).to_bits() == 4294967295u
        && ymd::math::exp<30>(ymd::math::fixed<30, int32_t>::from_bits(-34219520)).to_bits() == 1040061836u
        && ymd::math::exp<30>(ymd::math::fixed<30, int32_t>::from_bits(1174736127)).to_bits() == 4294967295u
        && ymd::math::exp<30>(ymd::math::fixed<30, int32_t>::from_bits(988558794)).to_bits() == 4294967295u
        && ymd::math::exp<30>(ymd::math::fixed<30, int32_t>::from_bits(-277739598)).to_bits() == 829016204u
        && ymd::math::exp<30>(ymd::math::fixed<30, int32_t>::from_bits(-1277207740)).to_bits() == 326820947u
        && ymd::math::exp<30>(ymd::math::fixed<30, int32_t>::from_bits(300259304)).to_bits() == 1420185999u
        && ymd::math::exp<30>(ymd::math::fixed<30, int32_t>::from_bits(1180158356)).to_bits() == 4294967295u
        && ymd::math::exp<30>(ymd::math::fixed<30, int32_t>::from_bits(-1205653920)).to_bits() == 349342266u
        && ymd::math::exp<30>(ymd::math::fixed<30, int32_t>::from_bits(354575664)).to_bits() == 1493875725u
        && ymd::math::exp<30>(ymd::math::fixed<30, int32_t>::from_bits(-588669301)).to_bits() == 620585788u
        && ymd::math::exp<30>(ymd::math::fixed<30, int32_t>::from_bits(-1176916328)).to_bits() == 358818293u
        && ymd::math::exp<30>(ymd::math::fixed<30, int32_t>::from_bits(-1007732654)).to_bits() == 420052915u
        && ymd::math::exp<30>(ymd::math::fixed<30, int32_t>::from_bits(-2027183898)).to_bits() == 162543025u
        && ymd::math::exp<30>(ymd::math::fixed<30, int32_t>::from_bits(-787695374)).to_bits() == 515587164u
        && ymd::math::exp<30>(ymd::math::fixed<30, int32_t>::from_bits(1937206710)).to_bits() == 4294967295u
        && ymd::math::exp<30>(ymd::math::fixed<30, int32_t>::from_bits(-1703524772)).to_bits() == 219724345u
        && ymd::math::exp<30>(ymd::math::fixed<30, int32_t>::from_bits(-1387656012)).to_bits() == 294874396u
        && ymd::math::exp<30>(ymd::math::fixed<30, int32_t>::from_bits(1110102974)).to_bits() == 4294967295u
        && ymd::math::exp<30>(ymd::math::fixed<30, int32_t>::from_bits(932341077)).to_bits() == 4294967295u
        && ymd::math::exp<30>(ymd::math::fixed<30, int32_t>::from_bits(890780733)).to_bits() == 4294967295u
        && ymd::math::exp<30>(ymd::math::fixed<30, int32_t>::from_bits(-555568744)).to_bits() == 640014701u
        && ymd::math::exp<30>(ymd::math::fixed<30, int32_t>::from_bits(-1891079224)).to_bits() == 184509341u
        && ymd::math::exp<30>(ymd::math::fixed<30, int32_t>::from_bits(-684411768)).to_bits() == 567645288u
        ;
}
static_assert(exp_bomb_q30());


// ---- 派生<8> 边界与结构点 ----
    static_assert(ymd::math::sinh<8>(ymd::math::fixed<8, int32_t>::from_bits(-4081)).to_bits() == -1072691249);  // x=-4081
    static_assert(ymd::math::sinh<8>(ymd::math::fixed<8, int32_t>::from_bits(-4080)).to_bits() == -1068509222);  // x=-4080
    static_assert(ymd::math::sinh<8>(ymd::math::fixed<8, int32_t>::from_bits(-177)).to_bits() == -191);  // x=-177
    static_assert(ymd::math::sinh<8>(ymd::math::fixed<8, int32_t>::from_bits(-128)).to_bits() == -133);  // x=-128
    static_assert(ymd::math::sinh<8>(ymd::math::fixed<8, int32_t>::from_bits(-2)).to_bits() == -2);  // x=-2
    static_assert(ymd::math::sinh<8>(ymd::math::fixed<8, int32_t>::from_bits(-1)).to_bits() == -1);  // x=-1
    static_assert(ymd::math::sinh<8>(ymd::math::fixed<8, int32_t>::from_bits(0)).to_bits() == 0);  // x=0
    static_assert(ymd::math::sinh<8>(ymd::math::fixed<8, int32_t>::from_bits(1)).to_bits() == 1);  // x=1
    static_assert(ymd::math::sinh<8>(ymd::math::fixed<8, int32_t>::from_bits(2)).to_bits() == 2);  // x=2
    static_assert(ymd::math::sinh<8>(ymd::math::fixed<8, int32_t>::from_bits(128)).to_bits() == 133);  // x=128
    static_assert(ymd::math::sinh<8>(ymd::math::fixed<8, int32_t>::from_bits(177)).to_bits() == 191);  // x=177
    static_assert(ymd::math::sinh<8>(ymd::math::fixed<8, int32_t>::from_bits(4080)).to_bits() == 1068509222);  // x=4080
    static_assert(ymd::math::sinh<8>(ymd::math::fixed<8, int32_t>::from_bits(4081)).to_bits() == 1072691249);  // x=4081
    static_assert(ymd::math::cosh<8>(ymd::math::fixed<8, int32_t>::from_bits(-4081)).to_bits() == 1072691249u);  // x=-4081
    static_assert(ymd::math::cosh<8>(ymd::math::fixed<8, int32_t>::from_bits(-4080)).to_bits() == 1068509222u);  // x=-4080
    static_assert(ymd::math::cosh<8>(ymd::math::fixed<8, int32_t>::from_bits(-177)).to_bits() == 320u);  // x=-177
    static_assert(ymd::math::cosh<8>(ymd::math::fixed<8, int32_t>::from_bits(-128)).to_bits() == 289u);  // x=-128
    static_assert(ymd::math::cosh<8>(ymd::math::fixed<8, int32_t>::from_bits(-2)).to_bits() == 256u);  // x=-2
    static_assert(ymd::math::cosh<8>(ymd::math::fixed<8, int32_t>::from_bits(-1)).to_bits() == 257u);  // x=-1
    static_assert(ymd::math::cosh<8>(ymd::math::fixed<8, int32_t>::from_bits(0)).to_bits() == 256u);  // x=0
    static_assert(ymd::math::cosh<8>(ymd::math::fixed<8, int32_t>::from_bits(1)).to_bits() == 257u);  // x=1
    static_assert(ymd::math::cosh<8>(ymd::math::fixed<8, int32_t>::from_bits(2)).to_bits() == 256u);  // x=2
    static_assert(ymd::math::cosh<8>(ymd::math::fixed<8, int32_t>::from_bits(128)).to_bits() == 289u);  // x=128
    static_assert(ymd::math::cosh<8>(ymd::math::fixed<8, int32_t>::from_bits(177)).to_bits() == 320u);  // x=177
    static_assert(ymd::math::cosh<8>(ymd::math::fixed<8, int32_t>::from_bits(4080)).to_bits() == 1068509222u);  // x=4080
    static_assert(ymd::math::cosh<8>(ymd::math::fixed<8, int32_t>::from_bits(4081)).to_bits() == 1072691249u);  // x=4081
    static_assert(ymd::math::tanh<8>(ymd::math::fixed<8, int32_t>::from_bits(-2040)).to_bits() == -254);  // x=-2040
    static_assert(ymd::math::tanh<8>(ymd::math::fixed<8, int32_t>::from_bits(-2039)).to_bits() == -254);  // x=-2039
    static_assert(ymd::math::tanh<8>(ymd::math::fixed<8, int32_t>::from_bits(-177)).to_bits() == -152);  // x=-177
    static_assert(ymd::math::tanh<8>(ymd::math::fixed<8, int32_t>::from_bits(-128)).to_bits() == -116);  // x=-128
    static_assert(ymd::math::tanh<8>(ymd::math::fixed<8, int32_t>::from_bits(-2)).to_bits() == 0);  // x=-2
    static_assert(ymd::math::tanh<8>(ymd::math::fixed<8, int32_t>::from_bits(-1)).to_bits() == 0);  // x=-1
    static_assert(ymd::math::tanh<8>(ymd::math::fixed<8, int32_t>::from_bits(0)).to_bits() == 0);  // x=0
    static_assert(ymd::math::tanh<8>(ymd::math::fixed<8, int32_t>::from_bits(1)).to_bits() == 2);  // x=1
    static_assert(ymd::math::tanh<8>(ymd::math::fixed<8, int32_t>::from_bits(2)).to_bits() == 4);  // x=2
    static_assert(ymd::math::tanh<8>(ymd::math::fixed<8, int32_t>::from_bits(128)).to_bits() == 120);  // x=128
    static_assert(ymd::math::tanh<8>(ymd::math::fixed<8, int32_t>::from_bits(177)).to_bits() == 154);  // x=177
    static_assert(ymd::math::tanh<8>(ymd::math::fixed<8, int32_t>::from_bits(2039)).to_bits() == 256);  // x=2039
    static_assert(ymd::math::tanh<8>(ymd::math::fixed<8, int32_t>::from_bits(2040)).to_bits() == 256);  // x=2040
    static_assert(ymd::math::sigmoid<8>(ymd::math::fixed<8, int32_t>::from_bits(-4081)).to_bits() == 0u);  // x=-4081
    static_assert(ymd::math::sigmoid<8>(ymd::math::fixed<8, int32_t>::from_bits(-4080)).to_bits() == 0u);  // x=-4080
    static_assert(ymd::math::sigmoid<8>(ymd::math::fixed<8, int32_t>::from_bits(-177)).to_bits() == 85u);  // x=-177
    static_assert(ymd::math::sigmoid<8>(ymd::math::fixed<8, int32_t>::from_bits(-128)).to_bits() == 96u);  // x=-128
    static_assert(ymd::math::sigmoid<8>(ymd::math::fixed<8, int32_t>::from_bits(-2)).to_bits() == 127u);  // x=-2
    static_assert(ymd::math::sigmoid<8>(ymd::math::fixed<8, int32_t>::from_bits(-1)).to_bits() == 127u);  // x=-1
    static_assert(ymd::math::sigmoid<8>(ymd::math::fixed<8, int32_t>::from_bits(0)).to_bits() == 128u);  // x=0
    static_assert(ymd::math::sigmoid<8>(ymd::math::fixed<8, int32_t>::from_bits(1)).to_bits() == 128u);  // x=1
    static_assert(ymd::math::sigmoid<8>(ymd::math::fixed<8, int32_t>::from_bits(2)).to_bits() == 128u);  // x=2
    static_assert(ymd::math::sigmoid<8>(ymd::math::fixed<8, int32_t>::from_bits(128)).to_bits() == 159u);  // x=128
    static_assert(ymd::math::sigmoid<8>(ymd::math::fixed<8, int32_t>::from_bits(177)).to_bits() == 170u);  // x=177
    static_assert(ymd::math::sigmoid<8>(ymd::math::fixed<8, int32_t>::from_bits(4080)).to_bits() == 255u);  // x=4080
    static_assert(ymd::math::sigmoid<8>(ymd::math::fixed<8, int32_t>::from_bits(4081)).to_bits() == 255u);  // x=4081
    static_assert(ymd::math::artanh<8>(ymd::math::fixed<8, int32_t>::from_bits(-177)).to_bits() == -217);  // x=-177
    static_assert(ymd::math::artanh<8>(ymd::math::fixed<8, int32_t>::from_bits(-128)).to_bits() == -140);  // x=-128
    static_assert(ymd::math::artanh<8>(ymd::math::fixed<8, int32_t>::from_bits(-127)).to_bits() == -138);  // x=-127
    static_assert(ymd::math::artanh<8>(ymd::math::fixed<8, int32_t>::from_bits(-126)).to_bits() == -137);  // x=-126
    static_assert(ymd::math::artanh<8>(ymd::math::fixed<8, int32_t>::from_bits(-2)).to_bits() == -2);  // x=-2
    static_assert(ymd::math::artanh<8>(ymd::math::fixed<8, int32_t>::from_bits(-1)).to_bits() == -1);  // x=-1
    static_assert(ymd::math::artanh<8>(ymd::math::fixed<8, int32_t>::from_bits(0)).to_bits() == 0);  // x=0
    static_assert(ymd::math::artanh<8>(ymd::math::fixed<8, int32_t>::from_bits(1)).to_bits() == 1);  // x=1
    static_assert(ymd::math::artanh<8>(ymd::math::fixed<8, int32_t>::from_bits(2)).to_bits() == 2);  // x=2
    static_assert(ymd::math::artanh<8>(ymd::math::fixed<8, int32_t>::from_bits(126)).to_bits() == 137);  // x=126
    static_assert(ymd::math::artanh<8>(ymd::math::fixed<8, int32_t>::from_bits(127)).to_bits() == 139);  // x=127
    static_assert(ymd::math::artanh<8>(ymd::math::fixed<8, int32_t>::from_bits(128)).to_bits() == 140);  // x=128
    static_assert(ymd::math::artanh<8>(ymd::math::fixed<8, int32_t>::from_bits(177)).to_bits() == 217);  // x=177
    static_assert(ymd::math::arsinh<8>(ymd::math::fixed<8, int32_t>::from_bits(-65536)).to_bits() == -1597);  // x=-65536
    static_assert(ymd::math::arsinh<8>(ymd::math::fixed<8, int32_t>::from_bits(-65535)).to_bits() == -1596);  // x=-65535
    static_assert(ymd::math::arsinh<8>(ymd::math::fixed<8, int32_t>::from_bits(-177)).to_bits() == -164);  // x=-177
    static_assert(ymd::math::arsinh<8>(ymd::math::fixed<8, int32_t>::from_bits(-128)).to_bits() == -122);  // x=-128
    static_assert(ymd::math::arsinh<8>(ymd::math::fixed<8, int32_t>::from_bits(-2)).to_bits() == -1);  // x=-2
    static_assert(ymd::math::arsinh<8>(ymd::math::fixed<8, int32_t>::from_bits(-1)).to_bits() == 0);  // x=-1
    static_assert(ymd::math::arsinh<8>(ymd::math::fixed<8, int32_t>::from_bits(0)).to_bits() == 0);  // x=0
    static_assert(ymd::math::arsinh<8>(ymd::math::fixed<8, int32_t>::from_bits(1)).to_bits() == 0);  // x=1
    static_assert(ymd::math::arsinh<8>(ymd::math::fixed<8, int32_t>::from_bits(2)).to_bits() == 1);  // x=2
    static_assert(ymd::math::arsinh<8>(ymd::math::fixed<8, int32_t>::from_bits(128)).to_bits() == 122);  // x=128
    static_assert(ymd::math::arsinh<8>(ymd::math::fixed<8, int32_t>::from_bits(177)).to_bits() == 164);  // x=177
    static_assert(ymd::math::arsinh<8>(ymd::math::fixed<8, int32_t>::from_bits(65535)).to_bits() == 1596);  // x=65535
    static_assert(ymd::math::arsinh<8>(ymd::math::fixed<8, int32_t>::from_bits(65536)).to_bits() == 1597);  // x=65536

// ---- 派生<16> 边界与结构点 ----
    static_assert(ymd::math::sinh<16>(ymd::math::fixed<16, int32_t>::from_bits(-681391)).to_bits() == -1073735197);  // x=-681391
    static_assert(ymd::math::sinh<16>(ymd::math::fixed<16, int32_t>::from_bits(-681390)).to_bits() == -1073718813);  // x=-681390
    static_assert(ymd::math::sinh<16>(ymd::math::fixed<16, int32_t>::from_bits(-45416)).to_bits() == -49139);  // x=-45416
    static_assert(ymd::math::sinh<16>(ymd::math::fixed<16, int32_t>::from_bits(-32768)).to_bits() == -34151);  // x=-32768
    static_assert(ymd::math::sinh<16>(ymd::math::fixed<16, int32_t>::from_bits(-2)).to_bits() == -2);  // x=-2
    static_assert(ymd::math::sinh<16>(ymd::math::fixed<16, int32_t>::from_bits(-1)).to_bits() == -1);  // x=-1
    static_assert(ymd::math::sinh<16>(ymd::math::fixed<16, int32_t>::from_bits(0)).to_bits() == 0);  // x=0
    static_assert(ymd::math::sinh<16>(ymd::math::fixed<16, int32_t>::from_bits(1)).to_bits() == 1);  // x=1
    static_assert(ymd::math::sinh<16>(ymd::math::fixed<16, int32_t>::from_bits(2)).to_bits() == 2);  // x=2
    static_assert(ymd::math::sinh<16>(ymd::math::fixed<16, int32_t>::from_bits(32768)).to_bits() == 34151);  // x=32768
    static_assert(ymd::math::sinh<16>(ymd::math::fixed<16, int32_t>::from_bits(45416)).to_bits() == 49139);  // x=45416
    static_assert(ymd::math::sinh<16>(ymd::math::fixed<16, int32_t>::from_bits(681390)).to_bits() == 1073718813);  // x=681390
    static_assert(ymd::math::sinh<16>(ymd::math::fixed<16, int32_t>::from_bits(681391)).to_bits() == 1073735197);  // x=681391
    static_assert(ymd::math::cosh<16>(ymd::math::fixed<16, int32_t>::from_bits(-681391)).to_bits() == 1073735199u);  // x=-681391
    static_assert(ymd::math::cosh<16>(ymd::math::fixed<16, int32_t>::from_bits(-681390)).to_bits() == 1073718816u);  // x=-681390
    static_assert(ymd::math::cosh<16>(ymd::math::fixed<16, int32_t>::from_bits(-45416)).to_bits() == 81913u);  // x=-45416
    static_assert(ymd::math::cosh<16>(ymd::math::fixed<16, int32_t>::from_bits(-32768)).to_bits() == 73901u);  // x=-32768
    static_assert(ymd::math::cosh<16>(ymd::math::fixed<16, int32_t>::from_bits(-2)).to_bits() == 65536u);  // x=-2
    static_assert(ymd::math::cosh<16>(ymd::math::fixed<16, int32_t>::from_bits(-1)).to_bits() == 65536u);  // x=-1
    static_assert(ymd::math::cosh<16>(ymd::math::fixed<16, int32_t>::from_bits(0)).to_bits() == 65536u);  // x=0
    static_assert(ymd::math::cosh<16>(ymd::math::fixed<16, int32_t>::from_bits(1)).to_bits() == 65536u);  // x=1
    static_assert(ymd::math::cosh<16>(ymd::math::fixed<16, int32_t>::from_bits(2)).to_bits() == 65536u);  // x=2
    static_assert(ymd::math::cosh<16>(ymd::math::fixed<16, int32_t>::from_bits(32768)).to_bits() == 73901u);  // x=32768
    static_assert(ymd::math::cosh<16>(ymd::math::fixed<16, int32_t>::from_bits(45416)).to_bits() == 81913u);  // x=45416
    static_assert(ymd::math::cosh<16>(ymd::math::fixed<16, int32_t>::from_bits(681390)).to_bits() == 1073718816u);  // x=681390
    static_assert(ymd::math::cosh<16>(ymd::math::fixed<16, int32_t>::from_bits(681391)).to_bits() == 1073735199u);  // x=681391
    static_assert(ymd::math::tanh<16>(ymd::math::fixed<16, int32_t>::from_bits(-340695)).to_bits() == -65530);  // x=-340695
    static_assert(ymd::math::tanh<16>(ymd::math::fixed<16, int32_t>::from_bits(-340694)).to_bits() == -65530);  // x=-340694
    static_assert(ymd::math::tanh<16>(ymd::math::fixed<16, int32_t>::from_bits(-45416)).to_bits() == -39314);  // x=-45416
    static_assert(ymd::math::tanh<16>(ymd::math::fixed<16, int32_t>::from_bits(-32768)).to_bits() == -30284);  // x=-32768
    static_assert(ymd::math::tanh<16>(ymd::math::fixed<16, int32_t>::from_bits(-2)).to_bits() == -2);  // x=-2
    static_assert(ymd::math::tanh<16>(ymd::math::fixed<16, int32_t>::from_bits(-1)).to_bits() == 0);  // x=-1
    static_assert(ymd::math::tanh<16>(ymd::math::fixed<16, int32_t>::from_bits(0)).to_bits() == 0);  // x=0
    static_assert(ymd::math::tanh<16>(ymd::math::fixed<16, int32_t>::from_bits(1)).to_bits() == 2);  // x=1
    static_assert(ymd::math::tanh<16>(ymd::math::fixed<16, int32_t>::from_bits(2)).to_bits() == 4);  // x=2
    static_assert(ymd::math::tanh<16>(ymd::math::fixed<16, int32_t>::from_bits(32768)).to_bits() == 30286);  // x=32768
    static_assert(ymd::math::tanh<16>(ymd::math::fixed<16, int32_t>::from_bits(45416)).to_bits() == 39316);  // x=45416
    static_assert(ymd::math::tanh<16>(ymd::math::fixed<16, int32_t>::from_bits(340694)).to_bits() == 65532);  // x=340694
    static_assert(ymd::math::tanh<16>(ymd::math::fixed<16, int32_t>::from_bits(340695)).to_bits() == 65534);  // x=340695
    static_assert(ymd::math::sigmoid<16>(ymd::math::fixed<16, int32_t>::from_bits(-681391)).to_bits() == 1u);  // x=-681391
    static_assert(ymd::math::sigmoid<16>(ymd::math::fixed<16, int32_t>::from_bits(-681390)).to_bits() == 1u);  // x=-681390
    static_assert(ymd::math::sigmoid<16>(ymd::math::fixed<16, int32_t>::from_bits(-45416)).to_bits() == 21847u);  // x=-45416
    static_assert(ymd::math::sigmoid<16>(ymd::math::fixed<16, int32_t>::from_bits(-32768)).to_bits() == 24742u);  // x=-32768
    static_assert(ymd::math::sigmoid<16>(ymd::math::fixed<16, int32_t>::from_bits(-2)).to_bits() == 32767u);  // x=-2
    static_assert(ymd::math::sigmoid<16>(ymd::math::fixed<16, int32_t>::from_bits(-1)).to_bits() == 32767u);  // x=-1
    static_assert(ymd::math::sigmoid<16>(ymd::math::fixed<16, int32_t>::from_bits(0)).to_bits() == 32768u);  // x=0
    static_assert(ymd::math::sigmoid<16>(ymd::math::fixed<16, int32_t>::from_bits(1)).to_bits() == 32768u);  // x=1
    static_assert(ymd::math::sigmoid<16>(ymd::math::fixed<16, int32_t>::from_bits(2)).to_bits() == 32768u);  // x=2
    static_assert(ymd::math::sigmoid<16>(ymd::math::fixed<16, int32_t>::from_bits(32768)).to_bits() == 40793u);  // x=32768
    static_assert(ymd::math::sigmoid<16>(ymd::math::fixed<16, int32_t>::from_bits(45416)).to_bits() == 43688u);  // x=45416
    static_assert(ymd::math::sigmoid<16>(ymd::math::fixed<16, int32_t>::from_bits(681390)).to_bits() == 65533u);  // x=681390
    static_assert(ymd::math::sigmoid<16>(ymd::math::fixed<16, int32_t>::from_bits(681391)).to_bits() == 65533u);  // x=681391
    static_assert(ymd::math::artanh<16>(ymd::math::fixed<16, int32_t>::from_bits(-45416)).to_bits() == -55946);  // x=-45416
    static_assert(ymd::math::artanh<16>(ymd::math::fixed<16, int32_t>::from_bits(-32768)).to_bits() == -35999);  // x=-32768
    static_assert(ymd::math::artanh<16>(ymd::math::fixed<16, int32_t>::from_bits(-32767)).to_bits() == -35997);  // x=-32767
    static_assert(ymd::math::artanh<16>(ymd::math::fixed<16, int32_t>::from_bits(-32766)).to_bits() == -35996);  // x=-32766
    static_assert(ymd::math::artanh<16>(ymd::math::fixed<16, int32_t>::from_bits(-2)).to_bits() == -2);  // x=-2
    static_assert(ymd::math::artanh<16>(ymd::math::fixed<16, int32_t>::from_bits(-1)).to_bits() == -1);  // x=-1
    static_assert(ymd::math::artanh<16>(ymd::math::fixed<16, int32_t>::from_bits(0)).to_bits() == 0);  // x=0
    static_assert(ymd::math::artanh<16>(ymd::math::fixed<16, int32_t>::from_bits(1)).to_bits() == 1);  // x=1
    static_assert(ymd::math::artanh<16>(ymd::math::fixed<16, int32_t>::from_bits(2)).to_bits() == 2);  // x=2
    static_assert(ymd::math::artanh<16>(ymd::math::fixed<16, int32_t>::from_bits(32766)).to_bits() == 35996);  // x=32766
    static_assert(ymd::math::artanh<16>(ymd::math::fixed<16, int32_t>::from_bits(32767)).to_bits() == 35998);  // x=32767
    static_assert(ymd::math::artanh<16>(ymd::math::fixed<16, int32_t>::from_bits(32768)).to_bits() == 35999);  // x=32768
    static_assert(ymd::math::artanh<16>(ymd::math::fixed<16, int32_t>::from_bits(45416)).to_bits() == 55947);  // x=45416
    static_assert(ymd::math::arsinh<16>(ymd::math::fixed<16, int32_t>::from_bits(-65536)).to_bits() == -57761);  // x=-65536
    static_assert(ymd::math::arsinh<16>(ymd::math::fixed<16, int32_t>::from_bits(-65535)).to_bits() == -57760);  // x=-65535
    static_assert(ymd::math::arsinh<16>(ymd::math::fixed<16, int32_t>::from_bits(-45416)).to_bits() == -42396);  // x=-45416
    static_assert(ymd::math::arsinh<16>(ymd::math::fixed<16, int32_t>::from_bits(-32768)).to_bits() == -31536);  // x=-32768
    static_assert(ymd::math::arsinh<16>(ymd::math::fixed<16, int32_t>::from_bits(-2)).to_bits() == -1);  // x=-2
    static_assert(ymd::math::arsinh<16>(ymd::math::fixed<16, int32_t>::from_bits(-1)).to_bits() == 0);  // x=-1
    static_assert(ymd::math::arsinh<16>(ymd::math::fixed<16, int32_t>::from_bits(0)).to_bits() == 0);  // x=0
    static_assert(ymd::math::arsinh<16>(ymd::math::fixed<16, int32_t>::from_bits(1)).to_bits() == 0);  // x=1
    static_assert(ymd::math::arsinh<16>(ymd::math::fixed<16, int32_t>::from_bits(2)).to_bits() == 1);  // x=2
    static_assert(ymd::math::arsinh<16>(ymd::math::fixed<16, int32_t>::from_bits(32768)).to_bits() == 31536);  // x=32768
    static_assert(ymd::math::arsinh<16>(ymd::math::fixed<16, int32_t>::from_bits(45416)).to_bits() == 42396);  // x=45416
    static_assert(ymd::math::arsinh<16>(ymd::math::fixed<16, int32_t>::from_bits(65535)).to_bits() == 57760);  // x=65535
    static_assert(ymd::math::arsinh<16>(ymd::math::fixed<16, int32_t>::from_bits(65536)).to_bits() == 57761);  // x=65536

// ---- 派生<24> 边界与结构点 ----
    static_assert(ymd::math::sinh<24>(ymd::math::fixed<24, int32_t>::from_bits(-81403559)).to_bits() == -1073676238);  // x=-81403559
    static_assert(ymd::math::sinh<24>(ymd::math::fixed<24, int32_t>::from_bits(-81403558)).to_bits() == -1073676174);  // x=-81403558
    static_assert(ymd::math::sinh<24>(ymd::math::fixed<24, int32_t>::from_bits(-11626610)).to_bits() == -12579824);  // x=-11626610
    static_assert(ymd::math::sinh<24>(ymd::math::fixed<24, int32_t>::from_bits(-8388608)).to_bits() == -8742529);  // x=-8388608
    static_assert(ymd::math::sinh<24>(ymd::math::fixed<24, int32_t>::from_bits(-2)).to_bits() == -2);  // x=-2
    static_assert(ymd::math::sinh<24>(ymd::math::fixed<24, int32_t>::from_bits(-1)).to_bits() == -1);  // x=-1
    static_assert(ymd::math::sinh<24>(ymd::math::fixed<24, int32_t>::from_bits(0)).to_bits() == 0);  // x=0
    static_assert(ymd::math::sinh<24>(ymd::math::fixed<24, int32_t>::from_bits(1)).to_bits() == 1);  // x=1
    static_assert(ymd::math::sinh<24>(ymd::math::fixed<24, int32_t>::from_bits(2)).to_bits() == 2);  // x=2
    static_assert(ymd::math::sinh<24>(ymd::math::fixed<24, int32_t>::from_bits(8388608)).to_bits() == 8742529);  // x=8388608
    static_assert(ymd::math::sinh<24>(ymd::math::fixed<24, int32_t>::from_bits(11626610)).to_bits() == 12579824);  // x=11626610
    static_assert(ymd::math::sinh<24>(ymd::math::fixed<24, int32_t>::from_bits(81403558)).to_bits() == 1073676174);  // x=81403558
    static_assert(ymd::math::sinh<24>(ymd::math::fixed<24, int32_t>::from_bits(81403559)).to_bits() == 1073676238);  // x=81403559
    static_assert(ymd::math::cosh<24>(ymd::math::fixed<24, int32_t>::from_bits(-81403559)).to_bits() == 1073807310u);  // x=-81403559
    static_assert(ymd::math::cosh<24>(ymd::math::fixed<24, int32_t>::from_bits(-81403558)).to_bits() == 1073807246u);  // x=-81403558
    static_assert(ymd::math::cosh<24>(ymd::math::fixed<24, int32_t>::from_bits(-11626610)).to_bits() == 20969668u);  // x=-11626610
    static_assert(ymd::math::cosh<24>(ymd::math::fixed<24, int32_t>::from_bits(-8388608)).to_bits() == 18918425u);  // x=-8388608
    static_assert(ymd::math::cosh<24>(ymd::math::fixed<24, int32_t>::from_bits(-2)).to_bits() == 16777216u);  // x=-2
    static_assert(ymd::math::cosh<24>(ymd::math::fixed<24, int32_t>::from_bits(-1)).to_bits() == 16777216u);  // x=-1
    static_assert(ymd::math::cosh<24>(ymd::math::fixed<24, int32_t>::from_bits(0)).to_bits() == 16777216u);  // x=0
    static_assert(ymd::math::cosh<24>(ymd::math::fixed<24, int32_t>::from_bits(1)).to_bits() == 16777216u);  // x=1
    static_assert(ymd::math::cosh<24>(ymd::math::fixed<24, int32_t>::from_bits(2)).to_bits() == 16777216u);  // x=2
    static_assert(ymd::math::cosh<24>(ymd::math::fixed<24, int32_t>::from_bits(8388608)).to_bits() == 18918425u);  // x=8388608
    static_assert(ymd::math::cosh<24>(ymd::math::fixed<24, int32_t>::from_bits(11626610)).to_bits() == 20969668u);  // x=11626610
    static_assert(ymd::math::cosh<24>(ymd::math::fixed<24, int32_t>::from_bits(81403558)).to_bits() == 1073807246u);  // x=81403558
    static_assert(ymd::math::cosh<24>(ymd::math::fixed<24, int32_t>::from_bits(81403559)).to_bits() == 1073807310u);  // x=81403559
    static_assert(ymd::math::tanh<24>(ymd::math::fixed<24, int32_t>::from_bits(-40701779)).to_bits() == -16517104);  // x=-40701779
    static_assert(ymd::math::tanh<24>(ymd::math::fixed<24, int32_t>::from_bits(-40701778)).to_bits() == -16517104);  // x=-40701778
    static_assert(ymd::math::tanh<24>(ymd::math::fixed<24, int32_t>::from_bits(-11626610)).to_bits() == -10064746);  // x=-11626610
    static_assert(ymd::math::tanh<24>(ymd::math::fixed<24, int32_t>::from_bits(-8388608)).to_bits() == -7753038);  // x=-8388608
    static_assert(ymd::math::tanh<24>(ymd::math::fixed<24, int32_t>::from_bits(-2)).to_bits() == -2);  // x=-2
    static_assert(ymd::math::tanh<24>(ymd::math::fixed<24, int32_t>::from_bits(-1)).to_bits() == 0);  // x=-1
    static_assert(ymd::math::tanh<24>(ymd::math::fixed<24, int32_t>::from_bits(0)).to_bits() == 0);  // x=0
    static_assert(ymd::math::tanh<24>(ymd::math::fixed<24, int32_t>::from_bits(1)).to_bits() == 2);  // x=1
    static_assert(ymd::math::tanh<24>(ymd::math::fixed<24, int32_t>::from_bits(2)).to_bits() == 4);  // x=2
    static_assert(ymd::math::tanh<24>(ymd::math::fixed<24, int32_t>::from_bits(8388608)).to_bits() == 7753040);  // x=8388608
    static_assert(ymd::math::tanh<24>(ymd::math::fixed<24, int32_t>::from_bits(11626610)).to_bits() == 10064750);  // x=11626610
    static_assert(ymd::math::tanh<24>(ymd::math::fixed<24, int32_t>::from_bits(40701778)).to_bits() == 16517106);  // x=40701778
    static_assert(ymd::math::tanh<24>(ymd::math::fixed<24, int32_t>::from_bits(40701779)).to_bits() == 16517106);  // x=40701779
    static_assert(ymd::math::sigmoid<24>(ymd::math::fixed<24, int32_t>::from_bits(-81403559)).to_bits() == 130055u);  // x=-81403559
    static_assert(ymd::math::sigmoid<24>(ymd::math::fixed<24, int32_t>::from_bits(-81403558)).to_bits() == 130055u);  // x=-81403558
    static_assert(ymd::math::sigmoid<24>(ymd::math::fixed<24, int32_t>::from_bits(-11626610)).to_bits() == 5592954u);  // x=-11626610
    static_assert(ymd::math::sigmoid<24>(ymd::math::fixed<24, int32_t>::from_bits(-8388608)).to_bits() == 6334081u);  // x=-8388608
    static_assert(ymd::math::sigmoid<24>(ymd::math::fixed<24, int32_t>::from_bits(-2)).to_bits() == 8388607u);  // x=-2
    static_assert(ymd::math::sigmoid<24>(ymd::math::fixed<24, int32_t>::from_bits(-1)).to_bits() == 8388607u);  // x=-1
    static_assert(ymd::math::sigmoid<24>(ymd::math::fixed<24, int32_t>::from_bits(0)).to_bits() == 8388608u);  // x=0
    static_assert(ymd::math::sigmoid<24>(ymd::math::fixed<24, int32_t>::from_bits(1)).to_bits() == 8388608u);  // x=1
    static_assert(ymd::math::sigmoid<24>(ymd::math::fixed<24, int32_t>::from_bits(2)).to_bits() == 8388608u);  // x=2
    static_assert(ymd::math::sigmoid<24>(ymd::math::fixed<24, int32_t>::from_bits(8388608)).to_bits() == 10443134u);  // x=8388608
    static_assert(ymd::math::sigmoid<24>(ymd::math::fixed<24, int32_t>::from_bits(11626610)).to_bits() == 11184261u);  // x=11626610
    static_assert(ymd::math::sigmoid<24>(ymd::math::fixed<24, int32_t>::from_bits(81403558)).to_bits() == 16647160u);  // x=81403558
    static_assert(ymd::math::sigmoid<24>(ymd::math::fixed<24, int32_t>::from_bits(81403559)).to_bits() == 16647160u);  // x=81403559
    static_assert(ymd::math::artanh<24>(ymd::math::fixed<24, int32_t>::from_bits(-11626610)).to_bits() == -14322787);  // x=-11626610
    static_assert(ymd::math::artanh<24>(ymd::math::fixed<24, int32_t>::from_bits(-8388608)).to_bits() == -9215827);  // x=-8388608
    static_assert(ymd::math::artanh<24>(ymd::math::fixed<24, int32_t>::from_bits(-8388607)).to_bits() == -9215825);  // x=-8388607
    static_assert(ymd::math::artanh<24>(ymd::math::fixed<24, int32_t>::from_bits(-8388606)).to_bits() == -9215824);  // x=-8388606
    static_assert(ymd::math::artanh<24>(ymd::math::fixed<24, int32_t>::from_bits(-2)).to_bits() == -2);  // x=-2
    static_assert(ymd::math::artanh<24>(ymd::math::fixed<24, int32_t>::from_bits(-1)).to_bits() == -1);  // x=-1
    static_assert(ymd::math::artanh<24>(ymd::math::fixed<24, int32_t>::from_bits(0)).to_bits() == 0);  // x=0
    static_assert(ymd::math::artanh<24>(ymd::math::fixed<24, int32_t>::from_bits(1)).to_bits() == 1);  // x=1
    static_assert(ymd::math::artanh<24>(ymd::math::fixed<24, int32_t>::from_bits(2)).to_bits() == 2);  // x=2
    static_assert(ymd::math::artanh<24>(ymd::math::fixed<24, int32_t>::from_bits(8388606)).to_bits() == 9215824);  // x=8388606
    static_assert(ymd::math::artanh<24>(ymd::math::fixed<24, int32_t>::from_bits(8388607)).to_bits() == 9215826);  // x=8388607
    static_assert(ymd::math::artanh<24>(ymd::math::fixed<24, int32_t>::from_bits(8388608)).to_bits() == 9215827);  // x=8388608
    static_assert(ymd::math::artanh<24>(ymd::math::fixed<24, int32_t>::from_bits(11626610)).to_bits() == 14322788);  // x=11626610
    static_assert(ymd::math::arsinh<24>(ymd::math::fixed<24, int32_t>::from_bits(-11626610)).to_bits() == -10853557);  // x=-11626610
    static_assert(ymd::math::arsinh<24>(ymd::math::fixed<24, int32_t>::from_bits(-8388608)).to_bits() == -8073393);  // x=-8388608
    static_assert(ymd::math::arsinh<24>(ymd::math::fixed<24, int32_t>::from_bits(-65536)).to_bits() == -65535);  // x=-65536
    static_assert(ymd::math::arsinh<24>(ymd::math::fixed<24, int32_t>::from_bits(-65535)).to_bits() == -65533);  // x=-65535
    static_assert(ymd::math::arsinh<24>(ymd::math::fixed<24, int32_t>::from_bits(-2)).to_bits() == -1);  // x=-2
    static_assert(ymd::math::arsinh<24>(ymd::math::fixed<24, int32_t>::from_bits(-1)).to_bits() == 0);  // x=-1
    static_assert(ymd::math::arsinh<24>(ymd::math::fixed<24, int32_t>::from_bits(0)).to_bits() == 0);  // x=0
    static_assert(ymd::math::arsinh<24>(ymd::math::fixed<24, int32_t>::from_bits(1)).to_bits() == 0);  // x=1
    static_assert(ymd::math::arsinh<24>(ymd::math::fixed<24, int32_t>::from_bits(2)).to_bits() == 1);  // x=2
    static_assert(ymd::math::arsinh<24>(ymd::math::fixed<24, int32_t>::from_bits(65535)).to_bits() == 65533);  // x=65535
    static_assert(ymd::math::arsinh<24>(ymd::math::fixed<24, int32_t>::from_bits(65536)).to_bits() == 65535);  // x=65536
    static_assert(ymd::math::arsinh<24>(ymd::math::fixed<24, int32_t>::from_bits(8388608)).to_bits() == 8073393);  // x=8388608
    static_assert(ymd::math::arsinh<24>(ymd::math::fixed<24, int32_t>::from_bits(11626610)).to_bits() == 10853557);  // x=11626610


// ============ 派生<8> ============
    static_assert(ymd::math::sinh<8>(ymd::math::fixed<8, int32_t>::from_bits(-4081)).to_bits() == -1072691249);  // corner
    static_assert(ymd::math::sinh<8>(ymd::math::fixed<8, int32_t>::from_bits(-4080)).to_bits() == -1068509222);  // corner
    static_assert(ymd::math::sinh<8>(ymd::math::fixed<8, int32_t>::from_bits(-4079)).to_bits() == -1064343499);  // corner
    static_assert(ymd::math::sinh<8>(ymd::math::fixed<8, int32_t>::from_bits(-178)).to_bits() == -193);  // corner
    static_assert(ymd::math::sinh<8>(ymd::math::fixed<8, int32_t>::from_bits(-177)).to_bits() == -191);  // corner
    static_assert(ymd::math::sinh<8>(ymd::math::fixed<8, int32_t>::from_bits(-129)).to_bits() == -135);  // corner
    static_assert(ymd::math::sinh<8>(ymd::math::fixed<8, int32_t>::from_bits(-128)).to_bits() == -133);  // corner
    static_assert(ymd::math::sinh<8>(ymd::math::fixed<8, int32_t>::from_bits(-127)).to_bits() == -132);  // corner
    static_assert(ymd::math::sinh<8>(ymd::math::fixed<8, int32_t>::from_bits(-65)).to_bits() == -66);  // corner
    static_assert(ymd::math::sinh<8>(ymd::math::fixed<8, int32_t>::from_bits(-64)).to_bits() == -65);  // corner
    static_assert(ymd::math::sinh<8>(ymd::math::fixed<8, int32_t>::from_bits(-63)).to_bits() == -63);  // corner
    static_assert(ymd::math::sinh<8>(ymd::math::fixed<8, int32_t>::from_bits(-33)).to_bits() == -33);  // corner
    static_assert(ymd::math::sinh<8>(ymd::math::fixed<8, int32_t>::from_bits(-32)).to_bits() == -32);  // corner
    static_assert(ymd::math::sinh<8>(ymd::math::fixed<8, int32_t>::from_bits(-31)).to_bits() == -31);  // corner
    static_assert(ymd::math::sinh<8>(ymd::math::fixed<8, int32_t>::from_bits(-17)).to_bits() == -17);  // corner
    static_assert(ymd::math::sinh<8>(ymd::math::fixed<8, int32_t>::from_bits(-16)).to_bits() == -16);  // corner
    static_assert(ymd::math::sinh<8>(ymd::math::fixed<8, int32_t>::from_bits(-15)).to_bits() == -15);  // corner
    static_assert(ymd::math::sinh<8>(ymd::math::fixed<8, int32_t>::from_bits(-9)).to_bits() == -9);  // corner
    static_assert(ymd::math::sinh<8>(ymd::math::fixed<8, int32_t>::from_bits(-8)).to_bits() == -8);  // corner
    static_assert(ymd::math::sinh<8>(ymd::math::fixed<8, int32_t>::from_bits(-7)).to_bits() == -7);  // corner
    static_assert(ymd::math::sinh<8>(ymd::math::fixed<8, int32_t>::from_bits(-5)).to_bits() == -5);  // corner
    static_assert(ymd::math::sinh<8>(ymd::math::fixed<8, int32_t>::from_bits(-4)).to_bits() == -4);  // corner
    static_assert(ymd::math::sinh<8>(ymd::math::fixed<8, int32_t>::from_bits(-3)).to_bits() == -3);  // corner
    static_assert(ymd::math::sinh<8>(ymd::math::fixed<8, int32_t>::from_bits(-2)).to_bits() == -2);  // corner
    static_assert(ymd::math::sinh<8>(ymd::math::fixed<8, int32_t>::from_bits(-1)).to_bits() == -1);  // corner
    static_assert(ymd::math::sinh<8>(ymd::math::fixed<8, int32_t>::from_bits(0)).to_bits() == 0);  // corner
    static_assert(ymd::math::sinh<8>(ymd::math::fixed<8, int32_t>::from_bits(1)).to_bits() == 1);  // corner
    static_assert(ymd::math::sinh<8>(ymd::math::fixed<8, int32_t>::from_bits(2)).to_bits() == 2);  // corner
    static_assert(ymd::math::sinh<8>(ymd::math::fixed<8, int32_t>::from_bits(3)).to_bits() == 3);  // corner
    static_assert(ymd::math::sinh<8>(ymd::math::fixed<8, int32_t>::from_bits(4)).to_bits() == 4);  // corner
    static_assert(ymd::math::sinh<8>(ymd::math::fixed<8, int32_t>::from_bits(5)).to_bits() == 5);  // corner
    static_assert(ymd::math::sinh<8>(ymd::math::fixed<8, int32_t>::from_bits(7)).to_bits() == 7);  // corner
    static_assert(ymd::math::sinh<8>(ymd::math::fixed<8, int32_t>::from_bits(8)).to_bits() == 8);  // corner
    static_assert(ymd::math::sinh<8>(ymd::math::fixed<8, int32_t>::from_bits(9)).to_bits() == 9);  // corner
    static_assert(ymd::math::sinh<8>(ymd::math::fixed<8, int32_t>::from_bits(15)).to_bits() == 15);  // corner
    static_assert(ymd::math::sinh<8>(ymd::math::fixed<8, int32_t>::from_bits(16)).to_bits() == 16);  // corner
    static_assert(ymd::math::sinh<8>(ymd::math::fixed<8, int32_t>::from_bits(17)).to_bits() == 17);  // corner
    static_assert(ymd::math::sinh<8>(ymd::math::fixed<8, int32_t>::from_bits(31)).to_bits() == 31);  // corner
    static_assert(ymd::math::sinh<8>(ymd::math::fixed<8, int32_t>::from_bits(32)).to_bits() == 32);  // corner
    static_assert(ymd::math::sinh<8>(ymd::math::fixed<8, int32_t>::from_bits(33)).to_bits() == 33);  // corner
    static_assert(ymd::math::sinh<8>(ymd::math::fixed<8, int32_t>::from_bits(63)).to_bits() == 63);  // corner
    static_assert(ymd::math::sinh<8>(ymd::math::fixed<8, int32_t>::from_bits(64)).to_bits() == 65);  // corner
    static_assert(ymd::math::sinh<8>(ymd::math::fixed<8, int32_t>::from_bits(65)).to_bits() == 66);  // corner
    static_assert(ymd::math::sinh<8>(ymd::math::fixed<8, int32_t>::from_bits(127)).to_bits() == 132);  // corner
    static_assert(ymd::math::sinh<8>(ymd::math::fixed<8, int32_t>::from_bits(128)).to_bits() == 133);  // corner
    static_assert(ymd::math::sinh<8>(ymd::math::fixed<8, int32_t>::from_bits(129)).to_bits() == 135);  // corner
    static_assert(ymd::math::sinh<8>(ymd::math::fixed<8, int32_t>::from_bits(177)).to_bits() == 191);  // corner
    static_assert(ymd::math::sinh<8>(ymd::math::fixed<8, int32_t>::from_bits(178)).to_bits() == 193);  // corner
    static_assert(ymd::math::sinh<8>(ymd::math::fixed<8, int32_t>::from_bits(4079)).to_bits() == 1064343499);  // corner
    static_assert(ymd::math::sinh<8>(ymd::math::fixed<8, int32_t>::from_bits(4080)).to_bits() == 1068509222);  // corner
    static_assert(ymd::math::sinh<8>(ymd::math::fixed<8, int32_t>::from_bits(4081)).to_bits() == 1072691249);  // corner
    static_assert(ymd::math::cosh<8>(ymd::math::fixed<8, int32_t>::from_bits(-4081)).to_bits() == 1072691249u);  // corner
    static_assert(ymd::math::cosh<8>(ymd::math::fixed<8, int32_t>::from_bits(-4080)).to_bits() == 1068509222u);  // corner
    static_assert(ymd::math::cosh<8>(ymd::math::fixed<8, int32_t>::from_bits(-4079)).to_bits() == 1064343499u);  // corner
    static_assert(ymd::math::cosh<8>(ymd::math::fixed<8, int32_t>::from_bits(-178)).to_bits() == 321u);  // corner
    static_assert(ymd::math::cosh<8>(ymd::math::fixed<8, int32_t>::from_bits(-177)).to_bits() == 320u);  // corner
    static_assert(ymd::math::cosh<8>(ymd::math::fixed<8, int32_t>::from_bits(-129)).to_bits() == 289u);  // corner
    static_assert(ymd::math::cosh<8>(ymd::math::fixed<8, int32_t>::from_bits(-128)).to_bits() == 289u);  // corner
    static_assert(ymd::math::cosh<8>(ymd::math::fixed<8, int32_t>::from_bits(-127)).to_bits() == 288u);  // corner
    static_assert(ymd::math::cosh<8>(ymd::math::fixed<8, int32_t>::from_bits(-65)).to_bits() == 264u);  // corner
    static_assert(ymd::math::cosh<8>(ymd::math::fixed<8, int32_t>::from_bits(-64)).to_bits() == 265u);  // corner
    static_assert(ymd::math::cosh<8>(ymd::math::fixed<8, int32_t>::from_bits(-63)).to_bits() == 264u);  // corner
    static_assert(ymd::math::cosh<8>(ymd::math::fixed<8, int32_t>::from_bits(-33)).to_bits() == 259u);  // corner
    static_assert(ymd::math::cosh<8>(ymd::math::fixed<8, int32_t>::from_bits(-32)).to_bits() == 258u);  // corner
    static_assert(ymd::math::cosh<8>(ymd::math::fixed<8, int32_t>::from_bits(-31)).to_bits() == 258u);  // corner
    static_assert(ymd::math::cosh<8>(ymd::math::fixed<8, int32_t>::from_bits(-17)).to_bits() == 257u);  // corner
    static_assert(ymd::math::cosh<8>(ymd::math::fixed<8, int32_t>::from_bits(-16)).to_bits() == 257u);  // corner
    static_assert(ymd::math::cosh<8>(ymd::math::fixed<8, int32_t>::from_bits(-15)).to_bits() == 257u);  // corner
    static_assert(ymd::math::cosh<8>(ymd::math::fixed<8, int32_t>::from_bits(-9)).to_bits() == 257u);  // corner
    static_assert(ymd::math::cosh<8>(ymd::math::fixed<8, int32_t>::from_bits(-8)).to_bits() == 256u);  // corner
    static_assert(ymd::math::cosh<8>(ymd::math::fixed<8, int32_t>::from_bits(-7)).to_bits() == 257u);  // corner
    static_assert(ymd::math::cosh<8>(ymd::math::fixed<8, int32_t>::from_bits(-5)).to_bits() == 257u);  // corner
    static_assert(ymd::math::cosh<8>(ymd::math::fixed<8, int32_t>::from_bits(-4)).to_bits() == 256u);  // corner
    static_assert(ymd::math::cosh<8>(ymd::math::fixed<8, int32_t>::from_bits(-3)).to_bits() == 257u);  // corner
    static_assert(ymd::math::cosh<8>(ymd::math::fixed<8, int32_t>::from_bits(-2)).to_bits() == 256u);  // corner
    static_assert(ymd::math::cosh<8>(ymd::math::fixed<8, int32_t>::from_bits(-1)).to_bits() == 257u);  // corner
    static_assert(ymd::math::cosh<8>(ymd::math::fixed<8, int32_t>::from_bits(0)).to_bits() == 256u);  // corner
    static_assert(ymd::math::cosh<8>(ymd::math::fixed<8, int32_t>::from_bits(1)).to_bits() == 257u);  // corner
    static_assert(ymd::math::cosh<8>(ymd::math::fixed<8, int32_t>::from_bits(2)).to_bits() == 256u);  // corner
    static_assert(ymd::math::cosh<8>(ymd::math::fixed<8, int32_t>::from_bits(3)).to_bits() == 257u);  // corner
    static_assert(ymd::math::cosh<8>(ymd::math::fixed<8, int32_t>::from_bits(4)).to_bits() == 256u);  // corner
    static_assert(ymd::math::cosh<8>(ymd::math::fixed<8, int32_t>::from_bits(5)).to_bits() == 257u);  // corner
    static_assert(ymd::math::cosh<8>(ymd::math::fixed<8, int32_t>::from_bits(7)).to_bits() == 257u);  // corner
    static_assert(ymd::math::cosh<8>(ymd::math::fixed<8, int32_t>::from_bits(8)).to_bits() == 256u);  // corner
    static_assert(ymd::math::cosh<8>(ymd::math::fixed<8, int32_t>::from_bits(9)).to_bits() == 257u);  // corner
    static_assert(ymd::math::cosh<8>(ymd::math::fixed<8, int32_t>::from_bits(15)).to_bits() == 257u);  // corner
    static_assert(ymd::math::cosh<8>(ymd::math::fixed<8, int32_t>::from_bits(16)).to_bits() == 257u);  // corner
    static_assert(ymd::math::cosh<8>(ymd::math::fixed<8, int32_t>::from_bits(17)).to_bits() == 257u);  // corner
    static_assert(ymd::math::cosh<8>(ymd::math::fixed<8, int32_t>::from_bits(31)).to_bits() == 258u);  // corner
    static_assert(ymd::math::cosh<8>(ymd::math::fixed<8, int32_t>::from_bits(32)).to_bits() == 258u);  // corner
    static_assert(ymd::math::cosh<8>(ymd::math::fixed<8, int32_t>::from_bits(33)).to_bits() == 259u);  // corner
    static_assert(ymd::math::cosh<8>(ymd::math::fixed<8, int32_t>::from_bits(63)).to_bits() == 264u);  // corner
    static_assert(ymd::math::cosh<8>(ymd::math::fixed<8, int32_t>::from_bits(64)).to_bits() == 265u);  // corner
    static_assert(ymd::math::cosh<8>(ymd::math::fixed<8, int32_t>::from_bits(65)).to_bits() == 264u);  // corner
    static_assert(ymd::math::cosh<8>(ymd::math::fixed<8, int32_t>::from_bits(127)).to_bits() == 288u);  // corner
    static_assert(ymd::math::cosh<8>(ymd::math::fixed<8, int32_t>::from_bits(128)).to_bits() == 289u);  // corner
    static_assert(ymd::math::cosh<8>(ymd::math::fixed<8, int32_t>::from_bits(129)).to_bits() == 289u);  // corner
    static_assert(ymd::math::cosh<8>(ymd::math::fixed<8, int32_t>::from_bits(177)).to_bits() == 320u);  // corner
    static_assert(ymd::math::cosh<8>(ymd::math::fixed<8, int32_t>::from_bits(178)).to_bits() == 321u);  // corner
    static_assert(ymd::math::cosh<8>(ymd::math::fixed<8, int32_t>::from_bits(4079)).to_bits() == 1064343499u);  // corner
    static_assert(ymd::math::cosh<8>(ymd::math::fixed<8, int32_t>::from_bits(4080)).to_bits() == 1068509222u);  // corner
    static_assert(ymd::math::cosh<8>(ymd::math::fixed<8, int32_t>::from_bits(4081)).to_bits() == 1072691249u);  // corner
    static_assert(ymd::math::tanh<8>(ymd::math::fixed<8, int32_t>::from_bits(-2040)).to_bits() == -254);  // corner
    static_assert(ymd::math::tanh<8>(ymd::math::fixed<8, int32_t>::from_bits(-2039)).to_bits() == -254);  // corner
    static_assert(ymd::math::tanh<8>(ymd::math::fixed<8, int32_t>::from_bits(-2038)).to_bits() == -254);  // corner
    static_assert(ymd::math::tanh<8>(ymd::math::fixed<8, int32_t>::from_bits(-178)).to_bits() == -152);  // corner
    static_assert(ymd::math::tanh<8>(ymd::math::fixed<8, int32_t>::from_bits(-177)).to_bits() == -152);  // corner
    static_assert(ymd::math::tanh<8>(ymd::math::fixed<8, int32_t>::from_bits(-129)).to_bits() == -118);  // corner
    static_assert(ymd::math::tanh<8>(ymd::math::fixed<8, int32_t>::from_bits(-128)).to_bits() == -116);  // corner
    static_assert(ymd::math::tanh<8>(ymd::math::fixed<8, int32_t>::from_bits(-127)).to_bits() == -116);  // corner
    static_assert(ymd::math::tanh<8>(ymd::math::fixed<8, int32_t>::from_bits(-65)).to_bits() == -62);  // corner
    static_assert(ymd::math::tanh<8>(ymd::math::fixed<8, int32_t>::from_bits(-64)).to_bits() == -62);  // corner
    static_assert(ymd::math::tanh<8>(ymd::math::fixed<8, int32_t>::from_bits(-63)).to_bits() == -60);  // corner
    static_assert(ymd::math::tanh<8>(ymd::math::fixed<8, int32_t>::from_bits(-33)).to_bits() == -32);  // corner
    static_assert(ymd::math::tanh<8>(ymd::math::fixed<8, int32_t>::from_bits(-32)).to_bits() == -30);  // corner
    static_assert(ymd::math::tanh<8>(ymd::math::fixed<8, int32_t>::from_bits(-31)).to_bits() == -30);  // corner
    static_assert(ymd::math::tanh<8>(ymd::math::fixed<8, int32_t>::from_bits(-17)).to_bits() == -16);  // corner
    static_assert(ymd::math::tanh<8>(ymd::math::fixed<8, int32_t>::from_bits(-16)).to_bits() == -14);  // corner
    static_assert(ymd::math::tanh<8>(ymd::math::fixed<8, int32_t>::from_bits(-15)).to_bits() == -14);  // corner
    static_assert(ymd::math::tanh<8>(ymd::math::fixed<8, int32_t>::from_bits(-9)).to_bits() == -8);  // corner
    static_assert(ymd::math::tanh<8>(ymd::math::fixed<8, int32_t>::from_bits(-8)).to_bits() == -6);  // corner
    static_assert(ymd::math::tanh<8>(ymd::math::fixed<8, int32_t>::from_bits(-7)).to_bits() == -6);  // corner
    static_assert(ymd::math::tanh<8>(ymd::math::fixed<8, int32_t>::from_bits(-5)).to_bits() == -4);  // corner
    static_assert(ymd::math::tanh<8>(ymd::math::fixed<8, int32_t>::from_bits(-4)).to_bits() == -2);  // corner
    static_assert(ymd::math::tanh<8>(ymd::math::fixed<8, int32_t>::from_bits(-3)).to_bits() == -2);  // corner
    static_assert(ymd::math::tanh<8>(ymd::math::fixed<8, int32_t>::from_bits(-2)).to_bits() == 0);  // corner
    static_assert(ymd::math::tanh<8>(ymd::math::fixed<8, int32_t>::from_bits(-1)).to_bits() == 0);  // corner
    static_assert(ymd::math::tanh<8>(ymd::math::fixed<8, int32_t>::from_bits(0)).to_bits() == 0);  // corner
    static_assert(ymd::math::tanh<8>(ymd::math::fixed<8, int32_t>::from_bits(1)).to_bits() == 2);  // corner
    static_assert(ymd::math::tanh<8>(ymd::math::fixed<8, int32_t>::from_bits(2)).to_bits() == 4);  // corner
    static_assert(ymd::math::tanh<8>(ymd::math::fixed<8, int32_t>::from_bits(3)).to_bits() == 4);  // corner
    static_assert(ymd::math::tanh<8>(ymd::math::fixed<8, int32_t>::from_bits(4)).to_bits() == 6);  // corner
    static_assert(ymd::math::tanh<8>(ymd::math::fixed<8, int32_t>::from_bits(5)).to_bits() == 6);  // corner
    static_assert(ymd::math::tanh<8>(ymd::math::fixed<8, int32_t>::from_bits(7)).to_bits() == 8);  // corner
    static_assert(ymd::math::tanh<8>(ymd::math::fixed<8, int32_t>::from_bits(8)).to_bits() == 10);  // corner
    static_assert(ymd::math::tanh<8>(ymd::math::fixed<8, int32_t>::from_bits(9)).to_bits() == 10);  // corner
    static_assert(ymd::math::tanh<8>(ymd::math::fixed<8, int32_t>::from_bits(15)).to_bits() == 16);  // corner
    static_assert(ymd::math::tanh<8>(ymd::math::fixed<8, int32_t>::from_bits(16)).to_bits() == 18);  // corner
    static_assert(ymd::math::tanh<8>(ymd::math::fixed<8, int32_t>::from_bits(17)).to_bits() == 18);  // corner
    static_assert(ymd::math::tanh<8>(ymd::math::fixed<8, int32_t>::from_bits(31)).to_bits() == 32);  // corner
    static_assert(ymd::math::tanh<8>(ymd::math::fixed<8, int32_t>::from_bits(32)).to_bits() == 34);  // corner
    static_assert(ymd::math::tanh<8>(ymd::math::fixed<8, int32_t>::from_bits(33)).to_bits() == 34);  // corner
    static_assert(ymd::math::tanh<8>(ymd::math::fixed<8, int32_t>::from_bits(63)).to_bits() == 64);  // corner
    static_assert(ymd::math::tanh<8>(ymd::math::fixed<8, int32_t>::from_bits(64)).to_bits() == 64);  // corner
    static_assert(ymd::math::tanh<8>(ymd::math::fixed<8, int32_t>::from_bits(65)).to_bits() == 64);  // corner
    static_assert(ymd::math::tanh<8>(ymd::math::fixed<8, int32_t>::from_bits(127)).to_bits() == 118);  // corner
    static_assert(ymd::math::tanh<8>(ymd::math::fixed<8, int32_t>::from_bits(128)).to_bits() == 120);  // corner
    static_assert(ymd::math::tanh<8>(ymd::math::fixed<8, int32_t>::from_bits(129)).to_bits() == 120);  // corner
    static_assert(ymd::math::tanh<8>(ymd::math::fixed<8, int32_t>::from_bits(177)).to_bits() == 154);  // corner
    static_assert(ymd::math::tanh<8>(ymd::math::fixed<8, int32_t>::from_bits(178)).to_bits() == 154);  // corner
    static_assert(ymd::math::tanh<8>(ymd::math::fixed<8, int32_t>::from_bits(2038)).to_bits() == 256);  // corner
    static_assert(ymd::math::tanh<8>(ymd::math::fixed<8, int32_t>::from_bits(2039)).to_bits() == 256);  // corner
    static_assert(ymd::math::tanh<8>(ymd::math::fixed<8, int32_t>::from_bits(2040)).to_bits() == 256);  // corner
    static_assert(ymd::math::sigmoid<8>(ymd::math::fixed<8, int32_t>::from_bits(-4081)).to_bits() == 0u);  // corner
    static_assert(ymd::math::sigmoid<8>(ymd::math::fixed<8, int32_t>::from_bits(-4080)).to_bits() == 0u);  // corner
    static_assert(ymd::math::sigmoid<8>(ymd::math::fixed<8, int32_t>::from_bits(-4079)).to_bits() == 0u);  // corner
    static_assert(ymd::math::sigmoid<8>(ymd::math::fixed<8, int32_t>::from_bits(-178)).to_bits() == 85u);  // corner
    static_assert(ymd::math::sigmoid<8>(ymd::math::fixed<8, int32_t>::from_bits(-177)).to_bits() == 85u);  // corner
    static_assert(ymd::math::sigmoid<8>(ymd::math::fixed<8, int32_t>::from_bits(-129)).to_bits() == 96u);  // corner
    static_assert(ymd::math::sigmoid<8>(ymd::math::fixed<8, int32_t>::from_bits(-128)).to_bits() == 96u);  // corner
    static_assert(ymd::math::sigmoid<8>(ymd::math::fixed<8, int32_t>::from_bits(-127)).to_bits() == 96u);  // corner
    static_assert(ymd::math::sigmoid<8>(ymd::math::fixed<8, int32_t>::from_bits(-65)).to_bits() == 111u);  // corner
    static_assert(ymd::math::sigmoid<8>(ymd::math::fixed<8, int32_t>::from_bits(-64)).to_bits() == 111u);  // corner
    static_assert(ymd::math::sigmoid<8>(ymd::math::fixed<8, int32_t>::from_bits(-63)).to_bits() == 112u);  // corner
    static_assert(ymd::math::sigmoid<8>(ymd::math::fixed<8, int32_t>::from_bits(-33)).to_bits() == 119u);  // corner
    static_assert(ymd::math::sigmoid<8>(ymd::math::fixed<8, int32_t>::from_bits(-32)).to_bits() == 119u);  // corner
    static_assert(ymd::math::sigmoid<8>(ymd::math::fixed<8, int32_t>::from_bits(-31)).to_bits() == 120u);  // corner
    static_assert(ymd::math::sigmoid<8>(ymd::math::fixed<8, int32_t>::from_bits(-17)).to_bits() == 123u);  // corner
    static_assert(ymd::math::sigmoid<8>(ymd::math::fixed<8, int32_t>::from_bits(-16)).to_bits() == 123u);  // corner
    static_assert(ymd::math::sigmoid<8>(ymd::math::fixed<8, int32_t>::from_bits(-15)).to_bits() == 124u);  // corner
    static_assert(ymd::math::sigmoid<8>(ymd::math::fixed<8, int32_t>::from_bits(-9)).to_bits() == 125u);  // corner
    static_assert(ymd::math::sigmoid<8>(ymd::math::fixed<8, int32_t>::from_bits(-8)).to_bits() == 125u);  // corner
    static_assert(ymd::math::sigmoid<8>(ymd::math::fixed<8, int32_t>::from_bits(-7)).to_bits() == 126u);  // corner
    static_assert(ymd::math::sigmoid<8>(ymd::math::fixed<8, int32_t>::from_bits(-5)).to_bits() == 126u);  // corner
    static_assert(ymd::math::sigmoid<8>(ymd::math::fixed<8, int32_t>::from_bits(-4)).to_bits() == 126u);  // corner
    static_assert(ymd::math::sigmoid<8>(ymd::math::fixed<8, int32_t>::from_bits(-3)).to_bits() == 127u);  // corner
    static_assert(ymd::math::sigmoid<8>(ymd::math::fixed<8, int32_t>::from_bits(-2)).to_bits() == 127u);  // corner
    static_assert(ymd::math::sigmoid<8>(ymd::math::fixed<8, int32_t>::from_bits(-1)).to_bits() == 127u);  // corner
    static_assert(ymd::math::sigmoid<8>(ymd::math::fixed<8, int32_t>::from_bits(0)).to_bits() == 128u);  // corner
    static_assert(ymd::math::sigmoid<8>(ymd::math::fixed<8, int32_t>::from_bits(1)).to_bits() == 128u);  // corner
    static_assert(ymd::math::sigmoid<8>(ymd::math::fixed<8, int32_t>::from_bits(2)).to_bits() == 128u);  // corner
    static_assert(ymd::math::sigmoid<8>(ymd::math::fixed<8, int32_t>::from_bits(3)).to_bits() == 128u);  // corner
    static_assert(ymd::math::sigmoid<8>(ymd::math::fixed<8, int32_t>::from_bits(4)).to_bits() == 128u);  // corner
    static_assert(ymd::math::sigmoid<8>(ymd::math::fixed<8, int32_t>::from_bits(5)).to_bits() == 129u);  // corner
    static_assert(ymd::math::sigmoid<8>(ymd::math::fixed<8, int32_t>::from_bits(7)).to_bits() == 129u);  // corner
    static_assert(ymd::math::sigmoid<8>(ymd::math::fixed<8, int32_t>::from_bits(8)).to_bits() == 129u);  // corner
    static_assert(ymd::math::sigmoid<8>(ymd::math::fixed<8, int32_t>::from_bits(9)).to_bits() == 130u);  // corner
    static_assert(ymd::math::sigmoid<8>(ymd::math::fixed<8, int32_t>::from_bits(15)).to_bits() == 131u);  // corner
    static_assert(ymd::math::sigmoid<8>(ymd::math::fixed<8, int32_t>::from_bits(16)).to_bits() == 131u);  // corner
    static_assert(ymd::math::sigmoid<8>(ymd::math::fixed<8, int32_t>::from_bits(17)).to_bits() == 132u);  // corner
    static_assert(ymd::math::sigmoid<8>(ymd::math::fixed<8, int32_t>::from_bits(31)).to_bits() == 135u);  // corner
    static_assert(ymd::math::sigmoid<8>(ymd::math::fixed<8, int32_t>::from_bits(32)).to_bits() == 135u);  // corner
    static_assert(ymd::math::sigmoid<8>(ymd::math::fixed<8, int32_t>::from_bits(33)).to_bits() == 135u);  // corner
    static_assert(ymd::math::sigmoid<8>(ymd::math::fixed<8, int32_t>::from_bits(63)).to_bits() == 143u);  // corner
    static_assert(ymd::math::sigmoid<8>(ymd::math::fixed<8, int32_t>::from_bits(64)).to_bits() == 143u);  // corner
    static_assert(ymd::math::sigmoid<8>(ymd::math::fixed<8, int32_t>::from_bits(65)).to_bits() == 144u);  // corner
    static_assert(ymd::math::sigmoid<8>(ymd::math::fixed<8, int32_t>::from_bits(127)).to_bits() == 158u);  // corner
    static_assert(ymd::math::sigmoid<8>(ymd::math::fixed<8, int32_t>::from_bits(128)).to_bits() == 159u);  // corner
    static_assert(ymd::math::sigmoid<8>(ymd::math::fixed<8, int32_t>::from_bits(129)).to_bits() == 159u);  // corner
    static_assert(ymd::math::sigmoid<8>(ymd::math::fixed<8, int32_t>::from_bits(177)).to_bits() == 170u);  // corner
    static_assert(ymd::math::sigmoid<8>(ymd::math::fixed<8, int32_t>::from_bits(178)).to_bits() == 170u);  // corner
    static_assert(ymd::math::sigmoid<8>(ymd::math::fixed<8, int32_t>::from_bits(4079)).to_bits() == 255u);  // corner
    static_assert(ymd::math::sigmoid<8>(ymd::math::fixed<8, int32_t>::from_bits(4080)).to_bits() == 255u);  // corner
    static_assert(ymd::math::sigmoid<8>(ymd::math::fixed<8, int32_t>::from_bits(4081)).to_bits() == 255u);  // corner
    static_assert(ymd::math::artanh<8>(ymd::math::fixed<8, int32_t>::from_bits(-127)).to_bits() == -138);  // corner
    static_assert(ymd::math::artanh<8>(ymd::math::fixed<8, int32_t>::from_bits(-126)).to_bits() == -137);  // corner
    static_assert(ymd::math::artanh<8>(ymd::math::fixed<8, int32_t>::from_bits(-125)).to_bits() == -136);  // corner
    static_assert(ymd::math::artanh<8>(ymd::math::fixed<8, int32_t>::from_bits(-65)).to_bits() == -66);  // corner
    static_assert(ymd::math::artanh<8>(ymd::math::fixed<8, int32_t>::from_bits(-64)).to_bits() == -65);  // corner
    static_assert(ymd::math::artanh<8>(ymd::math::fixed<8, int32_t>::from_bits(-63)).to_bits() == -65);  // corner
    static_assert(ymd::math::artanh<8>(ymd::math::fixed<8, int32_t>::from_bits(-33)).to_bits() == -33);  // corner
    static_assert(ymd::math::artanh<8>(ymd::math::fixed<8, int32_t>::from_bits(-32)).to_bits() == -32);  // corner
    static_assert(ymd::math::artanh<8>(ymd::math::fixed<8, int32_t>::from_bits(-31)).to_bits() == -31);  // corner
    static_assert(ymd::math::artanh<8>(ymd::math::fixed<8, int32_t>::from_bits(-17)).to_bits() == -17);  // corner
    static_assert(ymd::math::artanh<8>(ymd::math::fixed<8, int32_t>::from_bits(-16)).to_bits() == -16);  // corner
    static_assert(ymd::math::artanh<8>(ymd::math::fixed<8, int32_t>::from_bits(-15)).to_bits() == -15);  // corner
    static_assert(ymd::math::artanh<8>(ymd::math::fixed<8, int32_t>::from_bits(-9)).to_bits() == -9);  // corner
    static_assert(ymd::math::artanh<8>(ymd::math::fixed<8, int32_t>::from_bits(-8)).to_bits() == -8);  // corner
    static_assert(ymd::math::artanh<8>(ymd::math::fixed<8, int32_t>::from_bits(-7)).to_bits() == -7);  // corner
    static_assert(ymd::math::artanh<8>(ymd::math::fixed<8, int32_t>::from_bits(-5)).to_bits() == -5);  // corner
    static_assert(ymd::math::artanh<8>(ymd::math::fixed<8, int32_t>::from_bits(-4)).to_bits() == -4);  // corner
    static_assert(ymd::math::artanh<8>(ymd::math::fixed<8, int32_t>::from_bits(-3)).to_bits() == -3);  // corner
    static_assert(ymd::math::artanh<8>(ymd::math::fixed<8, int32_t>::from_bits(-2)).to_bits() == -2);  // corner
    static_assert(ymd::math::artanh<8>(ymd::math::fixed<8, int32_t>::from_bits(-1)).to_bits() == -1);  // corner
    static_assert(ymd::math::artanh<8>(ymd::math::fixed<8, int32_t>::from_bits(0)).to_bits() == 0);  // corner
    static_assert(ymd::math::artanh<8>(ymd::math::fixed<8, int32_t>::from_bits(1)).to_bits() == 1);  // corner
    static_assert(ymd::math::artanh<8>(ymd::math::fixed<8, int32_t>::from_bits(2)).to_bits() == 2);  // corner
    static_assert(ymd::math::artanh<8>(ymd::math::fixed<8, int32_t>::from_bits(3)).to_bits() == 3);  // corner
    static_assert(ymd::math::artanh<8>(ymd::math::fixed<8, int32_t>::from_bits(4)).to_bits() == 4);  // corner
    static_assert(ymd::math::artanh<8>(ymd::math::fixed<8, int32_t>::from_bits(5)).to_bits() == 5);  // corner
    static_assert(ymd::math::artanh<8>(ymd::math::fixed<8, int32_t>::from_bits(7)).to_bits() == 7);  // corner
    static_assert(ymd::math::artanh<8>(ymd::math::fixed<8, int32_t>::from_bits(8)).to_bits() == 8);  // corner
    static_assert(ymd::math::artanh<8>(ymd::math::fixed<8, int32_t>::from_bits(9)).to_bits() == 9);  // corner
    static_assert(ymd::math::artanh<8>(ymd::math::fixed<8, int32_t>::from_bits(15)).to_bits() == 15);  // corner
    static_assert(ymd::math::artanh<8>(ymd::math::fixed<8, int32_t>::from_bits(16)).to_bits() == 16);  // corner
    static_assert(ymd::math::artanh<8>(ymd::math::fixed<8, int32_t>::from_bits(17)).to_bits() == 17);  // corner
    static_assert(ymd::math::artanh<8>(ymd::math::fixed<8, int32_t>::from_bits(31)).to_bits() == 31);  // corner
    static_assert(ymd::math::artanh<8>(ymd::math::fixed<8, int32_t>::from_bits(32)).to_bits() == 32);  // corner
    static_assert(ymd::math::artanh<8>(ymd::math::fixed<8, int32_t>::from_bits(33)).to_bits() == 33);  // corner
    static_assert(ymd::math::artanh<8>(ymd::math::fixed<8, int32_t>::from_bits(63)).to_bits() == 64);  // corner
    static_assert(ymd::math::artanh<8>(ymd::math::fixed<8, int32_t>::from_bits(64)).to_bits() == 65);  // corner
    static_assert(ymd::math::artanh<8>(ymd::math::fixed<8, int32_t>::from_bits(65)).to_bits() == 66);  // corner
    static_assert(ymd::math::artanh<8>(ymd::math::fixed<8, int32_t>::from_bits(125)).to_bits() == 136);  // corner
    static_assert(ymd::math::artanh<8>(ymd::math::fixed<8, int32_t>::from_bits(126)).to_bits() == 137);  // corner
    static_assert(ymd::math::artanh<8>(ymd::math::fixed<8, int32_t>::from_bits(127)).to_bits() == 139);  // corner
    static_assert(ymd::math::arsinh<8>(ymd::math::fixed<8, int32_t>::from_bits(-65536)).to_bits() == -1597);  // corner
    static_assert(ymd::math::arsinh<8>(ymd::math::fixed<8, int32_t>::from_bits(-65535)).to_bits() == -1596);  // corner
    static_assert(ymd::math::arsinh<8>(ymd::math::fixed<8, int32_t>::from_bits(-65534)).to_bits() == -1596);  // corner
    static_assert(ymd::math::arsinh<8>(ymd::math::fixed<8, int32_t>::from_bits(-178)).to_bits() == -165);  // corner
    static_assert(ymd::math::arsinh<8>(ymd::math::fixed<8, int32_t>::from_bits(-177)).to_bits() == -164);  // corner
    static_assert(ymd::math::arsinh<8>(ymd::math::fixed<8, int32_t>::from_bits(-129)).to_bits() == -123);  // corner
    static_assert(ymd::math::arsinh<8>(ymd::math::fixed<8, int32_t>::from_bits(-128)).to_bits() == -122);  // corner
    static_assert(ymd::math::arsinh<8>(ymd::math::fixed<8, int32_t>::from_bits(-127)).to_bits() == -121);  // corner
    static_assert(ymd::math::arsinh<8>(ymd::math::fixed<8, int32_t>::from_bits(-65)).to_bits() == -64);  // corner
    static_assert(ymd::math::arsinh<8>(ymd::math::fixed<8, int32_t>::from_bits(-64)).to_bits() == -63);  // corner
    static_assert(ymd::math::arsinh<8>(ymd::math::fixed<8, int32_t>::from_bits(-63)).to_bits() == -61);  // corner
    static_assert(ymd::math::arsinh<8>(ymd::math::fixed<8, int32_t>::from_bits(-33)).to_bits() == -32);  // corner
    static_assert(ymd::math::arsinh<8>(ymd::math::fixed<8, int32_t>::from_bits(-32)).to_bits() == -31);  // corner
    static_assert(ymd::math::arsinh<8>(ymd::math::fixed<8, int32_t>::from_bits(-31)).to_bits() == -30);  // corner
    static_assert(ymd::math::arsinh<8>(ymd::math::fixed<8, int32_t>::from_bits(-17)).to_bits() == -16);  // corner
    static_assert(ymd::math::arsinh<8>(ymd::math::fixed<8, int32_t>::from_bits(-16)).to_bits() == -15);  // corner
    static_assert(ymd::math::arsinh<8>(ymd::math::fixed<8, int32_t>::from_bits(-15)).to_bits() == -14);  // corner
    static_assert(ymd::math::arsinh<8>(ymd::math::fixed<8, int32_t>::from_bits(-9)).to_bits() == -8);  // corner
    static_assert(ymd::math::arsinh<8>(ymd::math::fixed<8, int32_t>::from_bits(-8)).to_bits() == -7);  // corner
    static_assert(ymd::math::arsinh<8>(ymd::math::fixed<8, int32_t>::from_bits(-7)).to_bits() == -6);  // corner
    static_assert(ymd::math::arsinh<8>(ymd::math::fixed<8, int32_t>::from_bits(-5)).to_bits() == -4);  // corner
    static_assert(ymd::math::arsinh<8>(ymd::math::fixed<8, int32_t>::from_bits(-4)).to_bits() == -3);  // corner
    static_assert(ymd::math::arsinh<8>(ymd::math::fixed<8, int32_t>::from_bits(-3)).to_bits() == -2);  // corner
    static_assert(ymd::math::arsinh<8>(ymd::math::fixed<8, int32_t>::from_bits(-2)).to_bits() == -1);  // corner
    static_assert(ymd::math::arsinh<8>(ymd::math::fixed<8, int32_t>::from_bits(-1)).to_bits() == 0);  // corner
    static_assert(ymd::math::arsinh<8>(ymd::math::fixed<8, int32_t>::from_bits(0)).to_bits() == 0);  // corner
    static_assert(ymd::math::arsinh<8>(ymd::math::fixed<8, int32_t>::from_bits(1)).to_bits() == 0);  // corner
    static_assert(ymd::math::arsinh<8>(ymd::math::fixed<8, int32_t>::from_bits(2)).to_bits() == 1);  // corner
    static_assert(ymd::math::arsinh<8>(ymd::math::fixed<8, int32_t>::from_bits(3)).to_bits() == 2);  // corner
    static_assert(ymd::math::arsinh<8>(ymd::math::fixed<8, int32_t>::from_bits(4)).to_bits() == 3);  // corner
    static_assert(ymd::math::arsinh<8>(ymd::math::fixed<8, int32_t>::from_bits(5)).to_bits() == 4);  // corner
    static_assert(ymd::math::arsinh<8>(ymd::math::fixed<8, int32_t>::from_bits(7)).to_bits() == 6);  // corner
    static_assert(ymd::math::arsinh<8>(ymd::math::fixed<8, int32_t>::from_bits(8)).to_bits() == 7);  // corner
    static_assert(ymd::math::arsinh<8>(ymd::math::fixed<8, int32_t>::from_bits(9)).to_bits() == 8);  // corner
    static_assert(ymd::math::arsinh<8>(ymd::math::fixed<8, int32_t>::from_bits(15)).to_bits() == 14);  // corner
    static_assert(ymd::math::arsinh<8>(ymd::math::fixed<8, int32_t>::from_bits(16)).to_bits() == 15);  // corner
    static_assert(ymd::math::arsinh<8>(ymd::math::fixed<8, int32_t>::from_bits(17)).to_bits() == 16);  // corner
    static_assert(ymd::math::arsinh<8>(ymd::math::fixed<8, int32_t>::from_bits(31)).to_bits() == 30);  // corner
    static_assert(ymd::math::arsinh<8>(ymd::math::fixed<8, int32_t>::from_bits(32)).to_bits() == 31);  // corner
    static_assert(ymd::math::arsinh<8>(ymd::math::fixed<8, int32_t>::from_bits(33)).to_bits() == 32);  // corner
    static_assert(ymd::math::arsinh<8>(ymd::math::fixed<8, int32_t>::from_bits(63)).to_bits() == 61);  // corner
    static_assert(ymd::math::arsinh<8>(ymd::math::fixed<8, int32_t>::from_bits(64)).to_bits() == 63);  // corner
    static_assert(ymd::math::arsinh<8>(ymd::math::fixed<8, int32_t>::from_bits(65)).to_bits() == 64);  // corner
    static_assert(ymd::math::arsinh<8>(ymd::math::fixed<8, int32_t>::from_bits(127)).to_bits() == 121);  // corner
    static_assert(ymd::math::arsinh<8>(ymd::math::fixed<8, int32_t>::from_bits(128)).to_bits() == 122);  // corner
    static_assert(ymd::math::arsinh<8>(ymd::math::fixed<8, int32_t>::from_bits(129)).to_bits() == 123);  // corner
    static_assert(ymd::math::arsinh<8>(ymd::math::fixed<8, int32_t>::from_bits(177)).to_bits() == 164);  // corner
    static_assert(ymd::math::arsinh<8>(ymd::math::fixed<8, int32_t>::from_bits(178)).to_bits() == 165);  // corner
    static_assert(ymd::math::arsinh<8>(ymd::math::fixed<8, int32_t>::from_bits(65534)).to_bits() == 1596);  // corner
    static_assert(ymd::math::arsinh<8>(ymd::math::fixed<8, int32_t>::from_bits(65535)).to_bits() == 1596);  // corner
    static_assert(ymd::math::arsinh<8>(ymd::math::fixed<8, int32_t>::from_bits(65536)).to_bits() == 1597);  // corner

// ============ 派生<12> ============
    static_assert(ymd::math::sinh<12>(ymd::math::fixed<12, int32_t>::from_bits(-53943)).to_bits() == -1073614382);  // corner
    static_assert(ymd::math::sinh<12>(ymd::math::fixed<12, int32_t>::from_bits(-53942)).to_bits() == -1073352301);  // corner
    static_assert(ymd::math::sinh<12>(ymd::math::fixed<12, int32_t>::from_bits(-53941)).to_bits() == -1073090285);  // corner
    static_assert(ymd::math::sinh<12>(ymd::math::fixed<12, int32_t>::from_bits(-2839)).to_bits() == -3072);  // corner
    static_assert(ymd::math::sinh<12>(ymd::math::fixed<12, int32_t>::from_bits(-2838)).to_bits() == -3071);  // corner
    static_assert(ymd::math::sinh<12>(ymd::math::fixed<12, int32_t>::from_bits(-2049)).to_bits() == -2136);  // corner
    static_assert(ymd::math::sinh<12>(ymd::math::fixed<12, int32_t>::from_bits(-2048)).to_bits() == -2134);  // corner
    static_assert(ymd::math::sinh<12>(ymd::math::fixed<12, int32_t>::from_bits(-2047)).to_bits() == -2134);  // corner
    static_assert(ymd::math::sinh<12>(ymd::math::fixed<12, int32_t>::from_bits(-1025)).to_bits() == -1036);  // corner
    static_assert(ymd::math::sinh<12>(ymd::math::fixed<12, int32_t>::from_bits(-1024)).to_bits() == -1035);  // corner
    static_assert(ymd::math::sinh<12>(ymd::math::fixed<12, int32_t>::from_bits(-1023)).to_bits() == -1034);  // corner
    static_assert(ymd::math::sinh<12>(ymd::math::fixed<12, int32_t>::from_bits(-513)).to_bits() == -515);  // corner
    static_assert(ymd::math::sinh<12>(ymd::math::fixed<12, int32_t>::from_bits(-512)).to_bits() == -513);  // corner
    static_assert(ymd::math::sinh<12>(ymd::math::fixed<12, int32_t>::from_bits(-511)).to_bits() == -512);  // corner
    static_assert(ymd::math::sinh<12>(ymd::math::fixed<12, int32_t>::from_bits(-257)).to_bits() == -257);  // corner
    static_assert(ymd::math::sinh<12>(ymd::math::fixed<12, int32_t>::from_bits(-256)).to_bits() == -256);  // corner
    static_assert(ymd::math::sinh<12>(ymd::math::fixed<12, int32_t>::from_bits(-255)).to_bits() == -255);  // corner
    static_assert(ymd::math::sinh<12>(ymd::math::fixed<12, int32_t>::from_bits(-129)).to_bits() == -129);  // corner
    static_assert(ymd::math::sinh<12>(ymd::math::fixed<12, int32_t>::from_bits(-128)).to_bits() == -128);  // corner
    static_assert(ymd::math::sinh<12>(ymd::math::fixed<12, int32_t>::from_bits(-127)).to_bits() == -127);  // corner
    static_assert(ymd::math::sinh<12>(ymd::math::fixed<12, int32_t>::from_bits(-65)).to_bits() == -65);  // corner
    static_assert(ymd::math::sinh<12>(ymd::math::fixed<12, int32_t>::from_bits(-64)).to_bits() == -64);  // corner
    static_assert(ymd::math::sinh<12>(ymd::math::fixed<12, int32_t>::from_bits(-63)).to_bits() == -63);  // corner
    static_assert(ymd::math::sinh<12>(ymd::math::fixed<12, int32_t>::from_bits(-33)).to_bits() == -33);  // corner
    static_assert(ymd::math::sinh<12>(ymd::math::fixed<12, int32_t>::from_bits(-32)).to_bits() == -32);  // corner
    static_assert(ymd::math::sinh<12>(ymd::math::fixed<12, int32_t>::from_bits(-31)).to_bits() == -31);  // corner
    static_assert(ymd::math::sinh<12>(ymd::math::fixed<12, int32_t>::from_bits(-17)).to_bits() == -17);  // corner
    static_assert(ymd::math::sinh<12>(ymd::math::fixed<12, int32_t>::from_bits(-16)).to_bits() == -16);  // corner
    static_assert(ymd::math::sinh<12>(ymd::math::fixed<12, int32_t>::from_bits(-15)).to_bits() == -15);  // corner
    static_assert(ymd::math::sinh<12>(ymd::math::fixed<12, int32_t>::from_bits(-9)).to_bits() == -9);  // corner
    static_assert(ymd::math::sinh<12>(ymd::math::fixed<12, int32_t>::from_bits(-8)).to_bits() == -8);  // corner
    static_assert(ymd::math::sinh<12>(ymd::math::fixed<12, int32_t>::from_bits(-7)).to_bits() == -7);  // corner
    static_assert(ymd::math::sinh<12>(ymd::math::fixed<12, int32_t>::from_bits(-5)).to_bits() == -5);  // corner
    static_assert(ymd::math::sinh<12>(ymd::math::fixed<12, int32_t>::from_bits(-4)).to_bits() == -4);  // corner
    static_assert(ymd::math::sinh<12>(ymd::math::fixed<12, int32_t>::from_bits(-3)).to_bits() == -3);  // corner
    static_assert(ymd::math::sinh<12>(ymd::math::fixed<12, int32_t>::from_bits(-2)).to_bits() == -2);  // corner
    static_assert(ymd::math::sinh<12>(ymd::math::fixed<12, int32_t>::from_bits(-1)).to_bits() == -1);  // corner
    static_assert(ymd::math::sinh<12>(ymd::math::fixed<12, int32_t>::from_bits(0)).to_bits() == 0);  // corner
    static_assert(ymd::math::sinh<12>(ymd::math::fixed<12, int32_t>::from_bits(1)).to_bits() == 1);  // corner
    static_assert(ymd::math::sinh<12>(ymd::math::fixed<12, int32_t>::from_bits(2)).to_bits() == 2);  // corner
    static_assert(ymd::math::sinh<12>(ymd::math::fixed<12, int32_t>::from_bits(3)).to_bits() == 3);  // corner
    static_assert(ymd::math::sinh<12>(ymd::math::fixed<12, int32_t>::from_bits(4)).to_bits() == 4);  // corner
    static_assert(ymd::math::sinh<12>(ymd::math::fixed<12, int32_t>::from_bits(5)).to_bits() == 5);  // corner
    static_assert(ymd::math::sinh<12>(ymd::math::fixed<12, int32_t>::from_bits(7)).to_bits() == 7);  // corner
    static_assert(ymd::math::sinh<12>(ymd::math::fixed<12, int32_t>::from_bits(8)).to_bits() == 8);  // corner
    static_assert(ymd::math::sinh<12>(ymd::math::fixed<12, int32_t>::from_bits(9)).to_bits() == 9);  // corner
    static_assert(ymd::math::sinh<12>(ymd::math::fixed<12, int32_t>::from_bits(15)).to_bits() == 15);  // corner
    static_assert(ymd::math::sinh<12>(ymd::math::fixed<12, int32_t>::from_bits(16)).to_bits() == 16);  // corner
    static_assert(ymd::math::sinh<12>(ymd::math::fixed<12, int32_t>::from_bits(17)).to_bits() == 17);  // corner
    static_assert(ymd::math::sinh<12>(ymd::math::fixed<12, int32_t>::from_bits(31)).to_bits() == 31);  // corner
    static_assert(ymd::math::sinh<12>(ymd::math::fixed<12, int32_t>::from_bits(32)).to_bits() == 32);  // corner
    static_assert(ymd::math::sinh<12>(ymd::math::fixed<12, int32_t>::from_bits(33)).to_bits() == 33);  // corner
    static_assert(ymd::math::sinh<12>(ymd::math::fixed<12, int32_t>::from_bits(63)).to_bits() == 63);  // corner
    static_assert(ymd::math::sinh<12>(ymd::math::fixed<12, int32_t>::from_bits(64)).to_bits() == 64);  // corner
    static_assert(ymd::math::sinh<12>(ymd::math::fixed<12, int32_t>::from_bits(65)).to_bits() == 65);  // corner
    static_assert(ymd::math::sinh<12>(ymd::math::fixed<12, int32_t>::from_bits(127)).to_bits() == 127);  // corner
    static_assert(ymd::math::sinh<12>(ymd::math::fixed<12, int32_t>::from_bits(128)).to_bits() == 128);  // corner
    static_assert(ymd::math::sinh<12>(ymd::math::fixed<12, int32_t>::from_bits(129)).to_bits() == 129);  // corner
    static_assert(ymd::math::sinh<12>(ymd::math::fixed<12, int32_t>::from_bits(255)).to_bits() == 255);  // corner
    static_assert(ymd::math::sinh<12>(ymd::math::fixed<12, int32_t>::from_bits(256)).to_bits() == 256);  // corner
    static_assert(ymd::math::sinh<12>(ymd::math::fixed<12, int32_t>::from_bits(257)).to_bits() == 257);  // corner
    static_assert(ymd::math::sinh<12>(ymd::math::fixed<12, int32_t>::from_bits(511)).to_bits() == 512);  // corner
    static_assert(ymd::math::sinh<12>(ymd::math::fixed<12, int32_t>::from_bits(512)).to_bits() == 513);  // corner
    static_assert(ymd::math::sinh<12>(ymd::math::fixed<12, int32_t>::from_bits(513)).to_bits() == 515);  // corner
    static_assert(ymd::math::sinh<12>(ymd::math::fixed<12, int32_t>::from_bits(1023)).to_bits() == 1034);  // corner
    static_assert(ymd::math::sinh<12>(ymd::math::fixed<12, int32_t>::from_bits(1024)).to_bits() == 1035);  // corner
    static_assert(ymd::math::sinh<12>(ymd::math::fixed<12, int32_t>::from_bits(1025)).to_bits() == 1036);  // corner
    static_assert(ymd::math::sinh<12>(ymd::math::fixed<12, int32_t>::from_bits(2047)).to_bits() == 2134);  // corner
    static_assert(ymd::math::sinh<12>(ymd::math::fixed<12, int32_t>::from_bits(2048)).to_bits() == 2134);  // corner
    static_assert(ymd::math::sinh<12>(ymd::math::fixed<12, int32_t>::from_bits(2049)).to_bits() == 2136);  // corner
    static_assert(ymd::math::sinh<12>(ymd::math::fixed<12, int32_t>::from_bits(2838)).to_bits() == 3071);  // corner
    static_assert(ymd::math::sinh<12>(ymd::math::fixed<12, int32_t>::from_bits(2839)).to_bits() == 3072);  // corner
    static_assert(ymd::math::sinh<12>(ymd::math::fixed<12, int32_t>::from_bits(53941)).to_bits() == 1073090285);  // corner
    static_assert(ymd::math::sinh<12>(ymd::math::fixed<12, int32_t>::from_bits(53942)).to_bits() == 1073352301);  // corner
    static_assert(ymd::math::sinh<12>(ymd::math::fixed<12, int32_t>::from_bits(53943)).to_bits() == 1073614382);  // corner
    static_assert(ymd::math::cosh<12>(ymd::math::fixed<12, int32_t>::from_bits(-53943)).to_bits() == 1073614382u);  // corner
    static_assert(ymd::math::cosh<12>(ymd::math::fixed<12, int32_t>::from_bits(-53942)).to_bits() == 1073352301u);  // corner
    static_assert(ymd::math::cosh<12>(ymd::math::fixed<12, int32_t>::from_bits(-53941)).to_bits() == 1073090285u);  // corner
    static_assert(ymd::math::cosh<12>(ymd::math::fixed<12, int32_t>::from_bits(-2839)).to_bits() == 5120u);  // corner
    static_assert(ymd::math::cosh<12>(ymd::math::fixed<12, int32_t>::from_bits(-2838)).to_bits() == 5119u);  // corner
    static_assert(ymd::math::cosh<12>(ymd::math::fixed<12, int32_t>::from_bits(-2049)).to_bits() == 4620u);  // corner
    static_assert(ymd::math::cosh<12>(ymd::math::fixed<12, int32_t>::from_bits(-2048)).to_bits() == 4619u);  // corner
    static_assert(ymd::math::cosh<12>(ymd::math::fixed<12, int32_t>::from_bits(-2047)).to_bits() == 4618u);  // corner
    static_assert(ymd::math::cosh<12>(ymd::math::fixed<12, int32_t>::from_bits(-1025)).to_bits() == 4225u);  // corner
    static_assert(ymd::math::cosh<12>(ymd::math::fixed<12, int32_t>::from_bits(-1024)).to_bits() == 4225u);  // corner
    static_assert(ymd::math::cosh<12>(ymd::math::fixed<12, int32_t>::from_bits(-1023)).to_bits() == 4224u);  // corner
    static_assert(ymd::math::cosh<12>(ymd::math::fixed<12, int32_t>::from_bits(-513)).to_bits() == 4129u);  // corner
    static_assert(ymd::math::cosh<12>(ymd::math::fixed<12, int32_t>::from_bits(-512)).to_bits() == 4128u);  // corner
    static_assert(ymd::math::cosh<12>(ymd::math::fixed<12, int32_t>::from_bits(-511)).to_bits() == 4128u);  // corner
    static_assert(ymd::math::cosh<12>(ymd::math::fixed<12, int32_t>::from_bits(-257)).to_bits() == 4104u);  // corner
    static_assert(ymd::math::cosh<12>(ymd::math::fixed<12, int32_t>::from_bits(-256)).to_bits() == 4104u);  // corner
    static_assert(ymd::math::cosh<12>(ymd::math::fixed<12, int32_t>::from_bits(-255)).to_bits() == 4104u);  // corner
    static_assert(ymd::math::cosh<12>(ymd::math::fixed<12, int32_t>::from_bits(-129)).to_bits() == 4098u);  // corner
    static_assert(ymd::math::cosh<12>(ymd::math::fixed<12, int32_t>::from_bits(-128)).to_bits() == 4098u);  // corner
    static_assert(ymd::math::cosh<12>(ymd::math::fixed<12, int32_t>::from_bits(-127)).to_bits() == 4098u);  // corner
    static_assert(ymd::math::cosh<12>(ymd::math::fixed<12, int32_t>::from_bits(-65)).to_bits() == 4097u);  // corner
    static_assert(ymd::math::cosh<12>(ymd::math::fixed<12, int32_t>::from_bits(-64)).to_bits() == 4097u);  // corner
    static_assert(ymd::math::cosh<12>(ymd::math::fixed<12, int32_t>::from_bits(-63)).to_bits() == 4097u);  // corner
    static_assert(ymd::math::cosh<12>(ymd::math::fixed<12, int32_t>::from_bits(-33)).to_bits() == 4096u);  // corner
    static_assert(ymd::math::cosh<12>(ymd::math::fixed<12, int32_t>::from_bits(-32)).to_bits() == 4096u);  // corner
    static_assert(ymd::math::cosh<12>(ymd::math::fixed<12, int32_t>::from_bits(-31)).to_bits() == 4096u);  // corner
    static_assert(ymd::math::cosh<12>(ymd::math::fixed<12, int32_t>::from_bits(-17)).to_bits() == 4096u);  // corner
    static_assert(ymd::math::cosh<12>(ymd::math::fixed<12, int32_t>::from_bits(-16)).to_bits() == 4096u);  // corner
    static_assert(ymd::math::cosh<12>(ymd::math::fixed<12, int32_t>::from_bits(-15)).to_bits() == 4096u);  // corner
    static_assert(ymd::math::cosh<12>(ymd::math::fixed<12, int32_t>::from_bits(-9)).to_bits() == 4096u);  // corner
    static_assert(ymd::math::cosh<12>(ymd::math::fixed<12, int32_t>::from_bits(-8)).to_bits() == 4096u);  // corner
    static_assert(ymd::math::cosh<12>(ymd::math::fixed<12, int32_t>::from_bits(-7)).to_bits() == 4096u);  // corner
    static_assert(ymd::math::cosh<12>(ymd::math::fixed<12, int32_t>::from_bits(-5)).to_bits() == 4096u);  // corner
    static_assert(ymd::math::cosh<12>(ymd::math::fixed<12, int32_t>::from_bits(-4)).to_bits() == 4096u);  // corner
    static_assert(ymd::math::cosh<12>(ymd::math::fixed<12, int32_t>::from_bits(-3)).to_bits() == 4096u);  // corner
    static_assert(ymd::math::cosh<12>(ymd::math::fixed<12, int32_t>::from_bits(-2)).to_bits() == 4096u);  // corner
    static_assert(ymd::math::cosh<12>(ymd::math::fixed<12, int32_t>::from_bits(-1)).to_bits() == 4096u);  // corner
    static_assert(ymd::math::cosh<12>(ymd::math::fixed<12, int32_t>::from_bits(0)).to_bits() == 4096u);  // corner
    static_assert(ymd::math::cosh<12>(ymd::math::fixed<12, int32_t>::from_bits(1)).to_bits() == 4096u);  // corner
    static_assert(ymd::math::cosh<12>(ymd::math::fixed<12, int32_t>::from_bits(2)).to_bits() == 4096u);  // corner
    static_assert(ymd::math::cosh<12>(ymd::math::fixed<12, int32_t>::from_bits(3)).to_bits() == 4096u);  // corner
    static_assert(ymd::math::cosh<12>(ymd::math::fixed<12, int32_t>::from_bits(4)).to_bits() == 4096u);  // corner
    static_assert(ymd::math::cosh<12>(ymd::math::fixed<12, int32_t>::from_bits(5)).to_bits() == 4096u);  // corner
    static_assert(ymd::math::cosh<12>(ymd::math::fixed<12, int32_t>::from_bits(7)).to_bits() == 4096u);  // corner
    static_assert(ymd::math::cosh<12>(ymd::math::fixed<12, int32_t>::from_bits(8)).to_bits() == 4096u);  // corner
    static_assert(ymd::math::cosh<12>(ymd::math::fixed<12, int32_t>::from_bits(9)).to_bits() == 4096u);  // corner
    static_assert(ymd::math::cosh<12>(ymd::math::fixed<12, int32_t>::from_bits(15)).to_bits() == 4096u);  // corner
    static_assert(ymd::math::cosh<12>(ymd::math::fixed<12, int32_t>::from_bits(16)).to_bits() == 4096u);  // corner
    static_assert(ymd::math::cosh<12>(ymd::math::fixed<12, int32_t>::from_bits(17)).to_bits() == 4096u);  // corner
    static_assert(ymd::math::cosh<12>(ymd::math::fixed<12, int32_t>::from_bits(31)).to_bits() == 4096u);  // corner
    static_assert(ymd::math::cosh<12>(ymd::math::fixed<12, int32_t>::from_bits(32)).to_bits() == 4096u);  // corner
    static_assert(ymd::math::cosh<12>(ymd::math::fixed<12, int32_t>::from_bits(33)).to_bits() == 4096u);  // corner
    static_assert(ymd::math::cosh<12>(ymd::math::fixed<12, int32_t>::from_bits(63)).to_bits() == 4097u);  // corner
    static_assert(ymd::math::cosh<12>(ymd::math::fixed<12, int32_t>::from_bits(64)).to_bits() == 4097u);  // corner
    static_assert(ymd::math::cosh<12>(ymd::math::fixed<12, int32_t>::from_bits(65)).to_bits() == 4097u);  // corner
    static_assert(ymd::math::cosh<12>(ymd::math::fixed<12, int32_t>::from_bits(127)).to_bits() == 4098u);  // corner
    static_assert(ymd::math::cosh<12>(ymd::math::fixed<12, int32_t>::from_bits(128)).to_bits() == 4098u);  // corner
    static_assert(ymd::math::cosh<12>(ymd::math::fixed<12, int32_t>::from_bits(129)).to_bits() == 4098u);  // corner
    static_assert(ymd::math::cosh<12>(ymd::math::fixed<12, int32_t>::from_bits(255)).to_bits() == 4104u);  // corner
    static_assert(ymd::math::cosh<12>(ymd::math::fixed<12, int32_t>::from_bits(256)).to_bits() == 4104u);  // corner
    static_assert(ymd::math::cosh<12>(ymd::math::fixed<12, int32_t>::from_bits(257)).to_bits() == 4104u);  // corner
    static_assert(ymd::math::cosh<12>(ymd::math::fixed<12, int32_t>::from_bits(511)).to_bits() == 4128u);  // corner
    static_assert(ymd::math::cosh<12>(ymd::math::fixed<12, int32_t>::from_bits(512)).to_bits() == 4128u);  // corner
    static_assert(ymd::math::cosh<12>(ymd::math::fixed<12, int32_t>::from_bits(513)).to_bits() == 4129u);  // corner
    static_assert(ymd::math::cosh<12>(ymd::math::fixed<12, int32_t>::from_bits(1023)).to_bits() == 4224u);  // corner
    static_assert(ymd::math::cosh<12>(ymd::math::fixed<12, int32_t>::from_bits(1024)).to_bits() == 4225u);  // corner
    static_assert(ymd::math::cosh<12>(ymd::math::fixed<12, int32_t>::from_bits(1025)).to_bits() == 4225u);  // corner
    static_assert(ymd::math::cosh<12>(ymd::math::fixed<12, int32_t>::from_bits(2047)).to_bits() == 4618u);  // corner
    static_assert(ymd::math::cosh<12>(ymd::math::fixed<12, int32_t>::from_bits(2048)).to_bits() == 4619u);  // corner
    static_assert(ymd::math::cosh<12>(ymd::math::fixed<12, int32_t>::from_bits(2049)).to_bits() == 4620u);  // corner
    static_assert(ymd::math::cosh<12>(ymd::math::fixed<12, int32_t>::from_bits(2838)).to_bits() == 5119u);  // corner
    static_assert(ymd::math::cosh<12>(ymd::math::fixed<12, int32_t>::from_bits(2839)).to_bits() == 5120u);  // corner
    static_assert(ymd::math::cosh<12>(ymd::math::fixed<12, int32_t>::from_bits(53941)).to_bits() == 1073090285u);  // corner
    static_assert(ymd::math::cosh<12>(ymd::math::fixed<12, int32_t>::from_bits(53942)).to_bits() == 1073352301u);  // corner
    static_assert(ymd::math::cosh<12>(ymd::math::fixed<12, int32_t>::from_bits(53943)).to_bits() == 1073614382u);  // corner
    static_assert(ymd::math::tanh<12>(ymd::math::fixed<12, int32_t>::from_bits(-26971)).to_bits() == -4094);  // corner
    static_assert(ymd::math::tanh<12>(ymd::math::fixed<12, int32_t>::from_bits(-26970)).to_bits() == -4094);  // corner
    static_assert(ymd::math::tanh<12>(ymd::math::fixed<12, int32_t>::from_bits(-26969)).to_bits() == -4094);  // corner
    static_assert(ymd::math::tanh<12>(ymd::math::fixed<12, int32_t>::from_bits(-2839)).to_bits() == -2456);  // corner
    static_assert(ymd::math::tanh<12>(ymd::math::fixed<12, int32_t>::from_bits(-2838)).to_bits() == -2456);  // corner
    static_assert(ymd::math::tanh<12>(ymd::math::fixed<12, int32_t>::from_bits(-2049)).to_bits() == -1892);  // corner
    static_assert(ymd::math::tanh<12>(ymd::math::fixed<12, int32_t>::from_bits(-2048)).to_bits() == -1890);  // corner
    static_assert(ymd::math::tanh<12>(ymd::math::fixed<12, int32_t>::from_bits(-2047)).to_bits() == -1890);  // corner
    static_assert(ymd::math::tanh<12>(ymd::math::fixed<12, int32_t>::from_bits(-1025)).to_bits() == -1002);  // corner
    static_assert(ymd::math::tanh<12>(ymd::math::fixed<12, int32_t>::from_bits(-1024)).to_bits() == -1002);  // corner
    static_assert(ymd::math::tanh<12>(ymd::math::fixed<12, int32_t>::from_bits(-1023)).to_bits() == -1000);  // corner
    static_assert(ymd::math::tanh<12>(ymd::math::fixed<12, int32_t>::from_bits(-513)).to_bits() == -508);  // corner
    static_assert(ymd::math::tanh<12>(ymd::math::fixed<12, int32_t>::from_bits(-512)).to_bits() == -508);  // corner
    static_assert(ymd::math::tanh<12>(ymd::math::fixed<12, int32_t>::from_bits(-511)).to_bits() == -508);  // corner
    static_assert(ymd::math::tanh<12>(ymd::math::fixed<12, int32_t>::from_bits(-257)).to_bits() == -256);  // corner
    static_assert(ymd::math::tanh<12>(ymd::math::fixed<12, int32_t>::from_bits(-256)).to_bits() == -254);  // corner
    static_assert(ymd::math::tanh<12>(ymd::math::fixed<12, int32_t>::from_bits(-255)).to_bits() == -254);  // corner
    static_assert(ymd::math::tanh<12>(ymd::math::fixed<12, int32_t>::from_bits(-129)).to_bits() == -128);  // corner
    static_assert(ymd::math::tanh<12>(ymd::math::fixed<12, int32_t>::from_bits(-128)).to_bits() == -126);  // corner
    static_assert(ymd::math::tanh<12>(ymd::math::fixed<12, int32_t>::from_bits(-127)).to_bits() == -126);  // corner
    static_assert(ymd::math::tanh<12>(ymd::math::fixed<12, int32_t>::from_bits(-65)).to_bits() == -64);  // corner
    static_assert(ymd::math::tanh<12>(ymd::math::fixed<12, int32_t>::from_bits(-64)).to_bits() == -62);  // corner
    static_assert(ymd::math::tanh<12>(ymd::math::fixed<12, int32_t>::from_bits(-63)).to_bits() == -62);  // corner
    static_assert(ymd::math::tanh<12>(ymd::math::fixed<12, int32_t>::from_bits(-33)).to_bits() == -32);  // corner
    static_assert(ymd::math::tanh<12>(ymd::math::fixed<12, int32_t>::from_bits(-32)).to_bits() == -30);  // corner
    static_assert(ymd::math::tanh<12>(ymd::math::fixed<12, int32_t>::from_bits(-31)).to_bits() == -30);  // corner
    static_assert(ymd::math::tanh<12>(ymd::math::fixed<12, int32_t>::from_bits(-17)).to_bits() == -16);  // corner
    static_assert(ymd::math::tanh<12>(ymd::math::fixed<12, int32_t>::from_bits(-16)).to_bits() == -16);  // corner
    static_assert(ymd::math::tanh<12>(ymd::math::fixed<12, int32_t>::from_bits(-15)).to_bits() == -14);  // corner
    static_assert(ymd::math::tanh<12>(ymd::math::fixed<12, int32_t>::from_bits(-9)).to_bits() == -8);  // corner
    static_assert(ymd::math::tanh<12>(ymd::math::fixed<12, int32_t>::from_bits(-8)).to_bits() == -8);  // corner
    static_assert(ymd::math::tanh<12>(ymd::math::fixed<12, int32_t>::from_bits(-7)).to_bits() == -6);  // corner
    static_assert(ymd::math::tanh<12>(ymd::math::fixed<12, int32_t>::from_bits(-5)).to_bits() == -4);  // corner
    static_assert(ymd::math::tanh<12>(ymd::math::fixed<12, int32_t>::from_bits(-4)).to_bits() == -4);  // corner
    static_assert(ymd::math::tanh<12>(ymd::math::fixed<12, int32_t>::from_bits(-3)).to_bits() == -2);  // corner
    static_assert(ymd::math::tanh<12>(ymd::math::fixed<12, int32_t>::from_bits(-2)).to_bits() == -2);  // corner
    static_assert(ymd::math::tanh<12>(ymd::math::fixed<12, int32_t>::from_bits(-1)).to_bits() == 0);  // corner
    static_assert(ymd::math::tanh<12>(ymd::math::fixed<12, int32_t>::from_bits(0)).to_bits() == 0);  // corner
    static_assert(ymd::math::tanh<12>(ymd::math::fixed<12, int32_t>::from_bits(1)).to_bits() == 2);  // corner
    static_assert(ymd::math::tanh<12>(ymd::math::fixed<12, int32_t>::from_bits(2)).to_bits() == 4);  // corner
    static_assert(ymd::math::tanh<12>(ymd::math::fixed<12, int32_t>::from_bits(3)).to_bits() == 4);  // corner
    static_assert(ymd::math::tanh<12>(ymd::math::fixed<12, int32_t>::from_bits(4)).to_bits() == 6);  // corner
    static_assert(ymd::math::tanh<12>(ymd::math::fixed<12, int32_t>::from_bits(5)).to_bits() == 6);  // corner
    static_assert(ymd::math::tanh<12>(ymd::math::fixed<12, int32_t>::from_bits(7)).to_bits() == 8);  // corner
    static_assert(ymd::math::tanh<12>(ymd::math::fixed<12, int32_t>::from_bits(8)).to_bits() == 10);  // corner
    static_assert(ymd::math::tanh<12>(ymd::math::fixed<12, int32_t>::from_bits(9)).to_bits() == 10);  // corner
    static_assert(ymd::math::tanh<12>(ymd::math::fixed<12, int32_t>::from_bits(15)).to_bits() == 16);  // corner
    static_assert(ymd::math::tanh<12>(ymd::math::fixed<12, int32_t>::from_bits(16)).to_bits() == 18);  // corner
    static_assert(ymd::math::tanh<12>(ymd::math::fixed<12, int32_t>::from_bits(17)).to_bits() == 18);  // corner
    static_assert(ymd::math::tanh<12>(ymd::math::fixed<12, int32_t>::from_bits(31)).to_bits() == 32);  // corner
    static_assert(ymd::math::tanh<12>(ymd::math::fixed<12, int32_t>::from_bits(32)).to_bits() == 34);  // corner
    static_assert(ymd::math::tanh<12>(ymd::math::fixed<12, int32_t>::from_bits(33)).to_bits() == 34);  // corner
    static_assert(ymd::math::tanh<12>(ymd::math::fixed<12, int32_t>::from_bits(63)).to_bits() == 64);  // corner
    static_assert(ymd::math::tanh<12>(ymd::math::fixed<12, int32_t>::from_bits(64)).to_bits() == 66);  // corner
    static_assert(ymd::math::tanh<12>(ymd::math::fixed<12, int32_t>::from_bits(65)).to_bits() == 66);  // corner
    static_assert(ymd::math::tanh<12>(ymd::math::fixed<12, int32_t>::from_bits(127)).to_bits() == 128);  // corner
    static_assert(ymd::math::tanh<12>(ymd::math::fixed<12, int32_t>::from_bits(128)).to_bits() == 130);  // corner
    static_assert(ymd::math::tanh<12>(ymd::math::fixed<12, int32_t>::from_bits(129)).to_bits() == 130);  // corner
    static_assert(ymd::math::tanh<12>(ymd::math::fixed<12, int32_t>::from_bits(255)).to_bits() == 256);  // corner
    static_assert(ymd::math::tanh<12>(ymd::math::fixed<12, int32_t>::from_bits(256)).to_bits() == 256);  // corner
    static_assert(ymd::math::tanh<12>(ymd::math::fixed<12, int32_t>::from_bits(257)).to_bits() == 258);  // corner
    static_assert(ymd::math::tanh<12>(ymd::math::fixed<12, int32_t>::from_bits(511)).to_bits() == 510);  // corner
    static_assert(ymd::math::tanh<12>(ymd::math::fixed<12, int32_t>::from_bits(512)).to_bits() == 510);  // corner
    static_assert(ymd::math::tanh<12>(ymd::math::fixed<12, int32_t>::from_bits(513)).to_bits() == 512);  // corner
    static_assert(ymd::math::tanh<12>(ymd::math::fixed<12, int32_t>::from_bits(1023)).to_bits() == 1004);  // corner
    static_assert(ymd::math::tanh<12>(ymd::math::fixed<12, int32_t>::from_bits(1024)).to_bits() == 1004);  // corner
    static_assert(ymd::math::tanh<12>(ymd::math::fixed<12, int32_t>::from_bits(1025)).to_bits() == 1006);  // corner
    static_assert(ymd::math::tanh<12>(ymd::math::fixed<12, int32_t>::from_bits(2047)).to_bits() == 1894);  // corner
    static_assert(ymd::math::tanh<12>(ymd::math::fixed<12, int32_t>::from_bits(2048)).to_bits() == 1894);  // corner
    static_assert(ymd::math::tanh<12>(ymd::math::fixed<12, int32_t>::from_bits(2049)).to_bits() == 1894);  // corner
    static_assert(ymd::math::tanh<12>(ymd::math::fixed<12, int32_t>::from_bits(2838)).to_bits() == 2458);  // corner
    static_assert(ymd::math::tanh<12>(ymd::math::fixed<12, int32_t>::from_bits(2839)).to_bits() == 2458);  // corner
    static_assert(ymd::math::tanh<12>(ymd::math::fixed<12, int32_t>::from_bits(26969)).to_bits() == 4096);  // corner
    static_assert(ymd::math::tanh<12>(ymd::math::fixed<12, int32_t>::from_bits(26970)).to_bits() == 4096);  // corner
    static_assert(ymd::math::tanh<12>(ymd::math::fixed<12, int32_t>::from_bits(26971)).to_bits() == 4096);  // corner
    static_assert(ymd::math::sigmoid<12>(ymd::math::fixed<12, int32_t>::from_bits(-53943)).to_bits() == 0u);  // corner
    static_assert(ymd::math::sigmoid<12>(ymd::math::fixed<12, int32_t>::from_bits(-53942)).to_bits() == 0u);  // corner
    static_assert(ymd::math::sigmoid<12>(ymd::math::fixed<12, int32_t>::from_bits(-53941)).to_bits() == 0u);  // corner
    static_assert(ymd::math::sigmoid<12>(ymd::math::fixed<12, int32_t>::from_bits(-2839)).to_bits() == 1365u);  // corner
    static_assert(ymd::math::sigmoid<12>(ymd::math::fixed<12, int32_t>::from_bits(-2838)).to_bits() == 1365u);  // corner
    static_assert(ymd::math::sigmoid<12>(ymd::math::fixed<12, int32_t>::from_bits(-2049)).to_bits() == 1546u);  // corner
    static_assert(ymd::math::sigmoid<12>(ymd::math::fixed<12, int32_t>::from_bits(-2048)).to_bits() == 1546u);  // corner
    static_assert(ymd::math::sigmoid<12>(ymd::math::fixed<12, int32_t>::from_bits(-2047)).to_bits() == 1546u);  // corner
    static_assert(ymd::math::sigmoid<12>(ymd::math::fixed<12, int32_t>::from_bits(-1025)).to_bits() == 1792u);  // corner
    static_assert(ymd::math::sigmoid<12>(ymd::math::fixed<12, int32_t>::from_bits(-1024)).to_bits() == 1793u);  // corner
    static_assert(ymd::math::sigmoid<12>(ymd::math::fixed<12, int32_t>::from_bits(-1023)).to_bits() == 1793u);  // corner
    static_assert(ymd::math::sigmoid<12>(ymd::math::fixed<12, int32_t>::from_bits(-513)).to_bits() == 1919u);  // corner
    static_assert(ymd::math::sigmoid<12>(ymd::math::fixed<12, int32_t>::from_bits(-512)).to_bits() == 1920u);  // corner
    static_assert(ymd::math::sigmoid<12>(ymd::math::fixed<12, int32_t>::from_bits(-511)).to_bits() == 1920u);  // corner
    static_assert(ymd::math::sigmoid<12>(ymd::math::fixed<12, int32_t>::from_bits(-257)).to_bits() == 1983u);  // corner
    static_assert(ymd::math::sigmoid<12>(ymd::math::fixed<12, int32_t>::from_bits(-256)).to_bits() == 1983u);  // corner
    static_assert(ymd::math::sigmoid<12>(ymd::math::fixed<12, int32_t>::from_bits(-255)).to_bits() == 1984u);  // corner
    static_assert(ymd::math::sigmoid<12>(ymd::math::fixed<12, int32_t>::from_bits(-129)).to_bits() == 2015u);  // corner
    static_assert(ymd::math::sigmoid<12>(ymd::math::fixed<12, int32_t>::from_bits(-128)).to_bits() == 2015u);  // corner
    static_assert(ymd::math::sigmoid<12>(ymd::math::fixed<12, int32_t>::from_bits(-127)).to_bits() == 2016u);  // corner
    static_assert(ymd::math::sigmoid<12>(ymd::math::fixed<12, int32_t>::from_bits(-65)).to_bits() == 2031u);  // corner
    static_assert(ymd::math::sigmoid<12>(ymd::math::fixed<12, int32_t>::from_bits(-64)).to_bits() == 2031u);  // corner
    static_assert(ymd::math::sigmoid<12>(ymd::math::fixed<12, int32_t>::from_bits(-63)).to_bits() == 2032u);  // corner
    static_assert(ymd::math::sigmoid<12>(ymd::math::fixed<12, int32_t>::from_bits(-33)).to_bits() == 2039u);  // corner
    static_assert(ymd::math::sigmoid<12>(ymd::math::fixed<12, int32_t>::from_bits(-32)).to_bits() == 2039u);  // corner
    static_assert(ymd::math::sigmoid<12>(ymd::math::fixed<12, int32_t>::from_bits(-31)).to_bits() == 2040u);  // corner
    static_assert(ymd::math::sigmoid<12>(ymd::math::fixed<12, int32_t>::from_bits(-17)).to_bits() == 2043u);  // corner
    static_assert(ymd::math::sigmoid<12>(ymd::math::fixed<12, int32_t>::from_bits(-16)).to_bits() == 2043u);  // corner
    static_assert(ymd::math::sigmoid<12>(ymd::math::fixed<12, int32_t>::from_bits(-15)).to_bits() == 2044u);  // corner
    static_assert(ymd::math::sigmoid<12>(ymd::math::fixed<12, int32_t>::from_bits(-9)).to_bits() == 2045u);  // corner
    static_assert(ymd::math::sigmoid<12>(ymd::math::fixed<12, int32_t>::from_bits(-8)).to_bits() == 2045u);  // corner
    static_assert(ymd::math::sigmoid<12>(ymd::math::fixed<12, int32_t>::from_bits(-7)).to_bits() == 2046u);  // corner
    static_assert(ymd::math::sigmoid<12>(ymd::math::fixed<12, int32_t>::from_bits(-5)).to_bits() == 2046u);  // corner
    static_assert(ymd::math::sigmoid<12>(ymd::math::fixed<12, int32_t>::from_bits(-4)).to_bits() == 2046u);  // corner
    static_assert(ymd::math::sigmoid<12>(ymd::math::fixed<12, int32_t>::from_bits(-3)).to_bits() == 2047u);  // corner
    static_assert(ymd::math::sigmoid<12>(ymd::math::fixed<12, int32_t>::from_bits(-2)).to_bits() == 2047u);  // corner
    static_assert(ymd::math::sigmoid<12>(ymd::math::fixed<12, int32_t>::from_bits(-1)).to_bits() == 2047u);  // corner
    static_assert(ymd::math::sigmoid<12>(ymd::math::fixed<12, int32_t>::from_bits(0)).to_bits() == 2048u);  // corner
    static_assert(ymd::math::sigmoid<12>(ymd::math::fixed<12, int32_t>::from_bits(1)).to_bits() == 2048u);  // corner
    static_assert(ymd::math::sigmoid<12>(ymd::math::fixed<12, int32_t>::from_bits(2)).to_bits() == 2048u);  // corner
    static_assert(ymd::math::sigmoid<12>(ymd::math::fixed<12, int32_t>::from_bits(3)).to_bits() == 2048u);  // corner
    static_assert(ymd::math::sigmoid<12>(ymd::math::fixed<12, int32_t>::from_bits(4)).to_bits() == 2049u);  // corner
    static_assert(ymd::math::sigmoid<12>(ymd::math::fixed<12, int32_t>::from_bits(5)).to_bits() == 2049u);  // corner
    static_assert(ymd::math::sigmoid<12>(ymd::math::fixed<12, int32_t>::from_bits(7)).to_bits() == 2049u);  // corner
    static_assert(ymd::math::sigmoid<12>(ymd::math::fixed<12, int32_t>::from_bits(8)).to_bits() == 2050u);  // corner
    static_assert(ymd::math::sigmoid<12>(ymd::math::fixed<12, int32_t>::from_bits(9)).to_bits() == 2050u);  // corner
    static_assert(ymd::math::sigmoid<12>(ymd::math::fixed<12, int32_t>::from_bits(15)).to_bits() == 2051u);  // corner
    static_assert(ymd::math::sigmoid<12>(ymd::math::fixed<12, int32_t>::from_bits(16)).to_bits() == 2052u);  // corner
    static_assert(ymd::math::sigmoid<12>(ymd::math::fixed<12, int32_t>::from_bits(17)).to_bits() == 2052u);  // corner
    static_assert(ymd::math::sigmoid<12>(ymd::math::fixed<12, int32_t>::from_bits(31)).to_bits() == 2055u);  // corner
    static_assert(ymd::math::sigmoid<12>(ymd::math::fixed<12, int32_t>::from_bits(32)).to_bits() == 2056u);  // corner
    static_assert(ymd::math::sigmoid<12>(ymd::math::fixed<12, int32_t>::from_bits(33)).to_bits() == 2056u);  // corner
    static_assert(ymd::math::sigmoid<12>(ymd::math::fixed<12, int32_t>::from_bits(63)).to_bits() == 2063u);  // corner
    static_assert(ymd::math::sigmoid<12>(ymd::math::fixed<12, int32_t>::from_bits(64)).to_bits() == 2063u);  // corner
    static_assert(ymd::math::sigmoid<12>(ymd::math::fixed<12, int32_t>::from_bits(65)).to_bits() == 2064u);  // corner
    static_assert(ymd::math::sigmoid<12>(ymd::math::fixed<12, int32_t>::from_bits(127)).to_bits() == 2079u);  // corner
    static_assert(ymd::math::sigmoid<12>(ymd::math::fixed<12, int32_t>::from_bits(128)).to_bits() == 2079u);  // corner
    static_assert(ymd::math::sigmoid<12>(ymd::math::fixed<12, int32_t>::from_bits(129)).to_bits() == 2080u);  // corner
    static_assert(ymd::math::sigmoid<12>(ymd::math::fixed<12, int32_t>::from_bits(255)).to_bits() == 2111u);  // corner
    static_assert(ymd::math::sigmoid<12>(ymd::math::fixed<12, int32_t>::from_bits(256)).to_bits() == 2111u);  // corner
    static_assert(ymd::math::sigmoid<12>(ymd::math::fixed<12, int32_t>::from_bits(257)).to_bits() == 2112u);  // corner
    static_assert(ymd::math::sigmoid<12>(ymd::math::fixed<12, int32_t>::from_bits(511)).to_bits() == 2175u);  // corner
    static_assert(ymd::math::sigmoid<12>(ymd::math::fixed<12, int32_t>::from_bits(512)).to_bits() == 2175u);  // corner
    static_assert(ymd::math::sigmoid<12>(ymd::math::fixed<12, int32_t>::from_bits(513)).to_bits() == 2176u);  // corner
    static_assert(ymd::math::sigmoid<12>(ymd::math::fixed<12, int32_t>::from_bits(1023)).to_bits() == 2302u);  // corner
    static_assert(ymd::math::sigmoid<12>(ymd::math::fixed<12, int32_t>::from_bits(1024)).to_bits() == 2302u);  // corner
    static_assert(ymd::math::sigmoid<12>(ymd::math::fixed<12, int32_t>::from_bits(1025)).to_bits() == 2302u);  // corner
    static_assert(ymd::math::sigmoid<12>(ymd::math::fixed<12, int32_t>::from_bits(2047)).to_bits() == 2549u);  // corner
    static_assert(ymd::math::sigmoid<12>(ymd::math::fixed<12, int32_t>::from_bits(2048)).to_bits() == 2549u);  // corner
    static_assert(ymd::math::sigmoid<12>(ymd::math::fixed<12, int32_t>::from_bits(2049)).to_bits() == 2549u);  // corner
    static_assert(ymd::math::sigmoid<12>(ymd::math::fixed<12, int32_t>::from_bits(2838)).to_bits() == 2730u);  // corner
    static_assert(ymd::math::sigmoid<12>(ymd::math::fixed<12, int32_t>::from_bits(2839)).to_bits() == 2730u);  // corner
    static_assert(ymd::math::sigmoid<12>(ymd::math::fixed<12, int32_t>::from_bits(53941)).to_bits() == 4095u);  // corner
    static_assert(ymd::math::sigmoid<12>(ymd::math::fixed<12, int32_t>::from_bits(53942)).to_bits() == 4095u);  // corner
    static_assert(ymd::math::sigmoid<12>(ymd::math::fixed<12, int32_t>::from_bits(53943)).to_bits() == 4095u);  // corner
    static_assert(ymd::math::artanh<12>(ymd::math::fixed<12, int32_t>::from_bits(-2047)).to_bits() == -2248);  // corner
    static_assert(ymd::math::artanh<12>(ymd::math::fixed<12, int32_t>::from_bits(-2046)).to_bits() == -2246);  // corner
    static_assert(ymd::math::artanh<12>(ymd::math::fixed<12, int32_t>::from_bits(-2045)).to_bits() == -2245);  // corner
    static_assert(ymd::math::artanh<12>(ymd::math::fixed<12, int32_t>::from_bits(-1025)).to_bits() == -1047);  // corner
    static_assert(ymd::math::artanh<12>(ymd::math::fixed<12, int32_t>::from_bits(-1024)).to_bits() == -1046);  // corner
    static_assert(ymd::math::artanh<12>(ymd::math::fixed<12, int32_t>::from_bits(-1023)).to_bits() == -1045);  // corner
    static_assert(ymd::math::artanh<12>(ymd::math::fixed<12, int32_t>::from_bits(-513)).to_bits() == -516);  // corner
    static_assert(ymd::math::artanh<12>(ymd::math::fixed<12, int32_t>::from_bits(-512)).to_bits() == -515);  // corner
    static_assert(ymd::math::artanh<12>(ymd::math::fixed<12, int32_t>::from_bits(-511)).to_bits() == -514);  // corner
    static_assert(ymd::math::artanh<12>(ymd::math::fixed<12, int32_t>::from_bits(-257)).to_bits() == -257);  // corner
    static_assert(ymd::math::artanh<12>(ymd::math::fixed<12, int32_t>::from_bits(-256)).to_bits() == -256);  // corner
    static_assert(ymd::math::artanh<12>(ymd::math::fixed<12, int32_t>::from_bits(-255)).to_bits() == -256);  // corner
    static_assert(ymd::math::artanh<12>(ymd::math::fixed<12, int32_t>::from_bits(-129)).to_bits() == -129);  // corner
    static_assert(ymd::math::artanh<12>(ymd::math::fixed<12, int32_t>::from_bits(-128)).to_bits() == -128);  // corner
    static_assert(ymd::math::artanh<12>(ymd::math::fixed<12, int32_t>::from_bits(-127)).to_bits() == -127);  // corner
    static_assert(ymd::math::artanh<12>(ymd::math::fixed<12, int32_t>::from_bits(-65)).to_bits() == -65);  // corner
    static_assert(ymd::math::artanh<12>(ymd::math::fixed<12, int32_t>::from_bits(-64)).to_bits() == -64);  // corner
    static_assert(ymd::math::artanh<12>(ymd::math::fixed<12, int32_t>::from_bits(-63)).to_bits() == -63);  // corner
    static_assert(ymd::math::artanh<12>(ymd::math::fixed<12, int32_t>::from_bits(-33)).to_bits() == -33);  // corner
    static_assert(ymd::math::artanh<12>(ymd::math::fixed<12, int32_t>::from_bits(-32)).to_bits() == -32);  // corner
    static_assert(ymd::math::artanh<12>(ymd::math::fixed<12, int32_t>::from_bits(-31)).to_bits() == -31);  // corner
    static_assert(ymd::math::artanh<12>(ymd::math::fixed<12, int32_t>::from_bits(-17)).to_bits() == -17);  // corner
    static_assert(ymd::math::artanh<12>(ymd::math::fixed<12, int32_t>::from_bits(-16)).to_bits() == -16);  // corner
    static_assert(ymd::math::artanh<12>(ymd::math::fixed<12, int32_t>::from_bits(-15)).to_bits() == -15);  // corner
    static_assert(ymd::math::artanh<12>(ymd::math::fixed<12, int32_t>::from_bits(-9)).to_bits() == -9);  // corner
    static_assert(ymd::math::artanh<12>(ymd::math::fixed<12, int32_t>::from_bits(-8)).to_bits() == -8);  // corner
    static_assert(ymd::math::artanh<12>(ymd::math::fixed<12, int32_t>::from_bits(-7)).to_bits() == -7);  // corner
    static_assert(ymd::math::artanh<12>(ymd::math::fixed<12, int32_t>::from_bits(-5)).to_bits() == -5);  // corner
    static_assert(ymd::math::artanh<12>(ymd::math::fixed<12, int32_t>::from_bits(-4)).to_bits() == -4);  // corner
    static_assert(ymd::math::artanh<12>(ymd::math::fixed<12, int32_t>::from_bits(-3)).to_bits() == -3);  // corner
    static_assert(ymd::math::artanh<12>(ymd::math::fixed<12, int32_t>::from_bits(-2)).to_bits() == -2);  // corner
    static_assert(ymd::math::artanh<12>(ymd::math::fixed<12, int32_t>::from_bits(-1)).to_bits() == -1);  // corner
    static_assert(ymd::math::artanh<12>(ymd::math::fixed<12, int32_t>::from_bits(0)).to_bits() == 0);  // corner
    static_assert(ymd::math::artanh<12>(ymd::math::fixed<12, int32_t>::from_bits(1)).to_bits() == 1);  // corner
    static_assert(ymd::math::artanh<12>(ymd::math::fixed<12, int32_t>::from_bits(2)).to_bits() == 2);  // corner
    static_assert(ymd::math::artanh<12>(ymd::math::fixed<12, int32_t>::from_bits(3)).to_bits() == 3);  // corner
    static_assert(ymd::math::artanh<12>(ymd::math::fixed<12, int32_t>::from_bits(4)).to_bits() == 4);  // corner
    static_assert(ymd::math::artanh<12>(ymd::math::fixed<12, int32_t>::from_bits(5)).to_bits() == 5);  // corner
    static_assert(ymd::math::artanh<12>(ymd::math::fixed<12, int32_t>::from_bits(7)).to_bits() == 7);  // corner
    static_assert(ymd::math::artanh<12>(ymd::math::fixed<12, int32_t>::from_bits(8)).to_bits() == 8);  // corner
    static_assert(ymd::math::artanh<12>(ymd::math::fixed<12, int32_t>::from_bits(9)).to_bits() == 9);  // corner
    static_assert(ymd::math::artanh<12>(ymd::math::fixed<12, int32_t>::from_bits(15)).to_bits() == 15);  // corner
    static_assert(ymd::math::artanh<12>(ymd::math::fixed<12, int32_t>::from_bits(16)).to_bits() == 16);  // corner
    static_assert(ymd::math::artanh<12>(ymd::math::fixed<12, int32_t>::from_bits(17)).to_bits() == 17);  // corner
    static_assert(ymd::math::artanh<12>(ymd::math::fixed<12, int32_t>::from_bits(31)).to_bits() == 31);  // corner
    static_assert(ymd::math::artanh<12>(ymd::math::fixed<12, int32_t>::from_bits(32)).to_bits() == 32);  // corner
    static_assert(ymd::math::artanh<12>(ymd::math::fixed<12, int32_t>::from_bits(33)).to_bits() == 33);  // corner
    static_assert(ymd::math::artanh<12>(ymd::math::fixed<12, int32_t>::from_bits(63)).to_bits() == 63);  // corner
    static_assert(ymd::math::artanh<12>(ymd::math::fixed<12, int32_t>::from_bits(64)).to_bits() == 64);  // corner
    static_assert(ymd::math::artanh<12>(ymd::math::fixed<12, int32_t>::from_bits(65)).to_bits() == 65);  // corner
    static_assert(ymd::math::artanh<12>(ymd::math::fixed<12, int32_t>::from_bits(127)).to_bits() == 127);  // corner
    static_assert(ymd::math::artanh<12>(ymd::math::fixed<12, int32_t>::from_bits(128)).to_bits() == 128);  // corner
    static_assert(ymd::math::artanh<12>(ymd::math::fixed<12, int32_t>::from_bits(129)).to_bits() == 129);  // corner
    static_assert(ymd::math::artanh<12>(ymd::math::fixed<12, int32_t>::from_bits(255)).to_bits() == 255);  // corner
    static_assert(ymd::math::artanh<12>(ymd::math::fixed<12, int32_t>::from_bits(256)).to_bits() == 256);  // corner
    static_assert(ymd::math::artanh<12>(ymd::math::fixed<12, int32_t>::from_bits(257)).to_bits() == 257);  // corner
    static_assert(ymd::math::artanh<12>(ymd::math::fixed<12, int32_t>::from_bits(511)).to_bits() == 513);  // corner
    static_assert(ymd::math::artanh<12>(ymd::math::fixed<12, int32_t>::from_bits(512)).to_bits() == 514);  // corner
    static_assert(ymd::math::artanh<12>(ymd::math::fixed<12, int32_t>::from_bits(513)).to_bits() == 515);  // corner
    static_assert(ymd::math::artanh<12>(ymd::math::fixed<12, int32_t>::from_bits(1023)).to_bits() == 1045);  // corner
    static_assert(ymd::math::artanh<12>(ymd::math::fixed<12, int32_t>::from_bits(1024)).to_bits() == 1046);  // corner
    static_assert(ymd::math::artanh<12>(ymd::math::fixed<12, int32_t>::from_bits(1025)).to_bits() == 1047);  // corner
    static_assert(ymd::math::artanh<12>(ymd::math::fixed<12, int32_t>::from_bits(2045)).to_bits() == 2245);  // corner
    static_assert(ymd::math::artanh<12>(ymd::math::fixed<12, int32_t>::from_bits(2046)).to_bits() == 2247);  // corner
    static_assert(ymd::math::artanh<12>(ymd::math::fixed<12, int32_t>::from_bits(2047)).to_bits() == 2248);  // corner
    static_assert(ymd::math::arsinh<12>(ymd::math::fixed<12, int32_t>::from_bits(-65536)).to_bits() == -14198);  // corner
    static_assert(ymd::math::arsinh<12>(ymd::math::fixed<12, int32_t>::from_bits(-65535)).to_bits() == -14198);  // corner
    static_assert(ymd::math::arsinh<12>(ymd::math::fixed<12, int32_t>::from_bits(-65534)).to_bits() == -14198);  // corner
    static_assert(ymd::math::arsinh<12>(ymd::math::fixed<12, int32_t>::from_bits(-2839)).to_bits() == -2649);  // corner
    static_assert(ymd::math::arsinh<12>(ymd::math::fixed<12, int32_t>::from_bits(-2838)).to_bits() == -2649);  // corner
    static_assert(ymd::math::arsinh<12>(ymd::math::fixed<12, int32_t>::from_bits(-2049)).to_bits() == -1971);  // corner
    static_assert(ymd::math::arsinh<12>(ymd::math::fixed<12, int32_t>::from_bits(-2048)).to_bits() == -1970);  // corner
    static_assert(ymd::math::arsinh<12>(ymd::math::fixed<12, int32_t>::from_bits(-2047)).to_bits() == -1970);  // corner
    static_assert(ymd::math::arsinh<12>(ymd::math::fixed<12, int32_t>::from_bits(-1025)).to_bits() == -1014);  // corner
    static_assert(ymd::math::arsinh<12>(ymd::math::fixed<12, int32_t>::from_bits(-1024)).to_bits() == -1013);  // corner
    static_assert(ymd::math::arsinh<12>(ymd::math::fixed<12, int32_t>::from_bits(-1023)).to_bits() == -1012);  // corner
    static_assert(ymd::math::arsinh<12>(ymd::math::fixed<12, int32_t>::from_bits(-513)).to_bits() == -511);  // corner
    static_assert(ymd::math::arsinh<12>(ymd::math::fixed<12, int32_t>::from_bits(-512)).to_bits() == -510);  // corner
    static_assert(ymd::math::arsinh<12>(ymd::math::fixed<12, int32_t>::from_bits(-511)).to_bits() == -509);  // corner
    static_assert(ymd::math::arsinh<12>(ymd::math::fixed<12, int32_t>::from_bits(-257)).to_bits() == -256);  // corner
    static_assert(ymd::math::arsinh<12>(ymd::math::fixed<12, int32_t>::from_bits(-256)).to_bits() == -255);  // corner
    static_assert(ymd::math::arsinh<12>(ymd::math::fixed<12, int32_t>::from_bits(-255)).to_bits() == -253);  // corner
    static_assert(ymd::math::arsinh<12>(ymd::math::fixed<12, int32_t>::from_bits(-129)).to_bits() == -128);  // corner
    static_assert(ymd::math::arsinh<12>(ymd::math::fixed<12, int32_t>::from_bits(-128)).to_bits() == -127);  // corner
    static_assert(ymd::math::arsinh<12>(ymd::math::fixed<12, int32_t>::from_bits(-127)).to_bits() == -126);  // corner
    static_assert(ymd::math::arsinh<12>(ymd::math::fixed<12, int32_t>::from_bits(-65)).to_bits() == -64);  // corner
    static_assert(ymd::math::arsinh<12>(ymd::math::fixed<12, int32_t>::from_bits(-64)).to_bits() == -63);  // corner
    static_assert(ymd::math::arsinh<12>(ymd::math::fixed<12, int32_t>::from_bits(-63)).to_bits() == -62);  // corner
    static_assert(ymd::math::arsinh<12>(ymd::math::fixed<12, int32_t>::from_bits(-33)).to_bits() == -32);  // corner
    static_assert(ymd::math::arsinh<12>(ymd::math::fixed<12, int32_t>::from_bits(-32)).to_bits() == -31);  // corner
    static_assert(ymd::math::arsinh<12>(ymd::math::fixed<12, int32_t>::from_bits(-31)).to_bits() == -30);  // corner
    static_assert(ymd::math::arsinh<12>(ymd::math::fixed<12, int32_t>::from_bits(-17)).to_bits() == -16);  // corner
    static_assert(ymd::math::arsinh<12>(ymd::math::fixed<12, int32_t>::from_bits(-16)).to_bits() == -15);  // corner
    static_assert(ymd::math::arsinh<12>(ymd::math::fixed<12, int32_t>::from_bits(-15)).to_bits() == -14);  // corner
    static_assert(ymd::math::arsinh<12>(ymd::math::fixed<12, int32_t>::from_bits(-9)).to_bits() == -8);  // corner
    static_assert(ymd::math::arsinh<12>(ymd::math::fixed<12, int32_t>::from_bits(-8)).to_bits() == -7);  // corner
    static_assert(ymd::math::arsinh<12>(ymd::math::fixed<12, int32_t>::from_bits(-7)).to_bits() == -6);  // corner
    static_assert(ymd::math::arsinh<12>(ymd::math::fixed<12, int32_t>::from_bits(-5)).to_bits() == -4);  // corner
    static_assert(ymd::math::arsinh<12>(ymd::math::fixed<12, int32_t>::from_bits(-4)).to_bits() == -3);  // corner
    static_assert(ymd::math::arsinh<12>(ymd::math::fixed<12, int32_t>::from_bits(-3)).to_bits() == -2);  // corner
    static_assert(ymd::math::arsinh<12>(ymd::math::fixed<12, int32_t>::from_bits(-2)).to_bits() == -1);  // corner
    static_assert(ymd::math::arsinh<12>(ymd::math::fixed<12, int32_t>::from_bits(-1)).to_bits() == 0);  // corner
    static_assert(ymd::math::arsinh<12>(ymd::math::fixed<12, int32_t>::from_bits(0)).to_bits() == 0);  // corner
    static_assert(ymd::math::arsinh<12>(ymd::math::fixed<12, int32_t>::from_bits(1)).to_bits() == 0);  // corner
    static_assert(ymd::math::arsinh<12>(ymd::math::fixed<12, int32_t>::from_bits(2)).to_bits() == 1);  // corner
    static_assert(ymd::math::arsinh<12>(ymd::math::fixed<12, int32_t>::from_bits(3)).to_bits() == 2);  // corner
    static_assert(ymd::math::arsinh<12>(ymd::math::fixed<12, int32_t>::from_bits(4)).to_bits() == 3);  // corner
    static_assert(ymd::math::arsinh<12>(ymd::math::fixed<12, int32_t>::from_bits(5)).to_bits() == 4);  // corner
    static_assert(ymd::math::arsinh<12>(ymd::math::fixed<12, int32_t>::from_bits(7)).to_bits() == 6);  // corner
    static_assert(ymd::math::arsinh<12>(ymd::math::fixed<12, int32_t>::from_bits(8)).to_bits() == 7);  // corner
    static_assert(ymd::math::arsinh<12>(ymd::math::fixed<12, int32_t>::from_bits(9)).to_bits() == 8);  // corner
    static_assert(ymd::math::arsinh<12>(ymd::math::fixed<12, int32_t>::from_bits(15)).to_bits() == 14);  // corner
    static_assert(ymd::math::arsinh<12>(ymd::math::fixed<12, int32_t>::from_bits(16)).to_bits() == 15);  // corner
    static_assert(ymd::math::arsinh<12>(ymd::math::fixed<12, int32_t>::from_bits(17)).to_bits() == 16);  // corner
    static_assert(ymd::math::arsinh<12>(ymd::math::fixed<12, int32_t>::from_bits(31)).to_bits() == 30);  // corner
    static_assert(ymd::math::arsinh<12>(ymd::math::fixed<12, int32_t>::from_bits(32)).to_bits() == 31);  // corner
    static_assert(ymd::math::arsinh<12>(ymd::math::fixed<12, int32_t>::from_bits(33)).to_bits() == 32);  // corner
    static_assert(ymd::math::arsinh<12>(ymd::math::fixed<12, int32_t>::from_bits(63)).to_bits() == 62);  // corner
    static_assert(ymd::math::arsinh<12>(ymd::math::fixed<12, int32_t>::from_bits(64)).to_bits() == 63);  // corner
    static_assert(ymd::math::arsinh<12>(ymd::math::fixed<12, int32_t>::from_bits(65)).to_bits() == 64);  // corner
    static_assert(ymd::math::arsinh<12>(ymd::math::fixed<12, int32_t>::from_bits(127)).to_bits() == 126);  // corner
    static_assert(ymd::math::arsinh<12>(ymd::math::fixed<12, int32_t>::from_bits(128)).to_bits() == 127);  // corner
    static_assert(ymd::math::arsinh<12>(ymd::math::fixed<12, int32_t>::from_bits(129)).to_bits() == 128);  // corner
    static_assert(ymd::math::arsinh<12>(ymd::math::fixed<12, int32_t>::from_bits(255)).to_bits() == 253);  // corner
    static_assert(ymd::math::arsinh<12>(ymd::math::fixed<12, int32_t>::from_bits(256)).to_bits() == 255);  // corner
    static_assert(ymd::math::arsinh<12>(ymd::math::fixed<12, int32_t>::from_bits(257)).to_bits() == 256);  // corner
    static_assert(ymd::math::arsinh<12>(ymd::math::fixed<12, int32_t>::from_bits(511)).to_bits() == 509);  // corner
    static_assert(ymd::math::arsinh<12>(ymd::math::fixed<12, int32_t>::from_bits(512)).to_bits() == 510);  // corner
    static_assert(ymd::math::arsinh<12>(ymd::math::fixed<12, int32_t>::from_bits(513)).to_bits() == 511);  // corner
    static_assert(ymd::math::arsinh<12>(ymd::math::fixed<12, int32_t>::from_bits(1023)).to_bits() == 1012);  // corner
    static_assert(ymd::math::arsinh<12>(ymd::math::fixed<12, int32_t>::from_bits(1024)).to_bits() == 1013);  // corner
    static_assert(ymd::math::arsinh<12>(ymd::math::fixed<12, int32_t>::from_bits(1025)).to_bits() == 1014);  // corner
    static_assert(ymd::math::arsinh<12>(ymd::math::fixed<12, int32_t>::from_bits(2047)).to_bits() == 1970);  // corner
    static_assert(ymd::math::arsinh<12>(ymd::math::fixed<12, int32_t>::from_bits(2048)).to_bits() == 1970);  // corner
    static_assert(ymd::math::arsinh<12>(ymd::math::fixed<12, int32_t>::from_bits(2049)).to_bits() == 1971);  // corner
    static_assert(ymd::math::arsinh<12>(ymd::math::fixed<12, int32_t>::from_bits(2838)).to_bits() == 2649);  // corner
    static_assert(ymd::math::arsinh<12>(ymd::math::fixed<12, int32_t>::from_bits(2839)).to_bits() == 2649);  // corner
    static_assert(ymd::math::arsinh<12>(ymd::math::fixed<12, int32_t>::from_bits(65534)).to_bits() == 14198);  // corner
    static_assert(ymd::math::arsinh<12>(ymd::math::fixed<12, int32_t>::from_bits(65535)).to_bits() == 14198);  // corner
    static_assert(ymd::math::arsinh<12>(ymd::math::fixed<12, int32_t>::from_bits(65536)).to_bits() == 14198);  // corner

// ============ 派生<16> ============
    static_assert(ymd::math::sinh<16>(ymd::math::fixed<16, int32_t>::from_bits(-681391)).to_bits() == -1073735197);  // corner
    static_assert(ymd::math::sinh<16>(ymd::math::fixed<16, int32_t>::from_bits(-681390)).to_bits() == -1073718813);  // corner
    static_assert(ymd::math::sinh<16>(ymd::math::fixed<16, int32_t>::from_bits(-681389)).to_bits() == -1073702430);  // corner
    static_assert(ymd::math::sinh<16>(ymd::math::fixed<16, int32_t>::from_bits(-45417)).to_bits() == -49141);  // corner
    static_assert(ymd::math::sinh<16>(ymd::math::fixed<16, int32_t>::from_bits(-45416)).to_bits() == -49139);  // corner
    static_assert(ymd::math::sinh<16>(ymd::math::fixed<16, int32_t>::from_bits(-32769)).to_bits() == -34152);  // corner
    static_assert(ymd::math::sinh<16>(ymd::math::fixed<16, int32_t>::from_bits(-32768)).to_bits() == -34151);  // corner
    static_assert(ymd::math::sinh<16>(ymd::math::fixed<16, int32_t>::from_bits(-32767)).to_bits() == -34149);  // corner
    static_assert(ymd::math::sinh<16>(ymd::math::fixed<16, int32_t>::from_bits(-16385)).to_bits() == -16556);  // corner
    static_assert(ymd::math::sinh<16>(ymd::math::fixed<16, int32_t>::from_bits(-16384)).to_bits() == -16555);  // corner
    static_assert(ymd::math::sinh<16>(ymd::math::fixed<16, int32_t>::from_bits(-16383)).to_bits() == -16554);  // corner
    static_assert(ymd::math::sinh<16>(ymd::math::fixed<16, int32_t>::from_bits(-8193)).to_bits() == -8214);  // corner
    static_assert(ymd::math::sinh<16>(ymd::math::fixed<16, int32_t>::from_bits(-8192)).to_bits() == -8214);  // corner
    static_assert(ymd::math::sinh<16>(ymd::math::fixed<16, int32_t>::from_bits(-8191)).to_bits() == -8213);  // corner
    static_assert(ymd::math::sinh<16>(ymd::math::fixed<16, int32_t>::from_bits(-4097)).to_bits() == -4100);  // corner
    static_assert(ymd::math::sinh<16>(ymd::math::fixed<16, int32_t>::from_bits(-4096)).to_bits() == -4099);  // corner
    static_assert(ymd::math::sinh<16>(ymd::math::fixed<16, int32_t>::from_bits(-4095)).to_bits() == -4098);  // corner
    static_assert(ymd::math::sinh<16>(ymd::math::fixed<16, int32_t>::from_bits(-2049)).to_bits() == -2049);  // corner
    static_assert(ymd::math::sinh<16>(ymd::math::fixed<16, int32_t>::from_bits(-2048)).to_bits() == -2048);  // corner
    static_assert(ymd::math::sinh<16>(ymd::math::fixed<16, int32_t>::from_bits(-2047)).to_bits() == -2047);  // corner
    static_assert(ymd::math::sinh<16>(ymd::math::fixed<16, int32_t>::from_bits(-1025)).to_bits() == -1025);  // corner
    static_assert(ymd::math::sinh<16>(ymd::math::fixed<16, int32_t>::from_bits(-1024)).to_bits() == -1024);  // corner
    static_assert(ymd::math::sinh<16>(ymd::math::fixed<16, int32_t>::from_bits(-1023)).to_bits() == -1023);  // corner
    static_assert(ymd::math::sinh<16>(ymd::math::fixed<16, int32_t>::from_bits(-513)).to_bits() == -513);  // corner
    static_assert(ymd::math::sinh<16>(ymd::math::fixed<16, int32_t>::from_bits(-512)).to_bits() == -512);  // corner
    static_assert(ymd::math::sinh<16>(ymd::math::fixed<16, int32_t>::from_bits(-511)).to_bits() == -511);  // corner
    static_assert(ymd::math::sinh<16>(ymd::math::fixed<16, int32_t>::from_bits(-257)).to_bits() == -257);  // corner
    static_assert(ymd::math::sinh<16>(ymd::math::fixed<16, int32_t>::from_bits(-256)).to_bits() == -256);  // corner
    static_assert(ymd::math::sinh<16>(ymd::math::fixed<16, int32_t>::from_bits(-255)).to_bits() == -255);  // corner
    static_assert(ymd::math::sinh<16>(ymd::math::fixed<16, int32_t>::from_bits(-129)).to_bits() == -129);  // corner
    static_assert(ymd::math::sinh<16>(ymd::math::fixed<16, int32_t>::from_bits(-128)).to_bits() == -128);  // corner
    static_assert(ymd::math::sinh<16>(ymd::math::fixed<16, int32_t>::from_bits(-127)).to_bits() == -127);  // corner
    static_assert(ymd::math::sinh<16>(ymd::math::fixed<16, int32_t>::from_bits(-65)).to_bits() == -65);  // corner
    static_assert(ymd::math::sinh<16>(ymd::math::fixed<16, int32_t>::from_bits(-64)).to_bits() == -64);  // corner
    static_assert(ymd::math::sinh<16>(ymd::math::fixed<16, int32_t>::from_bits(-63)).to_bits() == -63);  // corner
    static_assert(ymd::math::sinh<16>(ymd::math::fixed<16, int32_t>::from_bits(-33)).to_bits() == -33);  // corner
    static_assert(ymd::math::sinh<16>(ymd::math::fixed<16, int32_t>::from_bits(-32)).to_bits() == -32);  // corner
    static_assert(ymd::math::sinh<16>(ymd::math::fixed<16, int32_t>::from_bits(-31)).to_bits() == -31);  // corner
    static_assert(ymd::math::sinh<16>(ymd::math::fixed<16, int32_t>::from_bits(-17)).to_bits() == -17);  // corner
    static_assert(ymd::math::sinh<16>(ymd::math::fixed<16, int32_t>::from_bits(-16)).to_bits() == -16);  // corner
    static_assert(ymd::math::sinh<16>(ymd::math::fixed<16, int32_t>::from_bits(-15)).to_bits() == -15);  // corner
    static_assert(ymd::math::sinh<16>(ymd::math::fixed<16, int32_t>::from_bits(-9)).to_bits() == -9);  // corner
    static_assert(ymd::math::sinh<16>(ymd::math::fixed<16, int32_t>::from_bits(-8)).to_bits() == -8);  // corner
    static_assert(ymd::math::sinh<16>(ymd::math::fixed<16, int32_t>::from_bits(-7)).to_bits() == -7);  // corner
    static_assert(ymd::math::sinh<16>(ymd::math::fixed<16, int32_t>::from_bits(-5)).to_bits() == -5);  // corner
    static_assert(ymd::math::sinh<16>(ymd::math::fixed<16, int32_t>::from_bits(-4)).to_bits() == -4);  // corner
    static_assert(ymd::math::sinh<16>(ymd::math::fixed<16, int32_t>::from_bits(-3)).to_bits() == -3);  // corner
    static_assert(ymd::math::sinh<16>(ymd::math::fixed<16, int32_t>::from_bits(-2)).to_bits() == -2);  // corner
    static_assert(ymd::math::sinh<16>(ymd::math::fixed<16, int32_t>::from_bits(-1)).to_bits() == -1);  // corner
    static_assert(ymd::math::sinh<16>(ymd::math::fixed<16, int32_t>::from_bits(0)).to_bits() == 0);  // corner
    static_assert(ymd::math::sinh<16>(ymd::math::fixed<16, int32_t>::from_bits(1)).to_bits() == 1);  // corner
    static_assert(ymd::math::sinh<16>(ymd::math::fixed<16, int32_t>::from_bits(2)).to_bits() == 2);  // corner
    static_assert(ymd::math::sinh<16>(ymd::math::fixed<16, int32_t>::from_bits(3)).to_bits() == 3);  // corner
    static_assert(ymd::math::sinh<16>(ymd::math::fixed<16, int32_t>::from_bits(4)).to_bits() == 4);  // corner
    static_assert(ymd::math::sinh<16>(ymd::math::fixed<16, int32_t>::from_bits(5)).to_bits() == 5);  // corner
    static_assert(ymd::math::sinh<16>(ymd::math::fixed<16, int32_t>::from_bits(7)).to_bits() == 7);  // corner
    static_assert(ymd::math::sinh<16>(ymd::math::fixed<16, int32_t>::from_bits(8)).to_bits() == 8);  // corner
    static_assert(ymd::math::sinh<16>(ymd::math::fixed<16, int32_t>::from_bits(9)).to_bits() == 9);  // corner
    static_assert(ymd::math::sinh<16>(ymd::math::fixed<16, int32_t>::from_bits(15)).to_bits() == 15);  // corner
    static_assert(ymd::math::sinh<16>(ymd::math::fixed<16, int32_t>::from_bits(16)).to_bits() == 16);  // corner
    static_assert(ymd::math::sinh<16>(ymd::math::fixed<16, int32_t>::from_bits(17)).to_bits() == 17);  // corner
    static_assert(ymd::math::sinh<16>(ymd::math::fixed<16, int32_t>::from_bits(31)).to_bits() == 31);  // corner
    static_assert(ymd::math::sinh<16>(ymd::math::fixed<16, int32_t>::from_bits(32)).to_bits() == 32);  // corner
    static_assert(ymd::math::sinh<16>(ymd::math::fixed<16, int32_t>::from_bits(33)).to_bits() == 33);  // corner
    static_assert(ymd::math::sinh<16>(ymd::math::fixed<16, int32_t>::from_bits(63)).to_bits() == 63);  // corner
    static_assert(ymd::math::sinh<16>(ymd::math::fixed<16, int32_t>::from_bits(64)).to_bits() == 64);  // corner
    static_assert(ymd::math::sinh<16>(ymd::math::fixed<16, int32_t>::from_bits(65)).to_bits() == 65);  // corner
    static_assert(ymd::math::sinh<16>(ymd::math::fixed<16, int32_t>::from_bits(127)).to_bits() == 127);  // corner
    static_assert(ymd::math::sinh<16>(ymd::math::fixed<16, int32_t>::from_bits(128)).to_bits() == 128);  // corner
    static_assert(ymd::math::sinh<16>(ymd::math::fixed<16, int32_t>::from_bits(129)).to_bits() == 129);  // corner
    static_assert(ymd::math::sinh<16>(ymd::math::fixed<16, int32_t>::from_bits(255)).to_bits() == 255);  // corner
    static_assert(ymd::math::sinh<16>(ymd::math::fixed<16, int32_t>::from_bits(256)).to_bits() == 256);  // corner
    static_assert(ymd::math::sinh<16>(ymd::math::fixed<16, int32_t>::from_bits(257)).to_bits() == 257);  // corner
    static_assert(ymd::math::sinh<16>(ymd::math::fixed<16, int32_t>::from_bits(511)).to_bits() == 511);  // corner
    static_assert(ymd::math::sinh<16>(ymd::math::fixed<16, int32_t>::from_bits(512)).to_bits() == 512);  // corner
    static_assert(ymd::math::sinh<16>(ymd::math::fixed<16, int32_t>::from_bits(513)).to_bits() == 513);  // corner
    static_assert(ymd::math::sinh<16>(ymd::math::fixed<16, int32_t>::from_bits(1023)).to_bits() == 1023);  // corner
    static_assert(ymd::math::sinh<16>(ymd::math::fixed<16, int32_t>::from_bits(1024)).to_bits() == 1024);  // corner
    static_assert(ymd::math::sinh<16>(ymd::math::fixed<16, int32_t>::from_bits(1025)).to_bits() == 1025);  // corner
    static_assert(ymd::math::sinh<16>(ymd::math::fixed<16, int32_t>::from_bits(2047)).to_bits() == 2047);  // corner
    static_assert(ymd::math::sinh<16>(ymd::math::fixed<16, int32_t>::from_bits(2048)).to_bits() == 2048);  // corner
    static_assert(ymd::math::sinh<16>(ymd::math::fixed<16, int32_t>::from_bits(2049)).to_bits() == 2049);  // corner
    static_assert(ymd::math::sinh<16>(ymd::math::fixed<16, int32_t>::from_bits(4095)).to_bits() == 4098);  // corner
    static_assert(ymd::math::sinh<16>(ymd::math::fixed<16, int32_t>::from_bits(4096)).to_bits() == 4099);  // corner
    static_assert(ymd::math::sinh<16>(ymd::math::fixed<16, int32_t>::from_bits(4097)).to_bits() == 4100);  // corner
    static_assert(ymd::math::sinh<16>(ymd::math::fixed<16, int32_t>::from_bits(8191)).to_bits() == 8213);  // corner
    static_assert(ymd::math::sinh<16>(ymd::math::fixed<16, int32_t>::from_bits(8192)).to_bits() == 8214);  // corner
    static_assert(ymd::math::sinh<16>(ymd::math::fixed<16, int32_t>::from_bits(8193)).to_bits() == 8214);  // corner
    static_assert(ymd::math::sinh<16>(ymd::math::fixed<16, int32_t>::from_bits(16383)).to_bits() == 16554);  // corner
    static_assert(ymd::math::sinh<16>(ymd::math::fixed<16, int32_t>::from_bits(16384)).to_bits() == 16555);  // corner
    static_assert(ymd::math::sinh<16>(ymd::math::fixed<16, int32_t>::from_bits(16385)).to_bits() == 16556);  // corner
    static_assert(ymd::math::sinh<16>(ymd::math::fixed<16, int32_t>::from_bits(32767)).to_bits() == 34149);  // corner
    static_assert(ymd::math::sinh<16>(ymd::math::fixed<16, int32_t>::from_bits(32768)).to_bits() == 34151);  // corner
    static_assert(ymd::math::sinh<16>(ymd::math::fixed<16, int32_t>::from_bits(32769)).to_bits() == 34152);  // corner
    static_assert(ymd::math::sinh<16>(ymd::math::fixed<16, int32_t>::from_bits(45416)).to_bits() == 49139);  // corner
    static_assert(ymd::math::sinh<16>(ymd::math::fixed<16, int32_t>::from_bits(45417)).to_bits() == 49141);  // corner
    static_assert(ymd::math::sinh<16>(ymd::math::fixed<16, int32_t>::from_bits(681389)).to_bits() == 1073702430);  // corner
    static_assert(ymd::math::sinh<16>(ymd::math::fixed<16, int32_t>::from_bits(681390)).to_bits() == 1073718813);  // corner
    static_assert(ymd::math::sinh<16>(ymd::math::fixed<16, int32_t>::from_bits(681391)).to_bits() == 1073735197);  // corner
    static_assert(ymd::math::cosh<16>(ymd::math::fixed<16, int32_t>::from_bits(-681391)).to_bits() == 1073735199u);  // corner
    static_assert(ymd::math::cosh<16>(ymd::math::fixed<16, int32_t>::from_bits(-681390)).to_bits() == 1073718816u);  // corner
    static_assert(ymd::math::cosh<16>(ymd::math::fixed<16, int32_t>::from_bits(-681389)).to_bits() == 1073702432u);  // corner
    static_assert(ymd::math::cosh<16>(ymd::math::fixed<16, int32_t>::from_bits(-45417)).to_bits() == 81913u);  // corner
    static_assert(ymd::math::cosh<16>(ymd::math::fixed<16, int32_t>::from_bits(-45416)).to_bits() == 81913u);  // corner
    static_assert(ymd::math::cosh<16>(ymd::math::fixed<16, int32_t>::from_bits(-32769)).to_bits() == 73900u);  // corner
    static_assert(ymd::math::cosh<16>(ymd::math::fixed<16, int32_t>::from_bits(-32768)).to_bits() == 73901u);  // corner
    static_assert(ymd::math::cosh<16>(ymd::math::fixed<16, int32_t>::from_bits(-32767)).to_bits() == 73900u);  // corner
    static_assert(ymd::math::cosh<16>(ymd::math::fixed<16, int32_t>::from_bits(-16385)).to_bits() == 67595u);  // corner
    static_assert(ymd::math::cosh<16>(ymd::math::fixed<16, int32_t>::from_bits(-16384)).to_bits() == 67595u);  // corner
    static_assert(ymd::math::cosh<16>(ymd::math::fixed<16, int32_t>::from_bits(-16383)).to_bits() == 67595u);  // corner
    static_assert(ymd::math::cosh<16>(ymd::math::fixed<16, int32_t>::from_bits(-8193)).to_bits() == 66049u);  // corner
    static_assert(ymd::math::cosh<16>(ymd::math::fixed<16, int32_t>::from_bits(-8192)).to_bits() == 66048u);  // corner
    static_assert(ymd::math::cosh<16>(ymd::math::fixed<16, int32_t>::from_bits(-8191)).to_bits() == 66049u);  // corner
    static_assert(ymd::math::cosh<16>(ymd::math::fixed<16, int32_t>::from_bits(-4097)).to_bits() == 65664u);  // corner
    static_assert(ymd::math::cosh<16>(ymd::math::fixed<16, int32_t>::from_bits(-4096)).to_bits() == 65664u);  // corner
    static_assert(ymd::math::cosh<16>(ymd::math::fixed<16, int32_t>::from_bits(-4095)).to_bits() == 65664u);  // corner
    static_assert(ymd::math::cosh<16>(ymd::math::fixed<16, int32_t>::from_bits(-2049)).to_bits() == 65568u);  // corner
    static_assert(ymd::math::cosh<16>(ymd::math::fixed<16, int32_t>::from_bits(-2048)).to_bits() == 65568u);  // corner
    static_assert(ymd::math::cosh<16>(ymd::math::fixed<16, int32_t>::from_bits(-2047)).to_bits() == 65568u);  // corner
    static_assert(ymd::math::cosh<16>(ymd::math::fixed<16, int32_t>::from_bits(-1025)).to_bits() == 65544u);  // corner
    static_assert(ymd::math::cosh<16>(ymd::math::fixed<16, int32_t>::from_bits(-1024)).to_bits() == 65544u);  // corner
    static_assert(ymd::math::cosh<16>(ymd::math::fixed<16, int32_t>::from_bits(-1023)).to_bits() == 65544u);  // corner
    static_assert(ymd::math::cosh<16>(ymd::math::fixed<16, int32_t>::from_bits(-513)).to_bits() == 65538u);  // corner
    static_assert(ymd::math::cosh<16>(ymd::math::fixed<16, int32_t>::from_bits(-512)).to_bits() == 65538u);  // corner
    static_assert(ymd::math::cosh<16>(ymd::math::fixed<16, int32_t>::from_bits(-511)).to_bits() == 65538u);  // corner
    static_assert(ymd::math::cosh<16>(ymd::math::fixed<16, int32_t>::from_bits(-257)).to_bits() == 65537u);  // corner
    static_assert(ymd::math::cosh<16>(ymd::math::fixed<16, int32_t>::from_bits(-256)).to_bits() == 65537u);  // corner
    static_assert(ymd::math::cosh<16>(ymd::math::fixed<16, int32_t>::from_bits(-255)).to_bits() == 65537u);  // corner
    static_assert(ymd::math::cosh<16>(ymd::math::fixed<16, int32_t>::from_bits(-129)).to_bits() == 65536u);  // corner
    static_assert(ymd::math::cosh<16>(ymd::math::fixed<16, int32_t>::from_bits(-128)).to_bits() == 65536u);  // corner
    static_assert(ymd::math::cosh<16>(ymd::math::fixed<16, int32_t>::from_bits(-127)).to_bits() == 65536u);  // corner
    static_assert(ymd::math::cosh<16>(ymd::math::fixed<16, int32_t>::from_bits(-65)).to_bits() == 65536u);  // corner
    static_assert(ymd::math::cosh<16>(ymd::math::fixed<16, int32_t>::from_bits(-64)).to_bits() == 65536u);  // corner
    static_assert(ymd::math::cosh<16>(ymd::math::fixed<16, int32_t>::from_bits(-63)).to_bits() == 65536u);  // corner
    static_assert(ymd::math::cosh<16>(ymd::math::fixed<16, int32_t>::from_bits(-33)).to_bits() == 65536u);  // corner
    static_assert(ymd::math::cosh<16>(ymd::math::fixed<16, int32_t>::from_bits(-32)).to_bits() == 65536u);  // corner
    static_assert(ymd::math::cosh<16>(ymd::math::fixed<16, int32_t>::from_bits(-31)).to_bits() == 65536u);  // corner
    static_assert(ymd::math::cosh<16>(ymd::math::fixed<16, int32_t>::from_bits(-17)).to_bits() == 65536u);  // corner
    static_assert(ymd::math::cosh<16>(ymd::math::fixed<16, int32_t>::from_bits(-16)).to_bits() == 65536u);  // corner
    static_assert(ymd::math::cosh<16>(ymd::math::fixed<16, int32_t>::from_bits(-15)).to_bits() == 65536u);  // corner
    static_assert(ymd::math::cosh<16>(ymd::math::fixed<16, int32_t>::from_bits(-9)).to_bits() == 65536u);  // corner
    static_assert(ymd::math::cosh<16>(ymd::math::fixed<16, int32_t>::from_bits(-8)).to_bits() == 65536u);  // corner
    static_assert(ymd::math::cosh<16>(ymd::math::fixed<16, int32_t>::from_bits(-7)).to_bits() == 65536u);  // corner
    static_assert(ymd::math::cosh<16>(ymd::math::fixed<16, int32_t>::from_bits(-5)).to_bits() == 65536u);  // corner
    static_assert(ymd::math::cosh<16>(ymd::math::fixed<16, int32_t>::from_bits(-4)).to_bits() == 65536u);  // corner
    static_assert(ymd::math::cosh<16>(ymd::math::fixed<16, int32_t>::from_bits(-3)).to_bits() == 65536u);  // corner
    static_assert(ymd::math::cosh<16>(ymd::math::fixed<16, int32_t>::from_bits(-2)).to_bits() == 65536u);  // corner
    static_assert(ymd::math::cosh<16>(ymd::math::fixed<16, int32_t>::from_bits(-1)).to_bits() == 65536u);  // corner
    static_assert(ymd::math::cosh<16>(ymd::math::fixed<16, int32_t>::from_bits(0)).to_bits() == 65536u);  // corner
    static_assert(ymd::math::cosh<16>(ymd::math::fixed<16, int32_t>::from_bits(1)).to_bits() == 65536u);  // corner
    static_assert(ymd::math::cosh<16>(ymd::math::fixed<16, int32_t>::from_bits(2)).to_bits() == 65536u);  // corner
    static_assert(ymd::math::cosh<16>(ymd::math::fixed<16, int32_t>::from_bits(3)).to_bits() == 65536u);  // corner
    static_assert(ymd::math::cosh<16>(ymd::math::fixed<16, int32_t>::from_bits(4)).to_bits() == 65536u);  // corner
    static_assert(ymd::math::cosh<16>(ymd::math::fixed<16, int32_t>::from_bits(5)).to_bits() == 65536u);  // corner
    static_assert(ymd::math::cosh<16>(ymd::math::fixed<16, int32_t>::from_bits(7)).to_bits() == 65536u);  // corner
    static_assert(ymd::math::cosh<16>(ymd::math::fixed<16, int32_t>::from_bits(8)).to_bits() == 65536u);  // corner
    static_assert(ymd::math::cosh<16>(ymd::math::fixed<16, int32_t>::from_bits(9)).to_bits() == 65536u);  // corner
    static_assert(ymd::math::cosh<16>(ymd::math::fixed<16, int32_t>::from_bits(15)).to_bits() == 65536u);  // corner
    static_assert(ymd::math::cosh<16>(ymd::math::fixed<16, int32_t>::from_bits(16)).to_bits() == 65536u);  // corner
    static_assert(ymd::math::cosh<16>(ymd::math::fixed<16, int32_t>::from_bits(17)).to_bits() == 65536u);  // corner
    static_assert(ymd::math::cosh<16>(ymd::math::fixed<16, int32_t>::from_bits(31)).to_bits() == 65536u);  // corner
    static_assert(ymd::math::cosh<16>(ymd::math::fixed<16, int32_t>::from_bits(32)).to_bits() == 65536u);  // corner
    static_assert(ymd::math::cosh<16>(ymd::math::fixed<16, int32_t>::from_bits(33)).to_bits() == 65536u);  // corner
    static_assert(ymd::math::cosh<16>(ymd::math::fixed<16, int32_t>::from_bits(63)).to_bits() == 65536u);  // corner
    static_assert(ymd::math::cosh<16>(ymd::math::fixed<16, int32_t>::from_bits(64)).to_bits() == 65536u);  // corner
    static_assert(ymd::math::cosh<16>(ymd::math::fixed<16, int32_t>::from_bits(65)).to_bits() == 65536u);  // corner
    static_assert(ymd::math::cosh<16>(ymd::math::fixed<16, int32_t>::from_bits(127)).to_bits() == 65536u);  // corner
    static_assert(ymd::math::cosh<16>(ymd::math::fixed<16, int32_t>::from_bits(128)).to_bits() == 65536u);  // corner
    static_assert(ymd::math::cosh<16>(ymd::math::fixed<16, int32_t>::from_bits(129)).to_bits() == 65536u);  // corner
    static_assert(ymd::math::cosh<16>(ymd::math::fixed<16, int32_t>::from_bits(255)).to_bits() == 65537u);  // corner
    static_assert(ymd::math::cosh<16>(ymd::math::fixed<16, int32_t>::from_bits(256)).to_bits() == 65537u);  // corner
    static_assert(ymd::math::cosh<16>(ymd::math::fixed<16, int32_t>::from_bits(257)).to_bits() == 65537u);  // corner
    static_assert(ymd::math::cosh<16>(ymd::math::fixed<16, int32_t>::from_bits(511)).to_bits() == 65538u);  // corner
    static_assert(ymd::math::cosh<16>(ymd::math::fixed<16, int32_t>::from_bits(512)).to_bits() == 65538u);  // corner
    static_assert(ymd::math::cosh<16>(ymd::math::fixed<16, int32_t>::from_bits(513)).to_bits() == 65538u);  // corner
    static_assert(ymd::math::cosh<16>(ymd::math::fixed<16, int32_t>::from_bits(1023)).to_bits() == 65544u);  // corner
    static_assert(ymd::math::cosh<16>(ymd::math::fixed<16, int32_t>::from_bits(1024)).to_bits() == 65544u);  // corner
    static_assert(ymd::math::cosh<16>(ymd::math::fixed<16, int32_t>::from_bits(1025)).to_bits() == 65544u);  // corner
    static_assert(ymd::math::cosh<16>(ymd::math::fixed<16, int32_t>::from_bits(2047)).to_bits() == 65568u);  // corner
    static_assert(ymd::math::cosh<16>(ymd::math::fixed<16, int32_t>::from_bits(2048)).to_bits() == 65568u);  // corner
    static_assert(ymd::math::cosh<16>(ymd::math::fixed<16, int32_t>::from_bits(2049)).to_bits() == 65568u);  // corner
    static_assert(ymd::math::cosh<16>(ymd::math::fixed<16, int32_t>::from_bits(4095)).to_bits() == 65664u);  // corner
    static_assert(ymd::math::cosh<16>(ymd::math::fixed<16, int32_t>::from_bits(4096)).to_bits() == 65664u);  // corner
    static_assert(ymd::math::cosh<16>(ymd::math::fixed<16, int32_t>::from_bits(4097)).to_bits() == 65664u);  // corner
    static_assert(ymd::math::cosh<16>(ymd::math::fixed<16, int32_t>::from_bits(8191)).to_bits() == 66049u);  // corner
    static_assert(ymd::math::cosh<16>(ymd::math::fixed<16, int32_t>::from_bits(8192)).to_bits() == 66048u);  // corner
    static_assert(ymd::math::cosh<16>(ymd::math::fixed<16, int32_t>::from_bits(8193)).to_bits() == 66049u);  // corner
    static_assert(ymd::math::cosh<16>(ymd::math::fixed<16, int32_t>::from_bits(16383)).to_bits() == 67595u);  // corner
    static_assert(ymd::math::cosh<16>(ymd::math::fixed<16, int32_t>::from_bits(16384)).to_bits() == 67595u);  // corner
    static_assert(ymd::math::cosh<16>(ymd::math::fixed<16, int32_t>::from_bits(16385)).to_bits() == 67595u);  // corner
    static_assert(ymd::math::cosh<16>(ymd::math::fixed<16, int32_t>::from_bits(32767)).to_bits() == 73900u);  // corner
    static_assert(ymd::math::cosh<16>(ymd::math::fixed<16, int32_t>::from_bits(32768)).to_bits() == 73901u);  // corner
    static_assert(ymd::math::cosh<16>(ymd::math::fixed<16, int32_t>::from_bits(32769)).to_bits() == 73900u);  // corner
    static_assert(ymd::math::cosh<16>(ymd::math::fixed<16, int32_t>::from_bits(45416)).to_bits() == 81913u);  // corner
    static_assert(ymd::math::cosh<16>(ymd::math::fixed<16, int32_t>::from_bits(45417)).to_bits() == 81913u);  // corner
    static_assert(ymd::math::cosh<16>(ymd::math::fixed<16, int32_t>::from_bits(681389)).to_bits() == 1073702432u);  // corner
    static_assert(ymd::math::cosh<16>(ymd::math::fixed<16, int32_t>::from_bits(681390)).to_bits() == 1073718816u);  // corner
    static_assert(ymd::math::cosh<16>(ymd::math::fixed<16, int32_t>::from_bits(681391)).to_bits() == 1073735199u);  // corner
    static_assert(ymd::math::tanh<16>(ymd::math::fixed<16, int32_t>::from_bits(-340695)).to_bits() == -65530);  // corner
    static_assert(ymd::math::tanh<16>(ymd::math::fixed<16, int32_t>::from_bits(-340694)).to_bits() == -65530);  // corner
    static_assert(ymd::math::tanh<16>(ymd::math::fixed<16, int32_t>::from_bits(-340693)).to_bits() == -65530);  // corner
    static_assert(ymd::math::tanh<16>(ymd::math::fixed<16, int32_t>::from_bits(-45417)).to_bits() == -39314);  // corner
    static_assert(ymd::math::tanh<16>(ymd::math::fixed<16, int32_t>::from_bits(-45416)).to_bits() == -39314);  // corner
    static_assert(ymd::math::tanh<16>(ymd::math::fixed<16, int32_t>::from_bits(-32769)).to_bits() == -30284);  // corner
    static_assert(ymd::math::tanh<16>(ymd::math::fixed<16, int32_t>::from_bits(-32768)).to_bits() == -30284);  // corner
    static_assert(ymd::math::tanh<16>(ymd::math::fixed<16, int32_t>::from_bits(-32767)).to_bits() == -30282);  // corner
    static_assert(ymd::math::tanh<16>(ymd::math::fixed<16, int32_t>::from_bits(-16385)).to_bits() == -16050);  // corner
    static_assert(ymd::math::tanh<16>(ymd::math::fixed<16, int32_t>::from_bits(-16384)).to_bits() == -16050);  // corner
    static_assert(ymd::math::tanh<16>(ymd::math::fixed<16, int32_t>::from_bits(-16383)).to_bits() == -16048);  // corner
    static_assert(ymd::math::tanh<16>(ymd::math::fixed<16, int32_t>::from_bits(-8193)).to_bits() == -8150);  // corner
    static_assert(ymd::math::tanh<16>(ymd::math::fixed<16, int32_t>::from_bits(-8192)).to_bits() == -8148);  // corner
    static_assert(ymd::math::tanh<16>(ymd::math::fixed<16, int32_t>::from_bits(-8191)).to_bits() == -8148);  // corner
    static_assert(ymd::math::tanh<16>(ymd::math::fixed<16, int32_t>::from_bits(-4097)).to_bits() == -4090);  // corner
    static_assert(ymd::math::tanh<16>(ymd::math::fixed<16, int32_t>::from_bits(-4096)).to_bits() == -4090);  // corner
    static_assert(ymd::math::tanh<16>(ymd::math::fixed<16, int32_t>::from_bits(-4095)).to_bits() == -4088);  // corner
    static_assert(ymd::math::tanh<16>(ymd::math::fixed<16, int32_t>::from_bits(-2049)).to_bits() == -2048);  // corner
    static_assert(ymd::math::tanh<16>(ymd::math::fixed<16, int32_t>::from_bits(-2048)).to_bits() == -2046);  // corner
    static_assert(ymd::math::tanh<16>(ymd::math::fixed<16, int32_t>::from_bits(-2047)).to_bits() == -2046);  // corner
    static_assert(ymd::math::tanh<16>(ymd::math::fixed<16, int32_t>::from_bits(-1025)).to_bits() == -1024);  // corner
    static_assert(ymd::math::tanh<16>(ymd::math::fixed<16, int32_t>::from_bits(-1024)).to_bits() == -1022);  // corner
    static_assert(ymd::math::tanh<16>(ymd::math::fixed<16, int32_t>::from_bits(-1023)).to_bits() == -1022);  // corner
    static_assert(ymd::math::tanh<16>(ymd::math::fixed<16, int32_t>::from_bits(-513)).to_bits() == -512);  // corner
    static_assert(ymd::math::tanh<16>(ymd::math::fixed<16, int32_t>::from_bits(-512)).to_bits() == -510);  // corner
    static_assert(ymd::math::tanh<16>(ymd::math::fixed<16, int32_t>::from_bits(-511)).to_bits() == -510);  // corner
    static_assert(ymd::math::tanh<16>(ymd::math::fixed<16, int32_t>::from_bits(-257)).to_bits() == -256);  // corner
    static_assert(ymd::math::tanh<16>(ymd::math::fixed<16, int32_t>::from_bits(-256)).to_bits() == -254);  // corner
    static_assert(ymd::math::tanh<16>(ymd::math::fixed<16, int32_t>::from_bits(-255)).to_bits() == -254);  // corner
    static_assert(ymd::math::tanh<16>(ymd::math::fixed<16, int32_t>::from_bits(-129)).to_bits() == -128);  // corner
    static_assert(ymd::math::tanh<16>(ymd::math::fixed<16, int32_t>::from_bits(-128)).to_bits() == -126);  // corner
    static_assert(ymd::math::tanh<16>(ymd::math::fixed<16, int32_t>::from_bits(-127)).to_bits() == -126);  // corner
    static_assert(ymd::math::tanh<16>(ymd::math::fixed<16, int32_t>::from_bits(-65)).to_bits() == -64);  // corner
    static_assert(ymd::math::tanh<16>(ymd::math::fixed<16, int32_t>::from_bits(-64)).to_bits() == -64);  // corner
    static_assert(ymd::math::tanh<16>(ymd::math::fixed<16, int32_t>::from_bits(-63)).to_bits() == -62);  // corner
    static_assert(ymd::math::tanh<16>(ymd::math::fixed<16, int32_t>::from_bits(-33)).to_bits() == -32);  // corner
    static_assert(ymd::math::tanh<16>(ymd::math::fixed<16, int32_t>::from_bits(-32)).to_bits() == -32);  // corner
    static_assert(ymd::math::tanh<16>(ymd::math::fixed<16, int32_t>::from_bits(-31)).to_bits() == -30);  // corner
    static_assert(ymd::math::tanh<16>(ymd::math::fixed<16, int32_t>::from_bits(-17)).to_bits() == -16);  // corner
    static_assert(ymd::math::tanh<16>(ymd::math::fixed<16, int32_t>::from_bits(-16)).to_bits() == -16);  // corner
    static_assert(ymd::math::tanh<16>(ymd::math::fixed<16, int32_t>::from_bits(-15)).to_bits() == -14);  // corner
    static_assert(ymd::math::tanh<16>(ymd::math::fixed<16, int32_t>::from_bits(-9)).to_bits() == -8);  // corner
    static_assert(ymd::math::tanh<16>(ymd::math::fixed<16, int32_t>::from_bits(-8)).to_bits() == -8);  // corner
    static_assert(ymd::math::tanh<16>(ymd::math::fixed<16, int32_t>::from_bits(-7)).to_bits() == -6);  // corner
    static_assert(ymd::math::tanh<16>(ymd::math::fixed<16, int32_t>::from_bits(-5)).to_bits() == -4);  // corner
    static_assert(ymd::math::tanh<16>(ymd::math::fixed<16, int32_t>::from_bits(-4)).to_bits() == -4);  // corner
    static_assert(ymd::math::tanh<16>(ymd::math::fixed<16, int32_t>::from_bits(-3)).to_bits() == -2);  // corner
    static_assert(ymd::math::tanh<16>(ymd::math::fixed<16, int32_t>::from_bits(-2)).to_bits() == -2);  // corner
    static_assert(ymd::math::tanh<16>(ymd::math::fixed<16, int32_t>::from_bits(-1)).to_bits() == 0);  // corner
    static_assert(ymd::math::tanh<16>(ymd::math::fixed<16, int32_t>::from_bits(0)).to_bits() == 0);  // corner
    static_assert(ymd::math::tanh<16>(ymd::math::fixed<16, int32_t>::from_bits(1)).to_bits() == 2);  // corner
    static_assert(ymd::math::tanh<16>(ymd::math::fixed<16, int32_t>::from_bits(2)).to_bits() == 4);  // corner
    static_assert(ymd::math::tanh<16>(ymd::math::fixed<16, int32_t>::from_bits(3)).to_bits() == 4);  // corner
    static_assert(ymd::math::tanh<16>(ymd::math::fixed<16, int32_t>::from_bits(4)).to_bits() == 6);  // corner
    static_assert(ymd::math::tanh<16>(ymd::math::fixed<16, int32_t>::from_bits(5)).to_bits() == 6);  // corner
    static_assert(ymd::math::tanh<16>(ymd::math::fixed<16, int32_t>::from_bits(7)).to_bits() == 8);  // corner
    static_assert(ymd::math::tanh<16>(ymd::math::fixed<16, int32_t>::from_bits(8)).to_bits() == 10);  // corner
    static_assert(ymd::math::tanh<16>(ymd::math::fixed<16, int32_t>::from_bits(9)).to_bits() == 10);  // corner
    static_assert(ymd::math::tanh<16>(ymd::math::fixed<16, int32_t>::from_bits(15)).to_bits() == 16);  // corner
    static_assert(ymd::math::tanh<16>(ymd::math::fixed<16, int32_t>::from_bits(16)).to_bits() == 18);  // corner
    static_assert(ymd::math::tanh<16>(ymd::math::fixed<16, int32_t>::from_bits(17)).to_bits() == 18);  // corner
    static_assert(ymd::math::tanh<16>(ymd::math::fixed<16, int32_t>::from_bits(31)).to_bits() == 32);  // corner
    static_assert(ymd::math::tanh<16>(ymd::math::fixed<16, int32_t>::from_bits(32)).to_bits() == 34);  // corner
    static_assert(ymd::math::tanh<16>(ymd::math::fixed<16, int32_t>::from_bits(33)).to_bits() == 34);  // corner
    static_assert(ymd::math::tanh<16>(ymd::math::fixed<16, int32_t>::from_bits(63)).to_bits() == 64);  // corner
    static_assert(ymd::math::tanh<16>(ymd::math::fixed<16, int32_t>::from_bits(64)).to_bits() == 66);  // corner
    static_assert(ymd::math::tanh<16>(ymd::math::fixed<16, int32_t>::from_bits(65)).to_bits() == 66);  // corner
    static_assert(ymd::math::tanh<16>(ymd::math::fixed<16, int32_t>::from_bits(127)).to_bits() == 128);  // corner
    static_assert(ymd::math::tanh<16>(ymd::math::fixed<16, int32_t>::from_bits(128)).to_bits() == 130);  // corner
    static_assert(ymd::math::tanh<16>(ymd::math::fixed<16, int32_t>::from_bits(129)).to_bits() == 130);  // corner
    static_assert(ymd::math::tanh<16>(ymd::math::fixed<16, int32_t>::from_bits(255)).to_bits() == 256);  // corner
    static_assert(ymd::math::tanh<16>(ymd::math::fixed<16, int32_t>::from_bits(256)).to_bits() == 258);  // corner
    static_assert(ymd::math::tanh<16>(ymd::math::fixed<16, int32_t>::from_bits(257)).to_bits() == 258);  // corner
    static_assert(ymd::math::tanh<16>(ymd::math::fixed<16, int32_t>::from_bits(511)).to_bits() == 512);  // corner
    static_assert(ymd::math::tanh<16>(ymd::math::fixed<16, int32_t>::from_bits(512)).to_bits() == 514);  // corner
    static_assert(ymd::math::tanh<16>(ymd::math::fixed<16, int32_t>::from_bits(513)).to_bits() == 514);  // corner
    static_assert(ymd::math::tanh<16>(ymd::math::fixed<16, int32_t>::from_bits(1023)).to_bits() == 1024);  // corner
    static_assert(ymd::math::tanh<16>(ymd::math::fixed<16, int32_t>::from_bits(1024)).to_bits() == 1026);  // corner
    static_assert(ymd::math::tanh<16>(ymd::math::fixed<16, int32_t>::from_bits(1025)).to_bits() == 1026);  // corner
    static_assert(ymd::math::tanh<16>(ymd::math::fixed<16, int32_t>::from_bits(2047)).to_bits() == 2048);  // corner
    static_assert(ymd::math::tanh<16>(ymd::math::fixed<16, int32_t>::from_bits(2048)).to_bits() == 2048);  // corner
    static_assert(ymd::math::tanh<16>(ymd::math::fixed<16, int32_t>::from_bits(2049)).to_bits() == 2050);  // corner
    static_assert(ymd::math::tanh<16>(ymd::math::fixed<16, int32_t>::from_bits(4095)).to_bits() == 4092);  // corner
    static_assert(ymd::math::tanh<16>(ymd::math::fixed<16, int32_t>::from_bits(4096)).to_bits() == 4092);  // corner
    static_assert(ymd::math::tanh<16>(ymd::math::fixed<16, int32_t>::from_bits(4097)).to_bits() == 4092);  // corner
    static_assert(ymd::math::tanh<16>(ymd::math::fixed<16, int32_t>::from_bits(8191)).to_bits() == 8150);  // corner
    static_assert(ymd::math::tanh<16>(ymd::math::fixed<16, int32_t>::from_bits(8192)).to_bits() == 8152);  // corner
    static_assert(ymd::math::tanh<16>(ymd::math::fixed<16, int32_t>::from_bits(8193)).to_bits() == 8152);  // corner
    static_assert(ymd::math::tanh<16>(ymd::math::fixed<16, int32_t>::from_bits(16383)).to_bits() == 16052);  // corner
    static_assert(ymd::math::tanh<16>(ymd::math::fixed<16, int32_t>::from_bits(16384)).to_bits() == 16052);  // corner
    static_assert(ymd::math::tanh<16>(ymd::math::fixed<16, int32_t>::from_bits(16385)).to_bits() == 16054);  // corner
    static_assert(ymd::math::tanh<16>(ymd::math::fixed<16, int32_t>::from_bits(32767)).to_bits() == 30286);  // corner
    static_assert(ymd::math::tanh<16>(ymd::math::fixed<16, int32_t>::from_bits(32768)).to_bits() == 30286);  // corner
    static_assert(ymd::math::tanh<16>(ymd::math::fixed<16, int32_t>::from_bits(32769)).to_bits() == 30288);  // corner
    static_assert(ymd::math::tanh<16>(ymd::math::fixed<16, int32_t>::from_bits(45416)).to_bits() == 39316);  // corner
    static_assert(ymd::math::tanh<16>(ymd::math::fixed<16, int32_t>::from_bits(45417)).to_bits() == 39316);  // corner
    static_assert(ymd::math::tanh<16>(ymd::math::fixed<16, int32_t>::from_bits(340693)).to_bits() == 65532);  // corner
    static_assert(ymd::math::tanh<16>(ymd::math::fixed<16, int32_t>::from_bits(340694)).to_bits() == 65532);  // corner
    static_assert(ymd::math::tanh<16>(ymd::math::fixed<16, int32_t>::from_bits(340695)).to_bits() == 65534);  // corner
    static_assert(ymd::math::sigmoid<16>(ymd::math::fixed<16, int32_t>::from_bits(-681391)).to_bits() == 1u);  // corner
    static_assert(ymd::math::sigmoid<16>(ymd::math::fixed<16, int32_t>::from_bits(-681390)).to_bits() == 1u);  // corner
    static_assert(ymd::math::sigmoid<16>(ymd::math::fixed<16, int32_t>::from_bits(-681389)).to_bits() == 2u);  // corner
    static_assert(ymd::math::sigmoid<16>(ymd::math::fixed<16, int32_t>::from_bits(-45417)).to_bits() == 21847u);  // corner
    static_assert(ymd::math::sigmoid<16>(ymd::math::fixed<16, int32_t>::from_bits(-45416)).to_bits() == 21847u);  // corner
    static_assert(ymd::math::sigmoid<16>(ymd::math::fixed<16, int32_t>::from_bits(-32769)).to_bits() == 24742u);  // corner
    static_assert(ymd::math::sigmoid<16>(ymd::math::fixed<16, int32_t>::from_bits(-32768)).to_bits() == 24742u);  // corner
    static_assert(ymd::math::sigmoid<16>(ymd::math::fixed<16, int32_t>::from_bits(-32767)).to_bits() == 24742u);  // corner
    static_assert(ymd::math::sigmoid<16>(ymd::math::fixed<16, int32_t>::from_bits(-16385)).to_bits() == 28692u);  // corner
    static_assert(ymd::math::sigmoid<16>(ymd::math::fixed<16, int32_t>::from_bits(-16384)).to_bits() == 28692u);  // corner
    static_assert(ymd::math::sigmoid<16>(ymd::math::fixed<16, int32_t>::from_bits(-16383)).to_bits() == 28693u);  // corner
    static_assert(ymd::math::sigmoid<16>(ymd::math::fixed<16, int32_t>::from_bits(-8193)).to_bits() == 30722u);  // corner
    static_assert(ymd::math::sigmoid<16>(ymd::math::fixed<16, int32_t>::from_bits(-8192)).to_bits() == 30722u);  // corner
    static_assert(ymd::math::sigmoid<16>(ymd::math::fixed<16, int32_t>::from_bits(-8191)).to_bits() == 30722u);  // corner
    static_assert(ymd::math::sigmoid<16>(ymd::math::fixed<16, int32_t>::from_bits(-4097)).to_bits() == 31743u);  // corner
    static_assert(ymd::math::sigmoid<16>(ymd::math::fixed<16, int32_t>::from_bits(-4096)).to_bits() == 31744u);  // corner
    static_assert(ymd::math::sigmoid<16>(ymd::math::fixed<16, int32_t>::from_bits(-4095)).to_bits() == 31744u);  // corner
    static_assert(ymd::math::sigmoid<16>(ymd::math::fixed<16, int32_t>::from_bits(-2049)).to_bits() == 32255u);  // corner
    static_assert(ymd::math::sigmoid<16>(ymd::math::fixed<16, int32_t>::from_bits(-2048)).to_bits() == 32255u);  // corner
    static_assert(ymd::math::sigmoid<16>(ymd::math::fixed<16, int32_t>::from_bits(-2047)).to_bits() == 32256u);  // corner
    static_assert(ymd::math::sigmoid<16>(ymd::math::fixed<16, int32_t>::from_bits(-1025)).to_bits() == 32511u);  // corner
    static_assert(ymd::math::sigmoid<16>(ymd::math::fixed<16, int32_t>::from_bits(-1024)).to_bits() == 32511u);  // corner
    static_assert(ymd::math::sigmoid<16>(ymd::math::fixed<16, int32_t>::from_bits(-1023)).to_bits() == 32512u);  // corner
    static_assert(ymd::math::sigmoid<16>(ymd::math::fixed<16, int32_t>::from_bits(-513)).to_bits() == 32639u);  // corner
    static_assert(ymd::math::sigmoid<16>(ymd::math::fixed<16, int32_t>::from_bits(-512)).to_bits() == 32639u);  // corner
    static_assert(ymd::math::sigmoid<16>(ymd::math::fixed<16, int32_t>::from_bits(-511)).to_bits() == 32640u);  // corner
    static_assert(ymd::math::sigmoid<16>(ymd::math::fixed<16, int32_t>::from_bits(-257)).to_bits() == 32703u);  // corner
    static_assert(ymd::math::sigmoid<16>(ymd::math::fixed<16, int32_t>::from_bits(-256)).to_bits() == 32703u);  // corner
    static_assert(ymd::math::sigmoid<16>(ymd::math::fixed<16, int32_t>::from_bits(-255)).to_bits() == 32704u);  // corner
    static_assert(ymd::math::sigmoid<16>(ymd::math::fixed<16, int32_t>::from_bits(-129)).to_bits() == 32735u);  // corner
    static_assert(ymd::math::sigmoid<16>(ymd::math::fixed<16, int32_t>::from_bits(-128)).to_bits() == 32735u);  // corner
    static_assert(ymd::math::sigmoid<16>(ymd::math::fixed<16, int32_t>::from_bits(-127)).to_bits() == 32736u);  // corner
    static_assert(ymd::math::sigmoid<16>(ymd::math::fixed<16, int32_t>::from_bits(-65)).to_bits() == 32751u);  // corner
    static_assert(ymd::math::sigmoid<16>(ymd::math::fixed<16, int32_t>::from_bits(-64)).to_bits() == 32751u);  // corner
    static_assert(ymd::math::sigmoid<16>(ymd::math::fixed<16, int32_t>::from_bits(-63)).to_bits() == 32752u);  // corner
    static_assert(ymd::math::sigmoid<16>(ymd::math::fixed<16, int32_t>::from_bits(-33)).to_bits() == 32759u);  // corner
    static_assert(ymd::math::sigmoid<16>(ymd::math::fixed<16, int32_t>::from_bits(-32)).to_bits() == 32759u);  // corner
    static_assert(ymd::math::sigmoid<16>(ymd::math::fixed<16, int32_t>::from_bits(-31)).to_bits() == 32760u);  // corner
    static_assert(ymd::math::sigmoid<16>(ymd::math::fixed<16, int32_t>::from_bits(-17)).to_bits() == 32763u);  // corner
    static_assert(ymd::math::sigmoid<16>(ymd::math::fixed<16, int32_t>::from_bits(-16)).to_bits() == 32763u);  // corner
    static_assert(ymd::math::sigmoid<16>(ymd::math::fixed<16, int32_t>::from_bits(-15)).to_bits() == 32764u);  // corner
    static_assert(ymd::math::sigmoid<16>(ymd::math::fixed<16, int32_t>::from_bits(-9)).to_bits() == 32765u);  // corner
    static_assert(ymd::math::sigmoid<16>(ymd::math::fixed<16, int32_t>::from_bits(-8)).to_bits() == 32765u);  // corner
    static_assert(ymd::math::sigmoid<16>(ymd::math::fixed<16, int32_t>::from_bits(-7)).to_bits() == 32766u);  // corner
    static_assert(ymd::math::sigmoid<16>(ymd::math::fixed<16, int32_t>::from_bits(-5)).to_bits() == 32766u);  // corner
    static_assert(ymd::math::sigmoid<16>(ymd::math::fixed<16, int32_t>::from_bits(-4)).to_bits() == 32766u);  // corner
    static_assert(ymd::math::sigmoid<16>(ymd::math::fixed<16, int32_t>::from_bits(-3)).to_bits() == 32767u);  // corner
    static_assert(ymd::math::sigmoid<16>(ymd::math::fixed<16, int32_t>::from_bits(-2)).to_bits() == 32767u);  // corner
    static_assert(ymd::math::sigmoid<16>(ymd::math::fixed<16, int32_t>::from_bits(-1)).to_bits() == 32767u);  // corner
    static_assert(ymd::math::sigmoid<16>(ymd::math::fixed<16, int32_t>::from_bits(0)).to_bits() == 32768u);  // corner
    static_assert(ymd::math::sigmoid<16>(ymd::math::fixed<16, int32_t>::from_bits(1)).to_bits() == 32768u);  // corner
    static_assert(ymd::math::sigmoid<16>(ymd::math::fixed<16, int32_t>::from_bits(2)).to_bits() == 32768u);  // corner
    static_assert(ymd::math::sigmoid<16>(ymd::math::fixed<16, int32_t>::from_bits(3)).to_bits() == 32768u);  // corner
    static_assert(ymd::math::sigmoid<16>(ymd::math::fixed<16, int32_t>::from_bits(4)).to_bits() == 32769u);  // corner
    static_assert(ymd::math::sigmoid<16>(ymd::math::fixed<16, int32_t>::from_bits(5)).to_bits() == 32769u);  // corner
    static_assert(ymd::math::sigmoid<16>(ymd::math::fixed<16, int32_t>::from_bits(7)).to_bits() == 32769u);  // corner
    static_assert(ymd::math::sigmoid<16>(ymd::math::fixed<16, int32_t>::from_bits(8)).to_bits() == 32770u);  // corner
    static_assert(ymd::math::sigmoid<16>(ymd::math::fixed<16, int32_t>::from_bits(9)).to_bits() == 32770u);  // corner
    static_assert(ymd::math::sigmoid<16>(ymd::math::fixed<16, int32_t>::from_bits(15)).to_bits() == 32771u);  // corner
    static_assert(ymd::math::sigmoid<16>(ymd::math::fixed<16, int32_t>::from_bits(16)).to_bits() == 32772u);  // corner
    static_assert(ymd::math::sigmoid<16>(ymd::math::fixed<16, int32_t>::from_bits(17)).to_bits() == 32772u);  // corner
    static_assert(ymd::math::sigmoid<16>(ymd::math::fixed<16, int32_t>::from_bits(31)).to_bits() == 32775u);  // corner
    static_assert(ymd::math::sigmoid<16>(ymd::math::fixed<16, int32_t>::from_bits(32)).to_bits() == 32776u);  // corner
    static_assert(ymd::math::sigmoid<16>(ymd::math::fixed<16, int32_t>::from_bits(33)).to_bits() == 32776u);  // corner
    static_assert(ymd::math::sigmoid<16>(ymd::math::fixed<16, int32_t>::from_bits(63)).to_bits() == 32783u);  // corner
    static_assert(ymd::math::sigmoid<16>(ymd::math::fixed<16, int32_t>::from_bits(64)).to_bits() == 32784u);  // corner
    static_assert(ymd::math::sigmoid<16>(ymd::math::fixed<16, int32_t>::from_bits(65)).to_bits() == 32784u);  // corner
    static_assert(ymd::math::sigmoid<16>(ymd::math::fixed<16, int32_t>::from_bits(127)).to_bits() == 32799u);  // corner
    static_assert(ymd::math::sigmoid<16>(ymd::math::fixed<16, int32_t>::from_bits(128)).to_bits() == 32800u);  // corner
    static_assert(ymd::math::sigmoid<16>(ymd::math::fixed<16, int32_t>::from_bits(129)).to_bits() == 32800u);  // corner
    static_assert(ymd::math::sigmoid<16>(ymd::math::fixed<16, int32_t>::from_bits(255)).to_bits() == 32831u);  // corner
    static_assert(ymd::math::sigmoid<16>(ymd::math::fixed<16, int32_t>::from_bits(256)).to_bits() == 32831u);  // corner
    static_assert(ymd::math::sigmoid<16>(ymd::math::fixed<16, int32_t>::from_bits(257)).to_bits() == 32832u);  // corner
    static_assert(ymd::math::sigmoid<16>(ymd::math::fixed<16, int32_t>::from_bits(511)).to_bits() == 32895u);  // corner
    static_assert(ymd::math::sigmoid<16>(ymd::math::fixed<16, int32_t>::from_bits(512)).to_bits() == 32895u);  // corner
    static_assert(ymd::math::sigmoid<16>(ymd::math::fixed<16, int32_t>::from_bits(513)).to_bits() == 32896u);  // corner
    static_assert(ymd::math::sigmoid<16>(ymd::math::fixed<16, int32_t>::from_bits(1023)).to_bits() == 33023u);  // corner
    static_assert(ymd::math::sigmoid<16>(ymd::math::fixed<16, int32_t>::from_bits(1024)).to_bits() == 33023u);  // corner
    static_assert(ymd::math::sigmoid<16>(ymd::math::fixed<16, int32_t>::from_bits(1025)).to_bits() == 33024u);  // corner
    static_assert(ymd::math::sigmoid<16>(ymd::math::fixed<16, int32_t>::from_bits(2047)).to_bits() == 33279u);  // corner
    static_assert(ymd::math::sigmoid<16>(ymd::math::fixed<16, int32_t>::from_bits(2048)).to_bits() == 33279u);  // corner
    static_assert(ymd::math::sigmoid<16>(ymd::math::fixed<16, int32_t>::from_bits(2049)).to_bits() == 33280u);  // corner
    static_assert(ymd::math::sigmoid<16>(ymd::math::fixed<16, int32_t>::from_bits(4095)).to_bits() == 33791u);  // corner
    static_assert(ymd::math::sigmoid<16>(ymd::math::fixed<16, int32_t>::from_bits(4096)).to_bits() == 33791u);  // corner
    static_assert(ymd::math::sigmoid<16>(ymd::math::fixed<16, int32_t>::from_bits(4097)).to_bits() == 33791u);  // corner
    static_assert(ymd::math::sigmoid<16>(ymd::math::fixed<16, int32_t>::from_bits(8191)).to_bits() == 34813u);  // corner
    static_assert(ymd::math::sigmoid<16>(ymd::math::fixed<16, int32_t>::from_bits(8192)).to_bits() == 34813u);  // corner
    static_assert(ymd::math::sigmoid<16>(ymd::math::fixed<16, int32_t>::from_bits(8193)).to_bits() == 34813u);  // corner
    static_assert(ymd::math::sigmoid<16>(ymd::math::fixed<16, int32_t>::from_bits(16383)).to_bits() == 36842u);  // corner
    static_assert(ymd::math::sigmoid<16>(ymd::math::fixed<16, int32_t>::from_bits(16384)).to_bits() == 36842u);  // corner
    static_assert(ymd::math::sigmoid<16>(ymd::math::fixed<16, int32_t>::from_bits(16385)).to_bits() == 36842u);  // corner
    static_assert(ymd::math::sigmoid<16>(ymd::math::fixed<16, int32_t>::from_bits(32767)).to_bits() == 40792u);  // corner
    static_assert(ymd::math::sigmoid<16>(ymd::math::fixed<16, int32_t>::from_bits(32768)).to_bits() == 40793u);  // corner
    static_assert(ymd::math::sigmoid<16>(ymd::math::fixed<16, int32_t>::from_bits(32769)).to_bits() == 40793u);  // corner
    static_assert(ymd::math::sigmoid<16>(ymd::math::fixed<16, int32_t>::from_bits(45416)).to_bits() == 43688u);  // corner
    static_assert(ymd::math::sigmoid<16>(ymd::math::fixed<16, int32_t>::from_bits(45417)).to_bits() == 43688u);  // corner
    static_assert(ymd::math::sigmoid<16>(ymd::math::fixed<16, int32_t>::from_bits(681389)).to_bits() == 65533u);  // corner
    static_assert(ymd::math::sigmoid<16>(ymd::math::fixed<16, int32_t>::from_bits(681390)).to_bits() == 65533u);  // corner
    static_assert(ymd::math::sigmoid<16>(ymd::math::fixed<16, int32_t>::from_bits(681391)).to_bits() == 65533u);  // corner
    static_assert(ymd::math::artanh<16>(ymd::math::fixed<16, int32_t>::from_bits(-32767)).to_bits() == -35997);  // corner
    static_assert(ymd::math::artanh<16>(ymd::math::fixed<16, int32_t>::from_bits(-32766)).to_bits() == -35996);  // corner
    static_assert(ymd::math::artanh<16>(ymd::math::fixed<16, int32_t>::from_bits(-32765)).to_bits() == -35994);  // corner
    static_assert(ymd::math::artanh<16>(ymd::math::fixed<16, int32_t>::from_bits(-16385)).to_bits() == -16740);  // corner
    static_assert(ymd::math::artanh<16>(ymd::math::fixed<16, int32_t>::from_bits(-16384)).to_bits() == -16739);  // corner
    static_assert(ymd::math::artanh<16>(ymd::math::fixed<16, int32_t>::from_bits(-16383)).to_bits() == -16738);  // corner
    static_assert(ymd::math::artanh<16>(ymd::math::fixed<16, int32_t>::from_bits(-8193)).to_bits() == -8236);  // corner
    static_assert(ymd::math::artanh<16>(ymd::math::fixed<16, int32_t>::from_bits(-8192)).to_bits() == -8235);  // corner
    static_assert(ymd::math::artanh<16>(ymd::math::fixed<16, int32_t>::from_bits(-8191)).to_bits() == -8234);  // corner
    static_assert(ymd::math::artanh<16>(ymd::math::fixed<16, int32_t>::from_bits(-4097)).to_bits() == -4102);  // corner
    static_assert(ymd::math::artanh<16>(ymd::math::fixed<16, int32_t>::from_bits(-4096)).to_bits() == -4102);  // corner
    static_assert(ymd::math::artanh<16>(ymd::math::fixed<16, int32_t>::from_bits(-4095)).to_bits() == -4101);  // corner
    static_assert(ymd::math::artanh<16>(ymd::math::fixed<16, int32_t>::from_bits(-2049)).to_bits() == -2050);  // corner
    static_assert(ymd::math::artanh<16>(ymd::math::fixed<16, int32_t>::from_bits(-2048)).to_bits() == -2049);  // corner
    static_assert(ymd::math::artanh<16>(ymd::math::fixed<16, int32_t>::from_bits(-2047)).to_bits() == -2048);  // corner
    static_assert(ymd::math::artanh<16>(ymd::math::fixed<16, int32_t>::from_bits(-1025)).to_bits() == -1025);  // corner
    static_assert(ymd::math::artanh<16>(ymd::math::fixed<16, int32_t>::from_bits(-1024)).to_bits() == -1024);  // corner
    static_assert(ymd::math::artanh<16>(ymd::math::fixed<16, int32_t>::from_bits(-1023)).to_bits() == -1023);  // corner
    static_assert(ymd::math::artanh<16>(ymd::math::fixed<16, int32_t>::from_bits(-513)).to_bits() == -513);  // corner
    static_assert(ymd::math::artanh<16>(ymd::math::fixed<16, int32_t>::from_bits(-512)).to_bits() == -512);  // corner
    static_assert(ymd::math::artanh<16>(ymd::math::fixed<16, int32_t>::from_bits(-511)).to_bits() == -511);  // corner
    static_assert(ymd::math::artanh<16>(ymd::math::fixed<16, int32_t>::from_bits(-257)).to_bits() == -257);  // corner
    static_assert(ymd::math::artanh<16>(ymd::math::fixed<16, int32_t>::from_bits(-256)).to_bits() == -256);  // corner
    static_assert(ymd::math::artanh<16>(ymd::math::fixed<16, int32_t>::from_bits(-255)).to_bits() == -255);  // corner
    static_assert(ymd::math::artanh<16>(ymd::math::fixed<16, int32_t>::from_bits(-129)).to_bits() == -129);  // corner
    static_assert(ymd::math::artanh<16>(ymd::math::fixed<16, int32_t>::from_bits(-128)).to_bits() == -128);  // corner
    static_assert(ymd::math::artanh<16>(ymd::math::fixed<16, int32_t>::from_bits(-127)).to_bits() == -127);  // corner
    static_assert(ymd::math::artanh<16>(ymd::math::fixed<16, int32_t>::from_bits(-65)).to_bits() == -65);  // corner
    static_assert(ymd::math::artanh<16>(ymd::math::fixed<16, int32_t>::from_bits(-64)).to_bits() == -64);  // corner
    static_assert(ymd::math::artanh<16>(ymd::math::fixed<16, int32_t>::from_bits(-63)).to_bits() == -63);  // corner
    static_assert(ymd::math::artanh<16>(ymd::math::fixed<16, int32_t>::from_bits(-33)).to_bits() == -33);  // corner
    static_assert(ymd::math::artanh<16>(ymd::math::fixed<16, int32_t>::from_bits(-32)).to_bits() == -32);  // corner
    static_assert(ymd::math::artanh<16>(ymd::math::fixed<16, int32_t>::from_bits(-31)).to_bits() == -31);  // corner
    static_assert(ymd::math::artanh<16>(ymd::math::fixed<16, int32_t>::from_bits(-17)).to_bits() == -17);  // corner
    static_assert(ymd::math::artanh<16>(ymd::math::fixed<16, int32_t>::from_bits(-16)).to_bits() == -16);  // corner
    static_assert(ymd::math::artanh<16>(ymd::math::fixed<16, int32_t>::from_bits(-15)).to_bits() == -15);  // corner
    static_assert(ymd::math::artanh<16>(ymd::math::fixed<16, int32_t>::from_bits(-9)).to_bits() == -9);  // corner
    static_assert(ymd::math::artanh<16>(ymd::math::fixed<16, int32_t>::from_bits(-8)).to_bits() == -8);  // corner
    static_assert(ymd::math::artanh<16>(ymd::math::fixed<16, int32_t>::from_bits(-7)).to_bits() == -7);  // corner
    static_assert(ymd::math::artanh<16>(ymd::math::fixed<16, int32_t>::from_bits(-5)).to_bits() == -5);  // corner
    static_assert(ymd::math::artanh<16>(ymd::math::fixed<16, int32_t>::from_bits(-4)).to_bits() == -4);  // corner
    static_assert(ymd::math::artanh<16>(ymd::math::fixed<16, int32_t>::from_bits(-3)).to_bits() == -3);  // corner
    static_assert(ymd::math::artanh<16>(ymd::math::fixed<16, int32_t>::from_bits(-2)).to_bits() == -2);  // corner
    static_assert(ymd::math::artanh<16>(ymd::math::fixed<16, int32_t>::from_bits(-1)).to_bits() == -1);  // corner
    static_assert(ymd::math::artanh<16>(ymd::math::fixed<16, int32_t>::from_bits(0)).to_bits() == 0);  // corner
    static_assert(ymd::math::artanh<16>(ymd::math::fixed<16, int32_t>::from_bits(1)).to_bits() == 1);  // corner
    static_assert(ymd::math::artanh<16>(ymd::math::fixed<16, int32_t>::from_bits(2)).to_bits() == 2);  // corner
    static_assert(ymd::math::artanh<16>(ymd::math::fixed<16, int32_t>::from_bits(3)).to_bits() == 3);  // corner
    static_assert(ymd::math::artanh<16>(ymd::math::fixed<16, int32_t>::from_bits(4)).to_bits() == 4);  // corner
    static_assert(ymd::math::artanh<16>(ymd::math::fixed<16, int32_t>::from_bits(5)).to_bits() == 5);  // corner
    static_assert(ymd::math::artanh<16>(ymd::math::fixed<16, int32_t>::from_bits(7)).to_bits() == 7);  // corner
    static_assert(ymd::math::artanh<16>(ymd::math::fixed<16, int32_t>::from_bits(8)).to_bits() == 8);  // corner
    static_assert(ymd::math::artanh<16>(ymd::math::fixed<16, int32_t>::from_bits(9)).to_bits() == 9);  // corner
    static_assert(ymd::math::artanh<16>(ymd::math::fixed<16, int32_t>::from_bits(15)).to_bits() == 15);  // corner
    static_assert(ymd::math::artanh<16>(ymd::math::fixed<16, int32_t>::from_bits(16)).to_bits() == 16);  // corner
    static_assert(ymd::math::artanh<16>(ymd::math::fixed<16, int32_t>::from_bits(17)).to_bits() == 17);  // corner
    static_assert(ymd::math::artanh<16>(ymd::math::fixed<16, int32_t>::from_bits(31)).to_bits() == 31);  // corner
    static_assert(ymd::math::artanh<16>(ymd::math::fixed<16, int32_t>::from_bits(32)).to_bits() == 32);  // corner
    static_assert(ymd::math::artanh<16>(ymd::math::fixed<16, int32_t>::from_bits(33)).to_bits() == 33);  // corner
    static_assert(ymd::math::artanh<16>(ymd::math::fixed<16, int32_t>::from_bits(63)).to_bits() == 63);  // corner
    static_assert(ymd::math::artanh<16>(ymd::math::fixed<16, int32_t>::from_bits(64)).to_bits() == 64);  // corner
    static_assert(ymd::math::artanh<16>(ymd::math::fixed<16, int32_t>::from_bits(65)).to_bits() == 65);  // corner
    static_assert(ymd::math::artanh<16>(ymd::math::fixed<16, int32_t>::from_bits(127)).to_bits() == 127);  // corner
    static_assert(ymd::math::artanh<16>(ymd::math::fixed<16, int32_t>::from_bits(128)).to_bits() == 128);  // corner
    static_assert(ymd::math::artanh<16>(ymd::math::fixed<16, int32_t>::from_bits(129)).to_bits() == 129);  // corner
    static_assert(ymd::math::artanh<16>(ymd::math::fixed<16, int32_t>::from_bits(255)).to_bits() == 255);  // corner
    static_assert(ymd::math::artanh<16>(ymd::math::fixed<16, int32_t>::from_bits(256)).to_bits() == 256);  // corner
    static_assert(ymd::math::artanh<16>(ymd::math::fixed<16, int32_t>::from_bits(257)).to_bits() == 257);  // corner
    static_assert(ymd::math::artanh<16>(ymd::math::fixed<16, int32_t>::from_bits(511)).to_bits() == 511);  // corner
    static_assert(ymd::math::artanh<16>(ymd::math::fixed<16, int32_t>::from_bits(512)).to_bits() == 512);  // corner
    static_assert(ymd::math::artanh<16>(ymd::math::fixed<16, int32_t>::from_bits(513)).to_bits() == 513);  // corner
    static_assert(ymd::math::artanh<16>(ymd::math::fixed<16, int32_t>::from_bits(1023)).to_bits() == 1023);  // corner
    static_assert(ymd::math::artanh<16>(ymd::math::fixed<16, int32_t>::from_bits(1024)).to_bits() == 1024);  // corner
    static_assert(ymd::math::artanh<16>(ymd::math::fixed<16, int32_t>::from_bits(1025)).to_bits() == 1025);  // corner
    static_assert(ymd::math::artanh<16>(ymd::math::fixed<16, int32_t>::from_bits(2047)).to_bits() == 2047);  // corner
    static_assert(ymd::math::artanh<16>(ymd::math::fixed<16, int32_t>::from_bits(2048)).to_bits() == 2049);  // corner
    static_assert(ymd::math::artanh<16>(ymd::math::fixed<16, int32_t>::from_bits(2049)).to_bits() == 2050);  // corner
    static_assert(ymd::math::artanh<16>(ymd::math::fixed<16, int32_t>::from_bits(4095)).to_bits() == 4100);  // corner
    static_assert(ymd::math::artanh<16>(ymd::math::fixed<16, int32_t>::from_bits(4096)).to_bits() == 4101);  // corner
    static_assert(ymd::math::artanh<16>(ymd::math::fixed<16, int32_t>::from_bits(4097)).to_bits() == 4102);  // corner
    static_assert(ymd::math::artanh<16>(ymd::math::fixed<16, int32_t>::from_bits(8191)).to_bits() == 8234);  // corner
    static_assert(ymd::math::artanh<16>(ymd::math::fixed<16, int32_t>::from_bits(8192)).to_bits() == 8235);  // corner
    static_assert(ymd::math::artanh<16>(ymd::math::fixed<16, int32_t>::from_bits(8193)).to_bits() == 8236);  // corner
    static_assert(ymd::math::artanh<16>(ymd::math::fixed<16, int32_t>::from_bits(16383)).to_bits() == 16737);  // corner
    static_assert(ymd::math::artanh<16>(ymd::math::fixed<16, int32_t>::from_bits(16384)).to_bits() == 16738);  // corner
    static_assert(ymd::math::artanh<16>(ymd::math::fixed<16, int32_t>::from_bits(16385)).to_bits() == 16739);  // corner
    static_assert(ymd::math::artanh<16>(ymd::math::fixed<16, int32_t>::from_bits(32765)).to_bits() == 35995);  // corner
    static_assert(ymd::math::artanh<16>(ymd::math::fixed<16, int32_t>::from_bits(32766)).to_bits() == 35996);  // corner
    static_assert(ymd::math::artanh<16>(ymd::math::fixed<16, int32_t>::from_bits(32767)).to_bits() == 35998);  // corner
    static_assert(ymd::math::arsinh<16>(ymd::math::fixed<16, int32_t>::from_bits(-65536)).to_bits() == -57761);  // corner
    static_assert(ymd::math::arsinh<16>(ymd::math::fixed<16, int32_t>::from_bits(-65535)).to_bits() == -57760);  // corner
    static_assert(ymd::math::arsinh<16>(ymd::math::fixed<16, int32_t>::from_bits(-65534)).to_bits() == -57759);  // corner
    static_assert(ymd::math::arsinh<16>(ymd::math::fixed<16, int32_t>::from_bits(-45417)).to_bits() == -42397);  // corner
    static_assert(ymd::math::arsinh<16>(ymd::math::fixed<16, int32_t>::from_bits(-45416)).to_bits() == -42396);  // corner
    static_assert(ymd::math::arsinh<16>(ymd::math::fixed<16, int32_t>::from_bits(-32769)).to_bits() == -31537);  // corner
    static_assert(ymd::math::arsinh<16>(ymd::math::fixed<16, int32_t>::from_bits(-32768)).to_bits() == -31536);  // corner
    static_assert(ymd::math::arsinh<16>(ymd::math::fixed<16, int32_t>::from_bits(-32767)).to_bits() == -31535);  // corner
    static_assert(ymd::math::arsinh<16>(ymd::math::fixed<16, int32_t>::from_bits(-16385)).to_bits() == -16218);  // corner
    static_assert(ymd::math::arsinh<16>(ymd::math::fixed<16, int32_t>::from_bits(-16384)).to_bits() == -16217);  // corner
    static_assert(ymd::math::arsinh<16>(ymd::math::fixed<16, int32_t>::from_bits(-16383)).to_bits() == -16216);  // corner
    static_assert(ymd::math::arsinh<16>(ymd::math::fixed<16, int32_t>::from_bits(-8193)).to_bits() == -8171);  // corner
    static_assert(ymd::math::arsinh<16>(ymd::math::fixed<16, int32_t>::from_bits(-8192)).to_bits() == -8170);  // corner
    static_assert(ymd::math::arsinh<16>(ymd::math::fixed<16, int32_t>::from_bits(-8191)).to_bits() == -8169);  // corner
    static_assert(ymd::math::arsinh<16>(ymd::math::fixed<16, int32_t>::from_bits(-4097)).to_bits() == -4094);  // corner
    static_assert(ymd::math::arsinh<16>(ymd::math::fixed<16, int32_t>::from_bits(-4096)).to_bits() == -4093);  // corner
    static_assert(ymd::math::arsinh<16>(ymd::math::fixed<16, int32_t>::from_bits(-4095)).to_bits() == -4091);  // corner
    static_assert(ymd::math::arsinh<16>(ymd::math::fixed<16, int32_t>::from_bits(-2049)).to_bits() == -2048);  // corner
    static_assert(ymd::math::arsinh<16>(ymd::math::fixed<16, int32_t>::from_bits(-2048)).to_bits() == -2047);  // corner
    static_assert(ymd::math::arsinh<16>(ymd::math::fixed<16, int32_t>::from_bits(-2047)).to_bits() == -2045);  // corner
    static_assert(ymd::math::arsinh<16>(ymd::math::fixed<16, int32_t>::from_bits(-1025)).to_bits() == -1024);  // corner
    static_assert(ymd::math::arsinh<16>(ymd::math::fixed<16, int32_t>::from_bits(-1024)).to_bits() == -1023);  // corner
    static_assert(ymd::math::arsinh<16>(ymd::math::fixed<16, int32_t>::from_bits(-1023)).to_bits() == -1021);  // corner
    static_assert(ymd::math::arsinh<16>(ymd::math::fixed<16, int32_t>::from_bits(-513)).to_bits() == -512);  // corner
    static_assert(ymd::math::arsinh<16>(ymd::math::fixed<16, int32_t>::from_bits(-512)).to_bits() == -511);  // corner
    static_assert(ymd::math::arsinh<16>(ymd::math::fixed<16, int32_t>::from_bits(-511)).to_bits() == -510);  // corner
    static_assert(ymd::math::arsinh<16>(ymd::math::fixed<16, int32_t>::from_bits(-257)).to_bits() == -256);  // corner
    static_assert(ymd::math::arsinh<16>(ymd::math::fixed<16, int32_t>::from_bits(-256)).to_bits() == -255);  // corner
    static_assert(ymd::math::arsinh<16>(ymd::math::fixed<16, int32_t>::from_bits(-255)).to_bits() == -254);  // corner
    static_assert(ymd::math::arsinh<16>(ymd::math::fixed<16, int32_t>::from_bits(-129)).to_bits() == -128);  // corner
    static_assert(ymd::math::arsinh<16>(ymd::math::fixed<16, int32_t>::from_bits(-128)).to_bits() == -127);  // corner
    static_assert(ymd::math::arsinh<16>(ymd::math::fixed<16, int32_t>::from_bits(-127)).to_bits() == -126);  // corner
    static_assert(ymd::math::arsinh<16>(ymd::math::fixed<16, int32_t>::from_bits(-65)).to_bits() == -64);  // corner
    static_assert(ymd::math::arsinh<16>(ymd::math::fixed<16, int32_t>::from_bits(-64)).to_bits() == -63);  // corner
    static_assert(ymd::math::arsinh<16>(ymd::math::fixed<16, int32_t>::from_bits(-63)).to_bits() == -62);  // corner
    static_assert(ymd::math::arsinh<16>(ymd::math::fixed<16, int32_t>::from_bits(-33)).to_bits() == -32);  // corner
    static_assert(ymd::math::arsinh<16>(ymd::math::fixed<16, int32_t>::from_bits(-32)).to_bits() == -31);  // corner
    static_assert(ymd::math::arsinh<16>(ymd::math::fixed<16, int32_t>::from_bits(-31)).to_bits() == -30);  // corner
    static_assert(ymd::math::arsinh<16>(ymd::math::fixed<16, int32_t>::from_bits(-17)).to_bits() == -16);  // corner
    static_assert(ymd::math::arsinh<16>(ymd::math::fixed<16, int32_t>::from_bits(-16)).to_bits() == -15);  // corner
    static_assert(ymd::math::arsinh<16>(ymd::math::fixed<16, int32_t>::from_bits(-15)).to_bits() == -14);  // corner
    static_assert(ymd::math::arsinh<16>(ymd::math::fixed<16, int32_t>::from_bits(-9)).to_bits() == -8);  // corner
    static_assert(ymd::math::arsinh<16>(ymd::math::fixed<16, int32_t>::from_bits(-8)).to_bits() == -7);  // corner
    static_assert(ymd::math::arsinh<16>(ymd::math::fixed<16, int32_t>::from_bits(-7)).to_bits() == -6);  // corner
    static_assert(ymd::math::arsinh<16>(ymd::math::fixed<16, int32_t>::from_bits(-5)).to_bits() == -4);  // corner
    static_assert(ymd::math::arsinh<16>(ymd::math::fixed<16, int32_t>::from_bits(-4)).to_bits() == -3);  // corner
    static_assert(ymd::math::arsinh<16>(ymd::math::fixed<16, int32_t>::from_bits(-3)).to_bits() == -2);  // corner
    static_assert(ymd::math::arsinh<16>(ymd::math::fixed<16, int32_t>::from_bits(-2)).to_bits() == -1);  // corner
    static_assert(ymd::math::arsinh<16>(ymd::math::fixed<16, int32_t>::from_bits(-1)).to_bits() == 0);  // corner
    static_assert(ymd::math::arsinh<16>(ymd::math::fixed<16, int32_t>::from_bits(0)).to_bits() == 0);  // corner
    static_assert(ymd::math::arsinh<16>(ymd::math::fixed<16, int32_t>::from_bits(1)).to_bits() == 0);  // corner
    static_assert(ymd::math::arsinh<16>(ymd::math::fixed<16, int32_t>::from_bits(2)).to_bits() == 1);  // corner
    static_assert(ymd::math::arsinh<16>(ymd::math::fixed<16, int32_t>::from_bits(3)).to_bits() == 2);  // corner
    static_assert(ymd::math::arsinh<16>(ymd::math::fixed<16, int32_t>::from_bits(4)).to_bits() == 3);  // corner
    static_assert(ymd::math::arsinh<16>(ymd::math::fixed<16, int32_t>::from_bits(5)).to_bits() == 4);  // corner
    static_assert(ymd::math::arsinh<16>(ymd::math::fixed<16, int32_t>::from_bits(7)).to_bits() == 6);  // corner
    static_assert(ymd::math::arsinh<16>(ymd::math::fixed<16, int32_t>::from_bits(8)).to_bits() == 7);  // corner
    static_assert(ymd::math::arsinh<16>(ymd::math::fixed<16, int32_t>::from_bits(9)).to_bits() == 8);  // corner
    static_assert(ymd::math::arsinh<16>(ymd::math::fixed<16, int32_t>::from_bits(15)).to_bits() == 14);  // corner
    static_assert(ymd::math::arsinh<16>(ymd::math::fixed<16, int32_t>::from_bits(16)).to_bits() == 15);  // corner
    static_assert(ymd::math::arsinh<16>(ymd::math::fixed<16, int32_t>::from_bits(17)).to_bits() == 16);  // corner
    static_assert(ymd::math::arsinh<16>(ymd::math::fixed<16, int32_t>::from_bits(31)).to_bits() == 30);  // corner
    static_assert(ymd::math::arsinh<16>(ymd::math::fixed<16, int32_t>::from_bits(32)).to_bits() == 31);  // corner
    static_assert(ymd::math::arsinh<16>(ymd::math::fixed<16, int32_t>::from_bits(33)).to_bits() == 32);  // corner
    static_assert(ymd::math::arsinh<16>(ymd::math::fixed<16, int32_t>::from_bits(63)).to_bits() == 62);  // corner
    static_assert(ymd::math::arsinh<16>(ymd::math::fixed<16, int32_t>::from_bits(64)).to_bits() == 63);  // corner
    static_assert(ymd::math::arsinh<16>(ymd::math::fixed<16, int32_t>::from_bits(65)).to_bits() == 64);  // corner
    static_assert(ymd::math::arsinh<16>(ymd::math::fixed<16, int32_t>::from_bits(127)).to_bits() == 126);  // corner
    static_assert(ymd::math::arsinh<16>(ymd::math::fixed<16, int32_t>::from_bits(128)).to_bits() == 127);  // corner
    static_assert(ymd::math::arsinh<16>(ymd::math::fixed<16, int32_t>::from_bits(129)).to_bits() == 128);  // corner
    static_assert(ymd::math::arsinh<16>(ymd::math::fixed<16, int32_t>::from_bits(255)).to_bits() == 254);  // corner
    static_assert(ymd::math::arsinh<16>(ymd::math::fixed<16, int32_t>::from_bits(256)).to_bits() == 255);  // corner
    static_assert(ymd::math::arsinh<16>(ymd::math::fixed<16, int32_t>::from_bits(257)).to_bits() == 256);  // corner
    static_assert(ymd::math::arsinh<16>(ymd::math::fixed<16, int32_t>::from_bits(511)).to_bits() == 510);  // corner
    static_assert(ymd::math::arsinh<16>(ymd::math::fixed<16, int32_t>::from_bits(512)).to_bits() == 511);  // corner
    static_assert(ymd::math::arsinh<16>(ymd::math::fixed<16, int32_t>::from_bits(513)).to_bits() == 512);  // corner
    static_assert(ymd::math::arsinh<16>(ymd::math::fixed<16, int32_t>::from_bits(1023)).to_bits() == 1021);  // corner
    static_assert(ymd::math::arsinh<16>(ymd::math::fixed<16, int32_t>::from_bits(1024)).to_bits() == 1023);  // corner
    static_assert(ymd::math::arsinh<16>(ymd::math::fixed<16, int32_t>::from_bits(1025)).to_bits() == 1024);  // corner
    static_assert(ymd::math::arsinh<16>(ymd::math::fixed<16, int32_t>::from_bits(2047)).to_bits() == 2045);  // corner
    static_assert(ymd::math::arsinh<16>(ymd::math::fixed<16, int32_t>::from_bits(2048)).to_bits() == 2047);  // corner
    static_assert(ymd::math::arsinh<16>(ymd::math::fixed<16, int32_t>::from_bits(2049)).to_bits() == 2048);  // corner
    static_assert(ymd::math::arsinh<16>(ymd::math::fixed<16, int32_t>::from_bits(4095)).to_bits() == 4091);  // corner
    static_assert(ymd::math::arsinh<16>(ymd::math::fixed<16, int32_t>::from_bits(4096)).to_bits() == 4093);  // corner
    static_assert(ymd::math::arsinh<16>(ymd::math::fixed<16, int32_t>::from_bits(4097)).to_bits() == 4094);  // corner
    static_assert(ymd::math::arsinh<16>(ymd::math::fixed<16, int32_t>::from_bits(8191)).to_bits() == 8169);  // corner
    static_assert(ymd::math::arsinh<16>(ymd::math::fixed<16, int32_t>::from_bits(8192)).to_bits() == 8170);  // corner
    static_assert(ymd::math::arsinh<16>(ymd::math::fixed<16, int32_t>::from_bits(8193)).to_bits() == 8171);  // corner
    static_assert(ymd::math::arsinh<16>(ymd::math::fixed<16, int32_t>::from_bits(16383)).to_bits() == 16216);  // corner
    static_assert(ymd::math::arsinh<16>(ymd::math::fixed<16, int32_t>::from_bits(16384)).to_bits() == 16217);  // corner
    static_assert(ymd::math::arsinh<16>(ymd::math::fixed<16, int32_t>::from_bits(16385)).to_bits() == 16218);  // corner
    static_assert(ymd::math::arsinh<16>(ymd::math::fixed<16, int32_t>::from_bits(32767)).to_bits() == 31535);  // corner
    static_assert(ymd::math::arsinh<16>(ymd::math::fixed<16, int32_t>::from_bits(32768)).to_bits() == 31536);  // corner
    static_assert(ymd::math::arsinh<16>(ymd::math::fixed<16, int32_t>::from_bits(32769)).to_bits() == 31537);  // corner
    static_assert(ymd::math::arsinh<16>(ymd::math::fixed<16, int32_t>::from_bits(45416)).to_bits() == 42396);  // corner
    static_assert(ymd::math::arsinh<16>(ymd::math::fixed<16, int32_t>::from_bits(45417)).to_bits() == 42397);  // corner
    static_assert(ymd::math::arsinh<16>(ymd::math::fixed<16, int32_t>::from_bits(65534)).to_bits() == 57759);  // corner
    static_assert(ymd::math::arsinh<16>(ymd::math::fixed<16, int32_t>::from_bits(65535)).to_bits() == 57760);  // corner
    static_assert(ymd::math::arsinh<16>(ymd::math::fixed<16, int32_t>::from_bits(65536)).to_bits() == 57761);  // corner

// ============ 派生<20> ============
    static_assert(ymd::math::sinh<20>(ymd::math::fixed<20, int32_t>::from_bits(-7994992)).to_bits() == -1073741078);  // corner
    static_assert(ymd::math::sinh<20>(ymd::math::fixed<20, int32_t>::from_bits(-7994991)).to_bits() == -1073740054);  // corner
    static_assert(ymd::math::sinh<20>(ymd::math::fixed<20, int32_t>::from_bits(-7994990)).to_bits() == -1073739030);  // corner
    static_assert(ymd::math::sinh<20>(ymd::math::fixed<20, int32_t>::from_bits(-726664)).to_bits() == -786240);  // corner
    static_assert(ymd::math::sinh<20>(ymd::math::fixed<20, int32_t>::from_bits(-726663)).to_bits() == -786239);  // corner
    static_assert(ymd::math::sinh<20>(ymd::math::fixed<20, int32_t>::from_bits(-524289)).to_bits() == -546409);  // corner
    static_assert(ymd::math::sinh<20>(ymd::math::fixed<20, int32_t>::from_bits(-524288)).to_bits() == -546408);  // corner
    static_assert(ymd::math::sinh<20>(ymd::math::fixed<20, int32_t>::from_bits(-524287)).to_bits() == -546407);  // corner
    static_assert(ymd::math::sinh<20>(ymd::math::fixed<20, int32_t>::from_bits(-262145)).to_bits() == -264884);  // corner
    static_assert(ymd::math::sinh<20>(ymd::math::fixed<20, int32_t>::from_bits(-262144)).to_bits() == -264883);  // corner
    static_assert(ymd::math::sinh<20>(ymd::math::fixed<20, int32_t>::from_bits(-262143)).to_bits() == -264882);  // corner
    static_assert(ymd::math::sinh<20>(ymd::math::fixed<20, int32_t>::from_bits(-131073)).to_bits() == -131414);  // corner
    static_assert(ymd::math::sinh<20>(ymd::math::fixed<20, int32_t>::from_bits(-131072)).to_bits() == -131413);  // corner
    static_assert(ymd::math::sinh<20>(ymd::math::fixed<20, int32_t>::from_bits(-131071)).to_bits() == -131412);  // corner
    static_assert(ymd::math::sinh<20>(ymd::math::fixed<20, int32_t>::from_bits(-65537)).to_bits() == -65579);  // corner
    static_assert(ymd::math::sinh<20>(ymd::math::fixed<20, int32_t>::from_bits(-65536)).to_bits() == -65578);  // corner
    static_assert(ymd::math::sinh<20>(ymd::math::fixed<20, int32_t>::from_bits(-65535)).to_bits() == -65577);  // corner
    static_assert(ymd::math::sinh<20>(ymd::math::fixed<20, int32_t>::from_bits(-32769)).to_bits() == -32774);  // corner
    static_assert(ymd::math::sinh<20>(ymd::math::fixed<20, int32_t>::from_bits(-32768)).to_bits() == -32773);  // corner
    static_assert(ymd::math::sinh<20>(ymd::math::fixed<20, int32_t>::from_bits(-32767)).to_bits() == -32772);  // corner
    static_assert(ymd::math::sinh<20>(ymd::math::fixed<20, int32_t>::from_bits(-16385)).to_bits() == -16386);  // corner
    static_assert(ymd::math::sinh<20>(ymd::math::fixed<20, int32_t>::from_bits(-16384)).to_bits() == -16385);  // corner
    static_assert(ymd::math::sinh<20>(ymd::math::fixed<20, int32_t>::from_bits(-16383)).to_bits() == -16384);  // corner
    static_assert(ymd::math::sinh<20>(ymd::math::fixed<20, int32_t>::from_bits(-8193)).to_bits() == -8193);  // corner
    static_assert(ymd::math::sinh<20>(ymd::math::fixed<20, int32_t>::from_bits(-8192)).to_bits() == -8192);  // corner
    static_assert(ymd::math::sinh<20>(ymd::math::fixed<20, int32_t>::from_bits(-8191)).to_bits() == -8191);  // corner
    static_assert(ymd::math::sinh<20>(ymd::math::fixed<20, int32_t>::from_bits(-4097)).to_bits() == -4097);  // corner
    static_assert(ymd::math::sinh<20>(ymd::math::fixed<20, int32_t>::from_bits(-4096)).to_bits() == -4096);  // corner
    static_assert(ymd::math::sinh<20>(ymd::math::fixed<20, int32_t>::from_bits(-4095)).to_bits() == -4095);  // corner
    static_assert(ymd::math::sinh<20>(ymd::math::fixed<20, int32_t>::from_bits(-2049)).to_bits() == -2049);  // corner
    static_assert(ymd::math::sinh<20>(ymd::math::fixed<20, int32_t>::from_bits(-2048)).to_bits() == -2048);  // corner
    static_assert(ymd::math::sinh<20>(ymd::math::fixed<20, int32_t>::from_bits(-2047)).to_bits() == -2047);  // corner
    static_assert(ymd::math::sinh<20>(ymd::math::fixed<20, int32_t>::from_bits(-1025)).to_bits() == -1025);  // corner
    static_assert(ymd::math::sinh<20>(ymd::math::fixed<20, int32_t>::from_bits(-1024)).to_bits() == -1024);  // corner
    static_assert(ymd::math::sinh<20>(ymd::math::fixed<20, int32_t>::from_bits(-1023)).to_bits() == -1023);  // corner
    static_assert(ymd::math::sinh<20>(ymd::math::fixed<20, int32_t>::from_bits(-513)).to_bits() == -513);  // corner
    static_assert(ymd::math::sinh<20>(ymd::math::fixed<20, int32_t>::from_bits(-512)).to_bits() == -512);  // corner
    static_assert(ymd::math::sinh<20>(ymd::math::fixed<20, int32_t>::from_bits(-511)).to_bits() == -511);  // corner
    static_assert(ymd::math::sinh<20>(ymd::math::fixed<20, int32_t>::from_bits(-257)).to_bits() == -257);  // corner
    static_assert(ymd::math::sinh<20>(ymd::math::fixed<20, int32_t>::from_bits(-256)).to_bits() == -256);  // corner
    static_assert(ymd::math::sinh<20>(ymd::math::fixed<20, int32_t>::from_bits(-255)).to_bits() == -255);  // corner
    static_assert(ymd::math::sinh<20>(ymd::math::fixed<20, int32_t>::from_bits(-129)).to_bits() == -129);  // corner
    static_assert(ymd::math::sinh<20>(ymd::math::fixed<20, int32_t>::from_bits(-128)).to_bits() == -128);  // corner
    static_assert(ymd::math::sinh<20>(ymd::math::fixed<20, int32_t>::from_bits(-127)).to_bits() == -127);  // corner
    static_assert(ymd::math::sinh<20>(ymd::math::fixed<20, int32_t>::from_bits(-65)).to_bits() == -65);  // corner
    static_assert(ymd::math::sinh<20>(ymd::math::fixed<20, int32_t>::from_bits(-64)).to_bits() == -64);  // corner
    static_assert(ymd::math::sinh<20>(ymd::math::fixed<20, int32_t>::from_bits(-63)).to_bits() == -63);  // corner
    static_assert(ymd::math::sinh<20>(ymd::math::fixed<20, int32_t>::from_bits(-33)).to_bits() == -33);  // corner
    static_assert(ymd::math::sinh<20>(ymd::math::fixed<20, int32_t>::from_bits(-32)).to_bits() == -32);  // corner
    static_assert(ymd::math::sinh<20>(ymd::math::fixed<20, int32_t>::from_bits(-31)).to_bits() == -31);  // corner
    static_assert(ymd::math::sinh<20>(ymd::math::fixed<20, int32_t>::from_bits(-17)).to_bits() == -17);  // corner
    static_assert(ymd::math::sinh<20>(ymd::math::fixed<20, int32_t>::from_bits(-16)).to_bits() == -16);  // corner
    static_assert(ymd::math::sinh<20>(ymd::math::fixed<20, int32_t>::from_bits(-15)).to_bits() == -15);  // corner
    static_assert(ymd::math::sinh<20>(ymd::math::fixed<20, int32_t>::from_bits(-9)).to_bits() == -9);  // corner
    static_assert(ymd::math::sinh<20>(ymd::math::fixed<20, int32_t>::from_bits(-8)).to_bits() == -8);  // corner
    static_assert(ymd::math::sinh<20>(ymd::math::fixed<20, int32_t>::from_bits(-7)).to_bits() == -7);  // corner
    static_assert(ymd::math::sinh<20>(ymd::math::fixed<20, int32_t>::from_bits(-5)).to_bits() == -5);  // corner
    static_assert(ymd::math::sinh<20>(ymd::math::fixed<20, int32_t>::from_bits(-4)).to_bits() == -4);  // corner
    static_assert(ymd::math::sinh<20>(ymd::math::fixed<20, int32_t>::from_bits(-3)).to_bits() == -3);  // corner
    static_assert(ymd::math::sinh<20>(ymd::math::fixed<20, int32_t>::from_bits(-2)).to_bits() == -2);  // corner
    static_assert(ymd::math::sinh<20>(ymd::math::fixed<20, int32_t>::from_bits(-1)).to_bits() == -1);  // corner
    static_assert(ymd::math::sinh<20>(ymd::math::fixed<20, int32_t>::from_bits(0)).to_bits() == 0);  // corner
    static_assert(ymd::math::sinh<20>(ymd::math::fixed<20, int32_t>::from_bits(1)).to_bits() == 1);  // corner
    static_assert(ymd::math::sinh<20>(ymd::math::fixed<20, int32_t>::from_bits(2)).to_bits() == 2);  // corner
    static_assert(ymd::math::sinh<20>(ymd::math::fixed<20, int32_t>::from_bits(3)).to_bits() == 3);  // corner
    static_assert(ymd::math::sinh<20>(ymd::math::fixed<20, int32_t>::from_bits(4)).to_bits() == 4);  // corner
    static_assert(ymd::math::sinh<20>(ymd::math::fixed<20, int32_t>::from_bits(5)).to_bits() == 5);  // corner
    static_assert(ymd::math::sinh<20>(ymd::math::fixed<20, int32_t>::from_bits(7)).to_bits() == 7);  // corner
    static_assert(ymd::math::sinh<20>(ymd::math::fixed<20, int32_t>::from_bits(8)).to_bits() == 8);  // corner
    static_assert(ymd::math::sinh<20>(ymd::math::fixed<20, int32_t>::from_bits(9)).to_bits() == 9);  // corner
    static_assert(ymd::math::sinh<20>(ymd::math::fixed<20, int32_t>::from_bits(15)).to_bits() == 15);  // corner
    static_assert(ymd::math::sinh<20>(ymd::math::fixed<20, int32_t>::from_bits(16)).to_bits() == 16);  // corner
    static_assert(ymd::math::sinh<20>(ymd::math::fixed<20, int32_t>::from_bits(17)).to_bits() == 17);  // corner
    static_assert(ymd::math::sinh<20>(ymd::math::fixed<20, int32_t>::from_bits(31)).to_bits() == 31);  // corner
    static_assert(ymd::math::sinh<20>(ymd::math::fixed<20, int32_t>::from_bits(32)).to_bits() == 32);  // corner
    static_assert(ymd::math::sinh<20>(ymd::math::fixed<20, int32_t>::from_bits(33)).to_bits() == 33);  // corner
    static_assert(ymd::math::sinh<20>(ymd::math::fixed<20, int32_t>::from_bits(63)).to_bits() == 63);  // corner
    static_assert(ymd::math::sinh<20>(ymd::math::fixed<20, int32_t>::from_bits(64)).to_bits() == 64);  // corner
    static_assert(ymd::math::sinh<20>(ymd::math::fixed<20, int32_t>::from_bits(65)).to_bits() == 65);  // corner
    static_assert(ymd::math::sinh<20>(ymd::math::fixed<20, int32_t>::from_bits(127)).to_bits() == 127);  // corner
    static_assert(ymd::math::sinh<20>(ymd::math::fixed<20, int32_t>::from_bits(128)).to_bits() == 128);  // corner
    static_assert(ymd::math::sinh<20>(ymd::math::fixed<20, int32_t>::from_bits(129)).to_bits() == 129);  // corner
    static_assert(ymd::math::sinh<20>(ymd::math::fixed<20, int32_t>::from_bits(255)).to_bits() == 255);  // corner
    static_assert(ymd::math::sinh<20>(ymd::math::fixed<20, int32_t>::from_bits(256)).to_bits() == 256);  // corner
    static_assert(ymd::math::sinh<20>(ymd::math::fixed<20, int32_t>::from_bits(257)).to_bits() == 257);  // corner
    static_assert(ymd::math::sinh<20>(ymd::math::fixed<20, int32_t>::from_bits(511)).to_bits() == 511);  // corner
    static_assert(ymd::math::sinh<20>(ymd::math::fixed<20, int32_t>::from_bits(512)).to_bits() == 512);  // corner
    static_assert(ymd::math::sinh<20>(ymd::math::fixed<20, int32_t>::from_bits(513)).to_bits() == 513);  // corner
    static_assert(ymd::math::sinh<20>(ymd::math::fixed<20, int32_t>::from_bits(1023)).to_bits() == 1023);  // corner
    static_assert(ymd::math::sinh<20>(ymd::math::fixed<20, int32_t>::from_bits(1024)).to_bits() == 1024);  // corner
    static_assert(ymd::math::sinh<20>(ymd::math::fixed<20, int32_t>::from_bits(1025)).to_bits() == 1025);  // corner
    static_assert(ymd::math::sinh<20>(ymd::math::fixed<20, int32_t>::from_bits(2047)).to_bits() == 2047);  // corner
    static_assert(ymd::math::sinh<20>(ymd::math::fixed<20, int32_t>::from_bits(2048)).to_bits() == 2048);  // corner
    static_assert(ymd::math::sinh<20>(ymd::math::fixed<20, int32_t>::from_bits(2049)).to_bits() == 2049);  // corner
    static_assert(ymd::math::sinh<20>(ymd::math::fixed<20, int32_t>::from_bits(4095)).to_bits() == 4095);  // corner
    static_assert(ymd::math::sinh<20>(ymd::math::fixed<20, int32_t>::from_bits(4096)).to_bits() == 4096);  // corner
    static_assert(ymd::math::sinh<20>(ymd::math::fixed<20, int32_t>::from_bits(4097)).to_bits() == 4097);  // corner
    static_assert(ymd::math::sinh<20>(ymd::math::fixed<20, int32_t>::from_bits(8191)).to_bits() == 8191);  // corner
    static_assert(ymd::math::sinh<20>(ymd::math::fixed<20, int32_t>::from_bits(8192)).to_bits() == 8192);  // corner
    static_assert(ymd::math::sinh<20>(ymd::math::fixed<20, int32_t>::from_bits(8193)).to_bits() == 8193);  // corner
    static_assert(ymd::math::sinh<20>(ymd::math::fixed<20, int32_t>::from_bits(16383)).to_bits() == 16384);  // corner
    static_assert(ymd::math::sinh<20>(ymd::math::fixed<20, int32_t>::from_bits(16384)).to_bits() == 16385);  // corner
    static_assert(ymd::math::sinh<20>(ymd::math::fixed<20, int32_t>::from_bits(16385)).to_bits() == 16386);  // corner
    static_assert(ymd::math::sinh<20>(ymd::math::fixed<20, int32_t>::from_bits(32767)).to_bits() == 32772);  // corner
    static_assert(ymd::math::sinh<20>(ymd::math::fixed<20, int32_t>::from_bits(32768)).to_bits() == 32773);  // corner
    static_assert(ymd::math::sinh<20>(ymd::math::fixed<20, int32_t>::from_bits(32769)).to_bits() == 32774);  // corner
    static_assert(ymd::math::sinh<20>(ymd::math::fixed<20, int32_t>::from_bits(65535)).to_bits() == 65577);  // corner
    static_assert(ymd::math::sinh<20>(ymd::math::fixed<20, int32_t>::from_bits(65536)).to_bits() == 65578);  // corner
    static_assert(ymd::math::sinh<20>(ymd::math::fixed<20, int32_t>::from_bits(65537)).to_bits() == 65579);  // corner
    static_assert(ymd::math::sinh<20>(ymd::math::fixed<20, int32_t>::from_bits(131071)).to_bits() == 131412);  // corner
    static_assert(ymd::math::sinh<20>(ymd::math::fixed<20, int32_t>::from_bits(131072)).to_bits() == 131413);  // corner
    static_assert(ymd::math::sinh<20>(ymd::math::fixed<20, int32_t>::from_bits(131073)).to_bits() == 131414);  // corner
    static_assert(ymd::math::sinh<20>(ymd::math::fixed<20, int32_t>::from_bits(262143)).to_bits() == 264882);  // corner
    static_assert(ymd::math::sinh<20>(ymd::math::fixed<20, int32_t>::from_bits(262144)).to_bits() == 264883);  // corner
    static_assert(ymd::math::sinh<20>(ymd::math::fixed<20, int32_t>::from_bits(262145)).to_bits() == 264884);  // corner
    static_assert(ymd::math::sinh<20>(ymd::math::fixed<20, int32_t>::from_bits(524287)).to_bits() == 546407);  // corner
    static_assert(ymd::math::sinh<20>(ymd::math::fixed<20, int32_t>::from_bits(524288)).to_bits() == 546408);  // corner
    static_assert(ymd::math::sinh<20>(ymd::math::fixed<20, int32_t>::from_bits(524289)).to_bits() == 546409);  // corner
    static_assert(ymd::math::sinh<20>(ymd::math::fixed<20, int32_t>::from_bits(726663)).to_bits() == 786239);  // corner
    static_assert(ymd::math::sinh<20>(ymd::math::fixed<20, int32_t>::from_bits(726664)).to_bits() == 786240);  // corner
    static_assert(ymd::math::sinh<20>(ymd::math::fixed<20, int32_t>::from_bits(7994990)).to_bits() == 1073739030);  // corner
    static_assert(ymd::math::sinh<20>(ymd::math::fixed<20, int32_t>::from_bits(7994991)).to_bits() == 1073740054);  // corner
    static_assert(ymd::math::sinh<20>(ymd::math::fixed<20, int32_t>::from_bits(7994992)).to_bits() == 1073741078);  // corner
    static_assert(ymd::math::cosh<20>(ymd::math::fixed<20, int32_t>::from_bits(-7994992)).to_bits() == 1073741590u);  // corner
    static_assert(ymd::math::cosh<20>(ymd::math::fixed<20, int32_t>::from_bits(-7994991)).to_bits() == 1073740566u);  // corner
    static_assert(ymd::math::cosh<20>(ymd::math::fixed<20, int32_t>::from_bits(-7994990)).to_bits() == 1073739542u);  // corner
    static_assert(ymd::math::cosh<20>(ymd::math::fixed<20, int32_t>::from_bits(-726664)).to_bits() == 1310606u);  // corner
    static_assert(ymd::math::cosh<20>(ymd::math::fixed<20, int32_t>::from_bits(-726663)).to_bits() == 1310605u);  // corner
    static_assert(ymd::math::cosh<20>(ymd::math::fixed<20, int32_t>::from_bits(-524289)).to_bits() == 1182403u);  // corner
    static_assert(ymd::math::cosh<20>(ymd::math::fixed<20, int32_t>::from_bits(-524288)).to_bits() == 1182402u);  // corner
    static_assert(ymd::math::cosh<20>(ymd::math::fixed<20, int32_t>::from_bits(-524287)).to_bits() == 1182401u);  // corner
    static_assert(ymd::math::cosh<20>(ymd::math::fixed<20, int32_t>::from_bits(-262145)).to_bits() == 1081516u);  // corner
    static_assert(ymd::math::cosh<20>(ymd::math::fixed<20, int32_t>::from_bits(-262144)).to_bits() == 1081515u);  // corner
    static_assert(ymd::math::cosh<20>(ymd::math::fixed<20, int32_t>::from_bits(-262143)).to_bits() == 1081515u);  // corner
    static_assert(ymd::math::cosh<20>(ymd::math::fixed<20, int32_t>::from_bits(-131073)).to_bits() == 1056779u);  // corner
    static_assert(ymd::math::cosh<20>(ymd::math::fixed<20, int32_t>::from_bits(-131072)).to_bits() == 1056779u);  // corner
    static_assert(ymd::math::cosh<20>(ymd::math::fixed<20, int32_t>::from_bits(-131071)).to_bits() == 1056779u);  // corner
    static_assert(ymd::math::cosh<20>(ymd::math::fixed<20, int32_t>::from_bits(-65537)).to_bits() == 1050625u);  // corner
    static_assert(ymd::math::cosh<20>(ymd::math::fixed<20, int32_t>::from_bits(-65536)).to_bits() == 1050625u);  // corner
    static_assert(ymd::math::cosh<20>(ymd::math::fixed<20, int32_t>::from_bits(-65535)).to_bits() == 1050625u);  // corner
    static_assert(ymd::math::cosh<20>(ymd::math::fixed<20, int32_t>::from_bits(-32769)).to_bits() == 1049088u);  // corner
    static_assert(ymd::math::cosh<20>(ymd::math::fixed<20, int32_t>::from_bits(-32768)).to_bits() == 1049089u);  // corner
    static_assert(ymd::math::cosh<20>(ymd::math::fixed<20, int32_t>::from_bits(-32767)).to_bits() == 1049088u);  // corner
    static_assert(ymd::math::cosh<20>(ymd::math::fixed<20, int32_t>::from_bits(-16385)).to_bits() == 1048704u);  // corner
    static_assert(ymd::math::cosh<20>(ymd::math::fixed<20, int32_t>::from_bits(-16384)).to_bits() == 1048705u);  // corner
    static_assert(ymd::math::cosh<20>(ymd::math::fixed<20, int32_t>::from_bits(-16383)).to_bits() == 1048704u);  // corner
    static_assert(ymd::math::cosh<20>(ymd::math::fixed<20, int32_t>::from_bits(-8193)).to_bits() == 1048609u);  // corner
    static_assert(ymd::math::cosh<20>(ymd::math::fixed<20, int32_t>::from_bits(-8192)).to_bits() == 1048608u);  // corner
    static_assert(ymd::math::cosh<20>(ymd::math::fixed<20, int32_t>::from_bits(-8191)).to_bits() == 1048609u);  // corner
    static_assert(ymd::math::cosh<20>(ymd::math::fixed<20, int32_t>::from_bits(-4097)).to_bits() == 1048585u);  // corner
    static_assert(ymd::math::cosh<20>(ymd::math::fixed<20, int32_t>::from_bits(-4096)).to_bits() == 1048584u);  // corner
    static_assert(ymd::math::cosh<20>(ymd::math::fixed<20, int32_t>::from_bits(-4095)).to_bits() == 1048585u);  // corner
    static_assert(ymd::math::cosh<20>(ymd::math::fixed<20, int32_t>::from_bits(-2049)).to_bits() == 1048579u);  // corner
    static_assert(ymd::math::cosh<20>(ymd::math::fixed<20, int32_t>::from_bits(-2048)).to_bits() == 1048578u);  // corner
    static_assert(ymd::math::cosh<20>(ymd::math::fixed<20, int32_t>::from_bits(-2047)).to_bits() == 1048579u);  // corner
    static_assert(ymd::math::cosh<20>(ymd::math::fixed<20, int32_t>::from_bits(-1025)).to_bits() == 1048577u);  // corner
    static_assert(ymd::math::cosh<20>(ymd::math::fixed<20, int32_t>::from_bits(-1024)).to_bits() == 1048577u);  // corner
    static_assert(ymd::math::cosh<20>(ymd::math::fixed<20, int32_t>::from_bits(-1023)).to_bits() == 1048577u);  // corner
    static_assert(ymd::math::cosh<20>(ymd::math::fixed<20, int32_t>::from_bits(-513)).to_bits() == 1048577u);  // corner
    static_assert(ymd::math::cosh<20>(ymd::math::fixed<20, int32_t>::from_bits(-512)).to_bits() == 1048576u);  // corner
    static_assert(ymd::math::cosh<20>(ymd::math::fixed<20, int32_t>::from_bits(-511)).to_bits() == 1048577u);  // corner
    static_assert(ymd::math::cosh<20>(ymd::math::fixed<20, int32_t>::from_bits(-257)).to_bits() == 1048577u);  // corner
    static_assert(ymd::math::cosh<20>(ymd::math::fixed<20, int32_t>::from_bits(-256)).to_bits() == 1048576u);  // corner
    static_assert(ymd::math::cosh<20>(ymd::math::fixed<20, int32_t>::from_bits(-255)).to_bits() == 1048577u);  // corner
    static_assert(ymd::math::cosh<20>(ymd::math::fixed<20, int32_t>::from_bits(-129)).to_bits() == 1048577u);  // corner
    static_assert(ymd::math::cosh<20>(ymd::math::fixed<20, int32_t>::from_bits(-128)).to_bits() == 1048576u);  // corner
    static_assert(ymd::math::cosh<20>(ymd::math::fixed<20, int32_t>::from_bits(-127)).to_bits() == 1048577u);  // corner
    static_assert(ymd::math::cosh<20>(ymd::math::fixed<20, int32_t>::from_bits(-65)).to_bits() == 1048577u);  // corner
    static_assert(ymd::math::cosh<20>(ymd::math::fixed<20, int32_t>::from_bits(-64)).to_bits() == 1048576u);  // corner
    static_assert(ymd::math::cosh<20>(ymd::math::fixed<20, int32_t>::from_bits(-63)).to_bits() == 1048577u);  // corner
    static_assert(ymd::math::cosh<20>(ymd::math::fixed<20, int32_t>::from_bits(-33)).to_bits() == 1048577u);  // corner
    static_assert(ymd::math::cosh<20>(ymd::math::fixed<20, int32_t>::from_bits(-32)).to_bits() == 1048576u);  // corner
    static_assert(ymd::math::cosh<20>(ymd::math::fixed<20, int32_t>::from_bits(-31)).to_bits() == 1048577u);  // corner
    static_assert(ymd::math::cosh<20>(ymd::math::fixed<20, int32_t>::from_bits(-17)).to_bits() == 1048577u);  // corner
    static_assert(ymd::math::cosh<20>(ymd::math::fixed<20, int32_t>::from_bits(-16)).to_bits() == 1048576u);  // corner
    static_assert(ymd::math::cosh<20>(ymd::math::fixed<20, int32_t>::from_bits(-15)).to_bits() == 1048577u);  // corner
    static_assert(ymd::math::cosh<20>(ymd::math::fixed<20, int32_t>::from_bits(-9)).to_bits() == 1048577u);  // corner
    static_assert(ymd::math::cosh<20>(ymd::math::fixed<20, int32_t>::from_bits(-8)).to_bits() == 1048576u);  // corner
    static_assert(ymd::math::cosh<20>(ymd::math::fixed<20, int32_t>::from_bits(-7)).to_bits() == 1048577u);  // corner
    static_assert(ymd::math::cosh<20>(ymd::math::fixed<20, int32_t>::from_bits(-5)).to_bits() == 1048577u);  // corner
    static_assert(ymd::math::cosh<20>(ymd::math::fixed<20, int32_t>::from_bits(-4)).to_bits() == 1048576u);  // corner
    static_assert(ymd::math::cosh<20>(ymd::math::fixed<20, int32_t>::from_bits(-3)).to_bits() == 1048577u);  // corner
    static_assert(ymd::math::cosh<20>(ymd::math::fixed<20, int32_t>::from_bits(-2)).to_bits() == 1048576u);  // corner
    static_assert(ymd::math::cosh<20>(ymd::math::fixed<20, int32_t>::from_bits(-1)).to_bits() == 1048577u);  // corner
    static_assert(ymd::math::cosh<20>(ymd::math::fixed<20, int32_t>::from_bits(0)).to_bits() == 1048576u);  // corner
    static_assert(ymd::math::cosh<20>(ymd::math::fixed<20, int32_t>::from_bits(1)).to_bits() == 1048577u);  // corner
    static_assert(ymd::math::cosh<20>(ymd::math::fixed<20, int32_t>::from_bits(2)).to_bits() == 1048576u);  // corner
    static_assert(ymd::math::cosh<20>(ymd::math::fixed<20, int32_t>::from_bits(3)).to_bits() == 1048577u);  // corner
    static_assert(ymd::math::cosh<20>(ymd::math::fixed<20, int32_t>::from_bits(4)).to_bits() == 1048576u);  // corner
    static_assert(ymd::math::cosh<20>(ymd::math::fixed<20, int32_t>::from_bits(5)).to_bits() == 1048577u);  // corner
    static_assert(ymd::math::cosh<20>(ymd::math::fixed<20, int32_t>::from_bits(7)).to_bits() == 1048577u);  // corner
    static_assert(ymd::math::cosh<20>(ymd::math::fixed<20, int32_t>::from_bits(8)).to_bits() == 1048576u);  // corner
    static_assert(ymd::math::cosh<20>(ymd::math::fixed<20, int32_t>::from_bits(9)).to_bits() == 1048577u);  // corner
    static_assert(ymd::math::cosh<20>(ymd::math::fixed<20, int32_t>::from_bits(15)).to_bits() == 1048577u);  // corner
    static_assert(ymd::math::cosh<20>(ymd::math::fixed<20, int32_t>::from_bits(16)).to_bits() == 1048576u);  // corner
    static_assert(ymd::math::cosh<20>(ymd::math::fixed<20, int32_t>::from_bits(17)).to_bits() == 1048577u);  // corner
    static_assert(ymd::math::cosh<20>(ymd::math::fixed<20, int32_t>::from_bits(31)).to_bits() == 1048577u);  // corner
    static_assert(ymd::math::cosh<20>(ymd::math::fixed<20, int32_t>::from_bits(32)).to_bits() == 1048576u);  // corner
    static_assert(ymd::math::cosh<20>(ymd::math::fixed<20, int32_t>::from_bits(33)).to_bits() == 1048577u);  // corner
    static_assert(ymd::math::cosh<20>(ymd::math::fixed<20, int32_t>::from_bits(63)).to_bits() == 1048577u);  // corner
    static_assert(ymd::math::cosh<20>(ymd::math::fixed<20, int32_t>::from_bits(64)).to_bits() == 1048576u);  // corner
    static_assert(ymd::math::cosh<20>(ymd::math::fixed<20, int32_t>::from_bits(65)).to_bits() == 1048577u);  // corner
    static_assert(ymd::math::cosh<20>(ymd::math::fixed<20, int32_t>::from_bits(127)).to_bits() == 1048577u);  // corner
    static_assert(ymd::math::cosh<20>(ymd::math::fixed<20, int32_t>::from_bits(128)).to_bits() == 1048576u);  // corner
    static_assert(ymd::math::cosh<20>(ymd::math::fixed<20, int32_t>::from_bits(129)).to_bits() == 1048577u);  // corner
    static_assert(ymd::math::cosh<20>(ymd::math::fixed<20, int32_t>::from_bits(255)).to_bits() == 1048577u);  // corner
    static_assert(ymd::math::cosh<20>(ymd::math::fixed<20, int32_t>::from_bits(256)).to_bits() == 1048576u);  // corner
    static_assert(ymd::math::cosh<20>(ymd::math::fixed<20, int32_t>::from_bits(257)).to_bits() == 1048577u);  // corner
    static_assert(ymd::math::cosh<20>(ymd::math::fixed<20, int32_t>::from_bits(511)).to_bits() == 1048577u);  // corner
    static_assert(ymd::math::cosh<20>(ymd::math::fixed<20, int32_t>::from_bits(512)).to_bits() == 1048576u);  // corner
    static_assert(ymd::math::cosh<20>(ymd::math::fixed<20, int32_t>::from_bits(513)).to_bits() == 1048577u);  // corner
    static_assert(ymd::math::cosh<20>(ymd::math::fixed<20, int32_t>::from_bits(1023)).to_bits() == 1048577u);  // corner
    static_assert(ymd::math::cosh<20>(ymd::math::fixed<20, int32_t>::from_bits(1024)).to_bits() == 1048577u);  // corner
    static_assert(ymd::math::cosh<20>(ymd::math::fixed<20, int32_t>::from_bits(1025)).to_bits() == 1048577u);  // corner
    static_assert(ymd::math::cosh<20>(ymd::math::fixed<20, int32_t>::from_bits(2047)).to_bits() == 1048579u);  // corner
    static_assert(ymd::math::cosh<20>(ymd::math::fixed<20, int32_t>::from_bits(2048)).to_bits() == 1048578u);  // corner
    static_assert(ymd::math::cosh<20>(ymd::math::fixed<20, int32_t>::from_bits(2049)).to_bits() == 1048579u);  // corner
    static_assert(ymd::math::cosh<20>(ymd::math::fixed<20, int32_t>::from_bits(4095)).to_bits() == 1048585u);  // corner
    static_assert(ymd::math::cosh<20>(ymd::math::fixed<20, int32_t>::from_bits(4096)).to_bits() == 1048584u);  // corner
    static_assert(ymd::math::cosh<20>(ymd::math::fixed<20, int32_t>::from_bits(4097)).to_bits() == 1048585u);  // corner
    static_assert(ymd::math::cosh<20>(ymd::math::fixed<20, int32_t>::from_bits(8191)).to_bits() == 1048609u);  // corner
    static_assert(ymd::math::cosh<20>(ymd::math::fixed<20, int32_t>::from_bits(8192)).to_bits() == 1048608u);  // corner
    static_assert(ymd::math::cosh<20>(ymd::math::fixed<20, int32_t>::from_bits(8193)).to_bits() == 1048609u);  // corner
    static_assert(ymd::math::cosh<20>(ymd::math::fixed<20, int32_t>::from_bits(16383)).to_bits() == 1048704u);  // corner
    static_assert(ymd::math::cosh<20>(ymd::math::fixed<20, int32_t>::from_bits(16384)).to_bits() == 1048705u);  // corner
    static_assert(ymd::math::cosh<20>(ymd::math::fixed<20, int32_t>::from_bits(16385)).to_bits() == 1048704u);  // corner
    static_assert(ymd::math::cosh<20>(ymd::math::fixed<20, int32_t>::from_bits(32767)).to_bits() == 1049088u);  // corner
    static_assert(ymd::math::cosh<20>(ymd::math::fixed<20, int32_t>::from_bits(32768)).to_bits() == 1049089u);  // corner
    static_assert(ymd::math::cosh<20>(ymd::math::fixed<20, int32_t>::from_bits(32769)).to_bits() == 1049088u);  // corner
    static_assert(ymd::math::cosh<20>(ymd::math::fixed<20, int32_t>::from_bits(65535)).to_bits() == 1050625u);  // corner
    static_assert(ymd::math::cosh<20>(ymd::math::fixed<20, int32_t>::from_bits(65536)).to_bits() == 1050625u);  // corner
    static_assert(ymd::math::cosh<20>(ymd::math::fixed<20, int32_t>::from_bits(65537)).to_bits() == 1050625u);  // corner
    static_assert(ymd::math::cosh<20>(ymd::math::fixed<20, int32_t>::from_bits(131071)).to_bits() == 1056779u);  // corner
    static_assert(ymd::math::cosh<20>(ymd::math::fixed<20, int32_t>::from_bits(131072)).to_bits() == 1056779u);  // corner
    static_assert(ymd::math::cosh<20>(ymd::math::fixed<20, int32_t>::from_bits(131073)).to_bits() == 1056779u);  // corner
    static_assert(ymd::math::cosh<20>(ymd::math::fixed<20, int32_t>::from_bits(262143)).to_bits() == 1081515u);  // corner
    static_assert(ymd::math::cosh<20>(ymd::math::fixed<20, int32_t>::from_bits(262144)).to_bits() == 1081515u);  // corner
    static_assert(ymd::math::cosh<20>(ymd::math::fixed<20, int32_t>::from_bits(262145)).to_bits() == 1081516u);  // corner
    static_assert(ymd::math::cosh<20>(ymd::math::fixed<20, int32_t>::from_bits(524287)).to_bits() == 1182401u);  // corner
    static_assert(ymd::math::cosh<20>(ymd::math::fixed<20, int32_t>::from_bits(524288)).to_bits() == 1182402u);  // corner
    static_assert(ymd::math::cosh<20>(ymd::math::fixed<20, int32_t>::from_bits(524289)).to_bits() == 1182403u);  // corner
    static_assert(ymd::math::cosh<20>(ymd::math::fixed<20, int32_t>::from_bits(726663)).to_bits() == 1310605u);  // corner
    static_assert(ymd::math::cosh<20>(ymd::math::fixed<20, int32_t>::from_bits(726664)).to_bits() == 1310606u);  // corner
    static_assert(ymd::math::cosh<20>(ymd::math::fixed<20, int32_t>::from_bits(7994990)).to_bits() == 1073739542u);  // corner
    static_assert(ymd::math::cosh<20>(ymd::math::fixed<20, int32_t>::from_bits(7994991)).to_bits() == 1073740566u);  // corner
    static_assert(ymd::math::cosh<20>(ymd::math::fixed<20, int32_t>::from_bits(7994992)).to_bits() == 1073741590u);  // corner
    static_assert(ymd::math::tanh<20>(ymd::math::fixed<20, int32_t>::from_bits(-3997496)).to_bits() == -1047550);  // corner
    static_assert(ymd::math::tanh<20>(ymd::math::fixed<20, int32_t>::from_bits(-3997495)).to_bits() == -1047550);  // corner
    static_assert(ymd::math::tanh<20>(ymd::math::fixed<20, int32_t>::from_bits(-3997494)).to_bits() == -1047550);  // corner
    static_assert(ymd::math::tanh<20>(ymd::math::fixed<20, int32_t>::from_bits(-726664)).to_bits() == -629046);  // corner
    static_assert(ymd::math::tanh<20>(ymd::math::fixed<20, int32_t>::from_bits(-726663)).to_bits() == -629044);  // corner
    static_assert(ymd::math::tanh<20>(ymd::math::fixed<20, int32_t>::from_bits(-524289)).to_bits() == -484564);  // corner
    static_assert(ymd::math::tanh<20>(ymd::math::fixed<20, int32_t>::from_bits(-524288)).to_bits() == -484562);  // corner
    static_assert(ymd::math::tanh<20>(ymd::math::fixed<20, int32_t>::from_bits(-524287)).to_bits() == -484562);  // corner
    static_assert(ymd::math::tanh<20>(ymd::math::fixed<20, int32_t>::from_bits(-262145)).to_bits() == -256816);  // corner
    static_assert(ymd::math::tanh<20>(ymd::math::fixed<20, int32_t>::from_bits(-262144)).to_bits() == -256814);  // corner
    static_assert(ymd::math::tanh<20>(ymd::math::fixed<20, int32_t>::from_bits(-262143)).to_bits() == -256812);  // corner
    static_assert(ymd::math::tanh<20>(ymd::math::fixed<20, int32_t>::from_bits(-131073)).to_bits() == -130394);  // corner
    static_assert(ymd::math::tanh<20>(ymd::math::fixed<20, int32_t>::from_bits(-131072)).to_bits() == -130392);  // corner
    static_assert(ymd::math::tanh<20>(ymd::math::fixed<20, int32_t>::from_bits(-131071)).to_bits() == -130392);  // corner
    static_assert(ymd::math::tanh<20>(ymd::math::fixed<20, int32_t>::from_bits(-65537)).to_bits() == -65450);  // corner
    static_assert(ymd::math::tanh<20>(ymd::math::fixed<20, int32_t>::from_bits(-65536)).to_bits() == -65450);  // corner
    static_assert(ymd::math::tanh<20>(ymd::math::fixed<20, int32_t>::from_bits(-65535)).to_bits() == -65448);  // corner
    static_assert(ymd::math::tanh<20>(ymd::math::fixed<20, int32_t>::from_bits(-32769)).to_bits() == -32756);  // corner
    static_assert(ymd::math::tanh<20>(ymd::math::fixed<20, int32_t>::from_bits(-32768)).to_bits() == -32756);  // corner
    static_assert(ymd::math::tanh<20>(ymd::math::fixed<20, int32_t>::from_bits(-32767)).to_bits() == -32754);  // corner
    static_assert(ymd::math::tanh<20>(ymd::math::fixed<20, int32_t>::from_bits(-16385)).to_bits() == -16382);  // corner
    static_assert(ymd::math::tanh<20>(ymd::math::fixed<20, int32_t>::from_bits(-16384)).to_bits() == -16382);  // corner
    static_assert(ymd::math::tanh<20>(ymd::math::fixed<20, int32_t>::from_bits(-16383)).to_bits() == -16380);  // corner
    static_assert(ymd::math::tanh<20>(ymd::math::fixed<20, int32_t>::from_bits(-8193)).to_bits() == -8192);  // corner
    static_assert(ymd::math::tanh<20>(ymd::math::fixed<20, int32_t>::from_bits(-8192)).to_bits() == -8190);  // corner
    static_assert(ymd::math::tanh<20>(ymd::math::fixed<20, int32_t>::from_bits(-8191)).to_bits() == -8190);  // corner
    static_assert(ymd::math::tanh<20>(ymd::math::fixed<20, int32_t>::from_bits(-4097)).to_bits() == -4096);  // corner
    static_assert(ymd::math::tanh<20>(ymd::math::fixed<20, int32_t>::from_bits(-4096)).to_bits() == -4094);  // corner
    static_assert(ymd::math::tanh<20>(ymd::math::fixed<20, int32_t>::from_bits(-4095)).to_bits() == -4094);  // corner
    static_assert(ymd::math::tanh<20>(ymd::math::fixed<20, int32_t>::from_bits(-2049)).to_bits() == -2048);  // corner
    static_assert(ymd::math::tanh<20>(ymd::math::fixed<20, int32_t>::from_bits(-2048)).to_bits() == -2046);  // corner
    static_assert(ymd::math::tanh<20>(ymd::math::fixed<20, int32_t>::from_bits(-2047)).to_bits() == -2046);  // corner
    static_assert(ymd::math::tanh<20>(ymd::math::fixed<20, int32_t>::from_bits(-1025)).to_bits() == -1024);  // corner
    static_assert(ymd::math::tanh<20>(ymd::math::fixed<20, int32_t>::from_bits(-1024)).to_bits() == -1022);  // corner
    static_assert(ymd::math::tanh<20>(ymd::math::fixed<20, int32_t>::from_bits(-1023)).to_bits() == -1022);  // corner
    static_assert(ymd::math::tanh<20>(ymd::math::fixed<20, int32_t>::from_bits(-513)).to_bits() == -512);  // corner
    static_assert(ymd::math::tanh<20>(ymd::math::fixed<20, int32_t>::from_bits(-512)).to_bits() == -510);  // corner
    static_assert(ymd::math::tanh<20>(ymd::math::fixed<20, int32_t>::from_bits(-511)).to_bits() == -510);  // corner
    static_assert(ymd::math::tanh<20>(ymd::math::fixed<20, int32_t>::from_bits(-257)).to_bits() == -256);  // corner
    static_assert(ymd::math::tanh<20>(ymd::math::fixed<20, int32_t>::from_bits(-256)).to_bits() == -254);  // corner
    static_assert(ymd::math::tanh<20>(ymd::math::fixed<20, int32_t>::from_bits(-255)).to_bits() == -254);  // corner
    static_assert(ymd::math::tanh<20>(ymd::math::fixed<20, int32_t>::from_bits(-129)).to_bits() == -128);  // corner
    static_assert(ymd::math::tanh<20>(ymd::math::fixed<20, int32_t>::from_bits(-128)).to_bits() == -126);  // corner
    static_assert(ymd::math::tanh<20>(ymd::math::fixed<20, int32_t>::from_bits(-127)).to_bits() == -126);  // corner
    static_assert(ymd::math::tanh<20>(ymd::math::fixed<20, int32_t>::from_bits(-65)).to_bits() == -64);  // corner
    static_assert(ymd::math::tanh<20>(ymd::math::fixed<20, int32_t>::from_bits(-64)).to_bits() == -62);  // corner
    static_assert(ymd::math::tanh<20>(ymd::math::fixed<20, int32_t>::from_bits(-63)).to_bits() == -62);  // corner
    static_assert(ymd::math::tanh<20>(ymd::math::fixed<20, int32_t>::from_bits(-33)).to_bits() == -32);  // corner
    static_assert(ymd::math::tanh<20>(ymd::math::fixed<20, int32_t>::from_bits(-32)).to_bits() == -30);  // corner
    static_assert(ymd::math::tanh<20>(ymd::math::fixed<20, int32_t>::from_bits(-31)).to_bits() == -30);  // corner
    static_assert(ymd::math::tanh<20>(ymd::math::fixed<20, int32_t>::from_bits(-17)).to_bits() == -16);  // corner
    static_assert(ymd::math::tanh<20>(ymd::math::fixed<20, int32_t>::from_bits(-16)).to_bits() == -14);  // corner
    static_assert(ymd::math::tanh<20>(ymd::math::fixed<20, int32_t>::from_bits(-15)).to_bits() == -14);  // corner
    static_assert(ymd::math::tanh<20>(ymd::math::fixed<20, int32_t>::from_bits(-9)).to_bits() == -8);  // corner
    static_assert(ymd::math::tanh<20>(ymd::math::fixed<20, int32_t>::from_bits(-8)).to_bits() == -6);  // corner
    static_assert(ymd::math::tanh<20>(ymd::math::fixed<20, int32_t>::from_bits(-7)).to_bits() == -6);  // corner
    static_assert(ymd::math::tanh<20>(ymd::math::fixed<20, int32_t>::from_bits(-5)).to_bits() == -4);  // corner
    static_assert(ymd::math::tanh<20>(ymd::math::fixed<20, int32_t>::from_bits(-4)).to_bits() == -2);  // corner
    static_assert(ymd::math::tanh<20>(ymd::math::fixed<20, int32_t>::from_bits(-3)).to_bits() == -2);  // corner
    static_assert(ymd::math::tanh<20>(ymd::math::fixed<20, int32_t>::from_bits(-2)).to_bits() == 0);  // corner
    static_assert(ymd::math::tanh<20>(ymd::math::fixed<20, int32_t>::from_bits(-1)).to_bits() == 0);  // corner
    static_assert(ymd::math::tanh<20>(ymd::math::fixed<20, int32_t>::from_bits(0)).to_bits() == 0);  // corner
    static_assert(ymd::math::tanh<20>(ymd::math::fixed<20, int32_t>::from_bits(1)).to_bits() == 2);  // corner
    static_assert(ymd::math::tanh<20>(ymd::math::fixed<20, int32_t>::from_bits(2)).to_bits() == 4);  // corner
    static_assert(ymd::math::tanh<20>(ymd::math::fixed<20, int32_t>::from_bits(3)).to_bits() == 4);  // corner
    static_assert(ymd::math::tanh<20>(ymd::math::fixed<20, int32_t>::from_bits(4)).to_bits() == 6);  // corner
    static_assert(ymd::math::tanh<20>(ymd::math::fixed<20, int32_t>::from_bits(5)).to_bits() == 6);  // corner
    static_assert(ymd::math::tanh<20>(ymd::math::fixed<20, int32_t>::from_bits(7)).to_bits() == 8);  // corner
    static_assert(ymd::math::tanh<20>(ymd::math::fixed<20, int32_t>::from_bits(8)).to_bits() == 10);  // corner
    static_assert(ymd::math::tanh<20>(ymd::math::fixed<20, int32_t>::from_bits(9)).to_bits() == 10);  // corner
    static_assert(ymd::math::tanh<20>(ymd::math::fixed<20, int32_t>::from_bits(15)).to_bits() == 16);  // corner
    static_assert(ymd::math::tanh<20>(ymd::math::fixed<20, int32_t>::from_bits(16)).to_bits() == 18);  // corner
    static_assert(ymd::math::tanh<20>(ymd::math::fixed<20, int32_t>::from_bits(17)).to_bits() == 18);  // corner
    static_assert(ymd::math::tanh<20>(ymd::math::fixed<20, int32_t>::from_bits(31)).to_bits() == 32);  // corner
    static_assert(ymd::math::tanh<20>(ymd::math::fixed<20, int32_t>::from_bits(32)).to_bits() == 34);  // corner
    static_assert(ymd::math::tanh<20>(ymd::math::fixed<20, int32_t>::from_bits(33)).to_bits() == 34);  // corner
    static_assert(ymd::math::tanh<20>(ymd::math::fixed<20, int32_t>::from_bits(63)).to_bits() == 64);  // corner
    static_assert(ymd::math::tanh<20>(ymd::math::fixed<20, int32_t>::from_bits(64)).to_bits() == 66);  // corner
    static_assert(ymd::math::tanh<20>(ymd::math::fixed<20, int32_t>::from_bits(65)).to_bits() == 66);  // corner
    static_assert(ymd::math::tanh<20>(ymd::math::fixed<20, int32_t>::from_bits(127)).to_bits() == 128);  // corner
    static_assert(ymd::math::tanh<20>(ymd::math::fixed<20, int32_t>::from_bits(128)).to_bits() == 130);  // corner
    static_assert(ymd::math::tanh<20>(ymd::math::fixed<20, int32_t>::from_bits(129)).to_bits() == 130);  // corner
    static_assert(ymd::math::tanh<20>(ymd::math::fixed<20, int32_t>::from_bits(255)).to_bits() == 256);  // corner
    static_assert(ymd::math::tanh<20>(ymd::math::fixed<20, int32_t>::from_bits(256)).to_bits() == 258);  // corner
    static_assert(ymd::math::tanh<20>(ymd::math::fixed<20, int32_t>::from_bits(257)).to_bits() == 258);  // corner
    static_assert(ymd::math::tanh<20>(ymd::math::fixed<20, int32_t>::from_bits(511)).to_bits() == 512);  // corner
    static_assert(ymd::math::tanh<20>(ymd::math::fixed<20, int32_t>::from_bits(512)).to_bits() == 514);  // corner
    static_assert(ymd::math::tanh<20>(ymd::math::fixed<20, int32_t>::from_bits(513)).to_bits() == 514);  // corner
    static_assert(ymd::math::tanh<20>(ymd::math::fixed<20, int32_t>::from_bits(1023)).to_bits() == 1024);  // corner
    static_assert(ymd::math::tanh<20>(ymd::math::fixed<20, int32_t>::from_bits(1024)).to_bits() == 1026);  // corner
    static_assert(ymd::math::tanh<20>(ymd::math::fixed<20, int32_t>::from_bits(1025)).to_bits() == 1026);  // corner
    static_assert(ymd::math::tanh<20>(ymd::math::fixed<20, int32_t>::from_bits(2047)).to_bits() == 2048);  // corner
    static_assert(ymd::math::tanh<20>(ymd::math::fixed<20, int32_t>::from_bits(2048)).to_bits() == 2050);  // corner
    static_assert(ymd::math::tanh<20>(ymd::math::fixed<20, int32_t>::from_bits(2049)).to_bits() == 2050);  // corner
    static_assert(ymd::math::tanh<20>(ymd::math::fixed<20, int32_t>::from_bits(4095)).to_bits() == 4096);  // corner
    static_assert(ymd::math::tanh<20>(ymd::math::fixed<20, int32_t>::from_bits(4096)).to_bits() == 4098);  // corner
    static_assert(ymd::math::tanh<20>(ymd::math::fixed<20, int32_t>::from_bits(4097)).to_bits() == 4098);  // corner
    static_assert(ymd::math::tanh<20>(ymd::math::fixed<20, int32_t>::from_bits(8191)).to_bits() == 8192);  // corner
    static_assert(ymd::math::tanh<20>(ymd::math::fixed<20, int32_t>::from_bits(8192)).to_bits() == 8194);  // corner
    static_assert(ymd::math::tanh<20>(ymd::math::fixed<20, int32_t>::from_bits(8193)).to_bits() == 8194);  // corner
    static_assert(ymd::math::tanh<20>(ymd::math::fixed<20, int32_t>::from_bits(16383)).to_bits() == 16382);  // corner
    static_assert(ymd::math::tanh<20>(ymd::math::fixed<20, int32_t>::from_bits(16384)).to_bits() == 16384);  // corner
    static_assert(ymd::math::tanh<20>(ymd::math::fixed<20, int32_t>::from_bits(16385)).to_bits() == 16384);  // corner
    static_assert(ymd::math::tanh<20>(ymd::math::fixed<20, int32_t>::from_bits(32767)).to_bits() == 32758);  // corner
    static_assert(ymd::math::tanh<20>(ymd::math::fixed<20, int32_t>::from_bits(32768)).to_bits() == 32758);  // corner
    static_assert(ymd::math::tanh<20>(ymd::math::fixed<20, int32_t>::from_bits(32769)).to_bits() == 32760);  // corner
    static_assert(ymd::math::tanh<20>(ymd::math::fixed<20, int32_t>::from_bits(65535)).to_bits() == 65452);  // corner
    static_assert(ymd::math::tanh<20>(ymd::math::fixed<20, int32_t>::from_bits(65536)).to_bits() == 65452);  // corner
    static_assert(ymd::math::tanh<20>(ymd::math::fixed<20, int32_t>::from_bits(65537)).to_bits() == 65454);  // corner
    static_assert(ymd::math::tanh<20>(ymd::math::fixed<20, int32_t>::from_bits(131071)).to_bits() == 130394);  // corner
    static_assert(ymd::math::tanh<20>(ymd::math::fixed<20, int32_t>::from_bits(131072)).to_bits() == 130394);  // corner
    static_assert(ymd::math::tanh<20>(ymd::math::fixed<20, int32_t>::from_bits(131073)).to_bits() == 130396);  // corner
    static_assert(ymd::math::tanh<20>(ymd::math::fixed<20, int32_t>::from_bits(262143)).to_bits() == 256816);  // corner
    static_assert(ymd::math::tanh<20>(ymd::math::fixed<20, int32_t>::from_bits(262144)).to_bits() == 256818);  // corner
    static_assert(ymd::math::tanh<20>(ymd::math::fixed<20, int32_t>::from_bits(262145)).to_bits() == 256818);  // corner
    static_assert(ymd::math::tanh<20>(ymd::math::fixed<20, int32_t>::from_bits(524287)).to_bits() == 484566);  // corner
    static_assert(ymd::math::tanh<20>(ymd::math::fixed<20, int32_t>::from_bits(524288)).to_bits() == 484566);  // corner
    static_assert(ymd::math::tanh<20>(ymd::math::fixed<20, int32_t>::from_bits(524289)).to_bits() == 484566);  // corner
    static_assert(ymd::math::tanh<20>(ymd::math::fixed<20, int32_t>::from_bits(726663)).to_bits() == 629048);  // corner
    static_assert(ymd::math::tanh<20>(ymd::math::fixed<20, int32_t>::from_bits(726664)).to_bits() == 629048);  // corner
    static_assert(ymd::math::tanh<20>(ymd::math::fixed<20, int32_t>::from_bits(3997494)).to_bits() == 1047554);  // corner
    static_assert(ymd::math::tanh<20>(ymd::math::fixed<20, int32_t>::from_bits(3997495)).to_bits() == 1047554);  // corner
    static_assert(ymd::math::tanh<20>(ymd::math::fixed<20, int32_t>::from_bits(3997496)).to_bits() == 1047554);  // corner
    static_assert(ymd::math::sigmoid<20>(ymd::math::fixed<20, int32_t>::from_bits(-7994992)).to_bits() == 511u);  // corner
    static_assert(ymd::math::sigmoid<20>(ymd::math::fixed<20, int32_t>::from_bits(-7994991)).to_bits() == 511u);  // corner
    static_assert(ymd::math::sigmoid<20>(ymd::math::fixed<20, int32_t>::from_bits(-7994990)).to_bits() == 511u);  // corner
    static_assert(ymd::math::sigmoid<20>(ymd::math::fixed<20, int32_t>::from_bits(-726664)).to_bits() == 349559u);  // corner
    static_assert(ymd::math::sigmoid<20>(ymd::math::fixed<20, int32_t>::from_bits(-726663)).to_bits() == 349559u);  // corner
    static_assert(ymd::math::sigmoid<20>(ymd::math::fixed<20, int32_t>::from_bits(-524289)).to_bits() == 395879u);  // corner
    static_assert(ymd::math::sigmoid<20>(ymd::math::fixed<20, int32_t>::from_bits(-524288)).to_bits() == 395879u);  // corner
    static_assert(ymd::math::sigmoid<20>(ymd::math::fixed<20, int32_t>::from_bits(-524287)).to_bits() == 395880u);  // corner
    static_assert(ymd::math::sigmoid<20>(ymd::math::fixed<20, int32_t>::from_bits(-262145)).to_bits() == 459090u);  // corner
    static_assert(ymd::math::sigmoid<20>(ymd::math::fixed<20, int32_t>::from_bits(-262144)).to_bits() == 459091u);  // corner
    static_assert(ymd::math::sigmoid<20>(ymd::math::fixed<20, int32_t>::from_bits(-262143)).to_bits() == 459091u);  // corner
    static_assert(ymd::math::sigmoid<20>(ymd::math::fixed<20, int32_t>::from_bits(-131073)).to_bits() == 491562u);  // corner
    static_assert(ymd::math::sigmoid<20>(ymd::math::fixed<20, int32_t>::from_bits(-131072)).to_bits() == 491562u);  // corner
    static_assert(ymd::math::sigmoid<20>(ymd::math::fixed<20, int32_t>::from_bits(-131071)).to_bits() == 491562u);  // corner
    static_assert(ymd::math::sigmoid<20>(ymd::math::fixed<20, int32_t>::from_bits(-65537)).to_bits() == 507908u);  // corner
    static_assert(ymd::math::sigmoid<20>(ymd::math::fixed<20, int32_t>::from_bits(-65536)).to_bits() == 507909u);  // corner
    static_assert(ymd::math::sigmoid<20>(ymd::math::fixed<20, int32_t>::from_bits(-65535)).to_bits() == 507909u);  // corner
    static_assert(ymd::math::sigmoid<20>(ymd::math::fixed<20, int32_t>::from_bits(-32769)).to_bits() == 516096u);  // corner
    static_assert(ymd::math::sigmoid<20>(ymd::math::fixed<20, int32_t>::from_bits(-32768)).to_bits() == 516096u);  // corner
    static_assert(ymd::math::sigmoid<20>(ymd::math::fixed<20, int32_t>::from_bits(-32767)).to_bits() == 516096u);  // corner
    static_assert(ymd::math::sigmoid<20>(ymd::math::fixed<20, int32_t>::from_bits(-16385)).to_bits() == 520191u);  // corner
    static_assert(ymd::math::sigmoid<20>(ymd::math::fixed<20, int32_t>::from_bits(-16384)).to_bits() == 520191u);  // corner
    static_assert(ymd::math::sigmoid<20>(ymd::math::fixed<20, int32_t>::from_bits(-16383)).to_bits() == 520192u);  // corner
    static_assert(ymd::math::sigmoid<20>(ymd::math::fixed<20, int32_t>::from_bits(-8193)).to_bits() == 522239u);  // corner
    static_assert(ymd::math::sigmoid<20>(ymd::math::fixed<20, int32_t>::from_bits(-8192)).to_bits() == 522239u);  // corner
    static_assert(ymd::math::sigmoid<20>(ymd::math::fixed<20, int32_t>::from_bits(-8191)).to_bits() == 522240u);  // corner
    static_assert(ymd::math::sigmoid<20>(ymd::math::fixed<20, int32_t>::from_bits(-4097)).to_bits() == 523263u);  // corner
    static_assert(ymd::math::sigmoid<20>(ymd::math::fixed<20, int32_t>::from_bits(-4096)).to_bits() == 523263u);  // corner
    static_assert(ymd::math::sigmoid<20>(ymd::math::fixed<20, int32_t>::from_bits(-4095)).to_bits() == 523264u);  // corner
    static_assert(ymd::math::sigmoid<20>(ymd::math::fixed<20, int32_t>::from_bits(-2049)).to_bits() == 523775u);  // corner
    static_assert(ymd::math::sigmoid<20>(ymd::math::fixed<20, int32_t>::from_bits(-2048)).to_bits() == 523775u);  // corner
    static_assert(ymd::math::sigmoid<20>(ymd::math::fixed<20, int32_t>::from_bits(-2047)).to_bits() == 523776u);  // corner
    static_assert(ymd::math::sigmoid<20>(ymd::math::fixed<20, int32_t>::from_bits(-1025)).to_bits() == 524031u);  // corner
    static_assert(ymd::math::sigmoid<20>(ymd::math::fixed<20, int32_t>::from_bits(-1024)).to_bits() == 524031u);  // corner
    static_assert(ymd::math::sigmoid<20>(ymd::math::fixed<20, int32_t>::from_bits(-1023)).to_bits() == 524032u);  // corner
    static_assert(ymd::math::sigmoid<20>(ymd::math::fixed<20, int32_t>::from_bits(-513)).to_bits() == 524159u);  // corner
    static_assert(ymd::math::sigmoid<20>(ymd::math::fixed<20, int32_t>::from_bits(-512)).to_bits() == 524159u);  // corner
    static_assert(ymd::math::sigmoid<20>(ymd::math::fixed<20, int32_t>::from_bits(-511)).to_bits() == 524160u);  // corner
    static_assert(ymd::math::sigmoid<20>(ymd::math::fixed<20, int32_t>::from_bits(-257)).to_bits() == 524223u);  // corner
    static_assert(ymd::math::sigmoid<20>(ymd::math::fixed<20, int32_t>::from_bits(-256)).to_bits() == 524223u);  // corner
    static_assert(ymd::math::sigmoid<20>(ymd::math::fixed<20, int32_t>::from_bits(-255)).to_bits() == 524224u);  // corner
    static_assert(ymd::math::sigmoid<20>(ymd::math::fixed<20, int32_t>::from_bits(-129)).to_bits() == 524255u);  // corner
    static_assert(ymd::math::sigmoid<20>(ymd::math::fixed<20, int32_t>::from_bits(-128)).to_bits() == 524255u);  // corner
    static_assert(ymd::math::sigmoid<20>(ymd::math::fixed<20, int32_t>::from_bits(-127)).to_bits() == 524256u);  // corner
    static_assert(ymd::math::sigmoid<20>(ymd::math::fixed<20, int32_t>::from_bits(-65)).to_bits() == 524271u);  // corner
    static_assert(ymd::math::sigmoid<20>(ymd::math::fixed<20, int32_t>::from_bits(-64)).to_bits() == 524271u);  // corner
    static_assert(ymd::math::sigmoid<20>(ymd::math::fixed<20, int32_t>::from_bits(-63)).to_bits() == 524272u);  // corner
    static_assert(ymd::math::sigmoid<20>(ymd::math::fixed<20, int32_t>::from_bits(-33)).to_bits() == 524279u);  // corner
    static_assert(ymd::math::sigmoid<20>(ymd::math::fixed<20, int32_t>::from_bits(-32)).to_bits() == 524279u);  // corner
    static_assert(ymd::math::sigmoid<20>(ymd::math::fixed<20, int32_t>::from_bits(-31)).to_bits() == 524280u);  // corner
    static_assert(ymd::math::sigmoid<20>(ymd::math::fixed<20, int32_t>::from_bits(-17)).to_bits() == 524283u);  // corner
    static_assert(ymd::math::sigmoid<20>(ymd::math::fixed<20, int32_t>::from_bits(-16)).to_bits() == 524283u);  // corner
    static_assert(ymd::math::sigmoid<20>(ymd::math::fixed<20, int32_t>::from_bits(-15)).to_bits() == 524284u);  // corner
    static_assert(ymd::math::sigmoid<20>(ymd::math::fixed<20, int32_t>::from_bits(-9)).to_bits() == 524285u);  // corner
    static_assert(ymd::math::sigmoid<20>(ymd::math::fixed<20, int32_t>::from_bits(-8)).to_bits() == 524285u);  // corner
    static_assert(ymd::math::sigmoid<20>(ymd::math::fixed<20, int32_t>::from_bits(-7)).to_bits() == 524286u);  // corner
    static_assert(ymd::math::sigmoid<20>(ymd::math::fixed<20, int32_t>::from_bits(-5)).to_bits() == 524286u);  // corner
    static_assert(ymd::math::sigmoid<20>(ymd::math::fixed<20, int32_t>::from_bits(-4)).to_bits() == 524286u);  // corner
    static_assert(ymd::math::sigmoid<20>(ymd::math::fixed<20, int32_t>::from_bits(-3)).to_bits() == 524287u);  // corner
    static_assert(ymd::math::sigmoid<20>(ymd::math::fixed<20, int32_t>::from_bits(-2)).to_bits() == 524287u);  // corner
    static_assert(ymd::math::sigmoid<20>(ymd::math::fixed<20, int32_t>::from_bits(-1)).to_bits() == 524287u);  // corner
    static_assert(ymd::math::sigmoid<20>(ymd::math::fixed<20, int32_t>::from_bits(0)).to_bits() == 524288u);  // corner
    static_assert(ymd::math::sigmoid<20>(ymd::math::fixed<20, int32_t>::from_bits(1)).to_bits() == 524288u);  // corner
    static_assert(ymd::math::sigmoid<20>(ymd::math::fixed<20, int32_t>::from_bits(2)).to_bits() == 524288u);  // corner
    static_assert(ymd::math::sigmoid<20>(ymd::math::fixed<20, int32_t>::from_bits(3)).to_bits() == 524288u);  // corner
    static_assert(ymd::math::sigmoid<20>(ymd::math::fixed<20, int32_t>::from_bits(4)).to_bits() == 524288u);  // corner
    static_assert(ymd::math::sigmoid<20>(ymd::math::fixed<20, int32_t>::from_bits(5)).to_bits() == 524289u);  // corner
    static_assert(ymd::math::sigmoid<20>(ymd::math::fixed<20, int32_t>::from_bits(7)).to_bits() == 524289u);  // corner
    static_assert(ymd::math::sigmoid<20>(ymd::math::fixed<20, int32_t>::from_bits(8)).to_bits() == 524289u);  // corner
    static_assert(ymd::math::sigmoid<20>(ymd::math::fixed<20, int32_t>::from_bits(9)).to_bits() == 524290u);  // corner
    static_assert(ymd::math::sigmoid<20>(ymd::math::fixed<20, int32_t>::from_bits(15)).to_bits() == 524291u);  // corner
    static_assert(ymd::math::sigmoid<20>(ymd::math::fixed<20, int32_t>::from_bits(16)).to_bits() == 524291u);  // corner
    static_assert(ymd::math::sigmoid<20>(ymd::math::fixed<20, int32_t>::from_bits(17)).to_bits() == 524292u);  // corner
    static_assert(ymd::math::sigmoid<20>(ymd::math::fixed<20, int32_t>::from_bits(31)).to_bits() == 524295u);  // corner
    static_assert(ymd::math::sigmoid<20>(ymd::math::fixed<20, int32_t>::from_bits(32)).to_bits() == 524295u);  // corner
    static_assert(ymd::math::sigmoid<20>(ymd::math::fixed<20, int32_t>::from_bits(33)).to_bits() == 524296u);  // corner
    static_assert(ymd::math::sigmoid<20>(ymd::math::fixed<20, int32_t>::from_bits(63)).to_bits() == 524303u);  // corner
    static_assert(ymd::math::sigmoid<20>(ymd::math::fixed<20, int32_t>::from_bits(64)).to_bits() == 524303u);  // corner
    static_assert(ymd::math::sigmoid<20>(ymd::math::fixed<20, int32_t>::from_bits(65)).to_bits() == 524304u);  // corner
    static_assert(ymd::math::sigmoid<20>(ymd::math::fixed<20, int32_t>::from_bits(127)).to_bits() == 524319u);  // corner
    static_assert(ymd::math::sigmoid<20>(ymd::math::fixed<20, int32_t>::from_bits(128)).to_bits() == 524319u);  // corner
    static_assert(ymd::math::sigmoid<20>(ymd::math::fixed<20, int32_t>::from_bits(129)).to_bits() == 524320u);  // corner
    static_assert(ymd::math::sigmoid<20>(ymd::math::fixed<20, int32_t>::from_bits(255)).to_bits() == 524351u);  // corner
    static_assert(ymd::math::sigmoid<20>(ymd::math::fixed<20, int32_t>::from_bits(256)).to_bits() == 524351u);  // corner
    static_assert(ymd::math::sigmoid<20>(ymd::math::fixed<20, int32_t>::from_bits(257)).to_bits() == 524352u);  // corner
    static_assert(ymd::math::sigmoid<20>(ymd::math::fixed<20, int32_t>::from_bits(511)).to_bits() == 524415u);  // corner
    static_assert(ymd::math::sigmoid<20>(ymd::math::fixed<20, int32_t>::from_bits(512)).to_bits() == 524415u);  // corner
    static_assert(ymd::math::sigmoid<20>(ymd::math::fixed<20, int32_t>::from_bits(513)).to_bits() == 524416u);  // corner
    static_assert(ymd::math::sigmoid<20>(ymd::math::fixed<20, int32_t>::from_bits(1023)).to_bits() == 524543u);  // corner
    static_assert(ymd::math::sigmoid<20>(ymd::math::fixed<20, int32_t>::from_bits(1024)).to_bits() == 524543u);  // corner
    static_assert(ymd::math::sigmoid<20>(ymd::math::fixed<20, int32_t>::from_bits(1025)).to_bits() == 524544u);  // corner
    static_assert(ymd::math::sigmoid<20>(ymd::math::fixed<20, int32_t>::from_bits(2047)).to_bits() == 524799u);  // corner
    static_assert(ymd::math::sigmoid<20>(ymd::math::fixed<20, int32_t>::from_bits(2048)).to_bits() == 524799u);  // corner
    static_assert(ymd::math::sigmoid<20>(ymd::math::fixed<20, int32_t>::from_bits(2049)).to_bits() == 524799u);  // corner
    static_assert(ymd::math::sigmoid<20>(ymd::math::fixed<20, int32_t>::from_bits(4095)).to_bits() == 525311u);  // corner
    static_assert(ymd::math::sigmoid<20>(ymd::math::fixed<20, int32_t>::from_bits(4096)).to_bits() == 525311u);  // corner
    static_assert(ymd::math::sigmoid<20>(ymd::math::fixed<20, int32_t>::from_bits(4097)).to_bits() == 525311u);  // corner
    static_assert(ymd::math::sigmoid<20>(ymd::math::fixed<20, int32_t>::from_bits(8191)).to_bits() == 526335u);  // corner
    static_assert(ymd::math::sigmoid<20>(ymd::math::fixed<20, int32_t>::from_bits(8192)).to_bits() == 526335u);  // corner
    static_assert(ymd::math::sigmoid<20>(ymd::math::fixed<20, int32_t>::from_bits(8193)).to_bits() == 526335u);  // corner
    static_assert(ymd::math::sigmoid<20>(ymd::math::fixed<20, int32_t>::from_bits(16383)).to_bits() == 528383u);  // corner
    static_assert(ymd::math::sigmoid<20>(ymd::math::fixed<20, int32_t>::from_bits(16384)).to_bits() == 528383u);  // corner
    static_assert(ymd::math::sigmoid<20>(ymd::math::fixed<20, int32_t>::from_bits(16385)).to_bits() == 528384u);  // corner
    static_assert(ymd::math::sigmoid<20>(ymd::math::fixed<20, int32_t>::from_bits(32767)).to_bits() == 532478u);  // corner
    static_assert(ymd::math::sigmoid<20>(ymd::math::fixed<20, int32_t>::from_bits(32768)).to_bits() == 532479u);  // corner
    static_assert(ymd::math::sigmoid<20>(ymd::math::fixed<20, int32_t>::from_bits(32769)).to_bits() == 532479u);  // corner
    static_assert(ymd::math::sigmoid<20>(ymd::math::fixed<20, int32_t>::from_bits(65535)).to_bits() == 540666u);  // corner
    static_assert(ymd::math::sigmoid<20>(ymd::math::fixed<20, int32_t>::from_bits(65536)).to_bits() == 540666u);  // corner
    static_assert(ymd::math::sigmoid<20>(ymd::math::fixed<20, int32_t>::from_bits(65537)).to_bits() == 540666u);  // corner
    static_assert(ymd::math::sigmoid<20>(ymd::math::fixed<20, int32_t>::from_bits(131071)).to_bits() == 557012u);  // corner
    static_assert(ymd::math::sigmoid<20>(ymd::math::fixed<20, int32_t>::from_bits(131072)).to_bits() == 557013u);  // corner
    static_assert(ymd::math::sigmoid<20>(ymd::math::fixed<20, int32_t>::from_bits(131073)).to_bits() == 557013u);  // corner
    static_assert(ymd::math::sigmoid<20>(ymd::math::fixed<20, int32_t>::from_bits(262143)).to_bits() == 589484u);  // corner
    static_assert(ymd::math::sigmoid<20>(ymd::math::fixed<20, int32_t>::from_bits(262144)).to_bits() == 589484u);  // corner
    static_assert(ymd::math::sigmoid<20>(ymd::math::fixed<20, int32_t>::from_bits(262145)).to_bits() == 589484u);  // corner
    static_assert(ymd::math::sigmoid<20>(ymd::math::fixed<20, int32_t>::from_bits(524287)).to_bits() == 652695u);  // corner
    static_assert(ymd::math::sigmoid<20>(ymd::math::fixed<20, int32_t>::from_bits(524288)).to_bits() == 652695u);  // corner
    static_assert(ymd::math::sigmoid<20>(ymd::math::fixed<20, int32_t>::from_bits(524289)).to_bits() == 652695u);  // corner
    static_assert(ymd::math::sigmoid<20>(ymd::math::fixed<20, int32_t>::from_bits(726663)).to_bits() == 699016u);  // corner
    static_assert(ymd::math::sigmoid<20>(ymd::math::fixed<20, int32_t>::from_bits(726664)).to_bits() == 699016u);  // corner
    static_assert(ymd::math::sigmoid<20>(ymd::math::fixed<20, int32_t>::from_bits(7994990)).to_bits() == 1048063u);  // corner
    static_assert(ymd::math::sigmoid<20>(ymd::math::fixed<20, int32_t>::from_bits(7994991)).to_bits() == 1048063u);  // corner
    static_assert(ymd::math::sigmoid<20>(ymd::math::fixed<20, int32_t>::from_bits(7994992)).to_bits() == 1048063u);  // corner
    static_assert(ymd::math::artanh<20>(ymd::math::fixed<20, int32_t>::from_bits(-524287)).to_bits() == -575987);  // corner
    static_assert(ymd::math::artanh<20>(ymd::math::fixed<20, int32_t>::from_bits(-524286)).to_bits() == -575985);  // corner
    static_assert(ymd::math::artanh<20>(ymd::math::fixed<20, int32_t>::from_bits(-524285)).to_bits() == -575984);  // corner
    static_assert(ymd::math::artanh<20>(ymd::math::fixed<20, int32_t>::from_bits(-262145)).to_bits() == -267820);  // corner
    static_assert(ymd::math::artanh<20>(ymd::math::fixed<20, int32_t>::from_bits(-262144)).to_bits() == -267820);  // corner
    static_assert(ymd::math::artanh<20>(ymd::math::fixed<20, int32_t>::from_bits(-262143)).to_bits() == -267819);  // corner
    static_assert(ymd::math::artanh<20>(ymd::math::fixed<20, int32_t>::from_bits(-131073)).to_bits() == -131762);  // corner
    static_assert(ymd::math::artanh<20>(ymd::math::fixed<20, int32_t>::from_bits(-131072)).to_bits() == -131761);  // corner
    static_assert(ymd::math::artanh<20>(ymd::math::fixed<20, int32_t>::from_bits(-131071)).to_bits() == -131760);  // corner
    static_assert(ymd::math::artanh<20>(ymd::math::fixed<20, int32_t>::from_bits(-65537)).to_bits() == -65623);  // corner
    static_assert(ymd::math::artanh<20>(ymd::math::fixed<20, int32_t>::from_bits(-65536)).to_bits() == -65622);  // corner
    static_assert(ymd::math::artanh<20>(ymd::math::fixed<20, int32_t>::from_bits(-65535)).to_bits() == -65621);  // corner
    static_assert(ymd::math::artanh<20>(ymd::math::fixed<20, int32_t>::from_bits(-32769)).to_bits() == -32780);  // corner
    static_assert(ymd::math::artanh<20>(ymd::math::fixed<20, int32_t>::from_bits(-32768)).to_bits() == -32779);  // corner
    static_assert(ymd::math::artanh<20>(ymd::math::fixed<20, int32_t>::from_bits(-32767)).to_bits() == -32778);  // corner
    static_assert(ymd::math::artanh<20>(ymd::math::fixed<20, int32_t>::from_bits(-16385)).to_bits() == -16386);  // corner
    static_assert(ymd::math::artanh<20>(ymd::math::fixed<20, int32_t>::from_bits(-16384)).to_bits() == -16385);  // corner
    static_assert(ymd::math::artanh<20>(ymd::math::fixed<20, int32_t>::from_bits(-16383)).to_bits() == -16384);  // corner
    static_assert(ymd::math::artanh<20>(ymd::math::fixed<20, int32_t>::from_bits(-8193)).to_bits() == -8193);  // corner
    static_assert(ymd::math::artanh<20>(ymd::math::fixed<20, int32_t>::from_bits(-8192)).to_bits() == -8192);  // corner
    static_assert(ymd::math::artanh<20>(ymd::math::fixed<20, int32_t>::from_bits(-8191)).to_bits() == -8192);  // corner
    static_assert(ymd::math::artanh<20>(ymd::math::fixed<20, int32_t>::from_bits(-4097)).to_bits() == -4097);  // corner
    static_assert(ymd::math::artanh<20>(ymd::math::fixed<20, int32_t>::from_bits(-4096)).to_bits() == -4096);  // corner
    static_assert(ymd::math::artanh<20>(ymd::math::fixed<20, int32_t>::from_bits(-4095)).to_bits() == -4095);  // corner
    static_assert(ymd::math::artanh<20>(ymd::math::fixed<20, int32_t>::from_bits(-2049)).to_bits() == -2049);  // corner
    static_assert(ymd::math::artanh<20>(ymd::math::fixed<20, int32_t>::from_bits(-2048)).to_bits() == -2048);  // corner
    static_assert(ymd::math::artanh<20>(ymd::math::fixed<20, int32_t>::from_bits(-2047)).to_bits() == -2047);  // corner
    static_assert(ymd::math::artanh<20>(ymd::math::fixed<20, int32_t>::from_bits(-1025)).to_bits() == -1025);  // corner
    static_assert(ymd::math::artanh<20>(ymd::math::fixed<20, int32_t>::from_bits(-1024)).to_bits() == -1024);  // corner
    static_assert(ymd::math::artanh<20>(ymd::math::fixed<20, int32_t>::from_bits(-1023)).to_bits() == -1023);  // corner
    static_assert(ymd::math::artanh<20>(ymd::math::fixed<20, int32_t>::from_bits(-513)).to_bits() == -513);  // corner
    static_assert(ymd::math::artanh<20>(ymd::math::fixed<20, int32_t>::from_bits(-512)).to_bits() == -512);  // corner
    static_assert(ymd::math::artanh<20>(ymd::math::fixed<20, int32_t>::from_bits(-511)).to_bits() == -511);  // corner
    static_assert(ymd::math::artanh<20>(ymd::math::fixed<20, int32_t>::from_bits(-257)).to_bits() == -257);  // corner
    static_assert(ymd::math::artanh<20>(ymd::math::fixed<20, int32_t>::from_bits(-256)).to_bits() == -256);  // corner
    static_assert(ymd::math::artanh<20>(ymd::math::fixed<20, int32_t>::from_bits(-255)).to_bits() == -255);  // corner
    static_assert(ymd::math::artanh<20>(ymd::math::fixed<20, int32_t>::from_bits(-129)).to_bits() == -129);  // corner
    static_assert(ymd::math::artanh<20>(ymd::math::fixed<20, int32_t>::from_bits(-128)).to_bits() == -128);  // corner
    static_assert(ymd::math::artanh<20>(ymd::math::fixed<20, int32_t>::from_bits(-127)).to_bits() == -127);  // corner
    static_assert(ymd::math::artanh<20>(ymd::math::fixed<20, int32_t>::from_bits(-65)).to_bits() == -65);  // corner
    static_assert(ymd::math::artanh<20>(ymd::math::fixed<20, int32_t>::from_bits(-64)).to_bits() == -64);  // corner
    static_assert(ymd::math::artanh<20>(ymd::math::fixed<20, int32_t>::from_bits(-63)).to_bits() == -63);  // corner
    static_assert(ymd::math::artanh<20>(ymd::math::fixed<20, int32_t>::from_bits(-33)).to_bits() == -33);  // corner
    static_assert(ymd::math::artanh<20>(ymd::math::fixed<20, int32_t>::from_bits(-32)).to_bits() == -32);  // corner
    static_assert(ymd::math::artanh<20>(ymd::math::fixed<20, int32_t>::from_bits(-31)).to_bits() == -31);  // corner
    static_assert(ymd::math::artanh<20>(ymd::math::fixed<20, int32_t>::from_bits(-17)).to_bits() == -17);  // corner
    static_assert(ymd::math::artanh<20>(ymd::math::fixed<20, int32_t>::from_bits(-16)).to_bits() == -16);  // corner
    static_assert(ymd::math::artanh<20>(ymd::math::fixed<20, int32_t>::from_bits(-15)).to_bits() == -15);  // corner
    static_assert(ymd::math::artanh<20>(ymd::math::fixed<20, int32_t>::from_bits(-9)).to_bits() == -9);  // corner
    static_assert(ymd::math::artanh<20>(ymd::math::fixed<20, int32_t>::from_bits(-8)).to_bits() == -8);  // corner
    static_assert(ymd::math::artanh<20>(ymd::math::fixed<20, int32_t>::from_bits(-7)).to_bits() == -7);  // corner
    static_assert(ymd::math::artanh<20>(ymd::math::fixed<20, int32_t>::from_bits(-5)).to_bits() == -5);  // corner
    static_assert(ymd::math::artanh<20>(ymd::math::fixed<20, int32_t>::from_bits(-4)).to_bits() == -4);  // corner
    static_assert(ymd::math::artanh<20>(ymd::math::fixed<20, int32_t>::from_bits(-3)).to_bits() == -3);  // corner
    static_assert(ymd::math::artanh<20>(ymd::math::fixed<20, int32_t>::from_bits(-2)).to_bits() == -2);  // corner
    static_assert(ymd::math::artanh<20>(ymd::math::fixed<20, int32_t>::from_bits(-1)).to_bits() == -1);  // corner
    static_assert(ymd::math::artanh<20>(ymd::math::fixed<20, int32_t>::from_bits(0)).to_bits() == 0);  // corner
    static_assert(ymd::math::artanh<20>(ymd::math::fixed<20, int32_t>::from_bits(1)).to_bits() == 1);  // corner
    static_assert(ymd::math::artanh<20>(ymd::math::fixed<20, int32_t>::from_bits(2)).to_bits() == 2);  // corner
    static_assert(ymd::math::artanh<20>(ymd::math::fixed<20, int32_t>::from_bits(3)).to_bits() == 3);  // corner
    static_assert(ymd::math::artanh<20>(ymd::math::fixed<20, int32_t>::from_bits(4)).to_bits() == 4);  // corner
    static_assert(ymd::math::artanh<20>(ymd::math::fixed<20, int32_t>::from_bits(5)).to_bits() == 5);  // corner
    static_assert(ymd::math::artanh<20>(ymd::math::fixed<20, int32_t>::from_bits(7)).to_bits() == 7);  // corner
    static_assert(ymd::math::artanh<20>(ymd::math::fixed<20, int32_t>::from_bits(8)).to_bits() == 8);  // corner
    static_assert(ymd::math::artanh<20>(ymd::math::fixed<20, int32_t>::from_bits(9)).to_bits() == 9);  // corner
    static_assert(ymd::math::artanh<20>(ymd::math::fixed<20, int32_t>::from_bits(15)).to_bits() == 15);  // corner
    static_assert(ymd::math::artanh<20>(ymd::math::fixed<20, int32_t>::from_bits(16)).to_bits() == 16);  // corner
    static_assert(ymd::math::artanh<20>(ymd::math::fixed<20, int32_t>::from_bits(17)).to_bits() == 17);  // corner
    static_assert(ymd::math::artanh<20>(ymd::math::fixed<20, int32_t>::from_bits(31)).to_bits() == 31);  // corner
    static_assert(ymd::math::artanh<20>(ymd::math::fixed<20, int32_t>::from_bits(32)).to_bits() == 32);  // corner
    static_assert(ymd::math::artanh<20>(ymd::math::fixed<20, int32_t>::from_bits(33)).to_bits() == 33);  // corner
    static_assert(ymd::math::artanh<20>(ymd::math::fixed<20, int32_t>::from_bits(63)).to_bits() == 63);  // corner
    static_assert(ymd::math::artanh<20>(ymd::math::fixed<20, int32_t>::from_bits(64)).to_bits() == 64);  // corner
    static_assert(ymd::math::artanh<20>(ymd::math::fixed<20, int32_t>::from_bits(65)).to_bits() == 65);  // corner
    static_assert(ymd::math::artanh<20>(ymd::math::fixed<20, int32_t>::from_bits(127)).to_bits() == 127);  // corner
    static_assert(ymd::math::artanh<20>(ymd::math::fixed<20, int32_t>::from_bits(128)).to_bits() == 128);  // corner
    static_assert(ymd::math::artanh<20>(ymd::math::fixed<20, int32_t>::from_bits(129)).to_bits() == 129);  // corner
    static_assert(ymd::math::artanh<20>(ymd::math::fixed<20, int32_t>::from_bits(255)).to_bits() == 255);  // corner
    static_assert(ymd::math::artanh<20>(ymd::math::fixed<20, int32_t>::from_bits(256)).to_bits() == 256);  // corner
    static_assert(ymd::math::artanh<20>(ymd::math::fixed<20, int32_t>::from_bits(257)).to_bits() == 257);  // corner
    static_assert(ymd::math::artanh<20>(ymd::math::fixed<20, int32_t>::from_bits(511)).to_bits() == 511);  // corner
    static_assert(ymd::math::artanh<20>(ymd::math::fixed<20, int32_t>::from_bits(512)).to_bits() == 512);  // corner
    static_assert(ymd::math::artanh<20>(ymd::math::fixed<20, int32_t>::from_bits(513)).to_bits() == 513);  // corner
    static_assert(ymd::math::artanh<20>(ymd::math::fixed<20, int32_t>::from_bits(1023)).to_bits() == 1023);  // corner
    static_assert(ymd::math::artanh<20>(ymd::math::fixed<20, int32_t>::from_bits(1024)).to_bits() == 1024);  // corner
    static_assert(ymd::math::artanh<20>(ymd::math::fixed<20, int32_t>::from_bits(1025)).to_bits() == 1025);  // corner
    static_assert(ymd::math::artanh<20>(ymd::math::fixed<20, int32_t>::from_bits(2047)).to_bits() == 2047);  // corner
    static_assert(ymd::math::artanh<20>(ymd::math::fixed<20, int32_t>::from_bits(2048)).to_bits() == 2048);  // corner
    static_assert(ymd::math::artanh<20>(ymd::math::fixed<20, int32_t>::from_bits(2049)).to_bits() == 2049);  // corner
    static_assert(ymd::math::artanh<20>(ymd::math::fixed<20, int32_t>::from_bits(4095)).to_bits() == 4095);  // corner
    static_assert(ymd::math::artanh<20>(ymd::math::fixed<20, int32_t>::from_bits(4096)).to_bits() == 4096);  // corner
    static_assert(ymd::math::artanh<20>(ymd::math::fixed<20, int32_t>::from_bits(4097)).to_bits() == 4097);  // corner
    static_assert(ymd::math::artanh<20>(ymd::math::fixed<20, int32_t>::from_bits(8191)).to_bits() == 8191);  // corner
    static_assert(ymd::math::artanh<20>(ymd::math::fixed<20, int32_t>::from_bits(8192)).to_bits() == 8192);  // corner
    static_assert(ymd::math::artanh<20>(ymd::math::fixed<20, int32_t>::from_bits(8193)).to_bits() == 8193);  // corner
    static_assert(ymd::math::artanh<20>(ymd::math::fixed<20, int32_t>::from_bits(16383)).to_bits() == 16384);  // corner
    static_assert(ymd::math::artanh<20>(ymd::math::fixed<20, int32_t>::from_bits(16384)).to_bits() == 16385);  // corner
    static_assert(ymd::math::artanh<20>(ymd::math::fixed<20, int32_t>::from_bits(16385)).to_bits() == 16386);  // corner
    static_assert(ymd::math::artanh<20>(ymd::math::fixed<20, int32_t>::from_bits(32767)).to_bits() == 32777);  // corner
    static_assert(ymd::math::artanh<20>(ymd::math::fixed<20, int32_t>::from_bits(32768)).to_bits() == 32779);  // corner
    static_assert(ymd::math::artanh<20>(ymd::math::fixed<20, int32_t>::from_bits(32769)).to_bits() == 32780);  // corner
    static_assert(ymd::math::artanh<20>(ymd::math::fixed<20, int32_t>::from_bits(65535)).to_bits() == 65620);  // corner
    static_assert(ymd::math::artanh<20>(ymd::math::fixed<20, int32_t>::from_bits(65536)).to_bits() == 65621);  // corner
    static_assert(ymd::math::artanh<20>(ymd::math::fixed<20, int32_t>::from_bits(65537)).to_bits() == 65622);  // corner
    static_assert(ymd::math::artanh<20>(ymd::math::fixed<20, int32_t>::from_bits(131071)).to_bits() == 131760);  // corner
    static_assert(ymd::math::artanh<20>(ymd::math::fixed<20, int32_t>::from_bits(131072)).to_bits() == 131761);  // corner
    static_assert(ymd::math::artanh<20>(ymd::math::fixed<20, int32_t>::from_bits(131073)).to_bits() == 131762);  // corner
    static_assert(ymd::math::artanh<20>(ymd::math::fixed<20, int32_t>::from_bits(262143)).to_bits() == 267818);  // corner
    static_assert(ymd::math::artanh<20>(ymd::math::fixed<20, int32_t>::from_bits(262144)).to_bits() == 267819);  // corner
    static_assert(ymd::math::artanh<20>(ymd::math::fixed<20, int32_t>::from_bits(262145)).to_bits() == 267820);  // corner
    static_assert(ymd::math::artanh<20>(ymd::math::fixed<20, int32_t>::from_bits(524285)).to_bits() == 575984);  // corner
    static_assert(ymd::math::artanh<20>(ymd::math::fixed<20, int32_t>::from_bits(524286)).to_bits() == 575986);  // corner
    static_assert(ymd::math::artanh<20>(ymd::math::fixed<20, int32_t>::from_bits(524287)).to_bits() == 575987);  // corner
    static_assert(ymd::math::arsinh<20>(ymd::math::fixed<20, int32_t>::from_bits(-65536)).to_bits() == -65493);  // corner
    static_assert(ymd::math::arsinh<20>(ymd::math::fixed<20, int32_t>::from_bits(-65535)).to_bits() == -65492);  // corner
    static_assert(ymd::math::arsinh<20>(ymd::math::fixed<20, int32_t>::from_bits(-65534)).to_bits() == -65491);  // corner
    static_assert(ymd::math::arsinh<20>(ymd::math::fixed<20, int32_t>::from_bits(-32769)).to_bits() == -32763);  // corner
    static_assert(ymd::math::arsinh<20>(ymd::math::fixed<20, int32_t>::from_bits(-32768)).to_bits() == -32762);  // corner
    static_assert(ymd::math::arsinh<20>(ymd::math::fixed<20, int32_t>::from_bits(-32767)).to_bits() == -32760);  // corner
    static_assert(ymd::math::arsinh<20>(ymd::math::fixed<20, int32_t>::from_bits(-16385)).to_bits() == -16384);  // corner
    static_assert(ymd::math::arsinh<20>(ymd::math::fixed<20, int32_t>::from_bits(-16384)).to_bits() == -16383);  // corner
    static_assert(ymd::math::arsinh<20>(ymd::math::fixed<20, int32_t>::from_bits(-16383)).to_bits() == -16381);  // corner
    static_assert(ymd::math::arsinh<20>(ymd::math::fixed<20, int32_t>::from_bits(-8193)).to_bits() == -8192);  // corner
    static_assert(ymd::math::arsinh<20>(ymd::math::fixed<20, int32_t>::from_bits(-8192)).to_bits() == -8191);  // corner
    static_assert(ymd::math::arsinh<20>(ymd::math::fixed<20, int32_t>::from_bits(-8191)).to_bits() == -8189);  // corner
    static_assert(ymd::math::arsinh<20>(ymd::math::fixed<20, int32_t>::from_bits(-4097)).to_bits() == -4096);  // corner
    static_assert(ymd::math::arsinh<20>(ymd::math::fixed<20, int32_t>::from_bits(-4096)).to_bits() == -4095);  // corner
    static_assert(ymd::math::arsinh<20>(ymd::math::fixed<20, int32_t>::from_bits(-4095)).to_bits() == -4093);  // corner
    static_assert(ymd::math::arsinh<20>(ymd::math::fixed<20, int32_t>::from_bits(-2049)).to_bits() == -2048);  // corner
    static_assert(ymd::math::arsinh<20>(ymd::math::fixed<20, int32_t>::from_bits(-2048)).to_bits() == -2047);  // corner
    static_assert(ymd::math::arsinh<20>(ymd::math::fixed<20, int32_t>::from_bits(-2047)).to_bits() == -2047);  // corner
    static_assert(ymd::math::arsinh<20>(ymd::math::fixed<20, int32_t>::from_bits(-1025)).to_bits() == -1025);  // corner
    static_assert(ymd::math::arsinh<20>(ymd::math::fixed<20, int32_t>::from_bits(-1024)).to_bits() == -1024);  // corner
    static_assert(ymd::math::arsinh<20>(ymd::math::fixed<20, int32_t>::from_bits(-1023)).to_bits() == -1022);  // corner
    static_assert(ymd::math::arsinh<20>(ymd::math::fixed<20, int32_t>::from_bits(-513)).to_bits() == -512);  // corner
    static_assert(ymd::math::arsinh<20>(ymd::math::fixed<20, int32_t>::from_bits(-512)).to_bits() == -511);  // corner
    static_assert(ymd::math::arsinh<20>(ymd::math::fixed<20, int32_t>::from_bits(-511)).to_bits() == -510);  // corner
    static_assert(ymd::math::arsinh<20>(ymd::math::fixed<20, int32_t>::from_bits(-257)).to_bits() == -256);  // corner
    static_assert(ymd::math::arsinh<20>(ymd::math::fixed<20, int32_t>::from_bits(-256)).to_bits() == -255);  // corner
    static_assert(ymd::math::arsinh<20>(ymd::math::fixed<20, int32_t>::from_bits(-255)).to_bits() == -254);  // corner
    static_assert(ymd::math::arsinh<20>(ymd::math::fixed<20, int32_t>::from_bits(-129)).to_bits() == -128);  // corner
    static_assert(ymd::math::arsinh<20>(ymd::math::fixed<20, int32_t>::from_bits(-128)).to_bits() == -127);  // corner
    static_assert(ymd::math::arsinh<20>(ymd::math::fixed<20, int32_t>::from_bits(-127)).to_bits() == -126);  // corner
    static_assert(ymd::math::arsinh<20>(ymd::math::fixed<20, int32_t>::from_bits(-65)).to_bits() == -64);  // corner
    static_assert(ymd::math::arsinh<20>(ymd::math::fixed<20, int32_t>::from_bits(-64)).to_bits() == -63);  // corner
    static_assert(ymd::math::arsinh<20>(ymd::math::fixed<20, int32_t>::from_bits(-63)).to_bits() == -62);  // corner
    static_assert(ymd::math::arsinh<20>(ymd::math::fixed<20, int32_t>::from_bits(-33)).to_bits() == -32);  // corner
    static_assert(ymd::math::arsinh<20>(ymd::math::fixed<20, int32_t>::from_bits(-32)).to_bits() == -31);  // corner
    static_assert(ymd::math::arsinh<20>(ymd::math::fixed<20, int32_t>::from_bits(-31)).to_bits() == -30);  // corner
    static_assert(ymd::math::arsinh<20>(ymd::math::fixed<20, int32_t>::from_bits(-17)).to_bits() == -16);  // corner
    static_assert(ymd::math::arsinh<20>(ymd::math::fixed<20, int32_t>::from_bits(-16)).to_bits() == -15);  // corner
    static_assert(ymd::math::arsinh<20>(ymd::math::fixed<20, int32_t>::from_bits(-15)).to_bits() == -14);  // corner
    static_assert(ymd::math::arsinh<20>(ymd::math::fixed<20, int32_t>::from_bits(-9)).to_bits() == -8);  // corner
    static_assert(ymd::math::arsinh<20>(ymd::math::fixed<20, int32_t>::from_bits(-8)).to_bits() == -7);  // corner
    static_assert(ymd::math::arsinh<20>(ymd::math::fixed<20, int32_t>::from_bits(-7)).to_bits() == -6);  // corner
    static_assert(ymd::math::arsinh<20>(ymd::math::fixed<20, int32_t>::from_bits(-5)).to_bits() == -4);  // corner
    static_assert(ymd::math::arsinh<20>(ymd::math::fixed<20, int32_t>::from_bits(-4)).to_bits() == -3);  // corner
    static_assert(ymd::math::arsinh<20>(ymd::math::fixed<20, int32_t>::from_bits(-3)).to_bits() == -2);  // corner
    static_assert(ymd::math::arsinh<20>(ymd::math::fixed<20, int32_t>::from_bits(-2)).to_bits() == -1);  // corner
    static_assert(ymd::math::arsinh<20>(ymd::math::fixed<20, int32_t>::from_bits(-1)).to_bits() == 0);  // corner
    static_assert(ymd::math::arsinh<20>(ymd::math::fixed<20, int32_t>::from_bits(0)).to_bits() == 0);  // corner
    static_assert(ymd::math::arsinh<20>(ymd::math::fixed<20, int32_t>::from_bits(1)).to_bits() == 0);  // corner
    static_assert(ymd::math::arsinh<20>(ymd::math::fixed<20, int32_t>::from_bits(2)).to_bits() == 1);  // corner
    static_assert(ymd::math::arsinh<20>(ymd::math::fixed<20, int32_t>::from_bits(3)).to_bits() == 2);  // corner
    static_assert(ymd::math::arsinh<20>(ymd::math::fixed<20, int32_t>::from_bits(4)).to_bits() == 3);  // corner
    static_assert(ymd::math::arsinh<20>(ymd::math::fixed<20, int32_t>::from_bits(5)).to_bits() == 4);  // corner
    static_assert(ymd::math::arsinh<20>(ymd::math::fixed<20, int32_t>::from_bits(7)).to_bits() == 6);  // corner
    static_assert(ymd::math::arsinh<20>(ymd::math::fixed<20, int32_t>::from_bits(8)).to_bits() == 7);  // corner
    static_assert(ymd::math::arsinh<20>(ymd::math::fixed<20, int32_t>::from_bits(9)).to_bits() == 8);  // corner
    static_assert(ymd::math::arsinh<20>(ymd::math::fixed<20, int32_t>::from_bits(15)).to_bits() == 14);  // corner
    static_assert(ymd::math::arsinh<20>(ymd::math::fixed<20, int32_t>::from_bits(16)).to_bits() == 15);  // corner
    static_assert(ymd::math::arsinh<20>(ymd::math::fixed<20, int32_t>::from_bits(17)).to_bits() == 16);  // corner
    static_assert(ymd::math::arsinh<20>(ymd::math::fixed<20, int32_t>::from_bits(31)).to_bits() == 30);  // corner
    static_assert(ymd::math::arsinh<20>(ymd::math::fixed<20, int32_t>::from_bits(32)).to_bits() == 31);  // corner
    static_assert(ymd::math::arsinh<20>(ymd::math::fixed<20, int32_t>::from_bits(33)).to_bits() == 32);  // corner
    static_assert(ymd::math::arsinh<20>(ymd::math::fixed<20, int32_t>::from_bits(63)).to_bits() == 62);  // corner
    static_assert(ymd::math::arsinh<20>(ymd::math::fixed<20, int32_t>::from_bits(64)).to_bits() == 63);  // corner
    static_assert(ymd::math::arsinh<20>(ymd::math::fixed<20, int32_t>::from_bits(65)).to_bits() == 64);  // corner
    static_assert(ymd::math::arsinh<20>(ymd::math::fixed<20, int32_t>::from_bits(127)).to_bits() == 126);  // corner
    static_assert(ymd::math::arsinh<20>(ymd::math::fixed<20, int32_t>::from_bits(128)).to_bits() == 127);  // corner
    static_assert(ymd::math::arsinh<20>(ymd::math::fixed<20, int32_t>::from_bits(129)).to_bits() == 128);  // corner
    static_assert(ymd::math::arsinh<20>(ymd::math::fixed<20, int32_t>::from_bits(255)).to_bits() == 254);  // corner
    static_assert(ymd::math::arsinh<20>(ymd::math::fixed<20, int32_t>::from_bits(256)).to_bits() == 255);  // corner
    static_assert(ymd::math::arsinh<20>(ymd::math::fixed<20, int32_t>::from_bits(257)).to_bits() == 256);  // corner
    static_assert(ymd::math::arsinh<20>(ymd::math::fixed<20, int32_t>::from_bits(511)).to_bits() == 510);  // corner
    static_assert(ymd::math::arsinh<20>(ymd::math::fixed<20, int32_t>::from_bits(512)).to_bits() == 511);  // corner
    static_assert(ymd::math::arsinh<20>(ymd::math::fixed<20, int32_t>::from_bits(513)).to_bits() == 512);  // corner
    static_assert(ymd::math::arsinh<20>(ymd::math::fixed<20, int32_t>::from_bits(1023)).to_bits() == 1022);  // corner
    static_assert(ymd::math::arsinh<20>(ymd::math::fixed<20, int32_t>::from_bits(1024)).to_bits() == 1024);  // corner
    static_assert(ymd::math::arsinh<20>(ymd::math::fixed<20, int32_t>::from_bits(1025)).to_bits() == 1025);  // corner
    static_assert(ymd::math::arsinh<20>(ymd::math::fixed<20, int32_t>::from_bits(2047)).to_bits() == 2047);  // corner
    static_assert(ymd::math::arsinh<20>(ymd::math::fixed<20, int32_t>::from_bits(2048)).to_bits() == 2047);  // corner
    static_assert(ymd::math::arsinh<20>(ymd::math::fixed<20, int32_t>::from_bits(2049)).to_bits() == 2048);  // corner
    static_assert(ymd::math::arsinh<20>(ymd::math::fixed<20, int32_t>::from_bits(4095)).to_bits() == 4093);  // corner
    static_assert(ymd::math::arsinh<20>(ymd::math::fixed<20, int32_t>::from_bits(4096)).to_bits() == 4095);  // corner
    static_assert(ymd::math::arsinh<20>(ymd::math::fixed<20, int32_t>::from_bits(4097)).to_bits() == 4096);  // corner
    static_assert(ymd::math::arsinh<20>(ymd::math::fixed<20, int32_t>::from_bits(8191)).to_bits() == 8189);  // corner
    static_assert(ymd::math::arsinh<20>(ymd::math::fixed<20, int32_t>::from_bits(8192)).to_bits() == 8191);  // corner
    static_assert(ymd::math::arsinh<20>(ymd::math::fixed<20, int32_t>::from_bits(8193)).to_bits() == 8192);  // corner
    static_assert(ymd::math::arsinh<20>(ymd::math::fixed<20, int32_t>::from_bits(16383)).to_bits() == 16381);  // corner
    static_assert(ymd::math::arsinh<20>(ymd::math::fixed<20, int32_t>::from_bits(16384)).to_bits() == 16383);  // corner
    static_assert(ymd::math::arsinh<20>(ymd::math::fixed<20, int32_t>::from_bits(16385)).to_bits() == 16384);  // corner
    static_assert(ymd::math::arsinh<20>(ymd::math::fixed<20, int32_t>::from_bits(32767)).to_bits() == 32760);  // corner
    static_assert(ymd::math::arsinh<20>(ymd::math::fixed<20, int32_t>::from_bits(32768)).to_bits() == 32762);  // corner
    static_assert(ymd::math::arsinh<20>(ymd::math::fixed<20, int32_t>::from_bits(32769)).to_bits() == 32763);  // corner
    static_assert(ymd::math::arsinh<20>(ymd::math::fixed<20, int32_t>::from_bits(65534)).to_bits() == 65491);  // corner
    static_assert(ymd::math::arsinh<20>(ymd::math::fixed<20, int32_t>::from_bits(65535)).to_bits() == 65492);  // corner
    static_assert(ymd::math::arsinh<20>(ymd::math::fixed<20, int32_t>::from_bits(65536)).to_bits() == 65493);  // corner

// ============ 派生<24> ============
    static_assert(ymd::math::sinh<24>(ymd::math::fixed<24, int32_t>::from_bits(-81403559)).to_bits() == -1073676238);  // corner
    static_assert(ymd::math::sinh<24>(ymd::math::fixed<24, int32_t>::from_bits(-81403558)).to_bits() == -1073676174);  // corner
    static_assert(ymd::math::sinh<24>(ymd::math::fixed<24, int32_t>::from_bits(-81403557)).to_bits() == -1073676110);  // corner
    static_assert(ymd::math::sinh<24>(ymd::math::fixed<24, int32_t>::from_bits(-11626611)).to_bits() == -12579826);  // corner
    static_assert(ymd::math::sinh<24>(ymd::math::fixed<24, int32_t>::from_bits(-11626610)).to_bits() == -12579824);  // corner
    static_assert(ymd::math::sinh<24>(ymd::math::fixed<24, int32_t>::from_bits(-8388609)).to_bits() == -8742530);  // corner
    static_assert(ymd::math::sinh<24>(ymd::math::fixed<24, int32_t>::from_bits(-8388608)).to_bits() == -8742529);  // corner
    static_assert(ymd::math::sinh<24>(ymd::math::fixed<24, int32_t>::from_bits(-8388607)).to_bits() == -8742527);  // corner
    static_assert(ymd::math::sinh<24>(ymd::math::fixed<24, int32_t>::from_bits(-4194305)).to_bits() == -4238133);  // corner
    static_assert(ymd::math::sinh<24>(ymd::math::fixed<24, int32_t>::from_bits(-4194304)).to_bits() == -4238132);  // corner
    static_assert(ymd::math::sinh<24>(ymd::math::fixed<24, int32_t>::from_bits(-4194303)).to_bits() == -4238130);  // corner
    static_assert(ymd::math::sinh<24>(ymd::math::fixed<24, int32_t>::from_bits(-2097153)).to_bits() == -2102619);  // corner
    static_assert(ymd::math::sinh<24>(ymd::math::fixed<24, int32_t>::from_bits(-2097152)).to_bits() == -2102618);  // corner
    static_assert(ymd::math::sinh<24>(ymd::math::fixed<24, int32_t>::from_bits(-2097151)).to_bits() == -2102617);  // corner
    static_assert(ymd::math::sinh<24>(ymd::math::fixed<24, int32_t>::from_bits(-1048577)).to_bits() == -1049260);  // corner
    static_assert(ymd::math::sinh<24>(ymd::math::fixed<24, int32_t>::from_bits(-1048576)).to_bits() == -1049259);  // corner
    static_assert(ymd::math::sinh<24>(ymd::math::fixed<24, int32_t>::from_bits(-1048575)).to_bits() == -1049258);  // corner
    static_assert(ymd::math::sinh<24>(ymd::math::fixed<24, int32_t>::from_bits(-524289)).to_bits() == -524375);  // corner
    static_assert(ymd::math::sinh<24>(ymd::math::fixed<24, int32_t>::from_bits(-524288)).to_bits() == -524374);  // corner
    static_assert(ymd::math::sinh<24>(ymd::math::fixed<24, int32_t>::from_bits(-524287)).to_bits() == -524373);  // corner
    static_assert(ymd::math::sinh<24>(ymd::math::fixed<24, int32_t>::from_bits(-262145)).to_bits() == -262156);  // corner
    static_assert(ymd::math::sinh<24>(ymd::math::fixed<24, int32_t>::from_bits(-262144)).to_bits() == -262155);  // corner
    static_assert(ymd::math::sinh<24>(ymd::math::fixed<24, int32_t>::from_bits(-262143)).to_bits() == -262154);  // corner
    static_assert(ymd::math::sinh<24>(ymd::math::fixed<24, int32_t>::from_bits(-131073)).to_bits() == -131074);  // corner
    static_assert(ymd::math::sinh<24>(ymd::math::fixed<24, int32_t>::from_bits(-131072)).to_bits() == -131073);  // corner
    static_assert(ymd::math::sinh<24>(ymd::math::fixed<24, int32_t>::from_bits(-131071)).to_bits() == -131072);  // corner
    static_assert(ymd::math::sinh<24>(ymd::math::fixed<24, int32_t>::from_bits(-65537)).to_bits() == -65537);  // corner
    static_assert(ymd::math::sinh<24>(ymd::math::fixed<24, int32_t>::from_bits(-65536)).to_bits() == -65536);  // corner
    static_assert(ymd::math::sinh<24>(ymd::math::fixed<24, int32_t>::from_bits(-65535)).to_bits() == -65535);  // corner
    static_assert(ymd::math::sinh<24>(ymd::math::fixed<24, int32_t>::from_bits(-32769)).to_bits() == -32769);  // corner
    static_assert(ymd::math::sinh<24>(ymd::math::fixed<24, int32_t>::from_bits(-32768)).to_bits() == -32768);  // corner
    static_assert(ymd::math::sinh<24>(ymd::math::fixed<24, int32_t>::from_bits(-32767)).to_bits() == -32767);  // corner
    static_assert(ymd::math::sinh<24>(ymd::math::fixed<24, int32_t>::from_bits(-16385)).to_bits() == -16385);  // corner
    static_assert(ymd::math::sinh<24>(ymd::math::fixed<24, int32_t>::from_bits(-16384)).to_bits() == -16384);  // corner
    static_assert(ymd::math::sinh<24>(ymd::math::fixed<24, int32_t>::from_bits(-16383)).to_bits() == -16383);  // corner
    static_assert(ymd::math::sinh<24>(ymd::math::fixed<24, int32_t>::from_bits(-8193)).to_bits() == -8193);  // corner
    static_assert(ymd::math::sinh<24>(ymd::math::fixed<24, int32_t>::from_bits(-8192)).to_bits() == -8192);  // corner
    static_assert(ymd::math::sinh<24>(ymd::math::fixed<24, int32_t>::from_bits(-8191)).to_bits() == -8191);  // corner
    static_assert(ymd::math::sinh<24>(ymd::math::fixed<24, int32_t>::from_bits(-4097)).to_bits() == -4097);  // corner
    static_assert(ymd::math::sinh<24>(ymd::math::fixed<24, int32_t>::from_bits(-4096)).to_bits() == -4096);  // corner
    static_assert(ymd::math::sinh<24>(ymd::math::fixed<24, int32_t>::from_bits(-4095)).to_bits() == -4095);  // corner
    static_assert(ymd::math::sinh<24>(ymd::math::fixed<24, int32_t>::from_bits(-2049)).to_bits() == -2049);  // corner
    static_assert(ymd::math::sinh<24>(ymd::math::fixed<24, int32_t>::from_bits(-2048)).to_bits() == -2048);  // corner
    static_assert(ymd::math::sinh<24>(ymd::math::fixed<24, int32_t>::from_bits(-2047)).to_bits() == -2047);  // corner
    static_assert(ymd::math::sinh<24>(ymd::math::fixed<24, int32_t>::from_bits(-1025)).to_bits() == -1025);  // corner
    static_assert(ymd::math::sinh<24>(ymd::math::fixed<24, int32_t>::from_bits(-1024)).to_bits() == -1024);  // corner
    static_assert(ymd::math::sinh<24>(ymd::math::fixed<24, int32_t>::from_bits(-1023)).to_bits() == -1023);  // corner
    static_assert(ymd::math::sinh<24>(ymd::math::fixed<24, int32_t>::from_bits(-513)).to_bits() == -513);  // corner
    static_assert(ymd::math::sinh<24>(ymd::math::fixed<24, int32_t>::from_bits(-512)).to_bits() == -512);  // corner
    static_assert(ymd::math::sinh<24>(ymd::math::fixed<24, int32_t>::from_bits(-511)).to_bits() == -511);  // corner
    static_assert(ymd::math::sinh<24>(ymd::math::fixed<24, int32_t>::from_bits(-257)).to_bits() == -257);  // corner
    static_assert(ymd::math::sinh<24>(ymd::math::fixed<24, int32_t>::from_bits(-256)).to_bits() == -256);  // corner
    static_assert(ymd::math::sinh<24>(ymd::math::fixed<24, int32_t>::from_bits(-255)).to_bits() == -255);  // corner
    static_assert(ymd::math::sinh<24>(ymd::math::fixed<24, int32_t>::from_bits(-129)).to_bits() == -129);  // corner
    static_assert(ymd::math::sinh<24>(ymd::math::fixed<24, int32_t>::from_bits(-128)).to_bits() == -128);  // corner
    static_assert(ymd::math::sinh<24>(ymd::math::fixed<24, int32_t>::from_bits(-127)).to_bits() == -127);  // corner
    static_assert(ymd::math::sinh<24>(ymd::math::fixed<24, int32_t>::from_bits(-65)).to_bits() == -65);  // corner
    static_assert(ymd::math::sinh<24>(ymd::math::fixed<24, int32_t>::from_bits(-64)).to_bits() == -64);  // corner
    static_assert(ymd::math::sinh<24>(ymd::math::fixed<24, int32_t>::from_bits(-63)).to_bits() == -63);  // corner
    static_assert(ymd::math::sinh<24>(ymd::math::fixed<24, int32_t>::from_bits(-33)).to_bits() == -33);  // corner
    static_assert(ymd::math::sinh<24>(ymd::math::fixed<24, int32_t>::from_bits(-32)).to_bits() == -32);  // corner
    static_assert(ymd::math::sinh<24>(ymd::math::fixed<24, int32_t>::from_bits(-31)).to_bits() == -31);  // corner
    static_assert(ymd::math::sinh<24>(ymd::math::fixed<24, int32_t>::from_bits(-17)).to_bits() == -17);  // corner
    static_assert(ymd::math::sinh<24>(ymd::math::fixed<24, int32_t>::from_bits(-16)).to_bits() == -16);  // corner
    static_assert(ymd::math::sinh<24>(ymd::math::fixed<24, int32_t>::from_bits(-15)).to_bits() == -15);  // corner
    static_assert(ymd::math::sinh<24>(ymd::math::fixed<24, int32_t>::from_bits(-9)).to_bits() == -9);  // corner
    static_assert(ymd::math::sinh<24>(ymd::math::fixed<24, int32_t>::from_bits(-8)).to_bits() == -8);  // corner
    static_assert(ymd::math::sinh<24>(ymd::math::fixed<24, int32_t>::from_bits(-7)).to_bits() == -7);  // corner
    static_assert(ymd::math::sinh<24>(ymd::math::fixed<24, int32_t>::from_bits(-5)).to_bits() == -5);  // corner
    static_assert(ymd::math::sinh<24>(ymd::math::fixed<24, int32_t>::from_bits(-4)).to_bits() == -4);  // corner
    static_assert(ymd::math::sinh<24>(ymd::math::fixed<24, int32_t>::from_bits(-3)).to_bits() == -3);  // corner
    static_assert(ymd::math::sinh<24>(ymd::math::fixed<24, int32_t>::from_bits(-2)).to_bits() == -2);  // corner
    static_assert(ymd::math::sinh<24>(ymd::math::fixed<24, int32_t>::from_bits(-1)).to_bits() == -1);  // corner
    static_assert(ymd::math::sinh<24>(ymd::math::fixed<24, int32_t>::from_bits(0)).to_bits() == 0);  // corner
    static_assert(ymd::math::sinh<24>(ymd::math::fixed<24, int32_t>::from_bits(1)).to_bits() == 1);  // corner
    static_assert(ymd::math::sinh<24>(ymd::math::fixed<24, int32_t>::from_bits(2)).to_bits() == 2);  // corner
    static_assert(ymd::math::sinh<24>(ymd::math::fixed<24, int32_t>::from_bits(3)).to_bits() == 3);  // corner
    static_assert(ymd::math::sinh<24>(ymd::math::fixed<24, int32_t>::from_bits(4)).to_bits() == 4);  // corner
    static_assert(ymd::math::sinh<24>(ymd::math::fixed<24, int32_t>::from_bits(5)).to_bits() == 5);  // corner
    static_assert(ymd::math::sinh<24>(ymd::math::fixed<24, int32_t>::from_bits(7)).to_bits() == 7);  // corner
    static_assert(ymd::math::sinh<24>(ymd::math::fixed<24, int32_t>::from_bits(8)).to_bits() == 8);  // corner
    static_assert(ymd::math::sinh<24>(ymd::math::fixed<24, int32_t>::from_bits(9)).to_bits() == 9);  // corner
    static_assert(ymd::math::sinh<24>(ymd::math::fixed<24, int32_t>::from_bits(15)).to_bits() == 15);  // corner
    static_assert(ymd::math::sinh<24>(ymd::math::fixed<24, int32_t>::from_bits(16)).to_bits() == 16);  // corner
    static_assert(ymd::math::sinh<24>(ymd::math::fixed<24, int32_t>::from_bits(17)).to_bits() == 17);  // corner
    static_assert(ymd::math::sinh<24>(ymd::math::fixed<24, int32_t>::from_bits(31)).to_bits() == 31);  // corner
    static_assert(ymd::math::sinh<24>(ymd::math::fixed<24, int32_t>::from_bits(32)).to_bits() == 32);  // corner
    static_assert(ymd::math::sinh<24>(ymd::math::fixed<24, int32_t>::from_bits(33)).to_bits() == 33);  // corner
    static_assert(ymd::math::sinh<24>(ymd::math::fixed<24, int32_t>::from_bits(63)).to_bits() == 63);  // corner
    static_assert(ymd::math::sinh<24>(ymd::math::fixed<24, int32_t>::from_bits(64)).to_bits() == 64);  // corner
    static_assert(ymd::math::sinh<24>(ymd::math::fixed<24, int32_t>::from_bits(65)).to_bits() == 65);  // corner
    static_assert(ymd::math::sinh<24>(ymd::math::fixed<24, int32_t>::from_bits(127)).to_bits() == 127);  // corner
    static_assert(ymd::math::sinh<24>(ymd::math::fixed<24, int32_t>::from_bits(128)).to_bits() == 128);  // corner
    static_assert(ymd::math::sinh<24>(ymd::math::fixed<24, int32_t>::from_bits(129)).to_bits() == 129);  // corner
    static_assert(ymd::math::sinh<24>(ymd::math::fixed<24, int32_t>::from_bits(255)).to_bits() == 255);  // corner
    static_assert(ymd::math::sinh<24>(ymd::math::fixed<24, int32_t>::from_bits(256)).to_bits() == 256);  // corner
    static_assert(ymd::math::sinh<24>(ymd::math::fixed<24, int32_t>::from_bits(257)).to_bits() == 257);  // corner
    static_assert(ymd::math::sinh<24>(ymd::math::fixed<24, int32_t>::from_bits(511)).to_bits() == 511);  // corner
    static_assert(ymd::math::sinh<24>(ymd::math::fixed<24, int32_t>::from_bits(512)).to_bits() == 512);  // corner
    static_assert(ymd::math::sinh<24>(ymd::math::fixed<24, int32_t>::from_bits(513)).to_bits() == 513);  // corner
    static_assert(ymd::math::sinh<24>(ymd::math::fixed<24, int32_t>::from_bits(1023)).to_bits() == 1023);  // corner
    static_assert(ymd::math::sinh<24>(ymd::math::fixed<24, int32_t>::from_bits(1024)).to_bits() == 1024);  // corner
    static_assert(ymd::math::sinh<24>(ymd::math::fixed<24, int32_t>::from_bits(1025)).to_bits() == 1025);  // corner
    static_assert(ymd::math::sinh<24>(ymd::math::fixed<24, int32_t>::from_bits(2047)).to_bits() == 2047);  // corner
    static_assert(ymd::math::sinh<24>(ymd::math::fixed<24, int32_t>::from_bits(2048)).to_bits() == 2048);  // corner
    static_assert(ymd::math::sinh<24>(ymd::math::fixed<24, int32_t>::from_bits(2049)).to_bits() == 2049);  // corner
    static_assert(ymd::math::sinh<24>(ymd::math::fixed<24, int32_t>::from_bits(4095)).to_bits() == 4095);  // corner
    static_assert(ymd::math::sinh<24>(ymd::math::fixed<24, int32_t>::from_bits(4096)).to_bits() == 4096);  // corner
    static_assert(ymd::math::sinh<24>(ymd::math::fixed<24, int32_t>::from_bits(4097)).to_bits() == 4097);  // corner
    static_assert(ymd::math::sinh<24>(ymd::math::fixed<24, int32_t>::from_bits(8191)).to_bits() == 8191);  // corner
    static_assert(ymd::math::sinh<24>(ymd::math::fixed<24, int32_t>::from_bits(8192)).to_bits() == 8192);  // corner
    static_assert(ymd::math::sinh<24>(ymd::math::fixed<24, int32_t>::from_bits(8193)).to_bits() == 8193);  // corner
    static_assert(ymd::math::sinh<24>(ymd::math::fixed<24, int32_t>::from_bits(16383)).to_bits() == 16383);  // corner
    static_assert(ymd::math::sinh<24>(ymd::math::fixed<24, int32_t>::from_bits(16384)).to_bits() == 16384);  // corner
    static_assert(ymd::math::sinh<24>(ymd::math::fixed<24, int32_t>::from_bits(16385)).to_bits() == 16385);  // corner
    static_assert(ymd::math::sinh<24>(ymd::math::fixed<24, int32_t>::from_bits(32767)).to_bits() == 32767);  // corner
    static_assert(ymd::math::sinh<24>(ymd::math::fixed<24, int32_t>::from_bits(32768)).to_bits() == 32768);  // corner
    static_assert(ymd::math::sinh<24>(ymd::math::fixed<24, int32_t>::from_bits(32769)).to_bits() == 32769);  // corner
    static_assert(ymd::math::sinh<24>(ymd::math::fixed<24, int32_t>::from_bits(65535)).to_bits() == 65535);  // corner
    static_assert(ymd::math::sinh<24>(ymd::math::fixed<24, int32_t>::from_bits(65536)).to_bits() == 65536);  // corner
    static_assert(ymd::math::sinh<24>(ymd::math::fixed<24, int32_t>::from_bits(65537)).to_bits() == 65537);  // corner
    static_assert(ymd::math::sinh<24>(ymd::math::fixed<24, int32_t>::from_bits(131071)).to_bits() == 131072);  // corner
    static_assert(ymd::math::sinh<24>(ymd::math::fixed<24, int32_t>::from_bits(131072)).to_bits() == 131073);  // corner
    static_assert(ymd::math::sinh<24>(ymd::math::fixed<24, int32_t>::from_bits(131073)).to_bits() == 131074);  // corner
    static_assert(ymd::math::sinh<24>(ymd::math::fixed<24, int32_t>::from_bits(262143)).to_bits() == 262154);  // corner
    static_assert(ymd::math::sinh<24>(ymd::math::fixed<24, int32_t>::from_bits(262144)).to_bits() == 262155);  // corner
    static_assert(ymd::math::sinh<24>(ymd::math::fixed<24, int32_t>::from_bits(262145)).to_bits() == 262156);  // corner
    static_assert(ymd::math::sinh<24>(ymd::math::fixed<24, int32_t>::from_bits(524287)).to_bits() == 524373);  // corner
    static_assert(ymd::math::sinh<24>(ymd::math::fixed<24, int32_t>::from_bits(524288)).to_bits() == 524374);  // corner
    static_assert(ymd::math::sinh<24>(ymd::math::fixed<24, int32_t>::from_bits(524289)).to_bits() == 524375);  // corner
    static_assert(ymd::math::sinh<24>(ymd::math::fixed<24, int32_t>::from_bits(1048575)).to_bits() == 1049258);  // corner
    static_assert(ymd::math::sinh<24>(ymd::math::fixed<24, int32_t>::from_bits(1048576)).to_bits() == 1049259);  // corner
    static_assert(ymd::math::sinh<24>(ymd::math::fixed<24, int32_t>::from_bits(1048577)).to_bits() == 1049260);  // corner
    static_assert(ymd::math::sinh<24>(ymd::math::fixed<24, int32_t>::from_bits(2097151)).to_bits() == 2102617);  // corner
    static_assert(ymd::math::sinh<24>(ymd::math::fixed<24, int32_t>::from_bits(2097152)).to_bits() == 2102618);  // corner
    static_assert(ymd::math::sinh<24>(ymd::math::fixed<24, int32_t>::from_bits(2097153)).to_bits() == 2102619);  // corner
    static_assert(ymd::math::sinh<24>(ymd::math::fixed<24, int32_t>::from_bits(4194303)).to_bits() == 4238130);  // corner
    static_assert(ymd::math::sinh<24>(ymd::math::fixed<24, int32_t>::from_bits(4194304)).to_bits() == 4238132);  // corner
    static_assert(ymd::math::sinh<24>(ymd::math::fixed<24, int32_t>::from_bits(4194305)).to_bits() == 4238133);  // corner
    static_assert(ymd::math::sinh<24>(ymd::math::fixed<24, int32_t>::from_bits(8388607)).to_bits() == 8742527);  // corner
    static_assert(ymd::math::sinh<24>(ymd::math::fixed<24, int32_t>::from_bits(8388608)).to_bits() == 8742529);  // corner
    static_assert(ymd::math::sinh<24>(ymd::math::fixed<24, int32_t>::from_bits(8388609)).to_bits() == 8742530);  // corner
    static_assert(ymd::math::sinh<24>(ymd::math::fixed<24, int32_t>::from_bits(11626610)).to_bits() == 12579824);  // corner
    static_assert(ymd::math::sinh<24>(ymd::math::fixed<24, int32_t>::from_bits(11626611)).to_bits() == 12579826);  // corner
    static_assert(ymd::math::sinh<24>(ymd::math::fixed<24, int32_t>::from_bits(81403557)).to_bits() == 1073676110);  // corner
    static_assert(ymd::math::sinh<24>(ymd::math::fixed<24, int32_t>::from_bits(81403558)).to_bits() == 1073676174);  // corner
    static_assert(ymd::math::sinh<24>(ymd::math::fixed<24, int32_t>::from_bits(81403559)).to_bits() == 1073676238);  // corner
    static_assert(ymd::math::cosh<24>(ymd::math::fixed<24, int32_t>::from_bits(-81403559)).to_bits() == 1073807310u);  // corner
    static_assert(ymd::math::cosh<24>(ymd::math::fixed<24, int32_t>::from_bits(-81403558)).to_bits() == 1073807246u);  // corner
    static_assert(ymd::math::cosh<24>(ymd::math::fixed<24, int32_t>::from_bits(-81403557)).to_bits() == 1073807182u);  // corner
    static_assert(ymd::math::cosh<24>(ymd::math::fixed<24, int32_t>::from_bits(-11626611)).to_bits() == 20969668u);  // corner
    static_assert(ymd::math::cosh<24>(ymd::math::fixed<24, int32_t>::from_bits(-11626610)).to_bits() == 20969668u);  // corner
    static_assert(ymd::math::cosh<24>(ymd::math::fixed<24, int32_t>::from_bits(-8388609)).to_bits() == 18918426u);  // corner
    static_assert(ymd::math::cosh<24>(ymd::math::fixed<24, int32_t>::from_bits(-8388608)).to_bits() == 18918425u);  // corner
    static_assert(ymd::math::cosh<24>(ymd::math::fixed<24, int32_t>::from_bits(-8388607)).to_bits() == 18918424u);  // corner
    static_assert(ymd::math::cosh<24>(ymd::math::fixed<24, int32_t>::from_bits(-4194305)).to_bits() == 17304241u);  // corner
    static_assert(ymd::math::cosh<24>(ymd::math::fixed<24, int32_t>::from_bits(-4194304)).to_bits() == 17304240u);  // corner
    static_assert(ymd::math::cosh<24>(ymd::math::fixed<24, int32_t>::from_bits(-4194303)).to_bits() == 17304240u);  // corner
    static_assert(ymd::math::cosh<24>(ymd::math::fixed<24, int32_t>::from_bits(-2097153)).to_bits() == 16908459u);  // corner
    static_assert(ymd::math::cosh<24>(ymd::math::fixed<24, int32_t>::from_bits(-2097152)).to_bits() == 16908458u);  // corner
    static_assert(ymd::math::cosh<24>(ymd::math::fixed<24, int32_t>::from_bits(-2097151)).to_bits() == 16908459u);  // corner
    static_assert(ymd::math::cosh<24>(ymd::math::fixed<24, int32_t>::from_bits(-1048577)).to_bits() == 16809995u);  // corner
    static_assert(ymd::math::cosh<24>(ymd::math::fixed<24, int32_t>::from_bits(-1048576)).to_bits() == 16809995u);  // corner
    static_assert(ymd::math::cosh<24>(ymd::math::fixed<24, int32_t>::from_bits(-1048575)).to_bits() == 16809994u);  // corner
    static_assert(ymd::math::cosh<24>(ymd::math::fixed<24, int32_t>::from_bits(-524289)).to_bits() == 16785409u);  // corner
    static_assert(ymd::math::cosh<24>(ymd::math::fixed<24, int32_t>::from_bits(-524288)).to_bits() == 16785408u);  // corner
    static_assert(ymd::math::cosh<24>(ymd::math::fixed<24, int32_t>::from_bits(-524287)).to_bits() == 16785409u);  // corner
    static_assert(ymd::math::cosh<24>(ymd::math::fixed<24, int32_t>::from_bits(-262145)).to_bits() == 16779264u);  // corner
    static_assert(ymd::math::cosh<24>(ymd::math::fixed<24, int32_t>::from_bits(-262144)).to_bits() == 16779264u);  // corner
    static_assert(ymd::math::cosh<24>(ymd::math::fixed<24, int32_t>::from_bits(-262143)).to_bits() == 16779264u);  // corner
    static_assert(ymd::math::cosh<24>(ymd::math::fixed<24, int32_t>::from_bits(-131073)).to_bits() == 16777728u);  // corner
    static_assert(ymd::math::cosh<24>(ymd::math::fixed<24, int32_t>::from_bits(-131072)).to_bits() == 16777728u);  // corner
    static_assert(ymd::math::cosh<24>(ymd::math::fixed<24, int32_t>::from_bits(-131071)).to_bits() == 16777728u);  // corner
    static_assert(ymd::math::cosh<24>(ymd::math::fixed<24, int32_t>::from_bits(-65537)).to_bits() == 16777344u);  // corner
    static_assert(ymd::math::cosh<24>(ymd::math::fixed<24, int32_t>::from_bits(-65536)).to_bits() == 16777344u);  // corner
    static_assert(ymd::math::cosh<24>(ymd::math::fixed<24, int32_t>::from_bits(-65535)).to_bits() == 16777344u);  // corner
    static_assert(ymd::math::cosh<24>(ymd::math::fixed<24, int32_t>::from_bits(-32769)).to_bits() == 16777248u);  // corner
    static_assert(ymd::math::cosh<24>(ymd::math::fixed<24, int32_t>::from_bits(-32768)).to_bits() == 16777248u);  // corner
    static_assert(ymd::math::cosh<24>(ymd::math::fixed<24, int32_t>::from_bits(-32767)).to_bits() == 16777248u);  // corner
    static_assert(ymd::math::cosh<24>(ymd::math::fixed<24, int32_t>::from_bits(-16385)).to_bits() == 16777224u);  // corner
    static_assert(ymd::math::cosh<24>(ymd::math::fixed<24, int32_t>::from_bits(-16384)).to_bits() == 16777224u);  // corner
    static_assert(ymd::math::cosh<24>(ymd::math::fixed<24, int32_t>::from_bits(-16383)).to_bits() == 16777224u);  // corner
    static_assert(ymd::math::cosh<24>(ymd::math::fixed<24, int32_t>::from_bits(-8193)).to_bits() == 16777218u);  // corner
    static_assert(ymd::math::cosh<24>(ymd::math::fixed<24, int32_t>::from_bits(-8192)).to_bits() == 16777218u);  // corner
    static_assert(ymd::math::cosh<24>(ymd::math::fixed<24, int32_t>::from_bits(-8191)).to_bits() == 16777218u);  // corner
    static_assert(ymd::math::cosh<24>(ymd::math::fixed<24, int32_t>::from_bits(-4097)).to_bits() == 16777217u);  // corner
    static_assert(ymd::math::cosh<24>(ymd::math::fixed<24, int32_t>::from_bits(-4096)).to_bits() == 16777217u);  // corner
    static_assert(ymd::math::cosh<24>(ymd::math::fixed<24, int32_t>::from_bits(-4095)).to_bits() == 16777217u);  // corner
    static_assert(ymd::math::cosh<24>(ymd::math::fixed<24, int32_t>::from_bits(-2049)).to_bits() == 16777216u);  // corner
    static_assert(ymd::math::cosh<24>(ymd::math::fixed<24, int32_t>::from_bits(-2048)).to_bits() == 16777216u);  // corner
    static_assert(ymd::math::cosh<24>(ymd::math::fixed<24, int32_t>::from_bits(-2047)).to_bits() == 16777216u);  // corner
    static_assert(ymd::math::cosh<24>(ymd::math::fixed<24, int32_t>::from_bits(-1025)).to_bits() == 16777216u);  // corner
    static_assert(ymd::math::cosh<24>(ymd::math::fixed<24, int32_t>::from_bits(-1024)).to_bits() == 16777216u);  // corner
    static_assert(ymd::math::cosh<24>(ymd::math::fixed<24, int32_t>::from_bits(-1023)).to_bits() == 16777216u);  // corner
    static_assert(ymd::math::cosh<24>(ymd::math::fixed<24, int32_t>::from_bits(-513)).to_bits() == 16777216u);  // corner
    static_assert(ymd::math::cosh<24>(ymd::math::fixed<24, int32_t>::from_bits(-512)).to_bits() == 16777216u);  // corner
    static_assert(ymd::math::cosh<24>(ymd::math::fixed<24, int32_t>::from_bits(-511)).to_bits() == 16777216u);  // corner
    static_assert(ymd::math::cosh<24>(ymd::math::fixed<24, int32_t>::from_bits(-257)).to_bits() == 16777216u);  // corner
    static_assert(ymd::math::cosh<24>(ymd::math::fixed<24, int32_t>::from_bits(-256)).to_bits() == 16777216u);  // corner
    static_assert(ymd::math::cosh<24>(ymd::math::fixed<24, int32_t>::from_bits(-255)).to_bits() == 16777216u);  // corner
    static_assert(ymd::math::cosh<24>(ymd::math::fixed<24, int32_t>::from_bits(-129)).to_bits() == 16777216u);  // corner
    static_assert(ymd::math::cosh<24>(ymd::math::fixed<24, int32_t>::from_bits(-128)).to_bits() == 16777216u);  // corner
    static_assert(ymd::math::cosh<24>(ymd::math::fixed<24, int32_t>::from_bits(-127)).to_bits() == 16777216u);  // corner
    static_assert(ymd::math::cosh<24>(ymd::math::fixed<24, int32_t>::from_bits(-65)).to_bits() == 16777216u);  // corner
    static_assert(ymd::math::cosh<24>(ymd::math::fixed<24, int32_t>::from_bits(-64)).to_bits() == 16777216u);  // corner
    static_assert(ymd::math::cosh<24>(ymd::math::fixed<24, int32_t>::from_bits(-63)).to_bits() == 16777216u);  // corner
    static_assert(ymd::math::cosh<24>(ymd::math::fixed<24, int32_t>::from_bits(-33)).to_bits() == 16777216u);  // corner
    static_assert(ymd::math::cosh<24>(ymd::math::fixed<24, int32_t>::from_bits(-32)).to_bits() == 16777216u);  // corner
    static_assert(ymd::math::cosh<24>(ymd::math::fixed<24, int32_t>::from_bits(-31)).to_bits() == 16777216u);  // corner
    static_assert(ymd::math::cosh<24>(ymd::math::fixed<24, int32_t>::from_bits(-17)).to_bits() == 16777216u);  // corner
    static_assert(ymd::math::cosh<24>(ymd::math::fixed<24, int32_t>::from_bits(-16)).to_bits() == 16777216u);  // corner
    static_assert(ymd::math::cosh<24>(ymd::math::fixed<24, int32_t>::from_bits(-15)).to_bits() == 16777216u);  // corner
    static_assert(ymd::math::cosh<24>(ymd::math::fixed<24, int32_t>::from_bits(-9)).to_bits() == 16777216u);  // corner
    static_assert(ymd::math::cosh<24>(ymd::math::fixed<24, int32_t>::from_bits(-8)).to_bits() == 16777216u);  // corner
    static_assert(ymd::math::cosh<24>(ymd::math::fixed<24, int32_t>::from_bits(-7)).to_bits() == 16777216u);  // corner
    static_assert(ymd::math::cosh<24>(ymd::math::fixed<24, int32_t>::from_bits(-5)).to_bits() == 16777216u);  // corner
    static_assert(ymd::math::cosh<24>(ymd::math::fixed<24, int32_t>::from_bits(-4)).to_bits() == 16777216u);  // corner
    static_assert(ymd::math::cosh<24>(ymd::math::fixed<24, int32_t>::from_bits(-3)).to_bits() == 16777216u);  // corner
    static_assert(ymd::math::cosh<24>(ymd::math::fixed<24, int32_t>::from_bits(-2)).to_bits() == 16777216u);  // corner
    static_assert(ymd::math::cosh<24>(ymd::math::fixed<24, int32_t>::from_bits(-1)).to_bits() == 16777216u);  // corner
    static_assert(ymd::math::cosh<24>(ymd::math::fixed<24, int32_t>::from_bits(0)).to_bits() == 16777216u);  // corner
    static_assert(ymd::math::cosh<24>(ymd::math::fixed<24, int32_t>::from_bits(1)).to_bits() == 16777216u);  // corner
    static_assert(ymd::math::cosh<24>(ymd::math::fixed<24, int32_t>::from_bits(2)).to_bits() == 16777216u);  // corner
    static_assert(ymd::math::cosh<24>(ymd::math::fixed<24, int32_t>::from_bits(3)).to_bits() == 16777216u);  // corner
    static_assert(ymd::math::cosh<24>(ymd::math::fixed<24, int32_t>::from_bits(4)).to_bits() == 16777216u);  // corner
    static_assert(ymd::math::cosh<24>(ymd::math::fixed<24, int32_t>::from_bits(5)).to_bits() == 16777216u);  // corner
    static_assert(ymd::math::cosh<24>(ymd::math::fixed<24, int32_t>::from_bits(7)).to_bits() == 16777216u);  // corner
    static_assert(ymd::math::cosh<24>(ymd::math::fixed<24, int32_t>::from_bits(8)).to_bits() == 16777216u);  // corner
    static_assert(ymd::math::cosh<24>(ymd::math::fixed<24, int32_t>::from_bits(9)).to_bits() == 16777216u);  // corner
    static_assert(ymd::math::cosh<24>(ymd::math::fixed<24, int32_t>::from_bits(15)).to_bits() == 16777216u);  // corner
    static_assert(ymd::math::cosh<24>(ymd::math::fixed<24, int32_t>::from_bits(16)).to_bits() == 16777216u);  // corner
    static_assert(ymd::math::cosh<24>(ymd::math::fixed<24, int32_t>::from_bits(17)).to_bits() == 16777216u);  // corner
    static_assert(ymd::math::cosh<24>(ymd::math::fixed<24, int32_t>::from_bits(31)).to_bits() == 16777216u);  // corner
    static_assert(ymd::math::cosh<24>(ymd::math::fixed<24, int32_t>::from_bits(32)).to_bits() == 16777216u);  // corner
    static_assert(ymd::math::cosh<24>(ymd::math::fixed<24, int32_t>::from_bits(33)).to_bits() == 16777216u);  // corner
    static_assert(ymd::math::cosh<24>(ymd::math::fixed<24, int32_t>::from_bits(63)).to_bits() == 16777216u);  // corner
    static_assert(ymd::math::cosh<24>(ymd::math::fixed<24, int32_t>::from_bits(64)).to_bits() == 16777216u);  // corner
    static_assert(ymd::math::cosh<24>(ymd::math::fixed<24, int32_t>::from_bits(65)).to_bits() == 16777216u);  // corner
    static_assert(ymd::math::cosh<24>(ymd::math::fixed<24, int32_t>::from_bits(127)).to_bits() == 16777216u);  // corner
    static_assert(ymd::math::cosh<24>(ymd::math::fixed<24, int32_t>::from_bits(128)).to_bits() == 16777216u);  // corner
    static_assert(ymd::math::cosh<24>(ymd::math::fixed<24, int32_t>::from_bits(129)).to_bits() == 16777216u);  // corner
    static_assert(ymd::math::cosh<24>(ymd::math::fixed<24, int32_t>::from_bits(255)).to_bits() == 16777216u);  // corner
    static_assert(ymd::math::cosh<24>(ymd::math::fixed<24, int32_t>::from_bits(256)).to_bits() == 16777216u);  // corner
    static_assert(ymd::math::cosh<24>(ymd::math::fixed<24, int32_t>::from_bits(257)).to_bits() == 16777216u);  // corner
    static_assert(ymd::math::cosh<24>(ymd::math::fixed<24, int32_t>::from_bits(511)).to_bits() == 16777216u);  // corner
    static_assert(ymd::math::cosh<24>(ymd::math::fixed<24, int32_t>::from_bits(512)).to_bits() == 16777216u);  // corner
    static_assert(ymd::math::cosh<24>(ymd::math::fixed<24, int32_t>::from_bits(513)).to_bits() == 16777216u);  // corner
    static_assert(ymd::math::cosh<24>(ymd::math::fixed<24, int32_t>::from_bits(1023)).to_bits() == 16777216u);  // corner
    static_assert(ymd::math::cosh<24>(ymd::math::fixed<24, int32_t>::from_bits(1024)).to_bits() == 16777216u);  // corner
    static_assert(ymd::math::cosh<24>(ymd::math::fixed<24, int32_t>::from_bits(1025)).to_bits() == 16777216u);  // corner
    static_assert(ymd::math::cosh<24>(ymd::math::fixed<24, int32_t>::from_bits(2047)).to_bits() == 16777216u);  // corner
    static_assert(ymd::math::cosh<24>(ymd::math::fixed<24, int32_t>::from_bits(2048)).to_bits() == 16777216u);  // corner
    static_assert(ymd::math::cosh<24>(ymd::math::fixed<24, int32_t>::from_bits(2049)).to_bits() == 16777216u);  // corner
    static_assert(ymd::math::cosh<24>(ymd::math::fixed<24, int32_t>::from_bits(4095)).to_bits() == 16777217u);  // corner
    static_assert(ymd::math::cosh<24>(ymd::math::fixed<24, int32_t>::from_bits(4096)).to_bits() == 16777217u);  // corner
    static_assert(ymd::math::cosh<24>(ymd::math::fixed<24, int32_t>::from_bits(4097)).to_bits() == 16777217u);  // corner
    static_assert(ymd::math::cosh<24>(ymd::math::fixed<24, int32_t>::from_bits(8191)).to_bits() == 16777218u);  // corner
    static_assert(ymd::math::cosh<24>(ymd::math::fixed<24, int32_t>::from_bits(8192)).to_bits() == 16777218u);  // corner
    static_assert(ymd::math::cosh<24>(ymd::math::fixed<24, int32_t>::from_bits(8193)).to_bits() == 16777218u);  // corner
    static_assert(ymd::math::cosh<24>(ymd::math::fixed<24, int32_t>::from_bits(16383)).to_bits() == 16777224u);  // corner
    static_assert(ymd::math::cosh<24>(ymd::math::fixed<24, int32_t>::from_bits(16384)).to_bits() == 16777224u);  // corner
    static_assert(ymd::math::cosh<24>(ymd::math::fixed<24, int32_t>::from_bits(16385)).to_bits() == 16777224u);  // corner
    static_assert(ymd::math::cosh<24>(ymd::math::fixed<24, int32_t>::from_bits(32767)).to_bits() == 16777248u);  // corner
    static_assert(ymd::math::cosh<24>(ymd::math::fixed<24, int32_t>::from_bits(32768)).to_bits() == 16777248u);  // corner
    static_assert(ymd::math::cosh<24>(ymd::math::fixed<24, int32_t>::from_bits(32769)).to_bits() == 16777248u);  // corner
    static_assert(ymd::math::cosh<24>(ymd::math::fixed<24, int32_t>::from_bits(65535)).to_bits() == 16777344u);  // corner
    static_assert(ymd::math::cosh<24>(ymd::math::fixed<24, int32_t>::from_bits(65536)).to_bits() == 16777344u);  // corner
    static_assert(ymd::math::cosh<24>(ymd::math::fixed<24, int32_t>::from_bits(65537)).to_bits() == 16777344u);  // corner
    static_assert(ymd::math::cosh<24>(ymd::math::fixed<24, int32_t>::from_bits(131071)).to_bits() == 16777728u);  // corner
    static_assert(ymd::math::cosh<24>(ymd::math::fixed<24, int32_t>::from_bits(131072)).to_bits() == 16777728u);  // corner
    static_assert(ymd::math::cosh<24>(ymd::math::fixed<24, int32_t>::from_bits(131073)).to_bits() == 16777728u);  // corner
    static_assert(ymd::math::cosh<24>(ymd::math::fixed<24, int32_t>::from_bits(262143)).to_bits() == 16779264u);  // corner
    static_assert(ymd::math::cosh<24>(ymd::math::fixed<24, int32_t>::from_bits(262144)).to_bits() == 16779264u);  // corner
    static_assert(ymd::math::cosh<24>(ymd::math::fixed<24, int32_t>::from_bits(262145)).to_bits() == 16779264u);  // corner
    static_assert(ymd::math::cosh<24>(ymd::math::fixed<24, int32_t>::from_bits(524287)).to_bits() == 16785409u);  // corner
    static_assert(ymd::math::cosh<24>(ymd::math::fixed<24, int32_t>::from_bits(524288)).to_bits() == 16785408u);  // corner
    static_assert(ymd::math::cosh<24>(ymd::math::fixed<24, int32_t>::from_bits(524289)).to_bits() == 16785409u);  // corner
    static_assert(ymd::math::cosh<24>(ymd::math::fixed<24, int32_t>::from_bits(1048575)).to_bits() == 16809994u);  // corner
    static_assert(ymd::math::cosh<24>(ymd::math::fixed<24, int32_t>::from_bits(1048576)).to_bits() == 16809995u);  // corner
    static_assert(ymd::math::cosh<24>(ymd::math::fixed<24, int32_t>::from_bits(1048577)).to_bits() == 16809995u);  // corner
    static_assert(ymd::math::cosh<24>(ymd::math::fixed<24, int32_t>::from_bits(2097151)).to_bits() == 16908459u);  // corner
    static_assert(ymd::math::cosh<24>(ymd::math::fixed<24, int32_t>::from_bits(2097152)).to_bits() == 16908458u);  // corner
    static_assert(ymd::math::cosh<24>(ymd::math::fixed<24, int32_t>::from_bits(2097153)).to_bits() == 16908459u);  // corner
    static_assert(ymd::math::cosh<24>(ymd::math::fixed<24, int32_t>::from_bits(4194303)).to_bits() == 17304240u);  // corner
    static_assert(ymd::math::cosh<24>(ymd::math::fixed<24, int32_t>::from_bits(4194304)).to_bits() == 17304240u);  // corner
    static_assert(ymd::math::cosh<24>(ymd::math::fixed<24, int32_t>::from_bits(4194305)).to_bits() == 17304241u);  // corner
    static_assert(ymd::math::cosh<24>(ymd::math::fixed<24, int32_t>::from_bits(8388607)).to_bits() == 18918424u);  // corner
    static_assert(ymd::math::cosh<24>(ymd::math::fixed<24, int32_t>::from_bits(8388608)).to_bits() == 18918425u);  // corner
    static_assert(ymd::math::cosh<24>(ymd::math::fixed<24, int32_t>::from_bits(8388609)).to_bits() == 18918426u);  // corner
    static_assert(ymd::math::cosh<24>(ymd::math::fixed<24, int32_t>::from_bits(11626610)).to_bits() == 20969668u);  // corner
    static_assert(ymd::math::cosh<24>(ymd::math::fixed<24, int32_t>::from_bits(11626611)).to_bits() == 20969668u);  // corner
    static_assert(ymd::math::cosh<24>(ymd::math::fixed<24, int32_t>::from_bits(81403557)).to_bits() == 1073807182u);  // corner
    static_assert(ymd::math::cosh<24>(ymd::math::fixed<24, int32_t>::from_bits(81403558)).to_bits() == 1073807246u);  // corner
    static_assert(ymd::math::cosh<24>(ymd::math::fixed<24, int32_t>::from_bits(81403559)).to_bits() == 1073807310u);  // corner
    static_assert(ymd::math::tanh<24>(ymd::math::fixed<24, int32_t>::from_bits(-40701779)).to_bits() == -16517104);  // corner
    static_assert(ymd::math::tanh<24>(ymd::math::fixed<24, int32_t>::from_bits(-40701778)).to_bits() == -16517104);  // corner
    static_assert(ymd::math::tanh<24>(ymd::math::fixed<24, int32_t>::from_bits(-40701777)).to_bits() == -16517104);  // corner
    static_assert(ymd::math::tanh<24>(ymd::math::fixed<24, int32_t>::from_bits(-11626611)).to_bits() == -10064748);  // corner
    static_assert(ymd::math::tanh<24>(ymd::math::fixed<24, int32_t>::from_bits(-11626610)).to_bits() == -10064746);  // corner
    static_assert(ymd::math::tanh<24>(ymd::math::fixed<24, int32_t>::from_bits(-8388609)).to_bits() == -7753040);  // corner
    static_assert(ymd::math::tanh<24>(ymd::math::fixed<24, int32_t>::from_bits(-8388608)).to_bits() == -7753038);  // corner
    static_assert(ymd::math::tanh<24>(ymd::math::fixed<24, int32_t>::from_bits(-8388607)).to_bits() == -7753038);  // corner
    static_assert(ymd::math::tanh<24>(ymd::math::fixed<24, int32_t>::from_bits(-4194305)).to_bits() == -4109052);  // corner
    static_assert(ymd::math::tanh<24>(ymd::math::fixed<24, int32_t>::from_bits(-4194304)).to_bits() == -4109052);  // corner
    static_assert(ymd::math::tanh<24>(ymd::math::fixed<24, int32_t>::from_bits(-4194303)).to_bits() == -4109050);  // corner
    static_assert(ymd::math::tanh<24>(ymd::math::fixed<24, int32_t>::from_bits(-2097153)).to_bits() == -2086296);  // corner
    static_assert(ymd::math::tanh<24>(ymd::math::fixed<24, int32_t>::from_bits(-2097152)).to_bits() == -2086296);  // corner
    static_assert(ymd::math::tanh<24>(ymd::math::fixed<24, int32_t>::from_bits(-2097151)).to_bits() == -2086294);  // corner
    static_assert(ymd::math::tanh<24>(ymd::math::fixed<24, int32_t>::from_bits(-1048577)).to_bits() == -1047212);  // corner
    static_assert(ymd::math::tanh<24>(ymd::math::fixed<24, int32_t>::from_bits(-1048576)).to_bits() == -1047212);  // corner
    static_assert(ymd::math::tanh<24>(ymd::math::fixed<24, int32_t>::from_bits(-1048575)).to_bits() == -1047210);  // corner
    static_assert(ymd::math::tanh<24>(ymd::math::fixed<24, int32_t>::from_bits(-524289)).to_bits() == -524118);  // corner
    static_assert(ymd::math::tanh<24>(ymd::math::fixed<24, int32_t>::from_bits(-524288)).to_bits() == -524116);  // corner
    static_assert(ymd::math::tanh<24>(ymd::math::fixed<24, int32_t>::from_bits(-524287)).to_bits() == -524116);  // corner
    static_assert(ymd::math::tanh<24>(ymd::math::fixed<24, int32_t>::from_bits(-262145)).to_bits() == -262122);  // corner
    static_assert(ymd::math::tanh<24>(ymd::math::fixed<24, int32_t>::from_bits(-262144)).to_bits() == -262122);  // corner
    static_assert(ymd::math::tanh<24>(ymd::math::fixed<24, int32_t>::from_bits(-262143)).to_bits() == -262120);  // corner
    static_assert(ymd::math::tanh<24>(ymd::math::fixed<24, int32_t>::from_bits(-131073)).to_bits() == -131070);  // corner
    static_assert(ymd::math::tanh<24>(ymd::math::fixed<24, int32_t>::from_bits(-131072)).to_bits() == -131068);  // corner
    static_assert(ymd::math::tanh<24>(ymd::math::fixed<24, int32_t>::from_bits(-131071)).to_bits() == -131068);  // corner
    static_assert(ymd::math::tanh<24>(ymd::math::fixed<24, int32_t>::from_bits(-65537)).to_bits() == -65536);  // corner
    static_assert(ymd::math::tanh<24>(ymd::math::fixed<24, int32_t>::from_bits(-65536)).to_bits() == -65534);  // corner
    static_assert(ymd::math::tanh<24>(ymd::math::fixed<24, int32_t>::from_bits(-65535)).to_bits() == -65534);  // corner
    static_assert(ymd::math::tanh<24>(ymd::math::fixed<24, int32_t>::from_bits(-32769)).to_bits() == -32768);  // corner
    static_assert(ymd::math::tanh<24>(ymd::math::fixed<24, int32_t>::from_bits(-32768)).to_bits() == -32766);  // corner
    static_assert(ymd::math::tanh<24>(ymd::math::fixed<24, int32_t>::from_bits(-32767)).to_bits() == -32766);  // corner
    static_assert(ymd::math::tanh<24>(ymd::math::fixed<24, int32_t>::from_bits(-16385)).to_bits() == -16384);  // corner
    static_assert(ymd::math::tanh<24>(ymd::math::fixed<24, int32_t>::from_bits(-16384)).to_bits() == -16382);  // corner
    static_assert(ymd::math::tanh<24>(ymd::math::fixed<24, int32_t>::from_bits(-16383)).to_bits() == -16382);  // corner
    static_assert(ymd::math::tanh<24>(ymd::math::fixed<24, int32_t>::from_bits(-8193)).to_bits() == -8192);  // corner
    static_assert(ymd::math::tanh<24>(ymd::math::fixed<24, int32_t>::from_bits(-8192)).to_bits() == -8192);  // corner
    static_assert(ymd::math::tanh<24>(ymd::math::fixed<24, int32_t>::from_bits(-8191)).to_bits() == -8190);  // corner
    static_assert(ymd::math::tanh<24>(ymd::math::fixed<24, int32_t>::from_bits(-4097)).to_bits() == -4096);  // corner
    static_assert(ymd::math::tanh<24>(ymd::math::fixed<24, int32_t>::from_bits(-4096)).to_bits() == -4096);  // corner
    static_assert(ymd::math::tanh<24>(ymd::math::fixed<24, int32_t>::from_bits(-4095)).to_bits() == -4094);  // corner
    static_assert(ymd::math::tanh<24>(ymd::math::fixed<24, int32_t>::from_bits(-2049)).to_bits() == -2048);  // corner
    static_assert(ymd::math::tanh<24>(ymd::math::fixed<24, int32_t>::from_bits(-2048)).to_bits() == -2046);  // corner
    static_assert(ymd::math::tanh<24>(ymd::math::fixed<24, int32_t>::from_bits(-2047)).to_bits() == -2046);  // corner
    static_assert(ymd::math::tanh<24>(ymd::math::fixed<24, int32_t>::from_bits(-1025)).to_bits() == -1024);  // corner
    static_assert(ymd::math::tanh<24>(ymd::math::fixed<24, int32_t>::from_bits(-1024)).to_bits() == -1024);  // corner
    static_assert(ymd::math::tanh<24>(ymd::math::fixed<24, int32_t>::from_bits(-1023)).to_bits() == -1022);  // corner
    static_assert(ymd::math::tanh<24>(ymd::math::fixed<24, int32_t>::from_bits(-513)).to_bits() == -512);  // corner
    static_assert(ymd::math::tanh<24>(ymd::math::fixed<24, int32_t>::from_bits(-512)).to_bits() == -512);  // corner
    static_assert(ymd::math::tanh<24>(ymd::math::fixed<24, int32_t>::from_bits(-511)).to_bits() == -510);  // corner
    static_assert(ymd::math::tanh<24>(ymd::math::fixed<24, int32_t>::from_bits(-257)).to_bits() == -256);  // corner
    static_assert(ymd::math::tanh<24>(ymd::math::fixed<24, int32_t>::from_bits(-256)).to_bits() == -256);  // corner
    static_assert(ymd::math::tanh<24>(ymd::math::fixed<24, int32_t>::from_bits(-255)).to_bits() == -254);  // corner
    static_assert(ymd::math::tanh<24>(ymd::math::fixed<24, int32_t>::from_bits(-129)).to_bits() == -128);  // corner
    static_assert(ymd::math::tanh<24>(ymd::math::fixed<24, int32_t>::from_bits(-128)).to_bits() == -128);  // corner
    static_assert(ymd::math::tanh<24>(ymd::math::fixed<24, int32_t>::from_bits(-127)).to_bits() == -126);  // corner
    static_assert(ymd::math::tanh<24>(ymd::math::fixed<24, int32_t>::from_bits(-65)).to_bits() == -64);  // corner
    static_assert(ymd::math::tanh<24>(ymd::math::fixed<24, int32_t>::from_bits(-64)).to_bits() == -64);  // corner
    static_assert(ymd::math::tanh<24>(ymd::math::fixed<24, int32_t>::from_bits(-63)).to_bits() == -62);  // corner
    static_assert(ymd::math::tanh<24>(ymd::math::fixed<24, int32_t>::from_bits(-33)).to_bits() == -32);  // corner
    static_assert(ymd::math::tanh<24>(ymd::math::fixed<24, int32_t>::from_bits(-32)).to_bits() == -32);  // corner
    static_assert(ymd::math::tanh<24>(ymd::math::fixed<24, int32_t>::from_bits(-31)).to_bits() == -30);  // corner
    static_assert(ymd::math::tanh<24>(ymd::math::fixed<24, int32_t>::from_bits(-17)).to_bits() == -16);  // corner
    static_assert(ymd::math::tanh<24>(ymd::math::fixed<24, int32_t>::from_bits(-16)).to_bits() == -16);  // corner
    static_assert(ymd::math::tanh<24>(ymd::math::fixed<24, int32_t>::from_bits(-15)).to_bits() == -14);  // corner
    static_assert(ymd::math::tanh<24>(ymd::math::fixed<24, int32_t>::from_bits(-9)).to_bits() == -8);  // corner
    static_assert(ymd::math::tanh<24>(ymd::math::fixed<24, int32_t>::from_bits(-8)).to_bits() == -8);  // corner
    static_assert(ymd::math::tanh<24>(ymd::math::fixed<24, int32_t>::from_bits(-7)).to_bits() == -6);  // corner
    static_assert(ymd::math::tanh<24>(ymd::math::fixed<24, int32_t>::from_bits(-5)).to_bits() == -4);  // corner
    static_assert(ymd::math::tanh<24>(ymd::math::fixed<24, int32_t>::from_bits(-4)).to_bits() == -4);  // corner
    static_assert(ymd::math::tanh<24>(ymd::math::fixed<24, int32_t>::from_bits(-3)).to_bits() == -2);  // corner
    static_assert(ymd::math::tanh<24>(ymd::math::fixed<24, int32_t>::from_bits(-2)).to_bits() == -2);  // corner
    static_assert(ymd::math::tanh<24>(ymd::math::fixed<24, int32_t>::from_bits(-1)).to_bits() == 0);  // corner
    static_assert(ymd::math::tanh<24>(ymd::math::fixed<24, int32_t>::from_bits(0)).to_bits() == 0);  // corner
    static_assert(ymd::math::tanh<24>(ymd::math::fixed<24, int32_t>::from_bits(1)).to_bits() == 2);  // corner
    static_assert(ymd::math::tanh<24>(ymd::math::fixed<24, int32_t>::from_bits(2)).to_bits() == 4);  // corner
    static_assert(ymd::math::tanh<24>(ymd::math::fixed<24, int32_t>::from_bits(3)).to_bits() == 4);  // corner
    static_assert(ymd::math::tanh<24>(ymd::math::fixed<24, int32_t>::from_bits(4)).to_bits() == 6);  // corner
    static_assert(ymd::math::tanh<24>(ymd::math::fixed<24, int32_t>::from_bits(5)).to_bits() == 6);  // corner
    static_assert(ymd::math::tanh<24>(ymd::math::fixed<24, int32_t>::from_bits(7)).to_bits() == 8);  // corner
    static_assert(ymd::math::tanh<24>(ymd::math::fixed<24, int32_t>::from_bits(8)).to_bits() == 10);  // corner
    static_assert(ymd::math::tanh<24>(ymd::math::fixed<24, int32_t>::from_bits(9)).to_bits() == 10);  // corner
    static_assert(ymd::math::tanh<24>(ymd::math::fixed<24, int32_t>::from_bits(15)).to_bits() == 16);  // corner
    static_assert(ymd::math::tanh<24>(ymd::math::fixed<24, int32_t>::from_bits(16)).to_bits() == 18);  // corner
    static_assert(ymd::math::tanh<24>(ymd::math::fixed<24, int32_t>::from_bits(17)).to_bits() == 18);  // corner
    static_assert(ymd::math::tanh<24>(ymd::math::fixed<24, int32_t>::from_bits(31)).to_bits() == 32);  // corner
    static_assert(ymd::math::tanh<24>(ymd::math::fixed<24, int32_t>::from_bits(32)).to_bits() == 34);  // corner
    static_assert(ymd::math::tanh<24>(ymd::math::fixed<24, int32_t>::from_bits(33)).to_bits() == 34);  // corner
    static_assert(ymd::math::tanh<24>(ymd::math::fixed<24, int32_t>::from_bits(63)).to_bits() == 64);  // corner
    static_assert(ymd::math::tanh<24>(ymd::math::fixed<24, int32_t>::from_bits(64)).to_bits() == 66);  // corner
    static_assert(ymd::math::tanh<24>(ymd::math::fixed<24, int32_t>::from_bits(65)).to_bits() == 66);  // corner
    static_assert(ymd::math::tanh<24>(ymd::math::fixed<24, int32_t>::from_bits(127)).to_bits() == 128);  // corner
    static_assert(ymd::math::tanh<24>(ymd::math::fixed<24, int32_t>::from_bits(128)).to_bits() == 130);  // corner
    static_assert(ymd::math::tanh<24>(ymd::math::fixed<24, int32_t>::from_bits(129)).to_bits() == 130);  // corner
    static_assert(ymd::math::tanh<24>(ymd::math::fixed<24, int32_t>::from_bits(255)).to_bits() == 256);  // corner
    static_assert(ymd::math::tanh<24>(ymd::math::fixed<24, int32_t>::from_bits(256)).to_bits() == 258);  // corner
    static_assert(ymd::math::tanh<24>(ymd::math::fixed<24, int32_t>::from_bits(257)).to_bits() == 258);  // corner
    static_assert(ymd::math::tanh<24>(ymd::math::fixed<24, int32_t>::from_bits(511)).to_bits() == 512);  // corner
    static_assert(ymd::math::tanh<24>(ymd::math::fixed<24, int32_t>::from_bits(512)).to_bits() == 514);  // corner
    static_assert(ymd::math::tanh<24>(ymd::math::fixed<24, int32_t>::from_bits(513)).to_bits() == 514);  // corner
    static_assert(ymd::math::tanh<24>(ymd::math::fixed<24, int32_t>::from_bits(1023)).to_bits() == 1024);  // corner
    static_assert(ymd::math::tanh<24>(ymd::math::fixed<24, int32_t>::from_bits(1024)).to_bits() == 1026);  // corner
    static_assert(ymd::math::tanh<24>(ymd::math::fixed<24, int32_t>::from_bits(1025)).to_bits() == 1026);  // corner
    static_assert(ymd::math::tanh<24>(ymd::math::fixed<24, int32_t>::from_bits(2047)).to_bits() == 2048);  // corner
    static_assert(ymd::math::tanh<24>(ymd::math::fixed<24, int32_t>::from_bits(2048)).to_bits() == 2050);  // corner
    static_assert(ymd::math::tanh<24>(ymd::math::fixed<24, int32_t>::from_bits(2049)).to_bits() == 2050);  // corner
    static_assert(ymd::math::tanh<24>(ymd::math::fixed<24, int32_t>::from_bits(4095)).to_bits() == 4096);  // corner
    static_assert(ymd::math::tanh<24>(ymd::math::fixed<24, int32_t>::from_bits(4096)).to_bits() == 4098);  // corner
    static_assert(ymd::math::tanh<24>(ymd::math::fixed<24, int32_t>::from_bits(4097)).to_bits() == 4098);  // corner
    static_assert(ymd::math::tanh<24>(ymd::math::fixed<24, int32_t>::from_bits(8191)).to_bits() == 8192);  // corner
    static_assert(ymd::math::tanh<24>(ymd::math::fixed<24, int32_t>::from_bits(8192)).to_bits() == 8194);  // corner
    static_assert(ymd::math::tanh<24>(ymd::math::fixed<24, int32_t>::from_bits(8193)).to_bits() == 8194);  // corner
    static_assert(ymd::math::tanh<24>(ymd::math::fixed<24, int32_t>::from_bits(16383)).to_bits() == 16384);  // corner
    static_assert(ymd::math::tanh<24>(ymd::math::fixed<24, int32_t>::from_bits(16384)).to_bits() == 16386);  // corner
    static_assert(ymd::math::tanh<24>(ymd::math::fixed<24, int32_t>::from_bits(16385)).to_bits() == 16386);  // corner
    static_assert(ymd::math::tanh<24>(ymd::math::fixed<24, int32_t>::from_bits(32767)).to_bits() == 32768);  // corner
    static_assert(ymd::math::tanh<24>(ymd::math::fixed<24, int32_t>::from_bits(32768)).to_bits() == 32770);  // corner
    static_assert(ymd::math::tanh<24>(ymd::math::fixed<24, int32_t>::from_bits(32769)).to_bits() == 32770);  // corner
    static_assert(ymd::math::tanh<24>(ymd::math::fixed<24, int32_t>::from_bits(65535)).to_bits() == 65536);  // corner
    static_assert(ymd::math::tanh<24>(ymd::math::fixed<24, int32_t>::from_bits(65536)).to_bits() == 65536);  // corner
    static_assert(ymd::math::tanh<24>(ymd::math::fixed<24, int32_t>::from_bits(65537)).to_bits() == 65538);  // corner
    static_assert(ymd::math::tanh<24>(ymd::math::fixed<24, int32_t>::from_bits(131071)).to_bits() == 131070);  // corner
    static_assert(ymd::math::tanh<24>(ymd::math::fixed<24, int32_t>::from_bits(131072)).to_bits() == 131070);  // corner
    static_assert(ymd::math::tanh<24>(ymd::math::fixed<24, int32_t>::from_bits(131073)).to_bits() == 131072);  // corner
    static_assert(ymd::math::tanh<24>(ymd::math::fixed<24, int32_t>::from_bits(262143)).to_bits() == 262124);  // corner
    static_assert(ymd::math::tanh<24>(ymd::math::fixed<24, int32_t>::from_bits(262144)).to_bits() == 262124);  // corner
    static_assert(ymd::math::tanh<24>(ymd::math::fixed<24, int32_t>::from_bits(262145)).to_bits() == 262126);  // corner
    static_assert(ymd::math::tanh<24>(ymd::math::fixed<24, int32_t>::from_bits(524287)).to_bits() == 524118);  // corner
    static_assert(ymd::math::tanh<24>(ymd::math::fixed<24, int32_t>::from_bits(524288)).to_bits() == 524118);  // corner
    static_assert(ymd::math::tanh<24>(ymd::math::fixed<24, int32_t>::from_bits(524289)).to_bits() == 524120);  // corner
    static_assert(ymd::math::tanh<24>(ymd::math::fixed<24, int32_t>::from_bits(1048575)).to_bits() == 1047214);  // corner
    static_assert(ymd::math::tanh<24>(ymd::math::fixed<24, int32_t>::from_bits(1048576)).to_bits() == 1047214);  // corner
    static_assert(ymd::math::tanh<24>(ymd::math::fixed<24, int32_t>::from_bits(1048577)).to_bits() == 1047216);  // corner
    static_assert(ymd::math::tanh<24>(ymd::math::fixed<24, int32_t>::from_bits(2097151)).to_bits() == 2086298);  // corner
    static_assert(ymd::math::tanh<24>(ymd::math::fixed<24, int32_t>::from_bits(2097152)).to_bits() == 2086298);  // corner
    static_assert(ymd::math::tanh<24>(ymd::math::fixed<24, int32_t>::from_bits(2097153)).to_bits() == 2086300);  // corner
    static_assert(ymd::math::tanh<24>(ymd::math::fixed<24, int32_t>::from_bits(4194303)).to_bits() == 4109054);  // corner
    static_assert(ymd::math::tanh<24>(ymd::math::fixed<24, int32_t>::from_bits(4194304)).to_bits() == 4109054);  // corner
    static_assert(ymd::math::tanh<24>(ymd::math::fixed<24, int32_t>::from_bits(4194305)).to_bits() == 4109056);  // corner
    static_assert(ymd::math::tanh<24>(ymd::math::fixed<24, int32_t>::from_bits(8388607)).to_bits() == 7753040);  // corner
    static_assert(ymd::math::tanh<24>(ymd::math::fixed<24, int32_t>::from_bits(8388608)).to_bits() == 7753040);  // corner
    static_assert(ymd::math::tanh<24>(ymd::math::fixed<24, int32_t>::from_bits(8388609)).to_bits() == 7753042);  // corner
    static_assert(ymd::math::tanh<24>(ymd::math::fixed<24, int32_t>::from_bits(11626610)).to_bits() == 10064750);  // corner
    static_assert(ymd::math::tanh<24>(ymd::math::fixed<24, int32_t>::from_bits(11626611)).to_bits() == 10064750);  // corner
    static_assert(ymd::math::tanh<24>(ymd::math::fixed<24, int32_t>::from_bits(40701777)).to_bits() == 16517106);  // corner
    static_assert(ymd::math::tanh<24>(ymd::math::fixed<24, int32_t>::from_bits(40701778)).to_bits() == 16517106);  // corner
    static_assert(ymd::math::tanh<24>(ymd::math::fixed<24, int32_t>::from_bits(40701779)).to_bits() == 16517106);  // corner
    static_assert(ymd::math::sigmoid<24>(ymd::math::fixed<24, int32_t>::from_bits(-81403559)).to_bits() == 130055u);  // corner
    static_assert(ymd::math::sigmoid<24>(ymd::math::fixed<24, int32_t>::from_bits(-81403558)).to_bits() == 130055u);  // corner
    static_assert(ymd::math::sigmoid<24>(ymd::math::fixed<24, int32_t>::from_bits(-81403557)).to_bits() == 130055u);  // corner
    static_assert(ymd::math::sigmoid<24>(ymd::math::fixed<24, int32_t>::from_bits(-11626611)).to_bits() == 5592953u);  // corner
    static_assert(ymd::math::sigmoid<24>(ymd::math::fixed<24, int32_t>::from_bits(-11626610)).to_bits() == 5592954u);  // corner
    static_assert(ymd::math::sigmoid<24>(ymd::math::fixed<24, int32_t>::from_bits(-8388609)).to_bits() == 6334080u);  // corner
    static_assert(ymd::math::sigmoid<24>(ymd::math::fixed<24, int32_t>::from_bits(-8388608)).to_bits() == 6334081u);  // corner
    static_assert(ymd::math::sigmoid<24>(ymd::math::fixed<24, int32_t>::from_bits(-8388607)).to_bits() == 6334081u);  // corner
    static_assert(ymd::math::sigmoid<24>(ymd::math::fixed<24, int32_t>::from_bits(-4194305)).to_bits() == 7345458u);  // corner
    static_assert(ymd::math::sigmoid<24>(ymd::math::fixed<24, int32_t>::from_bits(-4194304)).to_bits() == 7345459u);  // corner
    static_assert(ymd::math::sigmoid<24>(ymd::math::fixed<24, int32_t>::from_bits(-4194303)).to_bits() == 7345459u);  // corner
    static_assert(ymd::math::sigmoid<24>(ymd::math::fixed<24, int32_t>::from_bits(-2097153)).to_bits() == 7865001u);  // corner
    static_assert(ymd::math::sigmoid<24>(ymd::math::fixed<24, int32_t>::from_bits(-2097152)).to_bits() == 7865001u);  // corner
    static_assert(ymd::math::sigmoid<24>(ymd::math::fixed<24, int32_t>::from_bits(-2097151)).to_bits() == 7865001u);  // corner
    static_assert(ymd::math::sigmoid<24>(ymd::math::fixed<24, int32_t>::from_bits(-1048577)).to_bits() == 8126548u);  // corner
    static_assert(ymd::math::sigmoid<24>(ymd::math::fixed<24, int32_t>::from_bits(-1048576)).to_bits() == 8126549u);  // corner
    static_assert(ymd::math::sigmoid<24>(ymd::math::fixed<24, int32_t>::from_bits(-1048575)).to_bits() == 8126549u);  // corner
    static_assert(ymd::math::sigmoid<24>(ymd::math::fixed<24, int32_t>::from_bits(-524289)).to_bits() == 8257546u);  // corner
    static_assert(ymd::math::sigmoid<24>(ymd::math::fixed<24, int32_t>::from_bits(-524288)).to_bits() == 8257546u);  // corner
    static_assert(ymd::math::sigmoid<24>(ymd::math::fixed<24, int32_t>::from_bits(-524287)).to_bits() == 8257546u);  // corner
    static_assert(ymd::math::sigmoid<24>(ymd::math::fixed<24, int32_t>::from_bits(-262145)).to_bits() == 8323072u);  // corner
    static_assert(ymd::math::sigmoid<24>(ymd::math::fixed<24, int32_t>::from_bits(-262144)).to_bits() == 8323073u);  // corner
    static_assert(ymd::math::sigmoid<24>(ymd::math::fixed<24, int32_t>::from_bits(-262143)).to_bits() == 8323073u);  // corner
    static_assert(ymd::math::sigmoid<24>(ymd::math::fixed<24, int32_t>::from_bits(-131073)).to_bits() == 8355839u);  // corner
    static_assert(ymd::math::sigmoid<24>(ymd::math::fixed<24, int32_t>::from_bits(-131072)).to_bits() == 8355840u);  // corner
    static_assert(ymd::math::sigmoid<24>(ymd::math::fixed<24, int32_t>::from_bits(-131071)).to_bits() == 8355840u);  // corner
    static_assert(ymd::math::sigmoid<24>(ymd::math::fixed<24, int32_t>::from_bits(-65537)).to_bits() == 8372223u);  // corner
    static_assert(ymd::math::sigmoid<24>(ymd::math::fixed<24, int32_t>::from_bits(-65536)).to_bits() == 8372223u);  // corner
    static_assert(ymd::math::sigmoid<24>(ymd::math::fixed<24, int32_t>::from_bits(-65535)).to_bits() == 8372224u);  // corner
    static_assert(ymd::math::sigmoid<24>(ymd::math::fixed<24, int32_t>::from_bits(-32769)).to_bits() == 8380415u);  // corner
    static_assert(ymd::math::sigmoid<24>(ymd::math::fixed<24, int32_t>::from_bits(-32768)).to_bits() == 8380415u);  // corner
    static_assert(ymd::math::sigmoid<24>(ymd::math::fixed<24, int32_t>::from_bits(-32767)).to_bits() == 8380416u);  // corner
    static_assert(ymd::math::sigmoid<24>(ymd::math::fixed<24, int32_t>::from_bits(-16385)).to_bits() == 8384511u);  // corner
    static_assert(ymd::math::sigmoid<24>(ymd::math::fixed<24, int32_t>::from_bits(-16384)).to_bits() == 8384511u);  // corner
    static_assert(ymd::math::sigmoid<24>(ymd::math::fixed<24, int32_t>::from_bits(-16383)).to_bits() == 8384512u);  // corner
    static_assert(ymd::math::sigmoid<24>(ymd::math::fixed<24, int32_t>::from_bits(-8193)).to_bits() == 8386559u);  // corner
    static_assert(ymd::math::sigmoid<24>(ymd::math::fixed<24, int32_t>::from_bits(-8192)).to_bits() == 8386559u);  // corner
    static_assert(ymd::math::sigmoid<24>(ymd::math::fixed<24, int32_t>::from_bits(-8191)).to_bits() == 8386560u);  // corner
    static_assert(ymd::math::sigmoid<24>(ymd::math::fixed<24, int32_t>::from_bits(-4097)).to_bits() == 8387583u);  // corner
    static_assert(ymd::math::sigmoid<24>(ymd::math::fixed<24, int32_t>::from_bits(-4096)).to_bits() == 8387583u);  // corner
    static_assert(ymd::math::sigmoid<24>(ymd::math::fixed<24, int32_t>::from_bits(-4095)).to_bits() == 8387584u);  // corner
    static_assert(ymd::math::sigmoid<24>(ymd::math::fixed<24, int32_t>::from_bits(-2049)).to_bits() == 8388095u);  // corner
    static_assert(ymd::math::sigmoid<24>(ymd::math::fixed<24, int32_t>::from_bits(-2048)).to_bits() == 8388095u);  // corner
    static_assert(ymd::math::sigmoid<24>(ymd::math::fixed<24, int32_t>::from_bits(-2047)).to_bits() == 8388096u);  // corner
    static_assert(ymd::math::sigmoid<24>(ymd::math::fixed<24, int32_t>::from_bits(-1025)).to_bits() == 8388351u);  // corner
    static_assert(ymd::math::sigmoid<24>(ymd::math::fixed<24, int32_t>::from_bits(-1024)).to_bits() == 8388351u);  // corner
    static_assert(ymd::math::sigmoid<24>(ymd::math::fixed<24, int32_t>::from_bits(-1023)).to_bits() == 8388352u);  // corner
    static_assert(ymd::math::sigmoid<24>(ymd::math::fixed<24, int32_t>::from_bits(-513)).to_bits() == 8388479u);  // corner
    static_assert(ymd::math::sigmoid<24>(ymd::math::fixed<24, int32_t>::from_bits(-512)).to_bits() == 8388479u);  // corner
    static_assert(ymd::math::sigmoid<24>(ymd::math::fixed<24, int32_t>::from_bits(-511)).to_bits() == 8388480u);  // corner
    static_assert(ymd::math::sigmoid<24>(ymd::math::fixed<24, int32_t>::from_bits(-257)).to_bits() == 8388543u);  // corner
    static_assert(ymd::math::sigmoid<24>(ymd::math::fixed<24, int32_t>::from_bits(-256)).to_bits() == 8388543u);  // corner
    static_assert(ymd::math::sigmoid<24>(ymd::math::fixed<24, int32_t>::from_bits(-255)).to_bits() == 8388544u);  // corner
    static_assert(ymd::math::sigmoid<24>(ymd::math::fixed<24, int32_t>::from_bits(-129)).to_bits() == 8388575u);  // corner
    static_assert(ymd::math::sigmoid<24>(ymd::math::fixed<24, int32_t>::from_bits(-128)).to_bits() == 8388575u);  // corner
    static_assert(ymd::math::sigmoid<24>(ymd::math::fixed<24, int32_t>::from_bits(-127)).to_bits() == 8388576u);  // corner
    static_assert(ymd::math::sigmoid<24>(ymd::math::fixed<24, int32_t>::from_bits(-65)).to_bits() == 8388591u);  // corner
    static_assert(ymd::math::sigmoid<24>(ymd::math::fixed<24, int32_t>::from_bits(-64)).to_bits() == 8388591u);  // corner
    static_assert(ymd::math::sigmoid<24>(ymd::math::fixed<24, int32_t>::from_bits(-63)).to_bits() == 8388592u);  // corner
    static_assert(ymd::math::sigmoid<24>(ymd::math::fixed<24, int32_t>::from_bits(-33)).to_bits() == 8388599u);  // corner
    static_assert(ymd::math::sigmoid<24>(ymd::math::fixed<24, int32_t>::from_bits(-32)).to_bits() == 8388599u);  // corner
    static_assert(ymd::math::sigmoid<24>(ymd::math::fixed<24, int32_t>::from_bits(-31)).to_bits() == 8388600u);  // corner
    static_assert(ymd::math::sigmoid<24>(ymd::math::fixed<24, int32_t>::from_bits(-17)).to_bits() == 8388603u);  // corner
    static_assert(ymd::math::sigmoid<24>(ymd::math::fixed<24, int32_t>::from_bits(-16)).to_bits() == 8388603u);  // corner
    static_assert(ymd::math::sigmoid<24>(ymd::math::fixed<24, int32_t>::from_bits(-15)).to_bits() == 8388604u);  // corner
    static_assert(ymd::math::sigmoid<24>(ymd::math::fixed<24, int32_t>::from_bits(-9)).to_bits() == 8388605u);  // corner
    static_assert(ymd::math::sigmoid<24>(ymd::math::fixed<24, int32_t>::from_bits(-8)).to_bits() == 8388605u);  // corner
    static_assert(ymd::math::sigmoid<24>(ymd::math::fixed<24, int32_t>::from_bits(-7)).to_bits() == 8388606u);  // corner
    static_assert(ymd::math::sigmoid<24>(ymd::math::fixed<24, int32_t>::from_bits(-5)).to_bits() == 8388606u);  // corner
    static_assert(ymd::math::sigmoid<24>(ymd::math::fixed<24, int32_t>::from_bits(-4)).to_bits() == 8388606u);  // corner
    static_assert(ymd::math::sigmoid<24>(ymd::math::fixed<24, int32_t>::from_bits(-3)).to_bits() == 8388607u);  // corner
    static_assert(ymd::math::sigmoid<24>(ymd::math::fixed<24, int32_t>::from_bits(-2)).to_bits() == 8388607u);  // corner
    static_assert(ymd::math::sigmoid<24>(ymd::math::fixed<24, int32_t>::from_bits(-1)).to_bits() == 8388607u);  // corner
    static_assert(ymd::math::sigmoid<24>(ymd::math::fixed<24, int32_t>::from_bits(0)).to_bits() == 8388608u);  // corner
    static_assert(ymd::math::sigmoid<24>(ymd::math::fixed<24, int32_t>::from_bits(1)).to_bits() == 8388608u);  // corner
    static_assert(ymd::math::sigmoid<24>(ymd::math::fixed<24, int32_t>::from_bits(2)).to_bits() == 8388608u);  // corner
    static_assert(ymd::math::sigmoid<24>(ymd::math::fixed<24, int32_t>::from_bits(3)).to_bits() == 8388608u);  // corner
    static_assert(ymd::math::sigmoid<24>(ymd::math::fixed<24, int32_t>::from_bits(4)).to_bits() == 8388609u);  // corner
    static_assert(ymd::math::sigmoid<24>(ymd::math::fixed<24, int32_t>::from_bits(5)).to_bits() == 8388609u);  // corner
    static_assert(ymd::math::sigmoid<24>(ymd::math::fixed<24, int32_t>::from_bits(7)).to_bits() == 8388609u);  // corner
    static_assert(ymd::math::sigmoid<24>(ymd::math::fixed<24, int32_t>::from_bits(8)).to_bits() == 8388610u);  // corner
    static_assert(ymd::math::sigmoid<24>(ymd::math::fixed<24, int32_t>::from_bits(9)).to_bits() == 8388610u);  // corner
    static_assert(ymd::math::sigmoid<24>(ymd::math::fixed<24, int32_t>::from_bits(15)).to_bits() == 8388611u);  // corner
    static_assert(ymd::math::sigmoid<24>(ymd::math::fixed<24, int32_t>::from_bits(16)).to_bits() == 8388612u);  // corner
    static_assert(ymd::math::sigmoid<24>(ymd::math::fixed<24, int32_t>::from_bits(17)).to_bits() == 8388612u);  // corner
    static_assert(ymd::math::sigmoid<24>(ymd::math::fixed<24, int32_t>::from_bits(31)).to_bits() == 8388615u);  // corner
    static_assert(ymd::math::sigmoid<24>(ymd::math::fixed<24, int32_t>::from_bits(32)).to_bits() == 8388616u);  // corner
    static_assert(ymd::math::sigmoid<24>(ymd::math::fixed<24, int32_t>::from_bits(33)).to_bits() == 8388616u);  // corner
    static_assert(ymd::math::sigmoid<24>(ymd::math::fixed<24, int32_t>::from_bits(63)).to_bits() == 8388623u);  // corner
    static_assert(ymd::math::sigmoid<24>(ymd::math::fixed<24, int32_t>::from_bits(64)).to_bits() == 8388624u);  // corner
    static_assert(ymd::math::sigmoid<24>(ymd::math::fixed<24, int32_t>::from_bits(65)).to_bits() == 8388624u);  // corner
    static_assert(ymd::math::sigmoid<24>(ymd::math::fixed<24, int32_t>::from_bits(127)).to_bits() == 8388639u);  // corner
    static_assert(ymd::math::sigmoid<24>(ymd::math::fixed<24, int32_t>::from_bits(128)).to_bits() == 8388640u);  // corner
    static_assert(ymd::math::sigmoid<24>(ymd::math::fixed<24, int32_t>::from_bits(129)).to_bits() == 8388640u);  // corner
    static_assert(ymd::math::sigmoid<24>(ymd::math::fixed<24, int32_t>::from_bits(255)).to_bits() == 8388671u);  // corner
    static_assert(ymd::math::sigmoid<24>(ymd::math::fixed<24, int32_t>::from_bits(256)).to_bits() == 8388672u);  // corner
    static_assert(ymd::math::sigmoid<24>(ymd::math::fixed<24, int32_t>::from_bits(257)).to_bits() == 8388672u);  // corner
    static_assert(ymd::math::sigmoid<24>(ymd::math::fixed<24, int32_t>::from_bits(511)).to_bits() == 8388735u);  // corner
    static_assert(ymd::math::sigmoid<24>(ymd::math::fixed<24, int32_t>::from_bits(512)).to_bits() == 8388736u);  // corner
    static_assert(ymd::math::sigmoid<24>(ymd::math::fixed<24, int32_t>::from_bits(513)).to_bits() == 8388736u);  // corner
    static_assert(ymd::math::sigmoid<24>(ymd::math::fixed<24, int32_t>::from_bits(1023)).to_bits() == 8388863u);  // corner
    static_assert(ymd::math::sigmoid<24>(ymd::math::fixed<24, int32_t>::from_bits(1024)).to_bits() == 8388864u);  // corner
    static_assert(ymd::math::sigmoid<24>(ymd::math::fixed<24, int32_t>::from_bits(1025)).to_bits() == 8388864u);  // corner
    static_assert(ymd::math::sigmoid<24>(ymd::math::fixed<24, int32_t>::from_bits(2047)).to_bits() == 8389119u);  // corner
    static_assert(ymd::math::sigmoid<24>(ymd::math::fixed<24, int32_t>::from_bits(2048)).to_bits() == 8389120u);  // corner
    static_assert(ymd::math::sigmoid<24>(ymd::math::fixed<24, int32_t>::from_bits(2049)).to_bits() == 8389120u);  // corner
    static_assert(ymd::math::sigmoid<24>(ymd::math::fixed<24, int32_t>::from_bits(4095)).to_bits() == 8389631u);  // corner
    static_assert(ymd::math::sigmoid<24>(ymd::math::fixed<24, int32_t>::from_bits(4096)).to_bits() == 8389631u);  // corner
    static_assert(ymd::math::sigmoid<24>(ymd::math::fixed<24, int32_t>::from_bits(4097)).to_bits() == 8389632u);  // corner
    static_assert(ymd::math::sigmoid<24>(ymd::math::fixed<24, int32_t>::from_bits(8191)).to_bits() == 8390655u);  // corner
    static_assert(ymd::math::sigmoid<24>(ymd::math::fixed<24, int32_t>::from_bits(8192)).to_bits() == 8390656u);  // corner
    static_assert(ymd::math::sigmoid<24>(ymd::math::fixed<24, int32_t>::from_bits(8193)).to_bits() == 8390656u);  // corner
    static_assert(ymd::math::sigmoid<24>(ymd::math::fixed<24, int32_t>::from_bits(16383)).to_bits() == 8392703u);  // corner
    static_assert(ymd::math::sigmoid<24>(ymd::math::fixed<24, int32_t>::from_bits(16384)).to_bits() == 8392704u);  // corner
    static_assert(ymd::math::sigmoid<24>(ymd::math::fixed<24, int32_t>::from_bits(16385)).to_bits() == 8392704u);  // corner
    static_assert(ymd::math::sigmoid<24>(ymd::math::fixed<24, int32_t>::from_bits(32767)).to_bits() == 8396799u);  // corner
    static_assert(ymd::math::sigmoid<24>(ymd::math::fixed<24, int32_t>::from_bits(32768)).to_bits() == 8396799u);  // corner
    static_assert(ymd::math::sigmoid<24>(ymd::math::fixed<24, int32_t>::from_bits(32769)).to_bits() == 8396800u);  // corner
    static_assert(ymd::math::sigmoid<24>(ymd::math::fixed<24, int32_t>::from_bits(65535)).to_bits() == 8404991u);  // corner
    static_assert(ymd::math::sigmoid<24>(ymd::math::fixed<24, int32_t>::from_bits(65536)).to_bits() == 8404991u);  // corner
    static_assert(ymd::math::sigmoid<24>(ymd::math::fixed<24, int32_t>::from_bits(65537)).to_bits() == 8404992u);  // corner
    static_assert(ymd::math::sigmoid<24>(ymd::math::fixed<24, int32_t>::from_bits(131071)).to_bits() == 8421375u);  // corner
    static_assert(ymd::math::sigmoid<24>(ymd::math::fixed<24, int32_t>::from_bits(131072)).to_bits() == 8421375u);  // corner
    static_assert(ymd::math::sigmoid<24>(ymd::math::fixed<24, int32_t>::from_bits(131073)).to_bits() == 8421376u);  // corner
    static_assert(ymd::math::sigmoid<24>(ymd::math::fixed<24, int32_t>::from_bits(262143)).to_bits() == 8454142u);  // corner
    static_assert(ymd::math::sigmoid<24>(ymd::math::fixed<24, int32_t>::from_bits(262144)).to_bits() == 8454142u);  // corner
    static_assert(ymd::math::sigmoid<24>(ymd::math::fixed<24, int32_t>::from_bits(262145)).to_bits() == 8454143u);  // corner
    static_assert(ymd::math::sigmoid<24>(ymd::math::fixed<24, int32_t>::from_bits(524287)).to_bits() == 8519669u);  // corner
    static_assert(ymd::math::sigmoid<24>(ymd::math::fixed<24, int32_t>::from_bits(524288)).to_bits() == 8519669u);  // corner
    static_assert(ymd::math::sigmoid<24>(ymd::math::fixed<24, int32_t>::from_bits(524289)).to_bits() == 8519669u);  // corner
    static_assert(ymd::math::sigmoid<24>(ymd::math::fixed<24, int32_t>::from_bits(1048575)).to_bits() == 8650666u);  // corner
    static_assert(ymd::math::sigmoid<24>(ymd::math::fixed<24, int32_t>::from_bits(1048576)).to_bits() == 8650666u);  // corner
    static_assert(ymd::math::sigmoid<24>(ymd::math::fixed<24, int32_t>::from_bits(1048577)).to_bits() == 8650666u);  // corner
    static_assert(ymd::math::sigmoid<24>(ymd::math::fixed<24, int32_t>::from_bits(2097151)).to_bits() == 8912214u);  // corner
    static_assert(ymd::math::sigmoid<24>(ymd::math::fixed<24, int32_t>::from_bits(2097152)).to_bits() == 8912214u);  // corner
    static_assert(ymd::math::sigmoid<24>(ymd::math::fixed<24, int32_t>::from_bits(2097153)).to_bits() == 8912214u);  // corner
    static_assert(ymd::math::sigmoid<24>(ymd::math::fixed<24, int32_t>::from_bits(4194303)).to_bits() == 9431756u);  // corner
    static_assert(ymd::math::sigmoid<24>(ymd::math::fixed<24, int32_t>::from_bits(4194304)).to_bits() == 9431756u);  // corner
    static_assert(ymd::math::sigmoid<24>(ymd::math::fixed<24, int32_t>::from_bits(4194305)).to_bits() == 9431756u);  // corner
    static_assert(ymd::math::sigmoid<24>(ymd::math::fixed<24, int32_t>::from_bits(8388607)).to_bits() == 10443134u);  // corner
    static_assert(ymd::math::sigmoid<24>(ymd::math::fixed<24, int32_t>::from_bits(8388608)).to_bits() == 10443134u);  // corner
    static_assert(ymd::math::sigmoid<24>(ymd::math::fixed<24, int32_t>::from_bits(8388609)).to_bits() == 10443134u);  // corner
    static_assert(ymd::math::sigmoid<24>(ymd::math::fixed<24, int32_t>::from_bits(11626610)).to_bits() == 11184261u);  // corner
    static_assert(ymd::math::sigmoid<24>(ymd::math::fixed<24, int32_t>::from_bits(11626611)).to_bits() == 11184261u);  // corner
    static_assert(ymd::math::sigmoid<24>(ymd::math::fixed<24, int32_t>::from_bits(81403557)).to_bits() == 16647160u);  // corner
    static_assert(ymd::math::sigmoid<24>(ymd::math::fixed<24, int32_t>::from_bits(81403558)).to_bits() == 16647160u);  // corner
    static_assert(ymd::math::sigmoid<24>(ymd::math::fixed<24, int32_t>::from_bits(81403559)).to_bits() == 16647160u);  // corner
    static_assert(ymd::math::artanh<24>(ymd::math::fixed<24, int32_t>::from_bits(-8388607)).to_bits() == -9215825);  // corner
    static_assert(ymd::math::artanh<24>(ymd::math::fixed<24, int32_t>::from_bits(-8388606)).to_bits() == -9215824);  // corner
    static_assert(ymd::math::artanh<24>(ymd::math::fixed<24, int32_t>::from_bits(-8388605)).to_bits() == -9215822);  // corner
    static_assert(ymd::math::artanh<24>(ymd::math::fixed<24, int32_t>::from_bits(-4194305)).to_bits() == -4285116);  // corner
    static_assert(ymd::math::artanh<24>(ymd::math::fixed<24, int32_t>::from_bits(-4194304)).to_bits() == -4285116);  // corner
    static_assert(ymd::math::artanh<24>(ymd::math::fixed<24, int32_t>::from_bits(-4194303)).to_bits() == -4285115);  // corner
    static_assert(ymd::math::artanh<24>(ymd::math::fixed<24, int32_t>::from_bits(-2097153)).to_bits() == -2108179);  // corner
    static_assert(ymd::math::artanh<24>(ymd::math::fixed<24, int32_t>::from_bits(-2097152)).to_bits() == -2108179);  // corner
    static_assert(ymd::math::artanh<24>(ymd::math::fixed<24, int32_t>::from_bits(-2097151)).to_bits() == -2108177);  // corner
    static_assert(ymd::math::artanh<24>(ymd::math::fixed<24, int32_t>::from_bits(-1048577)).to_bits() == -1049946);  // corner
    static_assert(ymd::math::artanh<24>(ymd::math::fixed<24, int32_t>::from_bits(-1048576)).to_bits() == -1049945);  // corner
    static_assert(ymd::math::artanh<24>(ymd::math::fixed<24, int32_t>::from_bits(-1048575)).to_bits() == -1049944);  // corner
    static_assert(ymd::math::artanh<24>(ymd::math::fixed<24, int32_t>::from_bits(-524289)).to_bits() == -524460);  // corner
    static_assert(ymd::math::artanh<24>(ymd::math::fixed<24, int32_t>::from_bits(-524288)).to_bits() == -524459);  // corner
    static_assert(ymd::math::artanh<24>(ymd::math::fixed<24, int32_t>::from_bits(-524287)).to_bits() == -524458);  // corner
    static_assert(ymd::math::artanh<24>(ymd::math::fixed<24, int32_t>::from_bits(-262145)).to_bits() == -262166);  // corner
    static_assert(ymd::math::artanh<24>(ymd::math::fixed<24, int32_t>::from_bits(-262144)).to_bits() == -262166);  // corner
    static_assert(ymd::math::artanh<24>(ymd::math::fixed<24, int32_t>::from_bits(-262143)).to_bits() == -262165);  // corner
    static_assert(ymd::math::artanh<24>(ymd::math::fixed<24, int32_t>::from_bits(-131073)).to_bits() == -131076);  // corner
    static_assert(ymd::math::artanh<24>(ymd::math::fixed<24, int32_t>::from_bits(-131072)).to_bits() == -131075);  // corner
    static_assert(ymd::math::artanh<24>(ymd::math::fixed<24, int32_t>::from_bits(-131071)).to_bits() == -131074);  // corner
    static_assert(ymd::math::artanh<24>(ymd::math::fixed<24, int32_t>::from_bits(-65537)).to_bits() == -65537);  // corner
    static_assert(ymd::math::artanh<24>(ymd::math::fixed<24, int32_t>::from_bits(-65536)).to_bits() == -65536);  // corner
    static_assert(ymd::math::artanh<24>(ymd::math::fixed<24, int32_t>::from_bits(-65535)).to_bits() == -65536);  // corner
    static_assert(ymd::math::artanh<24>(ymd::math::fixed<24, int32_t>::from_bits(-32769)).to_bits() == -32769);  // corner
    static_assert(ymd::math::artanh<24>(ymd::math::fixed<24, int32_t>::from_bits(-32768)).to_bits() == -32768);  // corner
    static_assert(ymd::math::artanh<24>(ymd::math::fixed<24, int32_t>::from_bits(-32767)).to_bits() == -32767);  // corner
    static_assert(ymd::math::artanh<24>(ymd::math::fixed<24, int32_t>::from_bits(-16385)).to_bits() == -16385);  // corner
    static_assert(ymd::math::artanh<24>(ymd::math::fixed<24, int32_t>::from_bits(-16384)).to_bits() == -16384);  // corner
    static_assert(ymd::math::artanh<24>(ymd::math::fixed<24, int32_t>::from_bits(-16383)).to_bits() == -16383);  // corner
    static_assert(ymd::math::artanh<24>(ymd::math::fixed<24, int32_t>::from_bits(-8193)).to_bits() == -8193);  // corner
    static_assert(ymd::math::artanh<24>(ymd::math::fixed<24, int32_t>::from_bits(-8192)).to_bits() == -8192);  // corner
    static_assert(ymd::math::artanh<24>(ymd::math::fixed<24, int32_t>::from_bits(-8191)).to_bits() == -8191);  // corner
    static_assert(ymd::math::artanh<24>(ymd::math::fixed<24, int32_t>::from_bits(-4097)).to_bits() == -4097);  // corner
    static_assert(ymd::math::artanh<24>(ymd::math::fixed<24, int32_t>::from_bits(-4096)).to_bits() == -4096);  // corner
    static_assert(ymd::math::artanh<24>(ymd::math::fixed<24, int32_t>::from_bits(-4095)).to_bits() == -4095);  // corner
    static_assert(ymd::math::artanh<24>(ymd::math::fixed<24, int32_t>::from_bits(-2049)).to_bits() == -2049);  // corner
    static_assert(ymd::math::artanh<24>(ymd::math::fixed<24, int32_t>::from_bits(-2048)).to_bits() == -2048);  // corner
    static_assert(ymd::math::artanh<24>(ymd::math::fixed<24, int32_t>::from_bits(-2047)).to_bits() == -2047);  // corner
    static_assert(ymd::math::artanh<24>(ymd::math::fixed<24, int32_t>::from_bits(-1025)).to_bits() == -1025);  // corner
    static_assert(ymd::math::artanh<24>(ymd::math::fixed<24, int32_t>::from_bits(-1024)).to_bits() == -1024);  // corner
    static_assert(ymd::math::artanh<24>(ymd::math::fixed<24, int32_t>::from_bits(-1023)).to_bits() == -1023);  // corner
    static_assert(ymd::math::artanh<24>(ymd::math::fixed<24, int32_t>::from_bits(-513)).to_bits() == -513);  // corner
    static_assert(ymd::math::artanh<24>(ymd::math::fixed<24, int32_t>::from_bits(-512)).to_bits() == -512);  // corner
    static_assert(ymd::math::artanh<24>(ymd::math::fixed<24, int32_t>::from_bits(-511)).to_bits() == -511);  // corner
    static_assert(ymd::math::artanh<24>(ymd::math::fixed<24, int32_t>::from_bits(-257)).to_bits() == -257);  // corner
    static_assert(ymd::math::artanh<24>(ymd::math::fixed<24, int32_t>::from_bits(-256)).to_bits() == -256);  // corner
    static_assert(ymd::math::artanh<24>(ymd::math::fixed<24, int32_t>::from_bits(-255)).to_bits() == -255);  // corner
    static_assert(ymd::math::artanh<24>(ymd::math::fixed<24, int32_t>::from_bits(-129)).to_bits() == -129);  // corner
    static_assert(ymd::math::artanh<24>(ymd::math::fixed<24, int32_t>::from_bits(-128)).to_bits() == -128);  // corner
    static_assert(ymd::math::artanh<24>(ymd::math::fixed<24, int32_t>::from_bits(-127)).to_bits() == -127);  // corner
    static_assert(ymd::math::artanh<24>(ymd::math::fixed<24, int32_t>::from_bits(-65)).to_bits() == -65);  // corner
    static_assert(ymd::math::artanh<24>(ymd::math::fixed<24, int32_t>::from_bits(-64)).to_bits() == -64);  // corner
    static_assert(ymd::math::artanh<24>(ymd::math::fixed<24, int32_t>::from_bits(-63)).to_bits() == -63);  // corner
    static_assert(ymd::math::artanh<24>(ymd::math::fixed<24, int32_t>::from_bits(-33)).to_bits() == -33);  // corner
    static_assert(ymd::math::artanh<24>(ymd::math::fixed<24, int32_t>::from_bits(-32)).to_bits() == -32);  // corner
    static_assert(ymd::math::artanh<24>(ymd::math::fixed<24, int32_t>::from_bits(-31)).to_bits() == -31);  // corner
    static_assert(ymd::math::artanh<24>(ymd::math::fixed<24, int32_t>::from_bits(-17)).to_bits() == -17);  // corner
    static_assert(ymd::math::artanh<24>(ymd::math::fixed<24, int32_t>::from_bits(-16)).to_bits() == -16);  // corner
    static_assert(ymd::math::artanh<24>(ymd::math::fixed<24, int32_t>::from_bits(-15)).to_bits() == -15);  // corner
    static_assert(ymd::math::artanh<24>(ymd::math::fixed<24, int32_t>::from_bits(-9)).to_bits() == -9);  // corner
    static_assert(ymd::math::artanh<24>(ymd::math::fixed<24, int32_t>::from_bits(-8)).to_bits() == -8);  // corner
    static_assert(ymd::math::artanh<24>(ymd::math::fixed<24, int32_t>::from_bits(-7)).to_bits() == -7);  // corner
    static_assert(ymd::math::artanh<24>(ymd::math::fixed<24, int32_t>::from_bits(-5)).to_bits() == -5);  // corner
    static_assert(ymd::math::artanh<24>(ymd::math::fixed<24, int32_t>::from_bits(-4)).to_bits() == -4);  // corner
    static_assert(ymd::math::artanh<24>(ymd::math::fixed<24, int32_t>::from_bits(-3)).to_bits() == -3);  // corner
    static_assert(ymd::math::artanh<24>(ymd::math::fixed<24, int32_t>::from_bits(-2)).to_bits() == -2);  // corner
    static_assert(ymd::math::artanh<24>(ymd::math::fixed<24, int32_t>::from_bits(-1)).to_bits() == -1);  // corner
    static_assert(ymd::math::artanh<24>(ymd::math::fixed<24, int32_t>::from_bits(0)).to_bits() == 0);  // corner
    static_assert(ymd::math::artanh<24>(ymd::math::fixed<24, int32_t>::from_bits(1)).to_bits() == 1);  // corner
    static_assert(ymd::math::artanh<24>(ymd::math::fixed<24, int32_t>::from_bits(2)).to_bits() == 2);  // corner
    static_assert(ymd::math::artanh<24>(ymd::math::fixed<24, int32_t>::from_bits(3)).to_bits() == 3);  // corner
    static_assert(ymd::math::artanh<24>(ymd::math::fixed<24, int32_t>::from_bits(4)).to_bits() == 4);  // corner
    static_assert(ymd::math::artanh<24>(ymd::math::fixed<24, int32_t>::from_bits(5)).to_bits() == 5);  // corner
    static_assert(ymd::math::artanh<24>(ymd::math::fixed<24, int32_t>::from_bits(7)).to_bits() == 7);  // corner
    static_assert(ymd::math::artanh<24>(ymd::math::fixed<24, int32_t>::from_bits(8)).to_bits() == 8);  // corner
    static_assert(ymd::math::artanh<24>(ymd::math::fixed<24, int32_t>::from_bits(9)).to_bits() == 9);  // corner
    static_assert(ymd::math::artanh<24>(ymd::math::fixed<24, int32_t>::from_bits(15)).to_bits() == 15);  // corner
    static_assert(ymd::math::artanh<24>(ymd::math::fixed<24, int32_t>::from_bits(16)).to_bits() == 16);  // corner
    static_assert(ymd::math::artanh<24>(ymd::math::fixed<24, int32_t>::from_bits(17)).to_bits() == 17);  // corner
    static_assert(ymd::math::artanh<24>(ymd::math::fixed<24, int32_t>::from_bits(31)).to_bits() == 31);  // corner
    static_assert(ymd::math::artanh<24>(ymd::math::fixed<24, int32_t>::from_bits(32)).to_bits() == 32);  // corner
    static_assert(ymd::math::artanh<24>(ymd::math::fixed<24, int32_t>::from_bits(33)).to_bits() == 33);  // corner
    static_assert(ymd::math::artanh<24>(ymd::math::fixed<24, int32_t>::from_bits(63)).to_bits() == 63);  // corner
    static_assert(ymd::math::artanh<24>(ymd::math::fixed<24, int32_t>::from_bits(64)).to_bits() == 64);  // corner
    static_assert(ymd::math::artanh<24>(ymd::math::fixed<24, int32_t>::from_bits(65)).to_bits() == 65);  // corner
    static_assert(ymd::math::artanh<24>(ymd::math::fixed<24, int32_t>::from_bits(127)).to_bits() == 127);  // corner
    static_assert(ymd::math::artanh<24>(ymd::math::fixed<24, int32_t>::from_bits(128)).to_bits() == 128);  // corner
    static_assert(ymd::math::artanh<24>(ymd::math::fixed<24, int32_t>::from_bits(129)).to_bits() == 129);  // corner
    static_assert(ymd::math::artanh<24>(ymd::math::fixed<24, int32_t>::from_bits(255)).to_bits() == 255);  // corner
    static_assert(ymd::math::artanh<24>(ymd::math::fixed<24, int32_t>::from_bits(256)).to_bits() == 256);  // corner
    static_assert(ymd::math::artanh<24>(ymd::math::fixed<24, int32_t>::from_bits(257)).to_bits() == 257);  // corner
    static_assert(ymd::math::artanh<24>(ymd::math::fixed<24, int32_t>::from_bits(511)).to_bits() == 511);  // corner
    static_assert(ymd::math::artanh<24>(ymd::math::fixed<24, int32_t>::from_bits(512)).to_bits() == 512);  // corner
    static_assert(ymd::math::artanh<24>(ymd::math::fixed<24, int32_t>::from_bits(513)).to_bits() == 513);  // corner
    static_assert(ymd::math::artanh<24>(ymd::math::fixed<24, int32_t>::from_bits(1023)).to_bits() == 1023);  // corner
    static_assert(ymd::math::artanh<24>(ymd::math::fixed<24, int32_t>::from_bits(1024)).to_bits() == 1024);  // corner
    static_assert(ymd::math::artanh<24>(ymd::math::fixed<24, int32_t>::from_bits(1025)).to_bits() == 1025);  // corner
    static_assert(ymd::math::artanh<24>(ymd::math::fixed<24, int32_t>::from_bits(2047)).to_bits() == 2047);  // corner
    static_assert(ymd::math::artanh<24>(ymd::math::fixed<24, int32_t>::from_bits(2048)).to_bits() == 2048);  // corner
    static_assert(ymd::math::artanh<24>(ymd::math::fixed<24, int32_t>::from_bits(2049)).to_bits() == 2049);  // corner
    static_assert(ymd::math::artanh<24>(ymd::math::fixed<24, int32_t>::from_bits(4095)).to_bits() == 4095);  // corner
    static_assert(ymd::math::artanh<24>(ymd::math::fixed<24, int32_t>::from_bits(4096)).to_bits() == 4096);  // corner
    static_assert(ymd::math::artanh<24>(ymd::math::fixed<24, int32_t>::from_bits(4097)).to_bits() == 4097);  // corner
    static_assert(ymd::math::artanh<24>(ymd::math::fixed<24, int32_t>::from_bits(8191)).to_bits() == 8191);  // corner
    static_assert(ymd::math::artanh<24>(ymd::math::fixed<24, int32_t>::from_bits(8192)).to_bits() == 8192);  // corner
    static_assert(ymd::math::artanh<24>(ymd::math::fixed<24, int32_t>::from_bits(8193)).to_bits() == 8193);  // corner
    static_assert(ymd::math::artanh<24>(ymd::math::fixed<24, int32_t>::from_bits(16383)).to_bits() == 16383);  // corner
    static_assert(ymd::math::artanh<24>(ymd::math::fixed<24, int32_t>::from_bits(16384)).to_bits() == 16384);  // corner
    static_assert(ymd::math::artanh<24>(ymd::math::fixed<24, int32_t>::from_bits(16385)).to_bits() == 16385);  // corner
    static_assert(ymd::math::artanh<24>(ymd::math::fixed<24, int32_t>::from_bits(32767)).to_bits() == 32767);  // corner
    static_assert(ymd::math::artanh<24>(ymd::math::fixed<24, int32_t>::from_bits(32768)).to_bits() == 32768);  // corner
    static_assert(ymd::math::artanh<24>(ymd::math::fixed<24, int32_t>::from_bits(32769)).to_bits() == 32769);  // corner
    static_assert(ymd::math::artanh<24>(ymd::math::fixed<24, int32_t>::from_bits(65535)).to_bits() == 65535);  // corner
    static_assert(ymd::math::artanh<24>(ymd::math::fixed<24, int32_t>::from_bits(65536)).to_bits() == 65536);  // corner
    static_assert(ymd::math::artanh<24>(ymd::math::fixed<24, int32_t>::from_bits(65537)).to_bits() == 65537);  // corner
    static_assert(ymd::math::artanh<24>(ymd::math::fixed<24, int32_t>::from_bits(131071)).to_bits() == 131074);  // corner
    static_assert(ymd::math::artanh<24>(ymd::math::fixed<24, int32_t>::from_bits(131072)).to_bits() == 131075);  // corner
    static_assert(ymd::math::artanh<24>(ymd::math::fixed<24, int32_t>::from_bits(131073)).to_bits() == 131076);  // corner
    static_assert(ymd::math::artanh<24>(ymd::math::fixed<24, int32_t>::from_bits(262143)).to_bits() == 262164);  // corner
    static_assert(ymd::math::artanh<24>(ymd::math::fixed<24, int32_t>::from_bits(262144)).to_bits() == 262165);  // corner
    static_assert(ymd::math::artanh<24>(ymd::math::fixed<24, int32_t>::from_bits(262145)).to_bits() == 262166);  // corner
    static_assert(ymd::math::artanh<24>(ymd::math::fixed<24, int32_t>::from_bits(524287)).to_bits() == 524457);  // corner
    static_assert(ymd::math::artanh<24>(ymd::math::fixed<24, int32_t>::from_bits(524288)).to_bits() == 524459);  // corner
    static_assert(ymd::math::artanh<24>(ymd::math::fixed<24, int32_t>::from_bits(524289)).to_bits() == 524460);  // corner
    static_assert(ymd::math::artanh<24>(ymd::math::fixed<24, int32_t>::from_bits(1048575)).to_bits() == 1049943);  // corner
    static_assert(ymd::math::artanh<24>(ymd::math::fixed<24, int32_t>::from_bits(1048576)).to_bits() == 1049944);  // corner
    static_assert(ymd::math::artanh<24>(ymd::math::fixed<24, int32_t>::from_bits(1048577)).to_bits() == 1049945);  // corner
    static_assert(ymd::math::artanh<24>(ymd::math::fixed<24, int32_t>::from_bits(2097151)).to_bits() == 2108177);  // corner
    static_assert(ymd::math::artanh<24>(ymd::math::fixed<24, int32_t>::from_bits(2097152)).to_bits() == 2108178);  // corner
    static_assert(ymd::math::artanh<24>(ymd::math::fixed<24, int32_t>::from_bits(2097153)).to_bits() == 2108179);  // corner
    static_assert(ymd::math::artanh<24>(ymd::math::fixed<24, int32_t>::from_bits(4194303)).to_bits() == 4285114);  // corner
    static_assert(ymd::math::artanh<24>(ymd::math::fixed<24, int32_t>::from_bits(4194304)).to_bits() == 4285115);  // corner
    static_assert(ymd::math::artanh<24>(ymd::math::fixed<24, int32_t>::from_bits(4194305)).to_bits() == 4285116);  // corner
    static_assert(ymd::math::artanh<24>(ymd::math::fixed<24, int32_t>::from_bits(8388605)).to_bits() == 9215823);  // corner
    static_assert(ymd::math::artanh<24>(ymd::math::fixed<24, int32_t>::from_bits(8388606)).to_bits() == 9215824);  // corner
    static_assert(ymd::math::artanh<24>(ymd::math::fixed<24, int32_t>::from_bits(8388607)).to_bits() == 9215826);  // corner
    static_assert(ymd::math::arsinh<24>(ymd::math::fixed<24, int32_t>::from_bits(-65536)).to_bits() == -65535);  // corner
    static_assert(ymd::math::arsinh<24>(ymd::math::fixed<24, int32_t>::from_bits(-65535)).to_bits() == -65533);  // corner
    static_assert(ymd::math::arsinh<24>(ymd::math::fixed<24, int32_t>::from_bits(-65534)).to_bits() == -65532);  // corner
    static_assert(ymd::math::arsinh<24>(ymd::math::fixed<24, int32_t>::from_bits(-32769)).to_bits() == -32768);  // corner
    static_assert(ymd::math::arsinh<24>(ymd::math::fixed<24, int32_t>::from_bits(-32768)).to_bits() == -32767);  // corner
    static_assert(ymd::math::arsinh<24>(ymd::math::fixed<24, int32_t>::from_bits(-32767)).to_bits() == -32765);  // corner
    static_assert(ymd::math::arsinh<24>(ymd::math::fixed<24, int32_t>::from_bits(-16385)).to_bits() == -16384);  // corner
    static_assert(ymd::math::arsinh<24>(ymd::math::fixed<24, int32_t>::from_bits(-16384)).to_bits() == -16383);  // corner
    static_assert(ymd::math::arsinh<24>(ymd::math::fixed<24, int32_t>::from_bits(-16383)).to_bits() == -16382);  // corner
    static_assert(ymd::math::arsinh<24>(ymd::math::fixed<24, int32_t>::from_bits(-8193)).to_bits() == -8192);  // corner
    static_assert(ymd::math::arsinh<24>(ymd::math::fixed<24, int32_t>::from_bits(-8192)).to_bits() == -8191);  // corner
    static_assert(ymd::math::arsinh<24>(ymd::math::fixed<24, int32_t>::from_bits(-8191)).to_bits() == -8191);  // corner
    static_assert(ymd::math::arsinh<24>(ymd::math::fixed<24, int32_t>::from_bits(-4097)).to_bits() == -4096);  // corner
    static_assert(ymd::math::arsinh<24>(ymd::math::fixed<24, int32_t>::from_bits(-4096)).to_bits() == -4095);  // corner
    static_assert(ymd::math::arsinh<24>(ymd::math::fixed<24, int32_t>::from_bits(-4095)).to_bits() == -4094);  // corner
    static_assert(ymd::math::arsinh<24>(ymd::math::fixed<24, int32_t>::from_bits(-2049)).to_bits() == -2048);  // corner
    static_assert(ymd::math::arsinh<24>(ymd::math::fixed<24, int32_t>::from_bits(-2048)).to_bits() == -2047);  // corner
    static_assert(ymd::math::arsinh<24>(ymd::math::fixed<24, int32_t>::from_bits(-2047)).to_bits() == -2046);  // corner
    static_assert(ymd::math::arsinh<24>(ymd::math::fixed<24, int32_t>::from_bits(-1025)).to_bits() == -1024);  // corner
    static_assert(ymd::math::arsinh<24>(ymd::math::fixed<24, int32_t>::from_bits(-1024)).to_bits() == -1023);  // corner
    static_assert(ymd::math::arsinh<24>(ymd::math::fixed<24, int32_t>::from_bits(-1023)).to_bits() == -1022);  // corner
    static_assert(ymd::math::arsinh<24>(ymd::math::fixed<24, int32_t>::from_bits(-513)).to_bits() == -512);  // corner
    static_assert(ymd::math::arsinh<24>(ymd::math::fixed<24, int32_t>::from_bits(-512)).to_bits() == -511);  // corner
    static_assert(ymd::math::arsinh<24>(ymd::math::fixed<24, int32_t>::from_bits(-511)).to_bits() == -510);  // corner
    static_assert(ymd::math::arsinh<24>(ymd::math::fixed<24, int32_t>::from_bits(-257)).to_bits() == -256);  // corner
    static_assert(ymd::math::arsinh<24>(ymd::math::fixed<24, int32_t>::from_bits(-256)).to_bits() == -255);  // corner
    static_assert(ymd::math::arsinh<24>(ymd::math::fixed<24, int32_t>::from_bits(-255)).to_bits() == -254);  // corner
    static_assert(ymd::math::arsinh<24>(ymd::math::fixed<24, int32_t>::from_bits(-129)).to_bits() == -128);  // corner
    static_assert(ymd::math::arsinh<24>(ymd::math::fixed<24, int32_t>::from_bits(-128)).to_bits() == -127);  // corner
    static_assert(ymd::math::arsinh<24>(ymd::math::fixed<24, int32_t>::from_bits(-127)).to_bits() == -126);  // corner
    static_assert(ymd::math::arsinh<24>(ymd::math::fixed<24, int32_t>::from_bits(-65)).to_bits() == -64);  // corner
    static_assert(ymd::math::arsinh<24>(ymd::math::fixed<24, int32_t>::from_bits(-64)).to_bits() == -63);  // corner
    static_assert(ymd::math::arsinh<24>(ymd::math::fixed<24, int32_t>::from_bits(-63)).to_bits() == -62);  // corner
    static_assert(ymd::math::arsinh<24>(ymd::math::fixed<24, int32_t>::from_bits(-33)).to_bits() == -32);  // corner
    static_assert(ymd::math::arsinh<24>(ymd::math::fixed<24, int32_t>::from_bits(-32)).to_bits() == -31);  // corner
    static_assert(ymd::math::arsinh<24>(ymd::math::fixed<24, int32_t>::from_bits(-31)).to_bits() == -30);  // corner
    static_assert(ymd::math::arsinh<24>(ymd::math::fixed<24, int32_t>::from_bits(-17)).to_bits() == -16);  // corner
    static_assert(ymd::math::arsinh<24>(ymd::math::fixed<24, int32_t>::from_bits(-16)).to_bits() == -15);  // corner
    static_assert(ymd::math::arsinh<24>(ymd::math::fixed<24, int32_t>::from_bits(-15)).to_bits() == -14);  // corner
    static_assert(ymd::math::arsinh<24>(ymd::math::fixed<24, int32_t>::from_bits(-9)).to_bits() == -8);  // corner
    static_assert(ymd::math::arsinh<24>(ymd::math::fixed<24, int32_t>::from_bits(-8)).to_bits() == -7);  // corner
    static_assert(ymd::math::arsinh<24>(ymd::math::fixed<24, int32_t>::from_bits(-7)).to_bits() == -6);  // corner
    static_assert(ymd::math::arsinh<24>(ymd::math::fixed<24, int32_t>::from_bits(-5)).to_bits() == -4);  // corner
    static_assert(ymd::math::arsinh<24>(ymd::math::fixed<24, int32_t>::from_bits(-4)).to_bits() == -3);  // corner
    static_assert(ymd::math::arsinh<24>(ymd::math::fixed<24, int32_t>::from_bits(-3)).to_bits() == -2);  // corner
    static_assert(ymd::math::arsinh<24>(ymd::math::fixed<24, int32_t>::from_bits(-2)).to_bits() == -1);  // corner
    static_assert(ymd::math::arsinh<24>(ymd::math::fixed<24, int32_t>::from_bits(-1)).to_bits() == 0);  // corner
    static_assert(ymd::math::arsinh<24>(ymd::math::fixed<24, int32_t>::from_bits(0)).to_bits() == 0);  // corner
    static_assert(ymd::math::arsinh<24>(ymd::math::fixed<24, int32_t>::from_bits(1)).to_bits() == 0);  // corner
    static_assert(ymd::math::arsinh<24>(ymd::math::fixed<24, int32_t>::from_bits(2)).to_bits() == 1);  // corner
    static_assert(ymd::math::arsinh<24>(ymd::math::fixed<24, int32_t>::from_bits(3)).to_bits() == 2);  // corner
    static_assert(ymd::math::arsinh<24>(ymd::math::fixed<24, int32_t>::from_bits(4)).to_bits() == 3);  // corner
    static_assert(ymd::math::arsinh<24>(ymd::math::fixed<24, int32_t>::from_bits(5)).to_bits() == 4);  // corner
    static_assert(ymd::math::arsinh<24>(ymd::math::fixed<24, int32_t>::from_bits(7)).to_bits() == 6);  // corner
    static_assert(ymd::math::arsinh<24>(ymd::math::fixed<24, int32_t>::from_bits(8)).to_bits() == 7);  // corner
    static_assert(ymd::math::arsinh<24>(ymd::math::fixed<24, int32_t>::from_bits(9)).to_bits() == 8);  // corner
    static_assert(ymd::math::arsinh<24>(ymd::math::fixed<24, int32_t>::from_bits(15)).to_bits() == 14);  // corner
    static_assert(ymd::math::arsinh<24>(ymd::math::fixed<24, int32_t>::from_bits(16)).to_bits() == 15);  // corner
    static_assert(ymd::math::arsinh<24>(ymd::math::fixed<24, int32_t>::from_bits(17)).to_bits() == 16);  // corner
    static_assert(ymd::math::arsinh<24>(ymd::math::fixed<24, int32_t>::from_bits(31)).to_bits() == 30);  // corner
    static_assert(ymd::math::arsinh<24>(ymd::math::fixed<24, int32_t>::from_bits(32)).to_bits() == 31);  // corner
    static_assert(ymd::math::arsinh<24>(ymd::math::fixed<24, int32_t>::from_bits(33)).to_bits() == 32);  // corner
    static_assert(ymd::math::arsinh<24>(ymd::math::fixed<24, int32_t>::from_bits(63)).to_bits() == 62);  // corner
    static_assert(ymd::math::arsinh<24>(ymd::math::fixed<24, int32_t>::from_bits(64)).to_bits() == 63);  // corner
    static_assert(ymd::math::arsinh<24>(ymd::math::fixed<24, int32_t>::from_bits(65)).to_bits() == 64);  // corner
    static_assert(ymd::math::arsinh<24>(ymd::math::fixed<24, int32_t>::from_bits(127)).to_bits() == 126);  // corner
    static_assert(ymd::math::arsinh<24>(ymd::math::fixed<24, int32_t>::from_bits(128)).to_bits() == 127);  // corner
    static_assert(ymd::math::arsinh<24>(ymd::math::fixed<24, int32_t>::from_bits(129)).to_bits() == 128);  // corner
    static_assert(ymd::math::arsinh<24>(ymd::math::fixed<24, int32_t>::from_bits(255)).to_bits() == 254);  // corner
    static_assert(ymd::math::arsinh<24>(ymd::math::fixed<24, int32_t>::from_bits(256)).to_bits() == 255);  // corner
    static_assert(ymd::math::arsinh<24>(ymd::math::fixed<24, int32_t>::from_bits(257)).to_bits() == 256);  // corner
    static_assert(ymd::math::arsinh<24>(ymd::math::fixed<24, int32_t>::from_bits(511)).to_bits() == 510);  // corner
    static_assert(ymd::math::arsinh<24>(ymd::math::fixed<24, int32_t>::from_bits(512)).to_bits() == 511);  // corner
    static_assert(ymd::math::arsinh<24>(ymd::math::fixed<24, int32_t>::from_bits(513)).to_bits() == 512);  // corner
    static_assert(ymd::math::arsinh<24>(ymd::math::fixed<24, int32_t>::from_bits(1023)).to_bits() == 1022);  // corner
    static_assert(ymd::math::arsinh<24>(ymd::math::fixed<24, int32_t>::from_bits(1024)).to_bits() == 1023);  // corner
    static_assert(ymd::math::arsinh<24>(ymd::math::fixed<24, int32_t>::from_bits(1025)).to_bits() == 1024);  // corner
    static_assert(ymd::math::arsinh<24>(ymd::math::fixed<24, int32_t>::from_bits(2047)).to_bits() == 2046);  // corner
    static_assert(ymd::math::arsinh<24>(ymd::math::fixed<24, int32_t>::from_bits(2048)).to_bits() == 2047);  // corner
    static_assert(ymd::math::arsinh<24>(ymd::math::fixed<24, int32_t>::from_bits(2049)).to_bits() == 2048);  // corner
    static_assert(ymd::math::arsinh<24>(ymd::math::fixed<24, int32_t>::from_bits(4095)).to_bits() == 4094);  // corner
    static_assert(ymd::math::arsinh<24>(ymd::math::fixed<24, int32_t>::from_bits(4096)).to_bits() == 4095);  // corner
    static_assert(ymd::math::arsinh<24>(ymd::math::fixed<24, int32_t>::from_bits(4097)).to_bits() == 4096);  // corner
    static_assert(ymd::math::arsinh<24>(ymd::math::fixed<24, int32_t>::from_bits(8191)).to_bits() == 8191);  // corner
    static_assert(ymd::math::arsinh<24>(ymd::math::fixed<24, int32_t>::from_bits(8192)).to_bits() == 8191);  // corner
    static_assert(ymd::math::arsinh<24>(ymd::math::fixed<24, int32_t>::from_bits(8193)).to_bits() == 8192);  // corner
    static_assert(ymd::math::arsinh<24>(ymd::math::fixed<24, int32_t>::from_bits(16383)).to_bits() == 16382);  // corner
    static_assert(ymd::math::arsinh<24>(ymd::math::fixed<24, int32_t>::from_bits(16384)).to_bits() == 16383);  // corner
    static_assert(ymd::math::arsinh<24>(ymd::math::fixed<24, int32_t>::from_bits(16385)).to_bits() == 16384);  // corner
    static_assert(ymd::math::arsinh<24>(ymd::math::fixed<24, int32_t>::from_bits(32767)).to_bits() == 32765);  // corner
    static_assert(ymd::math::arsinh<24>(ymd::math::fixed<24, int32_t>::from_bits(32768)).to_bits() == 32767);  // corner
    static_assert(ymd::math::arsinh<24>(ymd::math::fixed<24, int32_t>::from_bits(32769)).to_bits() == 32768);  // corner
    static_assert(ymd::math::arsinh<24>(ymd::math::fixed<24, int32_t>::from_bits(65534)).to_bits() == 65532);  // corner
    static_assert(ymd::math::arsinh<24>(ymd::math::fixed<24, int32_t>::from_bits(65535)).to_bits() == 65533);  // corner
    static_assert(ymd::math::arsinh<24>(ymd::math::fixed<24, int32_t>::from_bits(65536)).to_bits() == 65535);  // corner


// ============ 派生<8> bomb ============
// ---- sinh<8>（64 点，域 [-4081, 4081]）----
    static_assert(ymd::math::sinh<8>(ymd::math::fixed<8, int32_t>::from_bits(-2171)).to_bits() == -616923);  // bomb
    static_assert(ymd::math::sinh<8>(ymd::math::fixed<8, int32_t>::from_bits(546)).to_bits() == 1065);  // bomb
    static_assert(ymd::math::sinh<8>(ymd::math::fixed<8, int32_t>::from_bits(3198)).to_bits() == 34079881);  // bomb
    static_assert(ymd::math::sinh<8>(ymd::math::fixed<8, int32_t>::from_bits(-1835)).to_bits() == -166043);  // bomb
    static_assert(ymd::math::sinh<8>(ymd::math::fixed<8, int32_t>::from_bits(416)).to_bits() == 624);  // bomb
    static_assert(ymd::math::sinh<8>(ymd::math::fixed<8, int32_t>::from_bits(-475)).to_bits() == -798);  // bomb
    static_assert(ymd::math::sinh<8>(ymd::math::fixed<8, int32_t>::from_bits(-3787)).to_bits() == -340184615);  // bomb
    static_assert(ymd::math::sinh<8>(ymd::math::fixed<8, int32_t>::from_bits(1920)).to_bits() == 231430);  // bomb
    static_assert(ymd::math::sinh<8>(ymd::math::fixed<8, int32_t>::from_bits(3803)).to_bits() == 362124638);  // bomb
    static_assert(ymd::math::sinh<8>(ymd::math::fixed<8, int32_t>::from_bits(-721)).to_bits() == -2132);  // bomb
    static_assert(ymd::math::sinh<8>(ymd::math::fixed<8, int32_t>::from_bits(-2352)).to_bits() == -1251096);  // bomb
    static_assert(ymd::math::sinh<8>(ymd::math::fixed<8, int32_t>::from_bits(430)).to_bits() == 662);  // bomb
    static_assert(ymd::math::sinh<8>(ymd::math::fixed<8, int32_t>::from_bits(-3434)).to_bits() == -85676811);  // bomb
    static_assert(ymd::math::sinh<8>(ymd::math::fixed<8, int32_t>::from_bits(2110)).to_bits() == 486123);  // bomb
    static_assert(ymd::math::sinh<8>(ymd::math::fixed<8, int32_t>::from_bits(1662)).to_bits() == 84476);  // bomb
    static_assert(ymd::math::sinh<8>(ymd::math::fixed<8, int32_t>::from_bits(3373)).to_bits() == 67511703);  // bomb
    static_assert(ymd::math::sinh<8>(ymd::math::fixed<8, int32_t>::from_bits(-3892)).to_bits() == -512676328);  // bomb
    static_assert(ymd::math::sinh<8>(ymd::math::fixed<8, int32_t>::from_bits(42)).to_bits() == 42);  // bomb
    static_assert(ymd::math::sinh<8>(ymd::math::fixed<8, int32_t>::from_bits(-2185)).to_bits() == -651600);  // bomb
    static_assert(ymd::math::sinh<8>(ymd::math::fixed<8, int32_t>::from_bits(-3424)).to_bits() == -82394584);  // bomb
    static_assert(ymd::math::sinh<8>(ymd::math::fixed<8, int32_t>::from_bits(2254)).to_bits() == 853173);  // bomb
    static_assert(ymd::math::sinh<8>(ymd::math::fixed<8, int32_t>::from_bits(2701)).to_bits() == 4890531);  // bomb
    static_assert(ymd::math::sinh<8>(ymd::math::fixed<8, int32_t>::from_bits(-3835)).to_bits() == -410340973);  // bomb
    static_assert(ymd::math::sinh<8>(ymd::math::fixed<8, int32_t>::from_bits(-1221)).to_bits() == -15085);  // bomb
    static_assert(ymd::math::sinh<8>(ymd::math::fixed<8, int32_t>::from_bits(-3449)).to_bits() == -90846926);  // bomb
    static_assert(ymd::math::sinh<8>(ymd::math::fixed<8, int32_t>::from_bits(-2279)).to_bits() == -940695);  // bomb
    static_assert(ymd::math::sinh<8>(ymd::math::fixed<8, int32_t>::from_bits(-2051)).to_bits() == -386060);  // bomb
    static_assert(ymd::math::sinh<8>(ymd::math::fixed<8, int32_t>::from_bits(527)).to_bits() == 987);  // bomb
    static_assert(ymd::math::sinh<8>(ymd::math::fixed<8, int32_t>::from_bits(-3116)).to_bits() == -24739341);  // bomb
    static_assert(ymd::math::sinh<8>(ymd::math::fixed<8, int32_t>::from_bits(-1840)).to_bits() == -169318);  // bomb
    static_assert(ymd::math::sinh<8>(ymd::math::fixed<8, int32_t>::from_bits(3535)).to_bits() == 127117703);  // bomb
    static_assert(ymd::math::sinh<8>(ymd::math::fixed<8, int32_t>::from_bits(-1455)).to_bits() == -37633);  // bomb
    static_assert(ymd::math::sinh<8>(ymd::math::fixed<8, int32_t>::from_bits(-2678)).to_bits() == -4470308);  // bomb
    static_assert(ymd::math::sinh<8>(ymd::math::fixed<8, int32_t>::from_bits(-3044)).to_bits() == -18674234);  // bomb
    static_assert(ymd::math::sinh<8>(ymd::math::fixed<8, int32_t>::from_bits(1764)).to_bits() == 125826);  // bomb
    static_assert(ymd::math::sinh<8>(ymd::math::fixed<8, int32_t>::from_bits(507)).to_bits() == 909);  // bomb
    static_assert(ymd::math::sinh<8>(ymd::math::fixed<8, int32_t>::from_bits(1117)).to_bits() == 10048);  // bomb
    static_assert(ymd::math::sinh<8>(ymd::math::fixed<8, int32_t>::from_bits(-3322)).to_bits() == -55317107);  // bomb
    static_assert(ymd::math::sinh<8>(ymd::math::fixed<8, int32_t>::from_bits(-1212)).to_bits() == -14564);  // bomb
    static_assert(ymd::math::sinh<8>(ymd::math::fixed<8, int32_t>::from_bits(3516)).to_bits() == 118024792);  // bomb
    static_assert(ymd::math::sinh<8>(ymd::math::fixed<8, int32_t>::from_bits(55)).to_bits() == 55);  // bomb
    static_assert(ymd::math::sinh<8>(ymd::math::fixed<8, int32_t>::from_bits(-751)).to_bits() == -2399);  // bomb
    static_assert(ymd::math::sinh<8>(ymd::math::fixed<8, int32_t>::from_bits(1152)).to_bits() == 11521);  // bomb
    static_assert(ymd::math::sinh<8>(ymd::math::fixed<8, int32_t>::from_bits(-492)).to_bits() == -855);  // bomb
    static_assert(ymd::math::sinh<8>(ymd::math::fixed<8, int32_t>::from_bits(898)).to_bits() == 4268);  // bomb
    static_assert(ymd::math::sinh<8>(ymd::math::fixed<8, int32_t>::from_bits(-3994)).to_bits() == -763629104);  // bomb
    static_assert(ymd::math::sinh<8>(ymd::math::fixed<8, int32_t>::from_bits(2958)).to_bits() == 13345873);  // bomb
    static_assert(ymd::math::sinh<8>(ymd::math::fixed<8, int32_t>::from_bits(-1463)).to_bits() == -38827);  // bomb
    static_assert(ymd::math::sinh<8>(ymd::math::fixed<8, int32_t>::from_bits(-2132)).to_bits() == -529747);  // bomb
    static_assert(ymd::math::sinh<8>(ymd::math::fixed<8, int32_t>::from_bits(3592)).to_bits() == 158819717);  // bomb
    static_assert(ymd::math::sinh<8>(ymd::math::fixed<8, int32_t>::from_bits(-1396)).to_bits() == -29886);  // bomb
    static_assert(ymd::math::sinh<8>(ymd::math::fixed<8, int32_t>::from_bits(3866)).to_bits() == 463164464);  // bomb
    static_assert(ymd::math::sinh<8>(ymd::math::fixed<8, int32_t>::from_bits(-3598)).to_bits() == -162586018);  // bomb
    static_assert(ymd::math::sinh<8>(ymd::math::fixed<8, int32_t>::from_bits(-3209)).to_bits() == -35576167);  // bomb
    static_assert(ymd::math::sinh<8>(ymd::math::fixed<8, int32_t>::from_bits(2261)).to_bits() == 876824);  // bomb
    static_assert(ymd::math::sinh<8>(ymd::math::fixed<8, int32_t>::from_bits(-1041)).to_bits() == -7466);  // bomb
    static_assert(ymd::math::sinh<8>(ymd::math::fixed<8, int32_t>::from_bits(1298)).to_bits() == 20380);  // bomb
    static_assert(ymd::math::sinh<8>(ymd::math::fixed<8, int32_t>::from_bits(1951)).to_bits() == 261222);  // bomb
    static_assert(ymd::math::sinh<8>(ymd::math::fixed<8, int32_t>::from_bits(-2047)).to_bits() == -380075);  // bomb
    static_assert(ymd::math::sinh<8>(ymd::math::fixed<8, int32_t>::from_bits(3919)).to_bits() == 569702022);  // bomb
    static_assert(ymd::math::sinh<8>(ymd::math::fixed<8, int32_t>::from_bits(171)).to_bits() == 184);  // bomb
    static_assert(ymd::math::sinh<8>(ymd::math::fixed<8, int32_t>::from_bits(-2648)).to_bits() == -3975974);  // bomb
    static_assert(ymd::math::sinh<8>(ymd::math::fixed<8, int32_t>::from_bits(-764)).to_bits() == -2524);  // bomb
    static_assert(ymd::math::sinh<8>(ymd::math::fixed<8, int32_t>::from_bits(107)).to_bits() == 110);  // bomb
// ---- cosh<8>（64 点，域 [-4081, 4081]）----
    static_assert(ymd::math::cosh<8>(ymd::math::fixed<8, int32_t>::from_bits(-2171)).to_bits() == 616923u);  // bomb
    static_assert(ymd::math::cosh<8>(ymd::math::fixed<8, int32_t>::from_bits(546)).to_bits() == 1095u);  // bomb
    static_assert(ymd::math::cosh<8>(ymd::math::fixed<8, int32_t>::from_bits(3198)).to_bits() == 34079881u);  // bomb
    static_assert(ymd::math::cosh<8>(ymd::math::fixed<8, int32_t>::from_bits(-1835)).to_bits() == 166043u);  // bomb
    static_assert(ymd::math::cosh<8>(ymd::math::fixed<8, int32_t>::from_bits(416)).to_bits() == 675u);  // bomb
    static_assert(ymd::math::cosh<8>(ymd::math::fixed<8, int32_t>::from_bits(-475)).to_bits() == 838u);  // bomb
    static_assert(ymd::math::cosh<8>(ymd::math::fixed<8, int32_t>::from_bits(-3787)).to_bits() == 340184615u);  // bomb
    static_assert(ymd::math::cosh<8>(ymd::math::fixed<8, int32_t>::from_bits(1920)).to_bits() == 231430u);  // bomb
    static_assert(ymd::math::cosh<8>(ymd::math::fixed<8, int32_t>::from_bits(3803)).to_bits() == 362124638u);  // bomb
    static_assert(ymd::math::cosh<8>(ymd::math::fixed<8, int32_t>::from_bits(-721)).to_bits() == 2148u);  // bomb
    static_assert(ymd::math::cosh<8>(ymd::math::fixed<8, int32_t>::from_bits(-2352)).to_bits() == 1251096u);  // bomb
    static_assert(ymd::math::cosh<8>(ymd::math::fixed<8, int32_t>::from_bits(430)).to_bits() == 710u);  // bomb
    static_assert(ymd::math::cosh<8>(ymd::math::fixed<8, int32_t>::from_bits(-3434)).to_bits() == 85676811u);  // bomb
    static_assert(ymd::math::cosh<8>(ymd::math::fixed<8, int32_t>::from_bits(2110)).to_bits() == 486123u);  // bomb
    static_assert(ymd::math::cosh<8>(ymd::math::fixed<8, int32_t>::from_bits(1662)).to_bits() == 84476u);  // bomb
    static_assert(ymd::math::cosh<8>(ymd::math::fixed<8, int32_t>::from_bits(3373)).to_bits() == 67511703u);  // bomb
    static_assert(ymd::math::cosh<8>(ymd::math::fixed<8, int32_t>::from_bits(-3892)).to_bits() == 512676328u);  // bomb
    static_assert(ymd::math::cosh<8>(ymd::math::fixed<8, int32_t>::from_bits(42)).to_bits() == 260u);  // bomb
    static_assert(ymd::math::cosh<8>(ymd::math::fixed<8, int32_t>::from_bits(-2185)).to_bits() == 651600u);  // bomb
    static_assert(ymd::math::cosh<8>(ymd::math::fixed<8, int32_t>::from_bits(-3424)).to_bits() == 82394584u);  // bomb
    static_assert(ymd::math::cosh<8>(ymd::math::fixed<8, int32_t>::from_bits(2254)).to_bits() == 853173u);  // bomb
    static_assert(ymd::math::cosh<8>(ymd::math::fixed<8, int32_t>::from_bits(2701)).to_bits() == 4890531u);  // bomb
    static_assert(ymd::math::cosh<8>(ymd::math::fixed<8, int32_t>::from_bits(-3835)).to_bits() == 410340973u);  // bomb
    static_assert(ymd::math::cosh<8>(ymd::math::fixed<8, int32_t>::from_bits(-1221)).to_bits() == 15088u);  // bomb
    static_assert(ymd::math::cosh<8>(ymd::math::fixed<8, int32_t>::from_bits(-3449)).to_bits() == 90846926u);  // bomb
    static_assert(ymd::math::cosh<8>(ymd::math::fixed<8, int32_t>::from_bits(-2279)).to_bits() == 940695u);  // bomb
    static_assert(ymd::math::cosh<8>(ymd::math::fixed<8, int32_t>::from_bits(-2051)).to_bits() == 386060u);  // bomb
    static_assert(ymd::math::cosh<8>(ymd::math::fixed<8, int32_t>::from_bits(527)).to_bits() == 1019u);  // bomb
    static_assert(ymd::math::cosh<8>(ymd::math::fixed<8, int32_t>::from_bits(-3116)).to_bits() == 24739341u);  // bomb
    static_assert(ymd::math::cosh<8>(ymd::math::fixed<8, int32_t>::from_bits(-1840)).to_bits() == 169318u);  // bomb
    static_assert(ymd::math::cosh<8>(ymd::math::fixed<8, int32_t>::from_bits(3535)).to_bits() == 127117703u);  // bomb
    static_assert(ymd::math::cosh<8>(ymd::math::fixed<8, int32_t>::from_bits(-1455)).to_bits() == 37633u);  // bomb
    static_assert(ymd::math::cosh<8>(ymd::math::fixed<8, int32_t>::from_bits(-2678)).to_bits() == 4470308u);  // bomb
    static_assert(ymd::math::cosh<8>(ymd::math::fixed<8, int32_t>::from_bits(-3044)).to_bits() == 18674234u);  // bomb
    static_assert(ymd::math::cosh<8>(ymd::math::fixed<8, int32_t>::from_bits(1764)).to_bits() == 125826u);  // bomb
    static_assert(ymd::math::cosh<8>(ymd::math::fixed<8, int32_t>::from_bits(507)).to_bits() == 945u);  // bomb
    static_assert(ymd::math::cosh<8>(ymd::math::fixed<8, int32_t>::from_bits(1117)).to_bits() == 10052u);  // bomb
    static_assert(ymd::math::cosh<8>(ymd::math::fixed<8, int32_t>::from_bits(-3322)).to_bits() == 55317107u);  // bomb
    static_assert(ymd::math::cosh<8>(ymd::math::fixed<8, int32_t>::from_bits(-1212)).to_bits() == 14567u);  // bomb
    static_assert(ymd::math::cosh<8>(ymd::math::fixed<8, int32_t>::from_bits(3516)).to_bits() == 118024792u);  // bomb
    static_assert(ymd::math::cosh<8>(ymd::math::fixed<8, int32_t>::from_bits(55)).to_bits() == 262u);  // bomb
    static_assert(ymd::math::cosh<8>(ymd::math::fixed<8, int32_t>::from_bits(-751)).to_bits() == 2413u);  // bomb
    static_assert(ymd::math::cosh<8>(ymd::math::fixed<8, int32_t>::from_bits(1152)).to_bits() == 11523u);  // bomb
    static_assert(ymd::math::cosh<8>(ymd::math::fixed<8, int32_t>::from_bits(-492)).to_bits() == 893u);  // bomb
    static_assert(ymd::math::cosh<8>(ymd::math::fixed<8, int32_t>::from_bits(898)).to_bits() == 4276u);  // bomb
    static_assert(ymd::math::cosh<8>(ymd::math::fixed<8, int32_t>::from_bits(-3994)).to_bits() == 763629104u);  // bomb
    static_assert(ymd::math::cosh<8>(ymd::math::fixed<8, int32_t>::from_bits(2958)).to_bits() == 13345873u);  // bomb
    static_assert(ymd::math::cosh<8>(ymd::math::fixed<8, int32_t>::from_bits(-1463)).to_bits() == 38827u);  // bomb
    static_assert(ymd::math::cosh<8>(ymd::math::fixed<8, int32_t>::from_bits(-2132)).to_bits() == 529747u);  // bomb
    static_assert(ymd::math::cosh<8>(ymd::math::fixed<8, int32_t>::from_bits(3592)).to_bits() == 158819717u);  // bomb
    static_assert(ymd::math::cosh<8>(ymd::math::fixed<8, int32_t>::from_bits(-1396)).to_bits() == 29886u);  // bomb
    static_assert(ymd::math::cosh<8>(ymd::math::fixed<8, int32_t>::from_bits(3866)).to_bits() == 463164464u);  // bomb
    static_assert(ymd::math::cosh<8>(ymd::math::fixed<8, int32_t>::from_bits(-3598)).to_bits() == 162586018u);  // bomb
    static_assert(ymd::math::cosh<8>(ymd::math::fixed<8, int32_t>::from_bits(-3209)).to_bits() == 35576167u);  // bomb
    static_assert(ymd::math::cosh<8>(ymd::math::fixed<8, int32_t>::from_bits(2261)).to_bits() == 876824u);  // bomb
    static_assert(ymd::math::cosh<8>(ymd::math::fixed<8, int32_t>::from_bits(-1041)).to_bits() == 7471u);  // bomb
    static_assert(ymd::math::cosh<8>(ymd::math::fixed<8, int32_t>::from_bits(1298)).to_bits() == 20381u);  // bomb
    static_assert(ymd::math::cosh<8>(ymd::math::fixed<8, int32_t>::from_bits(1951)).to_bits() == 261222u);  // bomb
    static_assert(ymd::math::cosh<8>(ymd::math::fixed<8, int32_t>::from_bits(-2047)).to_bits() == 380075u);  // bomb
    static_assert(ymd::math::cosh<8>(ymd::math::fixed<8, int32_t>::from_bits(3919)).to_bits() == 569702022u);  // bomb
    static_assert(ymd::math::cosh<8>(ymd::math::fixed<8, int32_t>::from_bits(171)).to_bits() == 316u);  // bomb
    static_assert(ymd::math::cosh<8>(ymd::math::fixed<8, int32_t>::from_bits(-2648)).to_bits() == 3975974u);  // bomb
    static_assert(ymd::math::cosh<8>(ymd::math::fixed<8, int32_t>::from_bits(-764)).to_bits() == 2538u);  // bomb
    static_assert(ymd::math::cosh<8>(ymd::math::fixed<8, int32_t>::from_bits(107)).to_bits() == 279u);  // bomb
// ---- tanh<8>（64 点，域 [-2040, 2040]）----
    static_assert(ymd::math::tanh<8>(ymd::math::fixed<8, int32_t>::from_bits(1633)).to_bits() == 256);  // bomb
    static_assert(ymd::math::tanh<8>(ymd::math::fixed<8, int32_t>::from_bits(208)).to_bits() == 172);  // bomb
    static_assert(ymd::math::tanh<8>(ymd::math::fixed<8, int32_t>::from_bits(795)).to_bits() == 256);  // bomb
    static_assert(ymd::math::tanh<8>(ymd::math::fixed<8, int32_t>::from_bits(755)).to_bits() == 256);  // bomb
    static_assert(ymd::math::tanh<8>(ymd::math::fixed<8, int32_t>::from_bits(1267)).to_bits() == 256);  // bomb
    static_assert(ymd::math::tanh<8>(ymd::math::fixed<8, int32_t>::from_bits(590)).to_bits() == 252);  // bomb
    static_assert(ymd::math::tanh<8>(ymd::math::fixed<8, int32_t>::from_bits(691)).to_bits() == 254);  // bomb
    static_assert(ymd::math::tanh<8>(ymd::math::fixed<8, int32_t>::from_bits(71)).to_bits() == 70);  // bomb
    static_assert(ymd::math::tanh<8>(ymd::math::fixed<8, int32_t>::from_bits(-1948)).to_bits() == -254);  // bomb
    static_assert(ymd::math::tanh<8>(ymd::math::fixed<8, int32_t>::from_bits(1615)).to_bits() == 256);  // bomb
    static_assert(ymd::math::tanh<8>(ymd::math::fixed<8, int32_t>::from_bits(1253)).to_bits() == 256);  // bomb
    static_assert(ymd::math::tanh<8>(ymd::math::fixed<8, int32_t>::from_bits(-80)).to_bits() == -76);  // bomb
    static_assert(ymd::math::tanh<8>(ymd::math::fixed<8, int32_t>::from_bits(-548)).to_bits() == -248);  // bomb
    static_assert(ymd::math::tanh<8>(ymd::math::fixed<8, int32_t>::from_bits(-867)).to_bits() == -254);  // bomb
    static_assert(ymd::math::tanh<8>(ymd::math::fixed<8, int32_t>::from_bits(1953)).to_bits() == 256);  // bomb
    static_assert(ymd::math::tanh<8>(ymd::math::fixed<8, int32_t>::from_bits(-1970)).to_bits() == -254);  // bomb
    static_assert(ymd::math::tanh<8>(ymd::math::fixed<8, int32_t>::from_bits(714)).to_bits() == 256);  // bomb
    static_assert(ymd::math::tanh<8>(ymd::math::fixed<8, int32_t>::from_bits(1814)).to_bits() == 256);  // bomb
    static_assert(ymd::math::tanh<8>(ymd::math::fixed<8, int32_t>::from_bits(-1746)).to_bits() == -254);  // bomb
    static_assert(ymd::math::tanh<8>(ymd::math::fixed<8, int32_t>::from_bits(-1605)).to_bits() == -254);  // bomb
    static_assert(ymd::math::tanh<8>(ymd::math::fixed<8, int32_t>::from_bits(-116)).to_bits() == -108);  // bomb
    static_assert(ymd::math::tanh<8>(ymd::math::fixed<8, int32_t>::from_bits(-358)).to_bits() == -224);  // bomb
    static_assert(ymd::math::tanh<8>(ymd::math::fixed<8, int32_t>::from_bits(407)).to_bits() == 236);  // bomb
    static_assert(ymd::math::tanh<8>(ymd::math::fixed<8, int32_t>::from_bits(-310)).to_bits() == -212);  // bomb
    static_assert(ymd::math::tanh<8>(ymd::math::fixed<8, int32_t>::from_bits(-1941)).to_bits() == -254);  // bomb
    static_assert(ymd::math::tanh<8>(ymd::math::fixed<8, int32_t>::from_bits(-1881)).to_bits() == -254);  // bomb
    static_assert(ymd::math::tanh<8>(ymd::math::fixed<8, int32_t>::from_bits(719)).to_bits() == 256);  // bomb
    static_assert(ymd::math::tanh<8>(ymd::math::fixed<8, int32_t>::from_bits(-950)).to_bits() == -254);  // bomb
    static_assert(ymd::math::tanh<8>(ymd::math::fixed<8, int32_t>::from_bits(-1292)).to_bits() == -254);  // bomb
    static_assert(ymd::math::tanh<8>(ymd::math::fixed<8, int32_t>::from_bits(-1860)).to_bits() == -254);  // bomb
    static_assert(ymd::math::tanh<8>(ymd::math::fixed<8, int32_t>::from_bits(676)).to_bits() == 254);  // bomb
    static_assert(ymd::math::tanh<8>(ymd::math::fixed<8, int32_t>::from_bits(829)).to_bits() == 256);  // bomb
    static_assert(ymd::math::tanh<8>(ymd::math::fixed<8, int32_t>::from_bits(1391)).to_bits() == 256);  // bomb
    static_assert(ymd::math::tanh<8>(ymd::math::fixed<8, int32_t>::from_bits(-408)).to_bits() == -234);  // bomb
    static_assert(ymd::math::tanh<8>(ymd::math::fixed<8, int32_t>::from_bits(132)).to_bits() == 122);  // bomb
    static_assert(ymd::math::tanh<8>(ymd::math::fixed<8, int32_t>::from_bits(922)).to_bits() == 256);  // bomb
    static_assert(ymd::math::tanh<8>(ymd::math::fixed<8, int32_t>::from_bits(1142)).to_bits() == 256);  // bomb
    static_assert(ymd::math::tanh<8>(ymd::math::fixed<8, int32_t>::from_bits(1284)).to_bits() == 256);  // bomb
    static_assert(ymd::math::tanh<8>(ymd::math::fixed<8, int32_t>::from_bits(-31)).to_bits() == -30);  // bomb
    static_assert(ymd::math::tanh<8>(ymd::math::fixed<8, int32_t>::from_bits(-150)).to_bits() == -134);  // bomb
    static_assert(ymd::math::tanh<8>(ymd::math::fixed<8, int32_t>::from_bits(566)).to_bits() == 250);  // bomb
    static_assert(ymd::math::tanh<8>(ymd::math::fixed<8, int32_t>::from_bits(-813)).to_bits() == -254);  // bomb
    static_assert(ymd::math::tanh<8>(ymd::math::fixed<8, int32_t>::from_bits(-811)).to_bits() == -254);  // bomb
    static_assert(ymd::math::tanh<8>(ymd::math::fixed<8, int32_t>::from_bits(588)).to_bits() == 252);  // bomb
    static_assert(ymd::math::tanh<8>(ymd::math::fixed<8, int32_t>::from_bits(1979)).to_bits() == 256);  // bomb
    static_assert(ymd::math::tanh<8>(ymd::math::fixed<8, int32_t>::from_bits(-101)).to_bits() == -94);  // bomb
    static_assert(ymd::math::tanh<8>(ymd::math::fixed<8, int32_t>::from_bits(-522)).to_bits() == -246);  // bomb
    static_assert(ymd::math::tanh<8>(ymd::math::fixed<8, int32_t>::from_bits(-1450)).to_bits() == -254);  // bomb
    static_assert(ymd::math::tanh<8>(ymd::math::fixed<8, int32_t>::from_bits(815)).to_bits() == 256);  // bomb
    static_assert(ymd::math::tanh<8>(ymd::math::fixed<8, int32_t>::from_bits(1787)).to_bits() == 256);  // bomb
    static_assert(ymd::math::tanh<8>(ymd::math::fixed<8, int32_t>::from_bits(1683)).to_bits() == 256);  // bomb
    static_assert(ymd::math::tanh<8>(ymd::math::fixed<8, int32_t>::from_bits(-588)).to_bits() == -250);  // bomb
    static_assert(ymd::math::tanh<8>(ymd::math::fixed<8, int32_t>::from_bits(1929)).to_bits() == 256);  // bomb
    static_assert(ymd::math::tanh<8>(ymd::math::fixed<8, int32_t>::from_bits(-1391)).to_bits() == -254);  // bomb
    static_assert(ymd::math::tanh<8>(ymd::math::fixed<8, int32_t>::from_bits(886)).to_bits() == 256);  // bomb
    static_assert(ymd::math::tanh<8>(ymd::math::fixed<8, int32_t>::from_bits(1371)).to_bits() == 256);  // bomb
    static_assert(ymd::math::tanh<8>(ymd::math::fixed<8, int32_t>::from_bits(1171)).to_bits() == 256);  // bomb
    static_assert(ymd::math::tanh<8>(ymd::math::fixed<8, int32_t>::from_bits(1065)).to_bits() == 256);  // bomb
    static_assert(ymd::math::tanh<8>(ymd::math::fixed<8, int32_t>::from_bits(662)).to_bits() == 254);  // bomb
    static_assert(ymd::math::tanh<8>(ymd::math::fixed<8, int32_t>::from_bits(-948)).to_bits() == -254);  // bomb
    static_assert(ymd::math::tanh<8>(ymd::math::fixed<8, int32_t>::from_bits(-1018)).to_bits() == -254);  // bomb
    static_assert(ymd::math::tanh<8>(ymd::math::fixed<8, int32_t>::from_bits(-1308)).to_bits() == -254);  // bomb
    static_assert(ymd::math::tanh<8>(ymd::math::fixed<8, int32_t>::from_bits(-1055)).to_bits() == -254);  // bomb
    static_assert(ymd::math::tanh<8>(ymd::math::fixed<8, int32_t>::from_bits(-314)).to_bits() == -212);  // bomb
// ---- sigmoid<8>（64 点，域 [-4081, 4081]）----
    static_assert(ymd::math::sigmoid<8>(ymd::math::fixed<8, int32_t>::from_bits(-1746)).to_bits() == 0u);  // bomb
    static_assert(ymd::math::sigmoid<8>(ymd::math::fixed<8, int32_t>::from_bits(2205)).to_bits() == 255u);  // bomb
    static_assert(ymd::math::sigmoid<8>(ymd::math::fixed<8, int32_t>::from_bits(3050)).to_bits() == 255u);  // bomb
    static_assert(ymd::math::sigmoid<8>(ymd::math::fixed<8, int32_t>::from_bits(-719)).to_bits() == 14u);  // bomb
    static_assert(ymd::math::sigmoid<8>(ymd::math::fixed<8, int32_t>::from_bits(-2736)).to_bits() == 0u);  // bomb
    static_assert(ymd::math::sigmoid<8>(ymd::math::fixed<8, int32_t>::from_bits(-3539)).to_bits() == 0u);  // bomb
    static_assert(ymd::math::sigmoid<8>(ymd::math::fixed<8, int32_t>::from_bits(1764)).to_bits() == 255u);  // bomb
    static_assert(ymd::math::sigmoid<8>(ymd::math::fixed<8, int32_t>::from_bits(1418)).to_bits() == 255u);  // bomb
    static_assert(ymd::math::sigmoid<8>(ymd::math::fixed<8, int32_t>::from_bits(-3965)).to_bits() == 0u);  // bomb
    static_assert(ymd::math::sigmoid<8>(ymd::math::fixed<8, int32_t>::from_bits(3158)).to_bits() == 255u);  // bomb
    static_assert(ymd::math::sigmoid<8>(ymd::math::fixed<8, int32_t>::from_bits(-1382)).to_bits() == 1u);  // bomb
    static_assert(ymd::math::sigmoid<8>(ymd::math::fixed<8, int32_t>::from_bits(-1599)).to_bits() == 0u);  // bomb
    static_assert(ymd::math::sigmoid<8>(ymd::math::fixed<8, int32_t>::from_bits(3510)).to_bits() == 255u);  // bomb
    static_assert(ymd::math::sigmoid<8>(ymd::math::fixed<8, int32_t>::from_bits(847)).to_bits() == 246u);  // bomb
    static_assert(ymd::math::sigmoid<8>(ymd::math::fixed<8, int32_t>::from_bits(3715)).to_bits() == 255u);  // bomb
    static_assert(ymd::math::sigmoid<8>(ymd::math::fixed<8, int32_t>::from_bits(-3237)).to_bits() == 0u);  // bomb
    static_assert(ymd::math::sigmoid<8>(ymd::math::fixed<8, int32_t>::from_bits(-3196)).to_bits() == 0u);  // bomb
    static_assert(ymd::math::sigmoid<8>(ymd::math::fixed<8, int32_t>::from_bits(3623)).to_bits() == 255u);  // bomb
    static_assert(ymd::math::sigmoid<8>(ymd::math::fixed<8, int32_t>::from_bits(1286)).to_bits() == 255u);  // bomb
    static_assert(ymd::math::sigmoid<8>(ymd::math::fixed<8, int32_t>::from_bits(1565)).to_bits() == 255u);  // bomb
    static_assert(ymd::math::sigmoid<8>(ymd::math::fixed<8, int32_t>::from_bits(-971)).to_bits() == 5u);  // bomb
    static_assert(ymd::math::sigmoid<8>(ymd::math::fixed<8, int32_t>::from_bits(-3876)).to_bits() == 0u);  // bomb
    static_assert(ymd::math::sigmoid<8>(ymd::math::fixed<8, int32_t>::from_bits(3043)).to_bits() == 255u);  // bomb
    static_assert(ymd::math::sigmoid<8>(ymd::math::fixed<8, int32_t>::from_bits(-3697)).to_bits() == 0u);  // bomb
    static_assert(ymd::math::sigmoid<8>(ymd::math::fixed<8, int32_t>::from_bits(290)).to_bits() == 193u);  // bomb
    static_assert(ymd::math::sigmoid<8>(ymd::math::fixed<8, int32_t>::from_bits(2646)).to_bits() == 255u);  // bomb
    static_assert(ymd::math::sigmoid<8>(ymd::math::fixed<8, int32_t>::from_bits(-2462)).to_bits() == 0u);  // bomb
    static_assert(ymd::math::sigmoid<8>(ymd::math::fixed<8, int32_t>::from_bits(1818)).to_bits() == 255u);  // bomb
    static_assert(ymd::math::sigmoid<8>(ymd::math::fixed<8, int32_t>::from_bits(559)).to_bits() == 229u);  // bomb
    static_assert(ymd::math::sigmoid<8>(ymd::math::fixed<8, int32_t>::from_bits(-1732)).to_bits() == 0u);  // bomb
    static_assert(ymd::math::sigmoid<8>(ymd::math::fixed<8, int32_t>::from_bits(-2742)).to_bits() == 0u);  // bomb
    static_assert(ymd::math::sigmoid<8>(ymd::math::fixed<8, int32_t>::from_bits(-3019)).to_bits() == 0u);  // bomb
    static_assert(ymd::math::sigmoid<8>(ymd::math::fixed<8, int32_t>::from_bits(-3114)).to_bits() == 0u);  // bomb
    static_assert(ymd::math::sigmoid<8>(ymd::math::fixed<8, int32_t>::from_bits(-2262)).to_bits() == 0u);  // bomb
    static_assert(ymd::math::sigmoid<8>(ymd::math::fixed<8, int32_t>::from_bits(-2431)).to_bits() == 0u);  // bomb
    static_assert(ymd::math::sigmoid<8>(ymd::math::fixed<8, int32_t>::from_bits(654)).to_bits() == 236u);  // bomb
    static_assert(ymd::math::sigmoid<8>(ymd::math::fixed<8, int32_t>::from_bits(-43)).to_bits() == 117u);  // bomb
    static_assert(ymd::math::sigmoid<8>(ymd::math::fixed<8, int32_t>::from_bits(-894)).to_bits() == 7u);  // bomb
    static_assert(ymd::math::sigmoid<8>(ymd::math::fixed<8, int32_t>::from_bits(530)).to_bits() == 226u);  // bomb
    static_assert(ymd::math::sigmoid<8>(ymd::math::fixed<8, int32_t>::from_bits(-3833)).to_bits() == 0u);  // bomb
    static_assert(ymd::math::sigmoid<8>(ymd::math::fixed<8, int32_t>::from_bits(-2325)).to_bits() == 0u);  // bomb
    static_assert(ymd::math::sigmoid<8>(ymd::math::fixed<8, int32_t>::from_bits(-3566)).to_bits() == 0u);  // bomb
    static_assert(ymd::math::sigmoid<8>(ymd::math::fixed<8, int32_t>::from_bits(-286)).to_bits() == 63u);  // bomb
    static_assert(ymd::math::sigmoid<8>(ymd::math::fixed<8, int32_t>::from_bits(-1130)).to_bits() == 3u);  // bomb
    static_assert(ymd::math::sigmoid<8>(ymd::math::fixed<8, int32_t>::from_bits(-1476)).to_bits() == 0u);  // bomb
    static_assert(ymd::math::sigmoid<8>(ymd::math::fixed<8, int32_t>::from_bits(-1281)).to_bits() == 1u);  // bomb
    static_assert(ymd::math::sigmoid<8>(ymd::math::fixed<8, int32_t>::from_bits(-660)).to_bits() == 18u);  // bomb
    static_assert(ymd::math::sigmoid<8>(ymd::math::fixed<8, int32_t>::from_bits(441)).to_bits() == 216u);  // bomb
    static_assert(ymd::math::sigmoid<8>(ymd::math::fixed<8, int32_t>::from_bits(-1826)).to_bits() == 0u);  // bomb
    static_assert(ymd::math::sigmoid<8>(ymd::math::fixed<8, int32_t>::from_bits(-2931)).to_bits() == 0u);  // bomb
    static_assert(ymd::math::sigmoid<8>(ymd::math::fixed<8, int32_t>::from_bits(1703)).to_bits() == 255u);  // bomb
    static_assert(ymd::math::sigmoid<8>(ymd::math::fixed<8, int32_t>::from_bits(-2375)).to_bits() == 0u);  // bomb
    static_assert(ymd::math::sigmoid<8>(ymd::math::fixed<8, int32_t>::from_bits(-1072)).to_bits() == 3u);  // bomb
    static_assert(ymd::math::sigmoid<8>(ymd::math::fixed<8, int32_t>::from_bits(2207)).to_bits() == 255u);  // bomb
    static_assert(ymd::math::sigmoid<8>(ymd::math::fixed<8, int32_t>::from_bits(81)).to_bits() == 147u);  // bomb
    static_assert(ymd::math::sigmoid<8>(ymd::math::fixed<8, int32_t>::from_bits(-3653)).to_bits() == 0u);  // bomb
    static_assert(ymd::math::sigmoid<8>(ymd::math::fixed<8, int32_t>::from_bits(455)).to_bits() == 218u);  // bomb
    static_assert(ymd::math::sigmoid<8>(ymd::math::fixed<8, int32_t>::from_bits(102)).to_bits() == 152u);  // bomb
    static_assert(ymd::math::sigmoid<8>(ymd::math::fixed<8, int32_t>::from_bits(-1270)).to_bits() == 1u);  // bomb
    static_assert(ymd::math::sigmoid<8>(ymd::math::fixed<8, int32_t>::from_bits(20)).to_bits() == 132u);  // bomb
    static_assert(ymd::math::sigmoid<8>(ymd::math::fixed<8, int32_t>::from_bits(2444)).to_bits() == 255u);  // bomb
    static_assert(ymd::math::sigmoid<8>(ymd::math::fixed<8, int32_t>::from_bits(2394)).to_bits() == 255u);  // bomb
    static_assert(ymd::math::sigmoid<8>(ymd::math::fixed<8, int32_t>::from_bits(441)).to_bits() == 216u);  // bomb
    static_assert(ymd::math::sigmoid<8>(ymd::math::fixed<8, int32_t>::from_bits(2841)).to_bits() == 255u);  // bomb
// ---- artanh<8>（64 点，域 [-127, 127]）----
    static_assert(ymd::math::artanh<8>(ymd::math::fixed<8, int32_t>::from_bits(17)).to_bits() == 17);  // bomb
    static_assert(ymd::math::artanh<8>(ymd::math::fixed<8, int32_t>::from_bits(-56)).to_bits() == -56);  // bomb
    static_assert(ymd::math::artanh<8>(ymd::math::fixed<8, int32_t>::from_bits(101)).to_bits() == 106);  // bomb
    static_assert(ymd::math::artanh<8>(ymd::math::fixed<8, int32_t>::from_bits(-85)).to_bits() == -88);  // bomb
    static_assert(ymd::math::artanh<8>(ymd::math::fixed<8, int32_t>::from_bits(82)).to_bits() == 84);  // bomb
    static_assert(ymd::math::artanh<8>(ymd::math::fixed<8, int32_t>::from_bits(23)).to_bits() == 23);  // bomb
    static_assert(ymd::math::artanh<8>(ymd::math::fixed<8, int32_t>::from_bits(-44)).to_bits() == -45);  // bomb
    static_assert(ymd::math::artanh<8>(ymd::math::fixed<8, int32_t>::from_bits(70)).to_bits() == 71);  // bomb
    static_assert(ymd::math::artanh<8>(ymd::math::fixed<8, int32_t>::from_bits(106)).to_bits() == 112);  // bomb
    static_assert(ymd::math::artanh<8>(ymd::math::fixed<8, int32_t>::from_bits(105)).to_bits() == 111);  // bomb
    static_assert(ymd::math::artanh<8>(ymd::math::fixed<8, int32_t>::from_bits(48)).to_bits() == 48);  // bomb
    static_assert(ymd::math::artanh<8>(ymd::math::fixed<8, int32_t>::from_bits(-12)).to_bits() == -12);  // bomb
    static_assert(ymd::math::artanh<8>(ymd::math::fixed<8, int32_t>::from_bits(73)).to_bits() == 75);  // bomb
    static_assert(ymd::math::artanh<8>(ymd::math::fixed<8, int32_t>::from_bits(-61)).to_bits() == -62);  // bomb
    static_assert(ymd::math::artanh<8>(ymd::math::fixed<8, int32_t>::from_bits(-125)).to_bits() == -136);  // bomb
    static_assert(ymd::math::artanh<8>(ymd::math::fixed<8, int32_t>::from_bits(46)).to_bits() == 46);  // bomb
    static_assert(ymd::math::artanh<8>(ymd::math::fixed<8, int32_t>::from_bits(43)).to_bits() == 43);  // bomb
    static_assert(ymd::math::artanh<8>(ymd::math::fixed<8, int32_t>::from_bits(91)).to_bits() == 95);  // bomb
    static_assert(ymd::math::artanh<8>(ymd::math::fixed<8, int32_t>::from_bits(112)).to_bits() == 120);  // bomb
    static_assert(ymd::math::artanh<8>(ymd::math::fixed<8, int32_t>::from_bits(40)).to_bits() == 40);  // bomb
    static_assert(ymd::math::artanh<8>(ymd::math::fixed<8, int32_t>::from_bits(-100)).to_bits() == -105);  // bomb
    static_assert(ymd::math::artanh<8>(ymd::math::fixed<8, int32_t>::from_bits(67)).to_bits() == 68);  // bomb
    static_assert(ymd::math::artanh<8>(ymd::math::fixed<8, int32_t>::from_bits(80)).to_bits() == 82);  // bomb
    static_assert(ymd::math::artanh<8>(ymd::math::fixed<8, int32_t>::from_bits(-94)).to_bits() == -98);  // bomb
    static_assert(ymd::math::artanh<8>(ymd::math::fixed<8, int32_t>::from_bits(52)).to_bits() == 52);  // bomb
    static_assert(ymd::math::artanh<8>(ymd::math::fixed<8, int32_t>::from_bits(-33)).to_bits() == -33);  // bomb
    static_assert(ymd::math::artanh<8>(ymd::math::fixed<8, int32_t>::from_bits(-36)).to_bits() == -37);  // bomb
    static_assert(ymd::math::artanh<8>(ymd::math::fixed<8, int32_t>::from_bits(29)).to_bits() == 29);  // bomb
    static_assert(ymd::math::artanh<8>(ymd::math::fixed<8, int32_t>::from_bits(24)).to_bits() == 24);  // bomb
    static_assert(ymd::math::artanh<8>(ymd::math::fixed<8, int32_t>::from_bits(51)).to_bits() == 51);  // bomb
    static_assert(ymd::math::artanh<8>(ymd::math::fixed<8, int32_t>::from_bits(-74)).to_bits() == -76);  // bomb
    static_assert(ymd::math::artanh<8>(ymd::math::fixed<8, int32_t>::from_bits(-69)).to_bits() == -70);  // bomb
    static_assert(ymd::math::artanh<8>(ymd::math::fixed<8, int32_t>::from_bits(4)).to_bits() == 4);  // bomb
    static_assert(ymd::math::artanh<8>(ymd::math::fixed<8, int32_t>::from_bits(105)).to_bits() == 111);  // bomb
    static_assert(ymd::math::artanh<8>(ymd::math::fixed<8, int32_t>::from_bits(-80)).to_bits() == -82);  // bomb
    static_assert(ymd::math::artanh<8>(ymd::math::fixed<8, int32_t>::from_bits(-106)).to_bits() == -112);  // bomb
    static_assert(ymd::math::artanh<8>(ymd::math::fixed<8, int32_t>::from_bits(-38)).to_bits() == -39);  // bomb
    static_assert(ymd::math::artanh<8>(ymd::math::fixed<8, int32_t>::from_bits(-72)).to_bits() == -74);  // bomb
    static_assert(ymd::math::artanh<8>(ymd::math::fixed<8, int32_t>::from_bits(-40)).to_bits() == -41);  // bomb
    static_assert(ymd::math::artanh<8>(ymd::math::fixed<8, int32_t>::from_bits(121)).to_bits() == 131);  // bomb
    static_assert(ymd::math::artanh<8>(ymd::math::fixed<8, int32_t>::from_bits(-21)).to_bits() == -21);  // bomb
    static_assert(ymd::math::artanh<8>(ymd::math::fixed<8, int32_t>::from_bits(-108)).to_bits() == -114);  // bomb
    static_assert(ymd::math::artanh<8>(ymd::math::fixed<8, int32_t>::from_bits(18)).to_bits() == 18);  // bomb
    static_assert(ymd::math::artanh<8>(ymd::math::fixed<8, int32_t>::from_bits(-120)).to_bits() == -130);  // bomb
    static_assert(ymd::math::artanh<8>(ymd::math::fixed<8, int32_t>::from_bits(-44)).to_bits() == -45);  // bomb
    static_assert(ymd::math::artanh<8>(ymd::math::fixed<8, int32_t>::from_bits(24)).to_bits() == 24);  // bomb
    static_assert(ymd::math::artanh<8>(ymd::math::fixed<8, int32_t>::from_bits(-98)).to_bits() == -103);  // bomb
    static_assert(ymd::math::artanh<8>(ymd::math::fixed<8, int32_t>::from_bits(24)).to_bits() == 24);  // bomb
    static_assert(ymd::math::artanh<8>(ymd::math::fixed<8, int32_t>::from_bits(-63)).to_bits() == -65);  // bomb
    static_assert(ymd::math::artanh<8>(ymd::math::fixed<8, int32_t>::from_bits(-25)).to_bits() == -25);  // bomb
    static_assert(ymd::math::artanh<8>(ymd::math::fixed<8, int32_t>::from_bits(-53)).to_bits() == -53);  // bomb
    static_assert(ymd::math::artanh<8>(ymd::math::fixed<8, int32_t>::from_bits(104)).to_bits() == 110);  // bomb
    static_assert(ymd::math::artanh<8>(ymd::math::fixed<8, int32_t>::from_bits(-16)).to_bits() == -16);  // bomb
    static_assert(ymd::math::artanh<8>(ymd::math::fixed<8, int32_t>::from_bits(-12)).to_bits() == -12);  // bomb
    static_assert(ymd::math::artanh<8>(ymd::math::fixed<8, int32_t>::from_bits(55)).to_bits() == 55);  // bomb
    static_assert(ymd::math::artanh<8>(ymd::math::fixed<8, int32_t>::from_bits(13)).to_bits() == 13);  // bomb
    static_assert(ymd::math::artanh<8>(ymd::math::fixed<8, int32_t>::from_bits(55)).to_bits() == 55);  // bomb
    static_assert(ymd::math::artanh<8>(ymd::math::fixed<8, int32_t>::from_bits(110)).to_bits() == 117);  // bomb
    static_assert(ymd::math::artanh<8>(ymd::math::fixed<8, int32_t>::from_bits(63)).to_bits() == 64);  // bomb
    static_assert(ymd::math::artanh<8>(ymd::math::fixed<8, int32_t>::from_bits(-108)).to_bits() == -114);  // bomb
    static_assert(ymd::math::artanh<8>(ymd::math::fixed<8, int32_t>::from_bits(46)).to_bits() == 46);  // bomb
    static_assert(ymd::math::artanh<8>(ymd::math::fixed<8, int32_t>::from_bits(27)).to_bits() == 27);  // bomb
    static_assert(ymd::math::artanh<8>(ymd::math::fixed<8, int32_t>::from_bits(106)).to_bits() == 112);  // bomb
    static_assert(ymd::math::artanh<8>(ymd::math::fixed<8, int32_t>::from_bits(-6)).to_bits() == -6);  // bomb
// ---- arsinh<8>（64 点，域 [-65536, 65536]）----
    static_assert(ymd::math::arsinh<8>(ymd::math::fixed<8, int32_t>::from_bits(-16996)).to_bits() == -1251);  // bomb
    static_assert(ymd::math::arsinh<8>(ymd::math::fixed<8, int32_t>::from_bits(-13451)).to_bits() == -1191);  // bomb
    static_assert(ymd::math::arsinh<8>(ymd::math::fixed<8, int32_t>::from_bits(-16789)).to_bits() == -1248);  // bomb
    static_assert(ymd::math::arsinh<8>(ymd::math::fixed<8, int32_t>::from_bits(-54832)).to_bits() == -1551);  // bomb
    static_assert(ymd::math::arsinh<8>(ymd::math::fixed<8, int32_t>::from_bits(-33692)).to_bits() == -1426);  // bomb
    static_assert(ymd::math::arsinh<8>(ymd::math::fixed<8, int32_t>::from_bits(-28252)).to_bits() == -1381);  // bomb
    static_assert(ymd::math::arsinh<8>(ymd::math::fixed<8, int32_t>::from_bits(43135)).to_bits() == 1489);  // bomb
    static_assert(ymd::math::arsinh<8>(ymd::math::fixed<8, int32_t>::from_bits(29287)).to_bits() == 1390);  // bomb
    static_assert(ymd::math::arsinh<8>(ymd::math::fixed<8, int32_t>::from_bits(-62285)).to_bits() == -1583);  // bomb
    static_assert(ymd::math::arsinh<8>(ymd::math::fixed<8, int32_t>::from_bits(39348)).to_bits() == 1465);  // bomb
    static_assert(ymd::math::arsinh<8>(ymd::math::fixed<8, int32_t>::from_bits(-27093)).to_bits() == -1370);  // bomb
    static_assert(ymd::math::arsinh<8>(ymd::math::fixed<8, int32_t>::from_bits(-21216)).to_bits() == -1308);  // bomb
    static_assert(ymd::math::arsinh<8>(ymd::math::fixed<8, int32_t>::from_bits(-19154)).to_bits() == -1282);  // bomb
    static_assert(ymd::math::arsinh<8>(ymd::math::fixed<8, int32_t>::from_bits(-24739)).to_bits() == -1347);  // bomb
    static_assert(ymd::math::arsinh<8>(ymd::math::fixed<8, int32_t>::from_bits(20608)).to_bits() == 1300);  // bomb
    static_assert(ymd::math::arsinh<8>(ymd::math::fixed<8, int32_t>::from_bits(-28235)).to_bits() == -1380);  // bomb
    static_assert(ymd::math::arsinh<8>(ymd::math::fixed<8, int32_t>::from_bits(23989)).to_bits() == 1339);  // bomb
    static_assert(ymd::math::arsinh<8>(ymd::math::fixed<8, int32_t>::from_bits(38245)).to_bits() == 1458);  // bomb
    static_assert(ymd::math::arsinh<8>(ymd::math::fixed<8, int32_t>::from_bits(-28895)).to_bits() == -1386);  // bomb
    static_assert(ymd::math::arsinh<8>(ymd::math::fixed<8, int32_t>::from_bits(9529)).to_bits() == 1102);  // bomb
    static_assert(ymd::math::arsinh<8>(ymd::math::fixed<8, int32_t>::from_bits(-22087)).to_bits() == -1318);  // bomb
    static_assert(ymd::math::arsinh<8>(ymd::math::fixed<8, int32_t>::from_bits(16213)).to_bits() == 1239);  // bomb
    static_assert(ymd::math::arsinh<8>(ymd::math::fixed<8, int32_t>::from_bits(24842)).to_bits() == 1348);  // bomb
    static_assert(ymd::math::arsinh<8>(ymd::math::fixed<8, int32_t>::from_bits(39653)).to_bits() == 1467);  // bomb
    static_assert(ymd::math::arsinh<8>(ymd::math::fixed<8, int32_t>::from_bits(31189)).to_bits() == 1406);  // bomb
    static_assert(ymd::math::arsinh<8>(ymd::math::fixed<8, int32_t>::from_bits(-33573)).to_bits() == -1425);  // bomb
    static_assert(ymd::math::arsinh<8>(ymd::math::fixed<8, int32_t>::from_bits(21078)).to_bits() == 1306);  // bomb
    static_assert(ymd::math::arsinh<8>(ymd::math::fixed<8, int32_t>::from_bits(-31831)).to_bits() == -1411);  // bomb
    static_assert(ymd::math::arsinh<8>(ymd::math::fixed<8, int32_t>::from_bits(-16062)).to_bits() == -1236);  // bomb
    static_assert(ymd::math::arsinh<8>(ymd::math::fixed<8, int32_t>::from_bits(-25752)).to_bits() == -1357);  // bomb
    static_assert(ymd::math::arsinh<8>(ymd::math::fixed<8, int32_t>::from_bits(-62258)).to_bits() == -1583);  // bomb
    static_assert(ymd::math::arsinh<8>(ymd::math::fixed<8, int32_t>::from_bits(51534)).to_bits() == 1535);  // bomb
    static_assert(ymd::math::arsinh<8>(ymd::math::fixed<8, int32_t>::from_bits(21529)).to_bits() == 1311);  // bomb
    static_assert(ymd::math::arsinh<8>(ymd::math::fixed<8, int32_t>::from_bits(45468)).to_bits() == 1503);  // bomb
    static_assert(ymd::math::arsinh<8>(ymd::math::fixed<8, int32_t>::from_bits(22084)).to_bits() == 1317);  // bomb
    static_assert(ymd::math::arsinh<8>(ymd::math::fixed<8, int32_t>::from_bits(27821)).to_bits() == 1377);  // bomb
    static_assert(ymd::math::arsinh<8>(ymd::math::fixed<8, int32_t>::from_bits(61900)).to_bits() == 1582);  // bomb
    static_assert(ymd::math::arsinh<8>(ymd::math::fixed<8, int32_t>::from_bits(-33111)).to_bits() == -1421);  // bomb
    static_assert(ymd::math::arsinh<8>(ymd::math::fixed<8, int32_t>::from_bits(42530)).to_bits() == 1485);  // bomb
    static_assert(ymd::math::arsinh<8>(ymd::math::fixed<8, int32_t>::from_bits(-64352)).to_bits() == -1592);  // bomb
    static_assert(ymd::math::arsinh<8>(ymd::math::fixed<8, int32_t>::from_bits(-33363)).to_bits() == -1423);  // bomb
    static_assert(ymd::math::arsinh<8>(ymd::math::fixed<8, int32_t>::from_bits(33171)).to_bits() == 1422);  // bomb
    static_assert(ymd::math::arsinh<8>(ymd::math::fixed<8, int32_t>::from_bits(60234)).to_bits() == 1575);  // bomb
    static_assert(ymd::math::arsinh<8>(ymd::math::fixed<8, int32_t>::from_bits(63873)).to_bits() == 1590);  // bomb
    static_assert(ymd::math::arsinh<8>(ymd::math::fixed<8, int32_t>::from_bits(44902)).to_bits() == 1500);  // bomb
    static_assert(ymd::math::arsinh<8>(ymd::math::fixed<8, int32_t>::from_bits(-32571)).to_bits() == -1417);  // bomb
    static_assert(ymd::math::arsinh<8>(ymd::math::fixed<8, int32_t>::from_bits(-41474)).to_bits() == -1479);  // bomb
    static_assert(ymd::math::arsinh<8>(ymd::math::fixed<8, int32_t>::from_bits(-8364)).to_bits() == -1069);  // bomb
    static_assert(ymd::math::arsinh<8>(ymd::math::fixed<8, int32_t>::from_bits(16863)).to_bits() == 1249);  // bomb
    static_assert(ymd::math::arsinh<8>(ymd::math::fixed<8, int32_t>::from_bits(33245)).to_bits() == 1422);  // bomb
    static_assert(ymd::math::arsinh<8>(ymd::math::fixed<8, int32_t>::from_bits(51877)).to_bits() == 1537);  // bomb
    static_assert(ymd::math::arsinh<8>(ymd::math::fixed<8, int32_t>::from_bits(8525)).to_bits() == 1074);  // bomb
    static_assert(ymd::math::arsinh<8>(ymd::math::fixed<8, int32_t>::from_bits(-26074)).to_bits() == -1360);  // bomb
    static_assert(ymd::math::arsinh<8>(ymd::math::fixed<8, int32_t>::from_bits(-61260)).to_bits() == -1579);  // bomb
    static_assert(ymd::math::arsinh<8>(ymd::math::fixed<8, int32_t>::from_bits(-14339)).to_bits() == -1207);  // bomb
    static_assert(ymd::math::arsinh<8>(ymd::math::fixed<8, int32_t>::from_bits(-61667)).to_bits() == -1581);  // bomb
    static_assert(ymd::math::arsinh<8>(ymd::math::fixed<8, int32_t>::from_bits(-35654)).to_bits() == -1440);  // bomb
    static_assert(ymd::math::arsinh<8>(ymd::math::fixed<8, int32_t>::from_bits(-20194)).to_bits() == -1295);  // bomb
    static_assert(ymd::math::arsinh<8>(ymd::math::fixed<8, int32_t>::from_bits(-52827)).to_bits() == -1541);  // bomb
    static_assert(ymd::math::arsinh<8>(ymd::math::fixed<8, int32_t>::from_bits(49476)).to_bits() == 1525);  // bomb
    static_assert(ymd::math::arsinh<8>(ymd::math::fixed<8, int32_t>::from_bits(-20687)).to_bits() == -1301);  // bomb
    static_assert(ymd::math::arsinh<8>(ymd::math::fixed<8, int32_t>::from_bits(-51474)).to_bits() == -1535);  // bomb
    static_assert(ymd::math::arsinh<8>(ymd::math::fixed<8, int32_t>::from_bits(11449)).to_bits() == 1150);  // bomb
    static_assert(ymd::math::arsinh<8>(ymd::math::fixed<8, int32_t>::from_bits(37254)).to_bits() == 1451);  // bomb

// ============ 派生<16> bomb ============
// ---- sinh<16>（64 点，域 [-681391, 681391]）----
    static_assert(ymd::math::sinh<16>(ymd::math::fixed<16, int32_t>::from_bits(489096)).to_bits() == 57094598);  // bomb
    static_assert(ymd::math::sinh<16>(ymd::math::fixed<16, int32_t>::from_bits(667984)).to_bits() == 875087693);  // bomb
    static_assert(ymd::math::sinh<16>(ymd::math::fixed<16, int32_t>::from_bits(299440)).to_bits() == 3160345);  // bomb
    static_assert(ymd::math::sinh<16>(ymd::math::fixed<16, int32_t>::from_bits(145866)).to_bits() == 299904);  // bomb
    static_assert(ymd::math::sinh<16>(ymd::math::fixed<16, int32_t>::from_bits(11922)).to_bits() == 11988);  // bomb
    static_assert(ymd::math::sinh<16>(ymd::math::fixed<16, int32_t>::from_bits(375507)).to_bits() == 10089232);  // bomb
    static_assert(ymd::math::sinh<16>(ymd::math::fixed<16, int32_t>::from_bits(266662)).to_bits() == 1916200);  // bomb
    static_assert(ymd::math::sinh<16>(ymd::math::fixed<16, int32_t>::from_bits(193552)).to_bits() == 626467);  // bomb
    static_assert(ymd::math::sinh<16>(ymd::math::fixed<16, int32_t>::from_bits(406942)).to_bits() == 16299513);  // bomb
    static_assert(ymd::math::sinh<16>(ymd::math::fixed<16, int32_t>::from_bits(-6747)).to_bits() == -6759);  // bomb
    static_assert(ymd::math::sinh<16>(ymd::math::fixed<16, int32_t>::from_bits(410739)).to_bits() == 17271769);  // bomb
    static_assert(ymd::math::sinh<16>(ymd::math::fixed<16, int32_t>::from_bits(644117)).to_bits() == 607980361);  // bomb
    static_assert(ymd::math::sinh<16>(ymd::math::fixed<16, int32_t>::from_bits(28206)).to_bits() == 29085);  // bomb
    static_assert(ymd::math::sinh<16>(ymd::math::fixed<16, int32_t>::from_bits(179526)).to_bits() == 505030);  // bomb
    static_assert(ymd::math::sinh<16>(ymd::math::fixed<16, int32_t>::from_bits(120111)).to_bits() == 199592);  // bomb
    static_assert(ymd::math::sinh<16>(ymd::math::fixed<16, int32_t>::from_bits(492692)).to_bits() == 60314959);  // bomb
    static_assert(ymd::math::sinh<16>(ymd::math::fixed<16, int32_t>::from_bits(127133)).to_bits() == 223291);  // bomb
    static_assert(ymd::math::sinh<16>(ymd::math::fixed<16, int32_t>::from_bits(533272)).to_bits() == 112031718);  // bomb
    static_assert(ymd::math::sinh<16>(ymd::math::fixed<16, int32_t>::from_bits(-37034)).to_bits() == -39037);  // bomb
    static_assert(ymd::math::sinh<16>(ymd::math::fixed<16, int32_t>::from_bits(-521031)).to_bits() == -92944184);  // bomb
    static_assert(ymd::math::sinh<16>(ymd::math::fixed<16, int32_t>::from_bits(107035)).to_bits() == 161384);  // bomb
    static_assert(ymd::math::sinh<16>(ymd::math::fixed<16, int32_t>::from_bits(618071)).to_bits() == 408589980);  // bomb
    static_assert(ymd::math::sinh<16>(ymd::math::fixed<16, int32_t>::from_bits(-632487)).to_bits() == -509119551);  // bomb
    static_assert(ymd::math::sinh<16>(ymd::math::fixed<16, int32_t>::from_bits(40050)).to_bits() == 42590);  // bomb
    static_assert(ymd::math::sinh<16>(ymd::math::fixed<16, int32_t>::from_bits(456872)).to_bits() == 34918254);  // bomb
    static_assert(ymd::math::sinh<16>(ymd::math::fixed<16, int32_t>::from_bits(-527231)).to_bits() == -102166482);  // bomb
    static_assert(ymd::math::sinh<16>(ymd::math::fixed<16, int32_t>::from_bits(379973)).to_bits() == 10800752);  // bomb
    static_assert(ymd::math::sinh<16>(ymd::math::fixed<16, int32_t>::from_bits(-217652)).to_bits() == -906194);  // bomb
    static_assert(ymd::math::sinh<16>(ymd::math::fixed<16, int32_t>::from_bits(114317)).to_bits() == 181775);  // bomb
    static_assert(ymd::math::sinh<16>(ymd::math::fixed<16, int32_t>::from_bits(-249719)).to_bits() == -1479370);  // bomb
    static_assert(ymd::math::sinh<16>(ymd::math::fixed<16, int32_t>::from_bits(-570913)).to_bits() == -198966837);  // bomb
    static_assert(ymd::math::sinh<16>(ymd::math::fixed<16, int32_t>::from_bits(270318)).to_bits() == 2026198);  // bomb
    static_assert(ymd::math::sinh<16>(ymd::math::fixed<16, int32_t>::from_bits(-121314)).to_bits() == -203482);  // bomb
    static_assert(ymd::math::sinh<16>(ymd::math::fixed<16, int32_t>::from_bits(371483)).to_bits() == 9488361);  // bomb
    static_assert(ymd::math::sinh<16>(ymd::math::fixed<16, int32_t>::from_bits(249837)).to_bits() == 1482038);  // bomb
    static_assert(ymd::math::sinh<16>(ymd::math::fixed<16, int32_t>::from_bits(-137305)).to_bits() == -262251);  // bomb
    static_assert(ymd::math::sinh<16>(ymd::math::fixed<16, int32_t>::from_bits(528349)).to_bits() == 103924325);  // bomb
    static_assert(ymd::math::sinh<16>(ymd::math::fixed<16, int32_t>::from_bits(668723)).to_bits() == 885011241);  // bomb
    static_assert(ymd::math::sinh<16>(ymd::math::fixed<16, int32_t>::from_bits(651883)).to_bits() == 684468303);  // bomb
    static_assert(ymd::math::sinh<16>(ymd::math::fixed<16, int32_t>::from_bits(589365)).to_bits() == 263668689);  // bomb
    static_assert(ymd::math::sinh<16>(ymd::math::fixed<16, int32_t>::from_bits(-567240)).to_bits() == -188122365);  // bomb
    static_assert(ymd::math::sinh<16>(ymd::math::fixed<16, int32_t>::from_bits(343337)).to_bits() == 6175414);  // bomb
    static_assert(ymd::math::sinh<16>(ymd::math::fixed<16, int32_t>::from_bits(-165073)).to_bits() == -404138);  // bomb
    static_assert(ymd::math::sinh<16>(ymd::math::fixed<16, int32_t>::from_bits(-502389)).to_bits() == -69933494);  // bomb
    static_assert(ymd::math::sinh<16>(ymd::math::fixed<16, int32_t>::from_bits(282671)).to_bits() == 2446687);  // bomb
    static_assert(ymd::math::sinh<16>(ymd::math::fixed<16, int32_t>::from_bits(339433)).to_bits() == 5818264);  // bomb
    static_assert(ymd::math::sinh<16>(ymd::math::fixed<16, int32_t>::from_bits(-630536)).to_bits() == -494186495);  // bomb
    static_assert(ymd::math::sinh<16>(ymd::math::fixed<16, int32_t>::from_bits(-195611)).to_bits() == -646569);  // bomb
    static_assert(ymd::math::sinh<16>(ymd::math::fixed<16, int32_t>::from_bits(-477699)).to_bits() == -47980993);  // bomb
    static_assert(ymd::math::sinh<16>(ymd::math::fixed<16, int32_t>::from_bits(-614094)).to_bits() == -384532362);  // bomb
    static_assert(ymd::math::sinh<16>(ymd::math::fixed<16, int32_t>::from_bits(-19197)).to_bits() == -19473);  // bomb
    static_assert(ymd::math::sinh<16>(ymd::math::fixed<16, int32_t>::from_bits(-370904)).to_bits() == -9404900);  // bomb
    static_assert(ymd::math::sinh<16>(ymd::math::fixed<16, int32_t>::from_bits(-268217)).to_bits() == -1962236);  // bomb
    static_assert(ymd::math::sinh<16>(ymd::math::fixed<16, int32_t>::from_bits(-104767)).to_bits() == -155452);  // bomb
    static_assert(ymd::math::sinh<16>(ymd::math::fixed<16, int32_t>::from_bits(-344005)).to_bits() == -6238684);  // bomb
    static_assert(ymd::math::sinh<16>(ymd::math::fixed<16, int32_t>::from_bits(552278)).to_bits() == 149723552);  // bomb
    static_assert(ymd::math::sinh<16>(ymd::math::fixed<16, int32_t>::from_bits(-571112)).to_bits() == -199571917);  // bomb
    static_assert(ymd::math::sinh<16>(ymd::math::fixed<16, int32_t>::from_bits(238663)).to_bits() == 1249469);  // bomb
    static_assert(ymd::math::sinh<16>(ymd::math::fixed<16, int32_t>::from_bits(-584757)).to_bits() == -245766241);  // bomb
    static_assert(ymd::math::sinh<16>(ymd::math::fixed<16, int32_t>::from_bits(648098)).to_bits() == 646057055);  // bomb
    static_assert(ymd::math::sinh<16>(ymd::math::fixed<16, int32_t>::from_bits(-349953)).to_bits() == -6831424);  // bomb
    static_assert(ymd::math::sinh<16>(ymd::math::fixed<16, int32_t>::from_bits(101425)).to_bits() == 147047);  // bomb
    static_assert(ymd::math::sinh<16>(ymd::math::fixed<16, int32_t>::from_bits(379665)).to_bits() == 10750110);  // bomb
    static_assert(ymd::math::sinh<16>(ymd::math::fixed<16, int32_t>::from_bits(401859)).to_bits() == 15083088);  // bomb
// ---- cosh<16>（64 点，域 [-681391, 681391]）----
    static_assert(ymd::math::cosh<16>(ymd::math::fixed<16, int32_t>::from_bits(489096)).to_bits() == 57094636u);  // bomb
    static_assert(ymd::math::cosh<16>(ymd::math::fixed<16, int32_t>::from_bits(667984)).to_bits() == 875087695u);  // bomb
    static_assert(ymd::math::cosh<16>(ymd::math::fixed<16, int32_t>::from_bits(299440)).to_bits() == 3161025u);  // bomb
    static_assert(ymd::math::cosh<16>(ymd::math::fixed<16, int32_t>::from_bits(145866)).to_bits() == 306980u);  // bomb
    static_assert(ymd::math::cosh<16>(ymd::math::fixed<16, int32_t>::from_bits(11922)).to_bits() == 66624u);  // bomb
    static_assert(ymd::math::cosh<16>(ymd::math::fixed<16, int32_t>::from_bits(375507)).to_bits() == 10089444u);  // bomb
    static_assert(ymd::math::cosh<16>(ymd::math::fixed<16, int32_t>::from_bits(266662)).to_bits() == 1917320u);  // bomb
    static_assert(ymd::math::cosh<16>(ymd::math::fixed<16, int32_t>::from_bits(193552)).to_bits() == 629886u);  // bomb
    static_assert(ymd::math::cosh<16>(ymd::math::fixed<16, int32_t>::from_bits(406942)).to_bits() == 16299645u);  // bomb
    static_assert(ymd::math::cosh<16>(ymd::math::fixed<16, int32_t>::from_bits(-6747)).to_bits() == 65884u);  // bomb
    static_assert(ymd::math::cosh<16>(ymd::math::fixed<16, int32_t>::from_bits(410739)).to_bits() == 17271893u);  // bomb
    static_assert(ymd::math::cosh<16>(ymd::math::fixed<16, int32_t>::from_bits(644117)).to_bits() == 607980365u);  // bomb
    static_assert(ymd::math::cosh<16>(ymd::math::fixed<16, int32_t>::from_bits(28206)).to_bits() == 71701u);  // bomb
    static_assert(ymd::math::cosh<16>(ymd::math::fixed<16, int32_t>::from_bits(179526)).to_bits() == 509265u);  // bomb
    static_assert(ymd::math::cosh<16>(ymd::math::fixed<16, int32_t>::from_bits(120111)).to_bits() == 210076u);  // bomb
    static_assert(ymd::math::cosh<16>(ymd::math::fixed<16, int32_t>::from_bits(492692)).to_bits() == 60314995u);  // bomb
    static_assert(ymd::math::cosh<16>(ymd::math::fixed<16, int32_t>::from_bits(127133)).to_bits() == 232709u);  // bomb
    static_assert(ymd::math::cosh<16>(ymd::math::fixed<16, int32_t>::from_bits(533272)).to_bits() == 112031738u);  // bomb
    static_assert(ymd::math::cosh<16>(ymd::math::fixed<16, int32_t>::from_bits(-37034)).to_bits() == 76281u);  // bomb
    static_assert(ymd::math::cosh<16>(ymd::math::fixed<16, int32_t>::from_bits(-521031)).to_bits() == 92944208u);  // bomb
    static_assert(ymd::math::cosh<16>(ymd::math::fixed<16, int32_t>::from_bits(107035)).to_bits() == 174184u);  // bomb
    static_assert(ymd::math::cosh<16>(ymd::math::fixed<16, int32_t>::from_bits(618071)).to_bits() == 408589984u);  // bomb
    static_assert(ymd::math::cosh<16>(ymd::math::fixed<16, int32_t>::from_bits(-632487)).to_bits() == 509119555u);  // bomb
    static_assert(ymd::math::cosh<16>(ymd::math::fixed<16, int32_t>::from_bits(40050)).to_bits() == 78160u);  // bomb
    static_assert(ymd::math::cosh<16>(ymd::math::fixed<16, int32_t>::from_bits(456872)).to_bits() == 34918316u);  // bomb
    static_assert(ymd::math::cosh<16>(ymd::math::fixed<16, int32_t>::from_bits(-527231)).to_bits() == 102166504u);  // bomb
    static_assert(ymd::math::cosh<16>(ymd::math::fixed<16, int32_t>::from_bits(379973)).to_bits() == 10800951u);  // bomb
    static_assert(ymd::math::cosh<16>(ymd::math::fixed<16, int32_t>::from_bits(-217652)).to_bits() == 908560u);  // bomb
    static_assert(ymd::math::cosh<16>(ymd::math::fixed<16, int32_t>::from_bits(114317)).to_bits() == 193229u);  // bomb
    static_assert(ymd::math::cosh<16>(ymd::math::fixed<16, int32_t>::from_bits(-249719)).to_bits() == 1480822u);  // bomb
    static_assert(ymd::math::cosh<16>(ymd::math::fixed<16, int32_t>::from_bits(-570913)).to_bits() == 198966849u);  // bomb
    static_assert(ymd::math::cosh<16>(ymd::math::fixed<16, int32_t>::from_bits(270318)).to_bits() == 2027258u);  // bomb
    static_assert(ymd::math::cosh<16>(ymd::math::fixed<16, int32_t>::from_bits(-121314)).to_bits() == 213776u);  // bomb
    static_assert(ymd::math::cosh<16>(ymd::math::fixed<16, int32_t>::from_bits(371483)).to_bits() == 9488588u);  // bomb
    static_assert(ymd::math::cosh<16>(ymd::math::fixed<16, int32_t>::from_bits(249837)).to_bits() == 1483487u);  // bomb
    static_assert(ymd::math::cosh<16>(ymd::math::fixed<16, int32_t>::from_bits(-137305)).to_bits() == 270315u);  // bomb
    static_assert(ymd::math::cosh<16>(ymd::math::fixed<16, int32_t>::from_bits(528349)).to_bits() == 103924346u);  // bomb
    static_assert(ymd::math::cosh<16>(ymd::math::fixed<16, int32_t>::from_bits(668723)).to_bits() == 885011244u);  // bomb
    static_assert(ymd::math::cosh<16>(ymd::math::fixed<16, int32_t>::from_bits(651883)).to_bits() == 684468307u);  // bomb
    static_assert(ymd::math::cosh<16>(ymd::math::fixed<16, int32_t>::from_bits(589365)).to_bits() == 263668698u);  // bomb
    static_assert(ymd::math::cosh<16>(ymd::math::fixed<16, int32_t>::from_bits(-567240)).to_bits() == 188122377u);  // bomb
    static_assert(ymd::math::cosh<16>(ymd::math::fixed<16, int32_t>::from_bits(343337)).to_bits() == 6175762u);  // bomb
    static_assert(ymd::math::cosh<16>(ymd::math::fixed<16, int32_t>::from_bits(-165073)).to_bits() == 409418u);  // bomb
    static_assert(ymd::math::cosh<16>(ymd::math::fixed<16, int32_t>::from_bits(-502389)).to_bits() == 69933525u);  // bomb
    static_assert(ymd::math::cosh<16>(ymd::math::fixed<16, int32_t>::from_bits(282671)).to_bits() == 2447565u);  // bomb
    static_assert(ymd::math::cosh<16>(ymd::math::fixed<16, int32_t>::from_bits(339433)).to_bits() == 5818633u);  // bomb
    static_assert(ymd::math::cosh<16>(ymd::math::fixed<16, int32_t>::from_bits(-630536)).to_bits() == 494186499u);  // bomb
    static_assert(ymd::math::cosh<16>(ymd::math::fixed<16, int32_t>::from_bits(-195611)).to_bits() == 649883u);  // bomb
    static_assert(ymd::math::cosh<16>(ymd::math::fixed<16, int32_t>::from_bits(-477699)).to_bits() == 47981038u);  // bomb
    static_assert(ymd::math::cosh<16>(ymd::math::fixed<16, int32_t>::from_bits(-614094)).to_bits() == 384532368u);  // bomb
    static_assert(ymd::math::cosh<16>(ymd::math::fixed<16, int32_t>::from_bits(-19197)).to_bits() == 68367u);  // bomb
    static_assert(ymd::math::cosh<16>(ymd::math::fixed<16, int32_t>::from_bits(-370904)).to_bits() == 9405129u);  // bomb
    static_assert(ymd::math::cosh<16>(ymd::math::fixed<16, int32_t>::from_bits(-268217)).to_bits() == 1963331u);  // bomb
    static_assert(ymd::math::cosh<16>(ymd::math::fixed<16, int32_t>::from_bits(-104767)).to_bits() == 168702u);  // bomb
    static_assert(ymd::math::cosh<16>(ymd::math::fixed<16, int32_t>::from_bits(-344005)).to_bits() == 6239028u);  // bomb
    static_assert(ymd::math::cosh<16>(ymd::math::fixed<16, int32_t>::from_bits(552278)).to_bits() == 149723566u);  // bomb
    static_assert(ymd::math::cosh<16>(ymd::math::fixed<16, int32_t>::from_bits(-571112)).to_bits() == 199571929u);  // bomb
    static_assert(ymd::math::cosh<16>(ymd::math::fixed<16, int32_t>::from_bits(238663)).to_bits() == 1251187u);  // bomb
    static_assert(ymd::math::cosh<16>(ymd::math::fixed<16, int32_t>::from_bits(-584757)).to_bits() == 245766251u);  // bomb
    static_assert(ymd::math::cosh<16>(ymd::math::fixed<16, int32_t>::from_bits(648098)).to_bits() == 646057059u);  // bomb
    static_assert(ymd::math::cosh<16>(ymd::math::fixed<16, int32_t>::from_bits(-349953)).to_bits() == 6831738u);  // bomb
    static_assert(ymd::math::cosh<16>(ymd::math::fixed<16, int32_t>::from_bits(101425)).to_bits() == 160990u);  // bomb
    static_assert(ymd::math::cosh<16>(ymd::math::fixed<16, int32_t>::from_bits(379665)).to_bits() == 10750310u);  // bomb
    static_assert(ymd::math::cosh<16>(ymd::math::fixed<16, int32_t>::from_bits(401859)).to_bits() == 15083231u);  // bomb
// ---- tanh<16>（64 点，域 [-340695, 340695]）----
    static_assert(ymd::math::tanh<16>(ymd::math::fixed<16, int32_t>::from_bits(-220146)).to_bits() == -65376);  // bomb
    static_assert(ymd::math::tanh<16>(ymd::math::fixed<16, int32_t>::from_bits(28662)).to_bits() == 26966);  // bomb
    static_assert(ymd::math::tanh<16>(ymd::math::fixed<16, int32_t>::from_bits(-34069)).to_bits() == -31298);  // bomb
    static_assert(ymd::math::tanh<16>(ymd::math::fixed<16, int32_t>::from_bits(187911)).to_bits() == 65114);  // bomb
    static_assert(ymd::math::tanh<16>(ymd::math::fixed<16, int32_t>::from_bits(-78639)).to_bits() == -54632);  // bomb
    static_assert(ymd::math::tanh<16>(ymd::math::fixed<16, int32_t>::from_bits(13697)).to_bits() == 13502);  // bomb
    static_assert(ymd::math::tanh<16>(ymd::math::fixed<16, int32_t>::from_bits(170362)).to_bits() == 64818);  // bomb
    static_assert(ymd::math::tanh<16>(ymd::math::fixed<16, int32_t>::from_bits(2258)).to_bits() == 2258);  // bomb
    static_assert(ymd::math::tanh<16>(ymd::math::fixed<16, int32_t>::from_bits(99366)).to_bits() == 59510);  // bomb
    static_assert(ymd::math::tanh<16>(ymd::math::fixed<16, int32_t>::from_bits(194552)).to_bits() == 65192);  // bomb
    static_assert(ymd::math::tanh<16>(ymd::math::fixed<16, int32_t>::from_bits(170797)).to_bits() == 64826);  // bomb
    static_assert(ymd::math::tanh<16>(ymd::math::fixed<16, int32_t>::from_bits(71741)).to_bits() == 52336);  // bomb
    static_assert(ymd::math::tanh<16>(ymd::math::fixed<16, int32_t>::from_bits(-141760)).to_bits() == -63824);  // bomb
    static_assert(ymd::math::tanh<16>(ymd::math::fixed<16, int32_t>::from_bits(-62778)).to_bits() == -48714);  // bomb
    static_assert(ymd::math::tanh<16>(ymd::math::fixed<16, int32_t>::from_bits(-146312)).to_bits() == -64042);  // bomb
    static_assert(ymd::math::tanh<16>(ymd::math::fixed<16, int32_t>::from_bits(-317421)).to_bits() == -65528);  // bomb
    static_assert(ymd::math::tanh<16>(ymd::math::fixed<16, int32_t>::from_bits(120285)).to_bits() == 62284);  // bomb
    static_assert(ymd::math::tanh<16>(ymd::math::fixed<16, int32_t>::from_bits(274349)).to_bits() == 65506);  // bomb
    static_assert(ymd::math::tanh<16>(ymd::math::fixed<16, int32_t>::from_bits(267493)).to_bits() == 65500);  // bomb
    static_assert(ymd::math::tanh<16>(ymd::math::fixed<16, int32_t>::from_bits(175426)).to_bits() == 64920);  // bomb
    static_assert(ymd::math::tanh<16>(ymd::math::fixed<16, int32_t>::from_bits(-244510)).to_bits() == -65460);  // bomb
    static_assert(ymd::math::tanh<16>(ymd::math::fixed<16, int32_t>::from_bits(-20437)).to_bits() == -19798);  // bomb
    static_assert(ymd::math::tanh<16>(ymd::math::fixed<16, int32_t>::from_bits(-119004)).to_bits() == -62154);  // bomb
    static_assert(ymd::math::tanh<16>(ymd::math::fixed<16, int32_t>::from_bits(173259)).to_bits() == 64878);  // bomb
    static_assert(ymd::math::tanh<16>(ymd::math::fixed<16, int32_t>::from_bits(-157799)).to_bits() == -64480);  // bomb
    static_assert(ymd::math::tanh<16>(ymd::math::fixed<16, int32_t>::from_bits(206496)).to_bits() == 65298);  // bomb
    static_assert(ymd::math::tanh<16>(ymd::math::fixed<16, int32_t>::from_bits(227793)).to_bits() == 65412);  // bomb
    static_assert(ymd::math::tanh<16>(ymd::math::fixed<16, int32_t>::from_bits(-234769)).to_bits() == -65434);  // bomb
    static_assert(ymd::math::tanh<16>(ymd::math::fixed<16, int32_t>::from_bits(-311132)).to_bits() == -65526);  // bomb
    static_assert(ymd::math::tanh<16>(ymd::math::fixed<16, int32_t>::from_bits(-3387)).to_bits() == -3384);  // bomb
    static_assert(ymd::math::tanh<16>(ymd::math::fixed<16, int32_t>::from_bits(-267867)).to_bits() == -65498);  // bomb
    static_assert(ymd::math::tanh<16>(ymd::math::fixed<16, int32_t>::from_bits(-135346)).to_bits() == -63460);  // bomb
    static_assert(ymd::math::tanh<16>(ymd::math::fixed<16, int32_t>::from_bits(14536)).to_bits() == 14304);  // bomb
    static_assert(ymd::math::tanh<16>(ymd::math::fixed<16, int32_t>::from_bits(-103142)).to_bits() == -60136);  // bomb
    static_assert(ymd::math::tanh<16>(ymd::math::fixed<16, int32_t>::from_bits(137353)).to_bits() == 63584);  // bomb
    static_assert(ymd::math::tanh<16>(ymd::math::fixed<16, int32_t>::from_bits(294908)).to_bits() == 65520);  // bomb
    static_assert(ymd::math::tanh<16>(ymd::math::fixed<16, int32_t>::from_bits(-143550)).to_bits() == -63914);  // bomb
    static_assert(ymd::math::tanh<16>(ymd::math::fixed<16, int32_t>::from_bits(-74165)).to_bits() == -53188);  // bomb
    static_assert(ymd::math::tanh<16>(ymd::math::fixed<16, int32_t>::from_bits(-193938)).to_bits() == -65182);  // bomb
    static_assert(ymd::math::tanh<16>(ymd::math::fixed<16, int32_t>::from_bits(254942)).to_bits() == 65482);  // bomb
    static_assert(ymd::math::tanh<16>(ymd::math::fixed<16, int32_t>::from_bits(-161005)).to_bits() == -64578);  // bomb
    static_assert(ymd::math::tanh<16>(ymd::math::fixed<16, int32_t>::from_bits(-200149)).to_bits() == -65244);  // bomb
    static_assert(ymd::math::tanh<16>(ymd::math::fixed<16, int32_t>::from_bits(-179064)).to_bits() == -64982);  // bomb
    static_assert(ymd::math::tanh<16>(ymd::math::fixed<16, int32_t>::from_bits(47859)).to_bits() == 40846);  // bomb
    static_assert(ymd::math::tanh<16>(ymd::math::fixed<16, int32_t>::from_bits(-147422)).to_bits() == -64092);  // bomb
    static_assert(ymd::math::tanh<16>(ymd::math::fixed<16, int32_t>::from_bits(99161)).to_bits() == 59474);  // bomb
    static_assert(ymd::math::tanh<16>(ymd::math::fixed<16, int32_t>::from_bits(127951)).to_bits() == 62948);  // bomb
    static_assert(ymd::math::tanh<16>(ymd::math::fixed<16, int32_t>::from_bits(-253836)).to_bits() == -65478);  // bomb
    static_assert(ymd::math::tanh<16>(ymd::math::fixed<16, int32_t>::from_bits(-92218)).to_bits() == -58122);  // bomb
    static_assert(ymd::math::tanh<16>(ymd::math::fixed<16, int32_t>::from_bits(94717)).to_bits() == 58640);  // bomb
    static_assert(ymd::math::tanh<16>(ymd::math::fixed<16, int32_t>::from_bits(25284)).to_bits() == 24102);  // bomb
    static_assert(ymd::math::tanh<16>(ymd::math::fixed<16, int32_t>::from_bits(-174543)).to_bits() == -64900);  // bomb
    static_assert(ymd::math::tanh<16>(ymd::math::fixed<16, int32_t>::from_bits(139468)).to_bits() == 63704);  // bomb
    static_assert(ymd::math::tanh<16>(ymd::math::fixed<16, int32_t>::from_bits(320751)).to_bits() == 65530);  // bomb
    static_assert(ymd::math::tanh<16>(ymd::math::fixed<16, int32_t>::from_bits(-175511)).to_bits() == -64920);  // bomb
    static_assert(ymd::math::tanh<16>(ymd::math::fixed<16, int32_t>::from_bits(317842)).to_bits() == 65528);  // bomb
    static_assert(ymd::math::tanh<16>(ymd::math::fixed<16, int32_t>::from_bits(235652)).to_bits() == 65438);  // bomb
    static_assert(ymd::math::tanh<16>(ymd::math::fixed<16, int32_t>::from_bits(-222433)).to_bits() == -65386);  // bomb
    static_assert(ymd::math::tanh<16>(ymd::math::fixed<16, int32_t>::from_bits(248762)).to_bits() == 65470);  // bomb
    static_assert(ymd::math::tanh<16>(ymd::math::fixed<16, int32_t>::from_bits(-231220)).to_bits() == -65424);  // bomb
    static_assert(ymd::math::tanh<16>(ymd::math::fixed<16, int32_t>::from_bits(-218724)).to_bits() == -65370);  // bomb
    static_assert(ymd::math::tanh<16>(ymd::math::fixed<16, int32_t>::from_bits(-332870)).to_bits() == -65530);  // bomb
    static_assert(ymd::math::tanh<16>(ymd::math::fixed<16, int32_t>::from_bits(44996)).to_bits() == 39046);  // bomb
    static_assert(ymd::math::tanh<16>(ymd::math::fixed<16, int32_t>::from_bits(229449)).to_bits() == 65418);  // bomb
// ---- sigmoid<16>（64 点，域 [-681391, 681391]）----
    static_assert(ymd::math::sigmoid<16>(ymd::math::fixed<16, int32_t>::from_bits(309705)).to_bits() == 64959u);  // bomb
    static_assert(ymd::math::sigmoid<16>(ymd::math::fixed<16, int32_t>::from_bits(-524985)).to_bits() == 21u);  // bomb
    static_assert(ymd::math::sigmoid<16>(ymd::math::fixed<16, int32_t>::from_bits(-49920)).to_bits() == 20858u);  // bomb
    static_assert(ymd::math::sigmoid<16>(ymd::math::fixed<16, int32_t>::from_bits(-423617)).to_bits() == 101u);  // bomb
    static_assert(ymd::math::sigmoid<16>(ymd::math::fixed<16, int32_t>::from_bits(-676306)).to_bits() == 2u);  // bomb
    static_assert(ymd::math::sigmoid<16>(ymd::math::fixed<16, int32_t>::from_bits(407702)).to_bits() == 65405u);  // bomb
    static_assert(ymd::math::sigmoid<16>(ymd::math::fixed<16, int32_t>::from_bits(419415)).to_bits() == 65427u);  // bomb
    static_assert(ymd::math::sigmoid<16>(ymd::math::fixed<16, int32_t>::from_bits(-306998)).to_bits() == 599u);  // bomb
    static_assert(ymd::math::sigmoid<16>(ymd::math::fixed<16, int32_t>::from_bits(454637)).to_bits() == 65472u);  // bomb
    static_assert(ymd::math::sigmoid<16>(ymd::math::fixed<16, int32_t>::from_bits(366566)).to_bits() == 65292u);  // bomb
    static_assert(ymd::math::sigmoid<16>(ymd::math::fixed<16, int32_t>::from_bits(-60106)).to_bits() == 18713u);  // bomb
    static_assert(ymd::math::sigmoid<16>(ymd::math::fixed<16, int32_t>::from_bits(-190885)).to_bits() == 3377u);  // bomb
    static_assert(ymd::math::sigmoid<16>(ymd::math::fixed<16, int32_t>::from_bits(322849)).to_bits() == 65063u);  // bomb
    static_assert(ymd::math::sigmoid<16>(ymd::math::fixed<16, int32_t>::from_bits(-170651)).to_bits() == 4514u);  // bomb
    static_assert(ymd::math::sigmoid<16>(ymd::math::fixed<16, int32_t>::from_bits(-644997)).to_bits() == 3u);  // bomb
    static_assert(ymd::math::sigmoid<16>(ymd::math::fixed<16, int32_t>::from_bits(-184612)).to_bits() == 3697u);  // bomb
    static_assert(ymd::math::sigmoid<16>(ymd::math::fixed<16, int32_t>::from_bits(-58828)).to_bits() == 18974u);  // bomb
    static_assert(ymd::math::sigmoid<16>(ymd::math::fixed<16, int32_t>::from_bits(90351)).to_bits() == 52348u);  // bomb
    static_assert(ymd::math::sigmoid<16>(ymd::math::fixed<16, int32_t>::from_bits(-80438)).to_bits() == 14852u);  // bomb
    static_assert(ymd::math::sigmoid<16>(ymd::math::fixed<16, int32_t>::from_bits(-402509)).to_bits() == 140u);  // bomb
    static_assert(ymd::math::sigmoid<16>(ymd::math::fixed<16, int32_t>::from_bits(-309643)).to_bits() == 576u);  // bomb
    static_assert(ymd::math::sigmoid<16>(ymd::math::fixed<16, int32_t>::from_bits(-312917)).to_bits() == 548u);  // bomb
    static_assert(ymd::math::sigmoid<16>(ymd::math::fixed<16, int32_t>::from_bits(310432)).to_bits() == 64966u);  // bomb
    static_assert(ymd::math::sigmoid<16>(ymd::math::fixed<16, int32_t>::from_bits(266943)).to_bits() == 64438u);  // bomb
    static_assert(ymd::math::sigmoid<16>(ymd::math::fixed<16, int32_t>::from_bits(-302104)).to_bits() == 645u);  // bomb
    static_assert(ymd::math::sigmoid<16>(ymd::math::fixed<16, int32_t>::from_bits(362546)).to_bits() == 65277u);  // bomb
    static_assert(ymd::math::sigmoid<16>(ymd::math::fixed<16, int32_t>::from_bits(402767)).to_bits() == 65395u);  // bomb
    static_assert(ymd::math::sigmoid<16>(ymd::math::fixed<16, int32_t>::from_bits(-100134)).to_bits() == 11684u);  // bomb
    static_assert(ymd::math::sigmoid<16>(ymd::math::fixed<16, int32_t>::from_bits(-448537)).to_bits() == 69u);  // bomb
    static_assert(ymd::math::sigmoid<16>(ymd::math::fixed<16, int32_t>::from_bits(237672)).to_bits() == 63837u);  // bomb
    static_assert(ymd::math::sigmoid<16>(ymd::math::fixed<16, int32_t>::from_bits(612710)).to_bits() == 65530u);  // bomb
    static_assert(ymd::math::sigmoid<16>(ymd::math::fixed<16, int32_t>::from_bits(490332)).to_bits() == 65499u);  // bomb
    static_assert(ymd::math::sigmoid<16>(ymd::math::fixed<16, int32_t>::from_bits(13141)).to_bits() == 36042u);  // bomb
    static_assert(ymd::math::sigmoid<16>(ymd::math::fixed<16, int32_t>::from_bits(-241488)).to_bits() == 1604u);  // bomb
    static_assert(ymd::math::sigmoid<16>(ymd::math::fixed<16, int32_t>::from_bits(156185)).to_bits() == 60000u);  // bomb
    static_assert(ymd::math::sigmoid<16>(ymd::math::fixed<16, int32_t>::from_bits(343818)).to_bits() == 65192u);  // bomb
    static_assert(ymd::math::sigmoid<16>(ymd::math::fixed<16, int32_t>::from_bits(-489818)).to_bits() == 37u);  // bomb
    static_assert(ymd::math::sigmoid<16>(ymd::math::fixed<16, int32_t>::from_bits(245502)).to_bits() == 64023u);  // bomb
    static_assert(ymd::math::sigmoid<16>(ymd::math::fixed<16, int32_t>::from_bits(39673)).to_bits() == 42393u);  // bomb
    static_assert(ymd::math::sigmoid<16>(ymd::math::fixed<16, int32_t>::from_bits(80312)).to_bits() == 50660u);  // bomb
    static_assert(ymd::math::sigmoid<16>(ymd::math::fixed<16, int32_t>::from_bits(154121)).to_bits() == 59838u);  // bomb
    static_assert(ymd::math::sigmoid<16>(ymd::math::fixed<16, int32_t>::from_bits(474547)).to_bits() == 65489u);  // bomb
    static_assert(ymd::math::sigmoid<16>(ymd::math::fixed<16, int32_t>::from_bits(-386991)).to_bits() == 178u);  // bomb
    static_assert(ymd::math::sigmoid<16>(ymd::math::fixed<16, int32_t>::from_bits(286389)).to_bits() == 64716u);  // bomb
    static_assert(ymd::math::sigmoid<16>(ymd::math::fixed<16, int32_t>::from_bits(-89747)).to_bits() == 13284u);  // bomb
    static_assert(ymd::math::sigmoid<16>(ymd::math::fixed<16, int32_t>::from_bits(197517)).to_bits() == 62468u);  // bomb
    static_assert(ymd::math::sigmoid<16>(ymd::math::fixed<16, int32_t>::from_bits(-481321)).to_bits() == 42u);  // bomb
    static_assert(ymd::math::sigmoid<16>(ymd::math::fixed<16, int32_t>::from_bits(71)).to_bits() == 32785u);  // bomb
    static_assert(ymd::math::sigmoid<16>(ymd::math::fixed<16, int32_t>::from_bits(-588630)).to_bits() == 8u);  // bomb
    static_assert(ymd::math::sigmoid<16>(ymd::math::fixed<16, int32_t>::from_bits(450937)).to_bits() == 65468u);  // bomb
    static_assert(ymd::math::sigmoid<16>(ymd::math::fixed<16, int32_t>::from_bits(-139571)).to_bits() == 6962u);  // bomb
    static_assert(ymd::math::sigmoid<16>(ymd::math::fixed<16, int32_t>::from_bits(623758)).to_bits() == 65531u);  // bomb
    static_assert(ymd::math::sigmoid<16>(ymd::math::fixed<16, int32_t>::from_bits(-169638)).to_bits() == 4579u);  // bomb
    static_assert(ymd::math::sigmoid<16>(ymd::math::fixed<16, int32_t>::from_bits(129841)).to_bits() == 57593u);  // bomb
    static_assert(ymd::math::sigmoid<16>(ymd::math::fixed<16, int32_t>::from_bits(337572)).to_bits() == 65158u);  // bomb
    static_assert(ymd::math::sigmoid<16>(ymd::math::fixed<16, int32_t>::from_bits(-655332)).to_bits() == 2u);  // bomb
    static_assert(ymd::math::sigmoid<16>(ymd::math::fixed<16, int32_t>::from_bits(632185)).to_bits() == 65531u);  // bomb
    static_assert(ymd::math::sigmoid<16>(ymd::math::fixed<16, int32_t>::from_bits(198314)).to_bits() == 62504u);  // bomb
    static_assert(ymd::math::sigmoid<16>(ymd::math::fixed<16, int32_t>::from_bits(-108541)).to_bits() == 10503u);  // bomb
    static_assert(ymd::math::sigmoid<16>(ymd::math::fixed<16, int32_t>::from_bits(-40108)).to_bits() == 23042u);  // bomb
    static_assert(ymd::math::sigmoid<16>(ymd::math::fixed<16, int32_t>::from_bits(-43713)).to_bits() == 22227u);  // bomb
    static_assert(ymd::math::sigmoid<16>(ymd::math::fixed<16, int32_t>::from_bits(162440)).to_bits() == 60465u);  // bomb
    static_assert(ymd::math::sigmoid<16>(ymd::math::fixed<16, int32_t>::from_bits(584272)).to_bits() == 65526u);  // bomb
    static_assert(ymd::math::sigmoid<16>(ymd::math::fixed<16, int32_t>::from_bits(359445)).to_bits() == 65265u);  // bomb
// ---- artanh<16>（64 点，域 [-32767, 32767]）----
    static_assert(ymd::math::artanh<16>(ymd::math::fixed<16, int32_t>::from_bits(1976)).to_bits() == 1976);  // bomb
    static_assert(ymd::math::artanh<16>(ymd::math::fixed<16, int32_t>::from_bits(7376)).to_bits() == 7407);  // bomb
    static_assert(ymd::math::artanh<16>(ymd::math::fixed<16, int32_t>::from_bits(5762)).to_bits() == 5776);  // bomb
    static_assert(ymd::math::artanh<16>(ymd::math::fixed<16, int32_t>::from_bits(13397)).to_bits() == 13588);  // bomb
    static_assert(ymd::math::artanh<16>(ymd::math::fixed<16, int32_t>::from_bits(8224)).to_bits() == 8267);  // bomb
    static_assert(ymd::math::artanh<16>(ymd::math::fixed<16, int32_t>::from_bits(2373)).to_bits() == 2374);  // bomb
    static_assert(ymd::math::artanh<16>(ymd::math::fixed<16, int32_t>::from_bits(2386)).to_bits() == 2387);  // bomb
    static_assert(ymd::math::artanh<16>(ymd::math::fixed<16, int32_t>::from_bits(-11976)).to_bits() == -12112);  // bomb
    static_assert(ymd::math::artanh<16>(ymd::math::fixed<16, int32_t>::from_bits(23481)).to_bits() == 24571);  // bomb
    static_assert(ymd::math::artanh<16>(ymd::math::fixed<16, int32_t>::from_bits(-26095)).to_bits() == -27623);  // bomb
    static_assert(ymd::math::artanh<16>(ymd::math::fixed<16, int32_t>::from_bits(-13209)).to_bits() == -13392);  // bomb
    static_assert(ymd::math::artanh<16>(ymd::math::fixed<16, int32_t>::from_bits(12744)).to_bits() == 12908);  // bomb
    static_assert(ymd::math::artanh<16>(ymd::math::fixed<16, int32_t>::from_bits(27367)).to_bits() == 29148);  // bomb
    static_assert(ymd::math::artanh<16>(ymd::math::fixed<16, int32_t>::from_bits(-13091)).to_bits() == -13269);  // bomb
    static_assert(ymd::math::artanh<16>(ymd::math::fixed<16, int32_t>::from_bits(4321)).to_bits() == 4327);  // bomb
    static_assert(ymd::math::artanh<16>(ymd::math::fixed<16, int32_t>::from_bits(9061)).to_bits() == 9119);  // bomb
    static_assert(ymd::math::artanh<16>(ymd::math::fixed<16, int32_t>::from_bits(-15649)).to_bits() == -15957);  // bomb
    static_assert(ymd::math::artanh<16>(ymd::math::fixed<16, int32_t>::from_bits(-11174)).to_bits() == -11284);  // bomb
    static_assert(ymd::math::artanh<16>(ymd::math::fixed<16, int32_t>::from_bits(-15491)).to_bits() == -15789);  // bomb
    static_assert(ymd::math::artanh<16>(ymd::math::fixed<16, int32_t>::from_bits(22325)).to_bits() == 23254);  // bomb
    static_assert(ymd::math::artanh<16>(ymd::math::fixed<16, int32_t>::from_bits(17615)).to_bits() == 18058);  // bomb
    static_assert(ymd::math::artanh<16>(ymd::math::fixed<16, int32_t>::from_bits(21370)).to_bits() == 22179);  // bomb
    static_assert(ymd::math::artanh<16>(ymd::math::fixed<16, int32_t>::from_bits(2744)).to_bits() == 2745);  // bomb
    static_assert(ymd::math::artanh<16>(ymd::math::fixed<16, int32_t>::from_bits(1897)).to_bits() == 1897);  // bomb
    static_assert(ymd::math::artanh<16>(ymd::math::fixed<16, int32_t>::from_bits(-6267)).to_bits() == -6287);  // bomb
    static_assert(ymd::math::artanh<16>(ymd::math::fixed<16, int32_t>::from_bits(-21599)).to_bits() == -22437);  // bomb
    static_assert(ymd::math::artanh<16>(ymd::math::fixed<16, int32_t>::from_bits(-31839)).to_bits() == -34773);  // bomb
    static_assert(ymd::math::artanh<16>(ymd::math::fixed<16, int32_t>::from_bits(31405)).to_bits() == 34206);  // bomb
    static_assert(ymd::math::artanh<16>(ymd::math::fixed<16, int32_t>::from_bits(20134)).to_bits() == 20806);  // bomb
    static_assert(ymd::math::artanh<16>(ymd::math::fixed<16, int32_t>::from_bits(-3978)).to_bits() == -3983);  // bomb
    static_assert(ymd::math::artanh<16>(ymd::math::fixed<16, int32_t>::from_bits(-26470)).to_bits() == -28069);  // bomb
    static_assert(ymd::math::artanh<16>(ymd::math::fixed<16, int32_t>::from_bits(13374)).to_bits() == 13564);  // bomb
    static_assert(ymd::math::artanh<16>(ymd::math::fixed<16, int32_t>::from_bits(8708)).to_bits() == 8759);  // bomb
    static_assert(ymd::math::artanh<16>(ymd::math::fixed<16, int32_t>::from_bits(-20758)).to_bits() == -21497);  // bomb
    static_assert(ymd::math::artanh<16>(ymd::math::fixed<16, int32_t>::from_bits(24819)).to_bits() == 26119);  // bomb
    static_assert(ymd::math::artanh<16>(ymd::math::fixed<16, int32_t>::from_bits(-4796)).to_bits() == -4805);  // bomb
    static_assert(ymd::math::artanh<16>(ymd::math::fixed<16, int32_t>::from_bits(-23574)).to_bits() == -24678);  // bomb
    static_assert(ymd::math::artanh<16>(ymd::math::fixed<16, int32_t>::from_bits(24195)).to_bits() == 25394);  // bomb
    static_assert(ymd::math::artanh<16>(ymd::math::fixed<16, int32_t>::from_bits(24438)).to_bits() == 25675);  // bomb
    static_assert(ymd::math::artanh<16>(ymd::math::fixed<16, int32_t>::from_bits(2717)).to_bits() == 2719);  // bomb
    static_assert(ymd::math::artanh<16>(ymd::math::fixed<16, int32_t>::from_bits(5953)).to_bits() == 5969);  // bomb
    static_assert(ymd::math::artanh<16>(ymd::math::fixed<16, int32_t>::from_bits(-22374)).to_bits() == -23310);  // bomb
    static_assert(ymd::math::artanh<16>(ymd::math::fixed<16, int32_t>::from_bits(8005)).to_bits() == 8045);  // bomb
    static_assert(ymd::math::artanh<16>(ymd::math::fixed<16, int32_t>::from_bits(17247)).to_bits() == 17662);  // bomb
    static_assert(ymd::math::artanh<16>(ymd::math::fixed<16, int32_t>::from_bits(6342)).to_bits() == 6361);  // bomb
    static_assert(ymd::math::artanh<16>(ymd::math::fixed<16, int32_t>::from_bits(17188)).to_bits() == 17599);  // bomb
    static_assert(ymd::math::artanh<16>(ymd::math::fixed<16, int32_t>::from_bits(26672)).to_bits() == 28310);  // bomb
    static_assert(ymd::math::artanh<16>(ymd::math::fixed<16, int32_t>::from_bits(29172)).to_bits() == 31366);  // bomb
    static_assert(ymd::math::artanh<16>(ymd::math::fixed<16, int32_t>::from_bits(29988)).to_bits() == 32391);  // bomb
    static_assert(ymd::math::artanh<16>(ymd::math::fixed<16, int32_t>::from_bits(-24658)).to_bits() == -25931);  // bomb
    static_assert(ymd::math::artanh<16>(ymd::math::fixed<16, int32_t>::from_bits(-1339)).to_bits() == -1339);  // bomb
    static_assert(ymd::math::artanh<16>(ymd::math::fixed<16, int32_t>::from_bits(14491)).to_bits() == 14734);  // bomb
    static_assert(ymd::math::artanh<16>(ymd::math::fixed<16, int32_t>::from_bits(32653)).to_bits() == 35846);  // bomb
    static_assert(ymd::math::artanh<16>(ymd::math::fixed<16, int32_t>::from_bits(-10795)).to_bits() == -10894);  // bomb
    static_assert(ymd::math::artanh<16>(ymd::math::fixed<16, int32_t>::from_bits(-21368)).to_bits() == -22178);  // bomb
    static_assert(ymd::math::artanh<16>(ymd::math::fixed<16, int32_t>::from_bits(-5547)).to_bits() == -5561);  // bomb
    static_assert(ymd::math::artanh<16>(ymd::math::fixed<16, int32_t>::from_bits(16268)).to_bits() == 16615);  // bomb
    static_assert(ymd::math::artanh<16>(ymd::math::fixed<16, int32_t>::from_bits(-16376)).to_bits() == -16731);  // bomb
    static_assert(ymd::math::artanh<16>(ymd::math::fixed<16, int32_t>::from_bits(2009)).to_bits() == 2010);  // bomb
    static_assert(ymd::math::artanh<16>(ymd::math::fixed<16, int32_t>::from_bits(2305)).to_bits() == 2306);  // bomb
    static_assert(ymd::math::artanh<16>(ymd::math::fixed<16, int32_t>::from_bits(23269)).to_bits() == 24328);  // bomb
    static_assert(ymd::math::artanh<16>(ymd::math::fixed<16, int32_t>::from_bits(5654)).to_bits() == 5668);  // bomb
    static_assert(ymd::math::artanh<16>(ymd::math::fixed<16, int32_t>::from_bits(14059)).to_bits() == 14280);  // bomb
    static_assert(ymd::math::artanh<16>(ymd::math::fixed<16, int32_t>::from_bits(-14874)).to_bits() == -15138);  // bomb
// ---- arsinh<16>（64 点，域 [-65536, 65536]）----
    static_assert(ymd::math::arsinh<16>(ymd::math::fixed<16, int32_t>::from_bits(-19324)).to_bits() == -19053);  // bomb
    static_assert(ymd::math::arsinh<16>(ymd::math::fixed<16, int32_t>::from_bits(19451)).to_bits() == 19176);  // bomb
    static_assert(ymd::math::arsinh<16>(ymd::math::fixed<16, int32_t>::from_bits(56336)).to_bits() == 51023);  // bomb
    static_assert(ymd::math::arsinh<16>(ymd::math::fixed<16, int32_t>::from_bits(-24550)).to_bits() == -24008);  // bomb
    static_assert(ymd::math::arsinh<16>(ymd::math::fixed<16, int32_t>::from_bits(24388)).to_bits() == 23856);  // bomb
    static_assert(ymd::math::arsinh<16>(ymd::math::fixed<16, int32_t>::from_bits(6807)).to_bits() == 6795);  // bomb
    static_assert(ymd::math::arsinh<16>(ymd::math::fixed<16, int32_t>::from_bits(29914)).to_bits() == 28961);  // bomb
    static_assert(ymd::math::arsinh<16>(ymd::math::fixed<16, int32_t>::from_bits(64524)).to_bits() == 57043);  // bomb
    static_assert(ymd::math::arsinh<16>(ymd::math::fixed<16, int32_t>::from_bits(-50031)).to_bits() == -46126);  // bomb
    static_assert(ymd::math::arsinh<16>(ymd::math::fixed<16, int32_t>::from_bits(53138)).to_bits() == 48568);  // bomb
    static_assert(ymd::math::arsinh<16>(ymd::math::fixed<16, int32_t>::from_bits(-59775)).to_bits() == -53597);  // bomb
    static_assert(ymd::math::arsinh<16>(ymd::math::fixed<16, int32_t>::from_bits(-45885)).to_bits() == -42780);  // bomb
    static_assert(ymd::math::arsinh<16>(ymd::math::fixed<16, int32_t>::from_bits(40135)).to_bits() == 37973);  // bomb
    static_assert(ymd::math::arsinh<16>(ymd::math::fixed<16, int32_t>::from_bits(-50729)).to_bits() == -46680);  // bomb
    static_assert(ymd::math::arsinh<16>(ymd::math::fixed<16, int32_t>::from_bits(-39488)).to_bits() == -37420);  // bomb
    static_assert(ymd::math::arsinh<16>(ymd::math::fixed<16, int32_t>::from_bits(-31943)).to_bits() == -30796);  // bomb
    static_assert(ymd::math::arsinh<16>(ymd::math::fixed<16, int32_t>::from_bits(61256)).to_bits() == 54685);  // bomb
    static_assert(ymd::math::arsinh<16>(ymd::math::fixed<16, int32_t>::from_bits(50425)).to_bits() == 46439);  // bomb
    static_assert(ymd::math::arsinh<16>(ymd::math::fixed<16, int32_t>::from_bits(-43349)).to_bits() == -40684);  // bomb
    static_assert(ymd::math::arsinh<16>(ymd::math::fixed<16, int32_t>::from_bits(40511)).to_bits() == 38294);  // bomb
    static_assert(ymd::math::arsinh<16>(ymd::math::fixed<16, int32_t>::from_bits(3638)).to_bits() == 3635);  // bomb
    static_assert(ymd::math::arsinh<16>(ymd::math::fixed<16, int32_t>::from_bits(25411)).to_bits() == 24813);  // bomb
    static_assert(ymd::math::arsinh<16>(ymd::math::fixed<16, int32_t>::from_bits(8252)).to_bits() == 8229);  // bomb
    static_assert(ymd::math::arsinh<16>(ymd::math::fixed<16, int32_t>::from_bits(57295)).to_bits() == 51747);  // bomb
    static_assert(ymd::math::arsinh<16>(ymd::math::fixed<16, int32_t>::from_bits(23877)).to_bits() == 23377);  // bomb
    static_assert(ymd::math::arsinh<16>(ymd::math::fixed<16, int32_t>::from_bits(42037)).to_bits() == 39585);  // bomb
    static_assert(ymd::math::arsinh<16>(ymd::math::fixed<16, int32_t>::from_bits(-18225)).to_bits() == -17997);  // bomb
    static_assert(ymd::math::arsinh<16>(ymd::math::fixed<16, int32_t>::from_bits(7939)).to_bits() == 7919);  // bomb
    static_assert(ymd::math::arsinh<16>(ymd::math::fixed<16, int32_t>::from_bits(18232)).to_bits() == 18004);  // bomb
    static_assert(ymd::math::arsinh<16>(ymd::math::fixed<16, int32_t>::from_bits(32622)).to_bits() == 31405);  // bomb
    static_assert(ymd::math::arsinh<16>(ymd::math::fixed<16, int32_t>::from_bits(-36724)).to_bits() == -35031);  // bomb
    static_assert(ymd::math::arsinh<16>(ymd::math::fixed<16, int32_t>::from_bits(14007)).to_bits() == 13902);  // bomb
    static_assert(ymd::math::arsinh<16>(ymd::math::fixed<16, int32_t>::from_bits(47846)).to_bits() == 44376);  // bomb
    static_assert(ymd::math::arsinh<16>(ymd::math::fixed<16, int32_t>::from_bits(50897)).to_bits() == 46812);  // bomb
    static_assert(ymd::math::arsinh<16>(ymd::math::fixed<16, int32_t>::from_bits(18996)).to_bits() == 18739);  // bomb
    static_assert(ymd::math::arsinh<16>(ymd::math::fixed<16, int32_t>::from_bits(-18179)).to_bits() == -17953);  // bomb
    static_assert(ymd::math::arsinh<16>(ymd::math::fixed<16, int32_t>::from_bits(57612)).to_bits() == 51985);  // bomb
    static_assert(ymd::math::arsinh<16>(ymd::math::fixed<16, int32_t>::from_bits(56244)).to_bits() == 50953);  // bomb
    static_assert(ymd::math::arsinh<16>(ymd::math::fixed<16, int32_t>::from_bits(-59508)).to_bits() == -53399);  // bomb
    static_assert(ymd::math::arsinh<16>(ymd::math::fixed<16, int32_t>::from_bits(-32797)).to_bits() == -31562);  // bomb
    static_assert(ymd::math::arsinh<16>(ymd::math::fixed<16, int32_t>::from_bits(-33260)).to_bits() == -31976);  // bomb
    static_assert(ymd::math::arsinh<16>(ymd::math::fixed<16, int32_t>::from_bits(-36720)).to_bits() == -35028);  // bomb
    static_assert(ymd::math::arsinh<16>(ymd::math::fixed<16, int32_t>::from_bits(424)).to_bits() == 423);  // bomb
    static_assert(ymd::math::arsinh<16>(ymd::math::fixed<16, int32_t>::from_bits(-4344)).to_bits() == -4340);  // bomb
    static_assert(ymd::math::arsinh<16>(ymd::math::fixed<16, int32_t>::from_bits(-41343)).to_bits() == -38999);  // bomb
    static_assert(ymd::math::arsinh<16>(ymd::math::fixed<16, int32_t>::from_bits(13576)).to_bits() == 13480);  // bomb
    static_assert(ymd::math::arsinh<16>(ymd::math::fixed<16, int32_t>::from_bits(-61252)).to_bits() == -54682);  // bomb
    static_assert(ymd::math::arsinh<16>(ymd::math::fixed<16, int32_t>::from_bits(3009)).to_bits() == 3007);  // bomb
    static_assert(ymd::math::arsinh<16>(ymd::math::fixed<16, int32_t>::from_bits(207)).to_bits() == 206);  // bomb
    static_assert(ymd::math::arsinh<16>(ymd::math::fixed<16, int32_t>::from_bits(-22903)).to_bits() == -22460);  // bomb
    static_assert(ymd::math::arsinh<16>(ymd::math::fixed<16, int32_t>::from_bits(18629)).to_bits() == 18386);  // bomb
    static_assert(ymd::math::arsinh<16>(ymd::math::fixed<16, int32_t>::from_bits(8578)).to_bits() == 8553);  // bomb
    static_assert(ymd::math::arsinh<16>(ymd::math::fixed<16, int32_t>::from_bits(59740)).to_bits() == 53571);  // bomb
    static_assert(ymd::math::arsinh<16>(ymd::math::fixed<16, int32_t>::from_bits(42233)).to_bits() == 39750);  // bomb
    static_assert(ymd::math::arsinh<16>(ymd::math::fixed<16, int32_t>::from_bits(-43751)).to_bits() == -41019);  // bomb
    static_assert(ymd::math::arsinh<16>(ymd::math::fixed<16, int32_t>::from_bits(-27063)).to_bits() == -26347);  // bomb
    static_assert(ymd::math::arsinh<16>(ymd::math::fixed<16, int32_t>::from_bits(-49717)).to_bits() == -45876);  // bomb
    static_assert(ymd::math::arsinh<16>(ymd::math::fixed<16, int32_t>::from_bits(5752)).to_bits() == 5744);  // bomb
    static_assert(ymd::math::arsinh<16>(ymd::math::fixed<16, int32_t>::from_bits(-26098)).to_bits() == -25452);  // bomb
    static_assert(ymd::math::arsinh<16>(ymd::math::fixed<16, int32_t>::from_bits(10435)).to_bits() == 10390);  // bomb
    static_assert(ymd::math::arsinh<16>(ymd::math::fixed<16, int32_t>::from_bits(-32417)).to_bits() == -31222);  // bomb
    static_assert(ymd::math::arsinh<16>(ymd::math::fixed<16, int32_t>::from_bits(-40615)).to_bits() == -38382);  // bomb
    static_assert(ymd::math::arsinh<16>(ymd::math::fixed<16, int32_t>::from_bits(7702)).to_bits() == 7684);  // bomb
    static_assert(ymd::math::arsinh<16>(ymd::math::fixed<16, int32_t>::from_bits(-669)).to_bits() == -668);  // bomb

// ============ 派生<24> bomb ============
// ---- sinh<24>（64 点，域 [-81403559, 81403559]）----
    static_assert(ymd::math::sinh<24>(ymd::math::fixed<24, int32_t>::from_bits(-67426574)).to_bits() == -466607550);  // bomb
    static_assert(ymd::math::sinh<24>(ymd::math::fixed<24, int32_t>::from_bits(56859707)).to_bits() == 248349808);  // bomb
    static_assert(ymd::math::sinh<24>(ymd::math::fixed<24, int32_t>::from_bits(36985910)).to_bits() == 75125905);  // bomb
    static_assert(ymd::math::sinh<24>(ymd::math::fixed<24, int32_t>::from_bits(45934525)).to_bits() == 129100357);  // bomb
    static_assert(ymd::math::sinh<24>(ymd::math::fixed<24, int32_t>::from_bits(-9349644)).to_bits() == -9841158);  // bomb
    static_assert(ymd::math::sinh<24>(ymd::math::fixed<24, int32_t>::from_bits(37569137)).to_bits() == 77847778);  // bomb
    static_assert(ymd::math::sinh<24>(ymd::math::fixed<24, int32_t>::from_bits(66882396)).to_bits() == 451705919);  // bomb
    static_assert(ymd::math::sinh<24>(ymd::math::fixed<24, int32_t>::from_bits(-74643905)).to_bits() == -717563467);  // bomb
    static_assert(ymd::math::sinh<24>(ymd::math::fixed<24, int32_t>::from_bits(14551356)).to_bits() == 16445616);  // bomb
    static_assert(ymd::math::sinh<24>(ymd::math::fixed<24, int32_t>::from_bits(54027046)).to_bits() == 209671210);  // bomb
    static_assert(ymd::math::sinh<24>(ymd::math::fixed<24, int32_t>::from_bits(-59684644)).to_bits() == -293989313);  // bomb
    static_assert(ymd::math::sinh<24>(ymd::math::fixed<24, int32_t>::from_bits(-47092481)).to_bits() == -138400488);  // bomb
    static_assert(ymd::math::sinh<24>(ymd::math::fixed<24, int32_t>::from_bits(-45392548)).to_bits() == -124961423);  // bomb
    static_assert(ymd::math::sinh<24>(ymd::math::fixed<24, int32_t>::from_bits(-14558154)).to_bits() == -16455137);  // bomb
    static_assert(ymd::math::sinh<24>(ymd::math::fixed<24, int32_t>::from_bits(-49901888)).to_bits() == -163800044);  // bomb
    static_assert(ymd::math::sinh<24>(ymd::math::fixed<24, int32_t>::from_bits(-56833238)).to_bits() == -247957408);  // bomb
    static_assert(ymd::math::sinh<24>(ymd::math::fixed<24, int32_t>::from_bits(-69957127)).to_bits() == -542617900);  // bomb
    static_assert(ymd::math::sinh<24>(ymd::math::fixed<24, int32_t>::from_bits(74329808)).to_bits() == 704250802);  // bomb
    static_assert(ymd::math::sinh<24>(ymd::math::fixed<24, int32_t>::from_bits(-41627475)).to_bits() == -99588294);  // bomb
    static_assert(ymd::math::sinh<24>(ymd::math::fixed<24, int32_t>::from_bits(31355441)).to_bits() == 53075297);  // bomb
    static_assert(ymd::math::sinh<24>(ymd::math::fixed<24, int32_t>::from_bits(-36004377)).to_bits() == -70748514);  // bomb
    static_assert(ymd::math::sinh<24>(ymd::math::fixed<24, int32_t>::from_bits(59552225)).to_bits() == 291674276);  // bomb
    static_assert(ymd::math::sinh<24>(ymd::math::fixed<24, int32_t>::from_bits(40580004)).to_bits() == 93473035);  // bomb
    static_assert(ymd::math::sinh<24>(ymd::math::fixed<24, int32_t>::from_bits(40229902)).to_bits() == 91511505);  // bomb
    static_assert(ymd::math::sinh<24>(ymd::math::fixed<24, int32_t>::from_bits(-10637769)).to_bits() == -11365024);  // bomb
    static_assert(ymd::math::sinh<24>(ymd::math::fixed<24, int32_t>::from_bits(-41564314)).to_bits() == -99208796);  // bomb
    static_assert(ymd::math::sinh<24>(ymd::math::fixed<24, int32_t>::from_bits(-17989295)).to_bits() == -21640044);  // bomb
    static_assert(ymd::math::sinh<24>(ymd::math::fixed<24, int32_t>::from_bits(56347704)).to_bits() == 240867932);  // bomb
    static_assert(ymd::math::sinh<24>(ymd::math::fixed<24, int32_t>::from_bits(-4462970)).to_bits() == -4515793);  // bomb
    static_assert(ymd::math::sinh<24>(ymd::math::fixed<24, int32_t>::from_bits(-22090182)).to_bits() == -29049581);  // bomb
    static_assert(ymd::math::sinh<24>(ymd::math::fixed<24, int32_t>::from_bits(-28574317)).to_bits() == -44536601);  // bomb
    static_assert(ymd::math::sinh<24>(ymd::math::fixed<24, int32_t>::from_bits(44240342)).to_bits() == 116590465);  // bomb
    static_assert(ymd::math::sinh<24>(ymd::math::fixed<24, int32_t>::from_bits(35575576)).to_bits() == 68913046);  // bomb
    static_assert(ymd::math::sinh<24>(ymd::math::fixed<24, int32_t>::from_bits(-19911487)).to_bits() == -24926281);  // bomb
    static_assert(ymd::math::sinh<24>(ymd::math::fixed<24, int32_t>::from_bits(5595259)).to_bits() == 5699559);  // bomb
    static_assert(ymd::math::sinh<24>(ymd::math::fixed<24, int32_t>::from_bits(-11274190)).to_bits() == -12142081);  // bomb
    static_assert(ymd::math::sinh<24>(ymd::math::fixed<24, int32_t>::from_bits(25757595)).to_bits() == 37137982);  // bomb
    static_assert(ymd::math::sinh<24>(ymd::math::fixed<24, int32_t>::from_bits(-14027096)).to_bits() == -15719401);  // bomb
    static_assert(ymd::math::sinh<24>(ymd::math::fixed<24, int32_t>::from_bits(-21007541)).to_bits() == -26943827);  // bomb
    static_assert(ymd::math::sinh<24>(ymd::math::fixed<24, int32_t>::from_bits(26940555)).to_bits() == 40106122);  // bomb
    static_assert(ymd::math::sinh<24>(ymd::math::fixed<24, int32_t>::from_bits(78330667)).to_bits() == 893957410);  // bomb
    static_assert(ymd::math::sinh<24>(ymd::math::fixed<24, int32_t>::from_bits(863749)).to_bits() == 864131);  // bomb
    static_assert(ymd::math::sinh<24>(ymd::math::fixed<24, int32_t>::from_bits(-1251874)).to_bits() == -1253036);  // bomb
    static_assert(ymd::math::sinh<24>(ymd::math::fixed<24, int32_t>::from_bits(-1465421)).to_bits() == -1467285);  // bomb
    static_assert(ymd::math::sinh<24>(ymd::math::fixed<24, int32_t>::from_bits(-72670690)).to_bits() == -637919680);  // bomb
    static_assert(ymd::math::sinh<24>(ymd::math::fixed<24, int32_t>::from_bits(7245431)).to_bits() == 7472758);  // bomb
    static_assert(ymd::math::sinh<24>(ymd::math::fixed<24, int32_t>::from_bits(73524941)).to_bits() == 671253224);  // bomb
    static_assert(ymd::math::sinh<24>(ymd::math::fixed<24, int32_t>::from_bits(18586093)).to_bits() == 22627968);  // bomb
    static_assert(ymd::math::sinh<24>(ymd::math::fixed<24, int32_t>::from_bits(74792673)).to_bits() == 723956324);  // bomb
    static_assert(ymd::math::sinh<24>(ymd::math::fixed<24, int32_t>::from_bits(-13546531)).to_bits() == -15067215);  // bomb
    static_assert(ymd::math::sinh<24>(ymd::math::fixed<24, int32_t>::from_bits(29237494)).to_bits() == 46453121);  // bomb
    static_assert(ymd::math::sinh<24>(ymd::math::fixed<24, int32_t>::from_bits(6635615)).to_bits() == 6809976);  // bomb
    static_assert(ymd::math::sinh<24>(ymd::math::fixed<24, int32_t>::from_bits(64924097)).to_bits() == 401905494);  // bomb
    static_assert(ymd::math::sinh<24>(ymd::math::fixed<24, int32_t>::from_bits(-49557030)).to_bits() == -160449863);  // bomb
    static_assert(ymd::math::sinh<24>(ymd::math::fixed<24, int32_t>::from_bits(-70833579)).to_bits() == -571731630);  // bomb
    static_assert(ymd::math::sinh<24>(ymd::math::fixed<24, int32_t>::from_bits(-39318380)).to_bits() == -86589343);  // bomb
    static_assert(ymd::math::sinh<24>(ymd::math::fixed<24, int32_t>::from_bits(-46009872)).to_bits() == -129686330);  // bomb
    static_assert(ymd::math::sinh<24>(ymd::math::fixed<24, int32_t>::from_bits(-11524399)).to_bits() == -12452305);  // bomb
    static_assert(ymd::math::sinh<24>(ymd::math::fixed<24, int32_t>::from_bits(37359163)).to_bits() == 76857182);  // bomb
    static_assert(ymd::math::sinh<24>(ymd::math::fixed<24, int32_t>::from_bits(-21837709)).to_bits() == -28548028);  // bomb
    static_assert(ymd::math::sinh<24>(ymd::math::fixed<24, int32_t>::from_bits(-23639322)).to_bits() == -32275438);  // bomb
    static_assert(ymd::math::sinh<24>(ymd::math::fixed<24, int32_t>::from_bits(-45653984)).to_bits() == -126941395);  // bomb
    static_assert(ymd::math::sinh<24>(ymd::math::fixed<24, int32_t>::from_bits(51856116)).to_bits() == 184135331);  // bomb
    static_assert(ymd::math::sinh<24>(ymd::math::fixed<24, int32_t>::from_bits(-74417829)).to_bits() == -707956384);  // bomb
// ---- cosh<24>（64 点，域 [-81403559, 81403559]）----
    static_assert(ymd::math::cosh<24>(ymd::math::fixed<24, int32_t>::from_bits(-67426574)).to_bits() == 466909070u);  // bomb
    static_assert(ymd::math::cosh<24>(ymd::math::fixed<24, int32_t>::from_bits(56859707)).to_bits() == 248915854u);  // bomb
    static_assert(ymd::math::cosh<24>(ymd::math::fixed<24, int32_t>::from_bits(36985910)).to_bits() == 76976468u);  // bomb
    static_assert(ymd::math::cosh<24>(ymd::math::fixed<24, int32_t>::from_bits(45934525)).to_bits() == 130185933u);  // bomb
    static_assert(ymd::math::cosh<24>(ymd::math::fixed<24, int32_t>::from_bits(-9349644)).to_bits() == 19450536u);  // bomb
    static_assert(ymd::math::cosh<24>(ymd::math::fixed<24, int32_t>::from_bits(37569137)).to_bits() == 79635115u);  // bomb
    static_assert(ymd::math::cosh<24>(ymd::math::fixed<24, int32_t>::from_bits(66882396)).to_bits() == 452017381u);  // bomb
    static_assert(ymd::math::cosh<24>(ymd::math::fixed<24, int32_t>::from_bits(-74643905)).to_bits() == 717759573u);  // bomb
    static_assert(ymd::math::cosh<24>(ymd::math::fixed<24, int32_t>::from_bits(14551356)).to_bits() == 23493260u);  // bomb
    static_assert(ymd::math::cosh<24>(ymd::math::fixed<24, int32_t>::from_bits(54027046)).to_bits() == 210341368u);  // bomb
    static_assert(ymd::math::cosh<24>(ymd::math::fixed<24, int32_t>::from_bits(-59684644)).to_bits() == 294467641u);  // bomb
    static_assert(ymd::math::cosh<24>(ymd::math::fixed<24, int32_t>::from_bits(-47092481)).to_bits() == 139413666u);  // bomb
    static_assert(ymd::math::cosh<24>(ymd::math::fixed<24, int32_t>::from_bits(-45392548)).to_bits() == 126082641u);  // bomb
    static_assert(ymd::math::cosh<24>(ymd::math::fixed<24, int32_t>::from_bits(-14558154)).to_bits() == 23499925u);  // bomb
    static_assert(ymd::math::cosh<24>(ymd::math::fixed<24, int32_t>::from_bits(-49901888)).to_bits() == 164657006u);  // bomb
    static_assert(ymd::math::cosh<24>(ymd::math::fixed<24, int32_t>::from_bits(-56833238)).to_bits() == 248524347u);  // bomb
    static_assert(ymd::math::cosh<24>(ymd::math::fixed<24, int32_t>::from_bits(-69957127)).to_bits() == 542877204u);  // bomb
    static_assert(ymd::math::cosh<24>(ymd::math::fixed<24, int32_t>::from_bits(74329808)).to_bits() == 704450614u);  // bomb
    static_assert(ymd::math::cosh<24>(ymd::math::fixed<24, int32_t>::from_bits(-41627475)).to_bits() == 100991600u);  // bomb
    static_assert(ymd::math::cosh<24>(ymd::math::fixed<24, int32_t>::from_bits(31355441)).to_bits() == 55663831u);  // bomb
    static_assert(ymd::math::cosh<24>(ymd::math::fixed<24, int32_t>::from_bits(-36004377)).to_bits() == 72710572u);  // bomb
    static_assert(ymd::math::cosh<24>(ymd::math::fixed<24, int32_t>::from_bits(59552225)).to_bits() == 292156394u);  // bomb
    static_assert(ymd::math::cosh<24>(ymd::math::fixed<24, int32_t>::from_bits(40580004)).to_bits() == 94966747u);  // bomb
    static_assert(ymd::math::cosh<24>(ymd::math::fixed<24, int32_t>::from_bits(40229902)).to_bits() == 93036716u);  // bomb
    static_assert(ymd::math::cosh<24>(ymd::math::fixed<24, int32_t>::from_bits(-10637769)).to_bits() == 20264224u);  // bomb
    static_assert(ymd::math::cosh<24>(ymd::math::fixed<24, int32_t>::from_bits(-41564314)).to_bits() == 100617395u);  // bomb
    static_assert(ymd::math::cosh<24>(ymd::math::fixed<24, int32_t>::from_bits(-17989295)).to_bits() == 27381864u);  // bomb
    static_assert(ymd::math::cosh<24>(ymd::math::fixed<24, int32_t>::from_bits(56347704)).to_bits() == 241451518u);  // bomb
    static_assert(ymd::math::cosh<24>(ymd::math::fixed<24, int32_t>::from_bits(-4462970)).to_bits() == 17374331u);  // bomb
    static_assert(ymd::math::cosh<24>(ymd::math::fixed<24, int32_t>::from_bits(-22090182)).to_bits() == 33546284u);  // bomb
    static_assert(ymd::math::cosh<24>(ymd::math::fixed<24, int32_t>::from_bits(-28574317)).to_bits() == 47591847u);  // bomb
    static_assert(ymd::math::cosh<24>(ymd::math::fixed<24, int32_t>::from_bits(44240342)).to_bits() == 117791390u);  // bomb
    static_assert(ymd::math::cosh<24>(ymd::math::fixed<24, int32_t>::from_bits(35575576)).to_bits() == 70925896u);  // bomb
    static_assert(ymd::math::cosh<24>(ymd::math::fixed<24, int32_t>::from_bits(-19911487)).to_bits() == 30046539u);  // bomb
    static_assert(ymd::math::cosh<24>(ymd::math::fixed<24, int32_t>::from_bits(5595259)).to_bits() == 17718915u);  // bomb
    static_assert(ymd::math::cosh<24>(ymd::math::fixed<24, int32_t>::from_bits(-11274190)).to_bits() == 20710025u);  // bomb
    static_assert(ymd::math::cosh<24>(ymd::math::fixed<24, int32_t>::from_bits(25757595)).to_bits() == 40751745u);  // bomb
    static_assert(ymd::math::cosh<24>(ymd::math::fixed<24, int32_t>::from_bits(-14027096)).to_bits() == 22990749u);  // bomb
    static_assert(ymd::math::cosh<24>(ymd::math::fixed<24, int32_t>::from_bits(-21007541)).to_bits() == 31740271u);  // bomb
    static_assert(ymd::math::cosh<24>(ymd::math::fixed<24, int32_t>::from_bits(26940555)).to_bits() == 43473855u);  // bomb
    static_assert(ymd::math::cosh<24>(ymd::math::fixed<24, int32_t>::from_bits(78330667)).to_bits() == 894114828u);  // bomb
    static_assert(ymd::math::cosh<24>(ymd::math::fixed<24, int32_t>::from_bits(863749)).to_bits() == 16799455u);  // bomb
    static_assert(ymd::math::cosh<24>(ymd::math::fixed<24, int32_t>::from_bits(-1251874)).to_bits() == 16823944u);  // bomb
    static_assert(ymd::math::cosh<24>(ymd::math::fixed<24, int32_t>::from_bits(-1465421)).to_bits() == 16841256u);  // bomb
    static_assert(ymd::math::cosh<24>(ymd::math::fixed<24, int32_t>::from_bits(-72670690)).to_bits() == 638140260u);  // bomb
    static_assert(ymd::math::cosh<24>(ymd::math::fixed<24, int32_t>::from_bits(7245431)).to_bits() == 18366194u);  // bomb
    static_assert(ymd::math::cosh<24>(ymd::math::fixed<24, int32_t>::from_bits(73524941)).to_bits() == 671462854u);  // bomb
    static_assert(ymd::math::cosh<24>(ymd::math::fixed<24, int32_t>::from_bits(18586093)).to_bits() == 28169131u);  // bomb
    static_assert(ymd::math::cosh<24>(ymd::math::fixed<24, int32_t>::from_bits(74792673)).to_bits() == 724150698u);  // bomb
    static_assert(ymd::math::cosh<24>(ymd::math::fixed<24, int32_t>::from_bits(-13546531)).to_bits() == 22549855u);  // bomb
    static_assert(ymd::math::cosh<24>(ymd::math::fixed<24, int32_t>::from_bits(29237494)).to_bits() == 49389953u);  // bomb
    static_assert(ymd::math::cosh<24>(ymd::math::fixed<24, int32_t>::from_bits(6635615)).to_bits() == 18106650u);  // bomb
    static_assert(ymd::math::cosh<24>(ymd::math::fixed<24, int32_t>::from_bits(64924097)).to_bits() == 402255518u);  // bomb
    static_assert(ymd::math::cosh<24>(ymd::math::fixed<24, int32_t>::from_bits(-49557030)).to_bits() == 161324622u);  // bomb
    static_assert(ymd::math::cosh<24>(ymd::math::fixed<24, int32_t>::from_bits(-70833579)).to_bits() == 571977737u);  // bomb
    static_assert(ymd::math::cosh<24>(ymd::math::fixed<24, int32_t>::from_bits(-39318380)).to_bits() == 88199713u);  // bomb
    static_assert(ymd::math::cosh<24>(ymd::math::fixed<24, int32_t>::from_bits(-46009872)).to_bits() == 130767042u);  // bomb
    static_assert(ymd::math::cosh<24>(ymd::math::fixed<24, int32_t>::from_bits(-11524399)).to_bits() == 20893417u);  // bomb
    static_assert(ymd::math::cosh<24>(ymd::math::fixed<24, int32_t>::from_bits(37359163)).to_bits() == 78667028u);  // bomb
    static_assert(ymd::math::cosh<24>(ymd::math::fixed<24, int32_t>::from_bits(-21837709)).to_bits() == 33112911u);  // bomb
    static_assert(ymd::math::cosh<24>(ymd::math::fixed<24, int32_t>::from_bits(-23639322)).to_bits() == 36375526u);  // bomb
    static_assert(ymd::math::cosh<24>(ymd::math::fixed<24, int32_t>::from_bits(-45653984)).to_bits() == 128045277u);  // bomb
    static_assert(ymd::math::cosh<24>(ymd::math::fixed<24, int32_t>::from_bits(51856116)).to_bits() == 184898067u);  // bomb
    static_assert(ymd::math::cosh<24>(ymd::math::fixed<24, int32_t>::from_bits(-74417829)).to_bits() == 708155150u);  // bomb
// ---- tanh<24>（64 点，域 [-40701779, 40701779]）----
    static_assert(ymd::math::tanh<24>(ymd::math::fixed<24, int32_t>::from_bits(20853974)).to_bits() == 14198680);  // bomb
    static_assert(ymd::math::tanh<24>(ymd::math::fixed<24, int32_t>::from_bits(19426166)).to_bits() == 13763206);  // bomb
    static_assert(ymd::math::tanh<24>(ymd::math::fixed<24, int32_t>::from_bits(-14656530)).to_bits() == -11797690);  // bomb
    static_assert(ymd::math::tanh<24>(ymd::math::fixed<24, int32_t>::from_bits(-39029768)).to_bits() == -16460272);  // bomb
    static_assert(ymd::math::tanh<24>(ymd::math::fixed<24, int32_t>::from_bits(9441560)).to_bits() == 8556766);  // bomb
    static_assert(ymd::math::tanh<24>(ymd::math::fixed<24, int32_t>::from_bits(30142778)).to_bits() == 15878930);  // bomb
    static_assert(ymd::math::tanh<24>(ymd::math::fixed<24, int32_t>::from_bits(13496169)).to_bits() == 11182158);  // bomb
    static_assert(ymd::math::tanh<24>(ymd::math::fixed<24, int32_t>::from_bits(16348474)).to_bits() == 12593836);  // bomb
    static_assert(ymd::math::tanh<24>(ymd::math::fixed<24, int32_t>::from_bits(-27710456)).to_bits() == -15587488);  // bomb
    static_assert(ymd::math::tanh<24>(ymd::math::fixed<24, int32_t>::from_bits(-31842367)).to_bits() == -16040056);  // bomb
    static_assert(ymd::math::tanh<24>(ymd::math::fixed<24, int32_t>::from_bits(1506090)).to_bits() == 1502058);  // bomb
    static_assert(ymd::math::tanh<24>(ymd::math::fixed<24, int32_t>::from_bits(37265876)).to_bits() == 16386968);  // bomb
    static_assert(ymd::math::tanh<24>(ymd::math::fixed<24, int32_t>::from_bits(-1525985)).to_bits() == -1521790);  // bomb
    static_assert(ymd::math::tanh<24>(ymd::math::fixed<24, int32_t>::from_bits(3109222)).to_bits() == 3074110);  // bomb
    static_assert(ymd::math::tanh<24>(ymd::math::fixed<24, int32_t>::from_bits(14820687)).to_bits() == 11880106);  // bomb
    static_assert(ymd::math::tanh<24>(ymd::math::fixed<24, int32_t>::from_bits(28982389)).to_bits() == 15749748);  // bomb
    static_assert(ymd::math::tanh<24>(ymd::math::fixed<24, int32_t>::from_bits(36180536)).to_bits() == 16333776);  // bomb
    static_assert(ymd::math::tanh<24>(ymd::math::fixed<24, int32_t>::from_bits(-20591268)).to_bits() == -14123136);  // bomb
    static_assert(ymd::math::tanh<24>(ymd::math::fixed<24, int32_t>::from_bits(-16208817)).to_bits() == -12532488);  // bomb
    static_assert(ymd::math::tanh<24>(ymd::math::fixed<24, int32_t>::from_bits(-28110075)).to_bits() == -15640960);  // bomb
    static_assert(ymd::math::tanh<24>(ymd::math::fixed<24, int32_t>::from_bits(-19262571)).to_bits() == -13709274);  // bomb
    static_assert(ymd::math::tanh<24>(ymd::math::fixed<24, int32_t>::from_bits(-38152305)).to_bits() == -16425688);  // bomb
    static_assert(ymd::math::tanh<24>(ymd::math::fixed<24, int32_t>::from_bits(-12874018)).to_bits() == -10827788);  // bomb
    static_assert(ymd::math::tanh<24>(ymd::math::fixed<24, int32_t>::from_bits(-33746044)).to_bits() == -16187088);  // bomb
    static_assert(ymd::math::tanh<24>(ymd::math::fixed<24, int32_t>::from_bits(8017068)).to_bits() == 7457872);  // bomb
    static_assert(ymd::math::tanh<24>(ymd::math::fixed<24, int32_t>::from_bits(17244567)).to_bits() == 12969580);  // bomb
    static_assert(ymd::math::tanh<24>(ymd::math::fixed<24, int32_t>::from_bits(11676260)).to_bits() == 10096474);  // bomb
    static_assert(ymd::math::tanh<24>(ymd::math::fixed<24, int32_t>::from_bits(21157869)).to_bits() == 14283604);  // bomb
    static_assert(ymd::math::tanh<24>(ymd::math::fixed<24, int32_t>::from_bits(4438644)).to_bits() == 4337906);  // bomb
    static_assert(ymd::math::tanh<24>(ymd::math::fixed<24, int32_t>::from_bits(14247063)).to_bits() == 11587130);  // bomb
    static_assert(ymd::math::tanh<24>(ymd::math::fixed<24, int32_t>::from_bits(39590184)).to_bits() == 16480574);  // bomb
    static_assert(ymd::math::tanh<24>(ymd::math::fixed<24, int32_t>::from_bits(5833706)).to_bits() == 5609436);  // bomb
    static_assert(ymd::math::tanh<24>(ymd::math::fixed<24, int32_t>::from_bits(-11314331)).to_bits() == -9862620);  // bomb
    static_assert(ymd::math::tanh<24>(ymd::math::fixed<24, int32_t>::from_bits(10081997)).to_bits() == 9021340);  // bomb
    static_assert(ymd::math::tanh<24>(ymd::math::fixed<24, int32_t>::from_bits(31712230)).to_bits() == 16028790);  // bomb
    static_assert(ymd::math::tanh<24>(ymd::math::fixed<24, int32_t>::from_bits(28325393)).to_bits() == 15668806);  // bomb
    static_assert(ymd::math::tanh<24>(ymd::math::fixed<24, int32_t>::from_bits(9492814)).to_bits() == 8594630);  // bomb
    static_assert(ymd::math::tanh<24>(ymd::math::fixed<24, int32_t>::from_bits(-31479402)).to_bits() == -16008204);  // bomb
    static_assert(ymd::math::tanh<24>(ymd::math::fixed<24, int32_t>::from_bits(-26484365)).to_bits() == -15407886);  // bomb
    static_assert(ymd::math::tanh<24>(ymd::math::fixed<24, int32_t>::from_bits(39816617)).to_bits() == 16488406);  // bomb
    static_assert(ymd::math::tanh<24>(ymd::math::fixed<24, int32_t>::from_bits(9311092)).to_bits() == 8459854);  // bomb
    static_assert(ymd::math::tanh<24>(ymd::math::fixed<24, int32_t>::from_bits(35038410)).to_bits() == 16270076);  // bomb
    static_assert(ymd::math::tanh<24>(ymd::math::fixed<24, int32_t>::from_bits(-24023601)).to_bits() == -14966264);  // bomb
    static_assert(ymd::math::tanh<24>(ymd::math::fixed<24, int32_t>::from_bits(28746198)).to_bits() == 15721330);  // bomb
    static_assert(ymd::math::tanh<24>(ymd::math::fixed<24, int32_t>::from_bits(23271385)).to_bits() == 14806354);  // bomb
    static_assert(ymd::math::tanh<24>(ymd::math::fixed<24, int32_t>::from_bits(-2707097)).to_bits() == -2683844);  // bomb
    static_assert(ymd::math::tanh<24>(ymd::math::fixed<24, int32_t>::from_bits(-18312575)).to_bits() == -13378660);  // bomb
    static_assert(ymd::math::tanh<24>(ymd::math::fixed<24, int32_t>::from_bits(-17289566)).to_bits() == -12987648);  // bomb
    static_assert(ymd::math::tanh<24>(ymd::math::fixed<24, int32_t>::from_bits(-22570470)).to_bits() == -14645510);  // bomb
    static_assert(ymd::math::tanh<24>(ymd::math::fixed<24, int32_t>::from_bits(-18706942)).to_bits() == -13519582);  // bomb
    static_assert(ymd::math::tanh<24>(ymd::math::fixed<24, int32_t>::from_bits(32639441)).to_bits() == 16105540);  // bomb
    static_assert(ymd::math::tanh<24>(ymd::math::fixed<24, int32_t>::from_bits(-30024574)).to_bits() == -15866528);  // bomb
    static_assert(ymd::math::tanh<24>(ymd::math::fixed<24, int32_t>::from_bits(14168620)).to_bits() == 11545970);  // bomb
    static_assert(ymd::math::tanh<24>(ymd::math::fixed<24, int32_t>::from_bits(-28558152)).to_bits() == -15698160);  // bomb
    static_assert(ymd::math::tanh<24>(ymd::math::fixed<24, int32_t>::from_bits(27787614)).to_bits() == 15598000);  // bomb
    static_assert(ymd::math::tanh<24>(ymd::math::fixed<24, int32_t>::from_bits(39421839)).to_bits() == 16474616);  // bomb
    static_assert(ymd::math::tanh<24>(ymd::math::fixed<24, int32_t>::from_bits(-30498647)).to_bits() == -15915280);  // bomb
    static_assert(ymd::math::tanh<24>(ymd::math::fixed<24, int32_t>::from_bits(-27430102)).to_bits() == -15548534);  // bomb
    static_assert(ymd::math::tanh<24>(ymd::math::fixed<24, int32_t>::from_bits(-33586532)).to_bits() == -16175964);  // bomb
    static_assert(ymd::math::tanh<24>(ymd::math::fixed<24, int32_t>::from_bits(4443759)).to_bits() == 4342678);  // bomb
    static_assert(ymd::math::tanh<24>(ymd::math::fixed<24, int32_t>::from_bits(3944037)).to_bits() == 3872954);  // bomb
    static_assert(ymd::math::tanh<24>(ymd::math::fixed<24, int32_t>::from_bits(29072904)).to_bits() == 15760440);  // bomb
    static_assert(ymd::math::tanh<24>(ymd::math::fixed<24, int32_t>::from_bits(597008)).to_bits() == 596758);  // bomb
    static_assert(ymd::math::tanh<24>(ymd::math::fixed<24, int32_t>::from_bits(19268318)).to_bits() == 13711186);  // bomb
// ---- sigmoid<24>（64 点，域 [-81403559, 81403559]）----
    static_assert(ymd::math::sigmoid<24>(ymd::math::fixed<24, int32_t>::from_bits(-58857746)).to_bits() == 487880u);  // bomb
    static_assert(ymd::math::sigmoid<24>(ymd::math::fixed<24, int32_t>::from_bits(-2320909)).to_bits() == 7809304u);  // bomb
    static_assert(ymd::math::sigmoid<24>(ymd::math::fixed<24, int32_t>::from_bits(60682323)).to_bits() == 16338295u);  // bomb
    static_assert(ymd::math::sigmoid<24>(ymd::math::fixed<24, int32_t>::from_bits(-79540034)).to_bits() == 145202u);  // bomb
    static_assert(ymd::math::sigmoid<24>(ymd::math::fixed<24, int32_t>::from_bits(-11271001)).to_bits() == 5672259u);  // bomb
    static_assert(ymd::math::sigmoid<24>(ymd::math::fixed<24, int32_t>::from_bits(-8529113)).to_bits() == 6301096u);  // bomb
    static_assert(ymd::math::sigmoid<24>(ymd::math::fixed<24, int32_t>::from_bits(17289365)).to_bits() == 12365109u);  // bomb
    static_assert(ymd::math::sigmoid<24>(ymd::math::fixed<24, int32_t>::from_bits(22775762)).to_bits() == 13343922u);  // bomb
    static_assert(ymd::math::sigmoid<24>(ymd::math::fixed<24, int32_t>::from_bits(-19240107)).to_bits() == 4044552u);  // bomb
    static_assert(ymd::math::sigmoid<24>(ymd::math::fixed<24, int32_t>::from_bits(56548489)).to_bits() == 16219733u);  // bomb
    static_assert(ymd::math::sigmoid<24>(ymd::math::fixed<24, int32_t>::from_bits(45565533)).to_bits() == 15736346u);  // bomb
    static_assert(ymd::math::sigmoid<24>(ymd::math::fixed<24, int32_t>::from_bits(45089677)).to_bits() == 15708310u);  // bomb
    static_assert(ymd::math::sigmoid<24>(ymd::math::fixed<24, int32_t>::from_bits(14256226)).to_bits() == 11752641u);  // bomb
    static_assert(ymd::math::sigmoid<24>(ymd::math::fixed<24, int32_t>::from_bits(-44837812)).to_bits() == 1084029u);  // bomb
    static_assert(ymd::math::sigmoid<24>(ymd::math::fixed<24, int32_t>::from_bits(66997064)).to_bits() == 16473475u);  // bomb
    static_assert(ymd::math::sigmoid<24>(ymd::math::fixed<24, int32_t>::from_bits(58130859)).to_bits() == 16268387u);  // bomb
    static_assert(ymd::math::sigmoid<24>(ymd::math::fixed<24, int32_t>::from_bits(-75047400)).to_bits() == 189285u);  // bomb
    static_assert(ymd::math::sigmoid<24>(ymd::math::fixed<24, int32_t>::from_bits(36661122)).to_bits() == 15081209u);  // bomb
    static_assert(ymd::math::sigmoid<24>(ymd::math::fixed<24, int32_t>::from_bits(-42083843)).to_bits() == 1262853u);  // bomb
    static_assert(ymd::math::sigmoid<24>(ymd::math::fixed<24, int32_t>::from_bits(21884080)).to_bits() == 13196510u);  // bomb
    static_assert(ymd::math::sigmoid<24>(ymd::math::fixed<24, int32_t>::from_bits(14209087)).to_bits() == 11742746u);  // bomb
    static_assert(ymd::math::sigmoid<24>(ymd::math::fixed<24, int32_t>::from_bits(27593434)).to_bits() == 14062209u);  // bomb
    static_assert(ymd::math::sigmoid<24>(ymd::math::fixed<24, int32_t>::from_bits(81225367)).to_bits() == 16645781u);  // bomb
    static_assert(ymd::math::sigmoid<24>(ymd::math::fixed<24, int32_t>::from_bits(55565688)).to_bits() == 16187283u);  // bomb
    static_assert(ymd::math::sigmoid<24>(ymd::math::fixed<24, int32_t>::from_bits(-30775845)).to_bits() == 2310506u);  // bomb
    static_assert(ymd::math::sigmoid<24>(ymd::math::fixed<24, int32_t>::from_bits(-10414879)).to_bits() == 5865401u);  // bomb
    static_assert(ymd::math::sigmoid<24>(ymd::math::fixed<24, int32_t>::from_bits(-51264824)).to_bits() == 754561u);  // bomb
    static_assert(ymd::math::sigmoid<24>(ymd::math::fixed<24, int32_t>::from_bits(-19358756)).to_bits() == 4022884u);  // bomb
    static_assert(ymd::math::sigmoid<24>(ymd::math::fixed<24, int32_t>::from_bits(-41432975)).to_bits() == 1308910u);  // bomb
    static_assert(ymd::math::sigmoid<24>(ymd::math::fixed<24, int32_t>::from_bits(-52767659)).to_bits() == 692578u);  // bomb
    static_assert(ymd::math::sigmoid<24>(ymd::math::fixed<24, int32_t>::from_bits(-42930453)).to_bits() == 1205172u);  // bomb
    static_assert(ymd::math::sigmoid<24>(ymd::math::fixed<24, int32_t>::from_bits(-52218323)).to_bits() == 714649u);  // bomb
    static_assert(ymd::math::sigmoid<24>(ymd::math::fixed<24, int32_t>::from_bits(-27307031)).to_bits() == 2754078u);  // bomb
    static_assert(ymd::math::sigmoid<24>(ymd::math::fixed<24, int32_t>::from_bits(52622376)).to_bits() == 16078864u);  // bomb
    static_assert(ymd::math::sigmoid<24>(ymd::math::fixed<24, int32_t>::from_bits(-45543334)).to_bits() == 1042161u);  // bomb
    static_assert(ymd::math::sigmoid<24>(ymd::math::fixed<24, int32_t>::from_bits(3113912)).to_bits() == 9164858u);  // bomb
    static_assert(ymd::math::sigmoid<24>(ymd::math::fixed<24, int32_t>::from_bits(57849390)).to_bits() == 16260044u);  // bomb
    static_assert(ymd::math::sigmoid<24>(ymd::math::fixed<24, int32_t>::from_bits(69156106)).to_bits() == 16509568u);  // bomb
    static_assert(ymd::math::sigmoid<24>(ymd::math::fixed<24, int32_t>::from_bits(-20963358)).to_bits() == 3737701u);  // bomb
    static_assert(ymd::math::sigmoid<24>(ymd::math::fixed<24, int32_t>::from_bits(78877728)).to_bits() == 16626219u);  // bomb
    static_assert(ymd::math::sigmoid<24>(ymd::math::fixed<24, int32_t>::from_bits(53378349)).to_bits() == 16108406u);  // bomb
    static_assert(ymd::math::sigmoid<24>(ymd::math::fixed<24, int32_t>::from_bits(20306910)).to_bits() == 12924617u);  // bomb
    static_assert(ymd::math::sigmoid<24>(ymd::math::fixed<24, int32_t>::from_bits(-51691325)).to_bits() == 736452u);  // bomb
    static_assert(ymd::math::sigmoid<24>(ymd::math::fixed<24, int32_t>::from_bits(-47455171)).to_bits() == 936182u);  // bomb
    static_assert(ymd::math::sigmoid<24>(ymd::math::fixed<24, int32_t>::from_bits(-48919717)).to_bits() == 861945u);  // bomb
    static_assert(ymd::math::sigmoid<24>(ymd::math::fixed<24, int32_t>::from_bits(-24218010)).to_bits() == 3204499u);  // bomb
    static_assert(ymd::math::sigmoid<24>(ymd::math::fixed<24, int32_t>::from_bits(39459279)).to_bits() == 15319101u);  // bomb
    static_assert(ymd::math::sigmoid<24>(ymd::math::fixed<24, int32_t>::from_bits(-25121562)).to_bits() == 3067199u);  // bomb
    static_assert(ymd::math::sigmoid<24>(ymd::math::fixed<24, int32_t>::from_bits(-53667662)).to_bits() == 657823u);  // bomb
    static_assert(ymd::math::sigmoid<24>(ymd::math::fixed<24, int32_t>::from_bits(-46684634)).to_bits() == 977617u);  // bomb
    static_assert(ymd::math::sigmoid<24>(ymd::math::fixed<24, int32_t>::from_bits(58197505)).to_bits() == 16270343u);  // bomb
    static_assert(ymd::math::sigmoid<24>(ymd::math::fixed<24, int32_t>::from_bits(29976815)).to_bits() == 14370176u);  // bomb
    static_assert(ymd::math::sigmoid<24>(ymd::math::fixed<24, int32_t>::from_bits(32158827)).to_bits() == 14626089u);  // bomb
    static_assert(ymd::math::sigmoid<24>(ymd::math::fixed<24, int32_t>::from_bits(29120303)).to_bits() == 14262994u);  // bomb
    static_assert(ymd::math::sigmoid<24>(ymd::math::fixed<24, int32_t>::from_bits(-75416920)).to_bits() == 185207u);  // bomb
    static_assert(ymd::math::sigmoid<24>(ymd::math::fixed<24, int32_t>::from_bits(865321)).to_bits() == 8604890u);  // bomb
    static_assert(ymd::math::sigmoid<24>(ymd::math::fixed<24, int32_t>::from_bits(31738210)).to_bits() == 14578633u);  // bomb
    static_assert(ymd::math::sigmoid<24>(ymd::math::fixed<24, int32_t>::from_bits(-36185818)).to_bits() == 1739688u);  // bomb
    static_assert(ymd::math::sigmoid<24>(ymd::math::fixed<24, int32_t>::from_bits(44464277)).to_bits() == 15670390u);  // bomb
    static_assert(ymd::math::sigmoid<24>(ymd::math::fixed<24, int32_t>::from_bits(-77576190)).to_bits() == 163058u);  // bomb
    static_assert(ymd::math::sigmoid<24>(ymd::math::fixed<24, int32_t>::from_bits(-71975634)).to_bits() == 226803u);  // bomb
    static_assert(ymd::math::sigmoid<24>(ymd::math::fixed<24, int32_t>::from_bits(-43340983)).to_bits() == 1178086u);  // bomb
    static_assert(ymd::math::sigmoid<24>(ymd::math::fixed<24, int32_t>::from_bits(-17200365)).to_bits() == 4429378u);  // bomb
    static_assert(ymd::math::sigmoid<24>(ymd::math::fixed<24, int32_t>::from_bits(42991223)).to_bits() == 15576088u);  // bomb
// ---- artanh<24>（64 点，域 [-8388607, 8388607]）----
    static_assert(ymd::math::artanh<24>(ymd::math::fixed<24, int32_t>::from_bits(6957566)).to_bits() == 7403416);  // bomb
    static_assert(ymd::math::artanh<24>(ymd::math::fixed<24, int32_t>::from_bits(6818160)).to_bits() == 7235748);  // bomb
    static_assert(ymd::math::artanh<24>(ymd::math::fixed<24, int32_t>::from_bits(3494441)).to_bits() == 3546330);  // bomb
    static_assert(ymd::math::artanh<24>(ymd::math::fixed<24, int32_t>::from_bits(-4031361)).to_bits() == -4111753);  // bomb
    static_assert(ymd::math::artanh<24>(ymd::math::fixed<24, int32_t>::from_bits(6888742)).to_bits() == 7320467);  // bomb
    static_assert(ymd::math::artanh<24>(ymd::math::fixed<24, int32_t>::from_bits(7026703)).to_bits() == 7487086);  // bomb
    static_assert(ymd::math::artanh<24>(ymd::math::fixed<24, int32_t>::from_bits(1168526)).to_bits() == 1170421);  // bomb
    static_assert(ymd::math::artanh<24>(ymd::math::fixed<24, int32_t>::from_bits(-4328863)).to_bits() == -4428956);  // bomb
    static_assert(ymd::math::artanh<24>(ymd::math::fixed<24, int32_t>::from_bits(6917208)).to_bits() == 7354734);  // bomb
    static_assert(ymd::math::artanh<24>(ymd::math::fixed<24, int32_t>::from_bits(7541481)).to_bits() == 8121558);  // bomb
    static_assert(ymd::math::artanh<24>(ymd::math::fixed<24, int32_t>::from_bits(6000200)).to_bits() == 6277646);  // bomb
    static_assert(ymd::math::artanh<24>(ymd::math::fixed<24, int32_t>::from_bits(-2010131)).to_bits() == -2019833);  // bomb
    static_assert(ymd::math::artanh<24>(ymd::math::fixed<24, int32_t>::from_bits(-1754586)).to_bits() == -1761025);  // bomb
    static_assert(ymd::math::artanh<24>(ymd::math::fixed<24, int32_t>::from_bits(6171859)).to_bits() == 6475320);  // bomb
    static_assert(ymd::math::artanh<24>(ymd::math::fixed<24, int32_t>::from_bits(-4312194)).to_bits() == -4411104);  // bomb
    static_assert(ymd::math::artanh<24>(ymd::math::fixed<24, int32_t>::from_bits(-1387526)).to_bits() == -1390703);  // bomb
    static_assert(ymd::math::artanh<24>(ymd::math::fixed<24, int32_t>::from_bits(-7016706)).to_bits() == -7474966);  // bomb
    static_assert(ymd::math::artanh<24>(ymd::math::fixed<24, int32_t>::from_bits(95463)).to_bits() == 95464);  // bomb
    static_assert(ymd::math::artanh<24>(ymd::math::fixed<24, int32_t>::from_bits(-5359027)).to_bits() == -5553330);  // bomb
    static_assert(ymd::math::artanh<24>(ymd::math::fixed<24, int32_t>::from_bits(3416969)).to_bits() == 3465426);  // bomb
    static_assert(ymd::math::artanh<24>(ymd::math::fixed<24, int32_t>::from_bits(-1036144)).to_bits() == -1037464);  // bomb
    static_assert(ymd::math::artanh<24>(ymd::math::fixed<24, int32_t>::from_bits(2994682)).to_bits() == 3027108);  // bomb
    static_assert(ymd::math::artanh<24>(ymd::math::fixed<24, int32_t>::from_bits(7380297)).to_bits() == 7920636);  // bomb
    static_assert(ymd::math::artanh<24>(ymd::math::fixed<24, int32_t>::from_bits(-4176354)).to_bits() == -4265974);  // bomb
    static_assert(ymd::math::artanh<24>(ymd::math::fixed<24, int32_t>::from_bits(1586646)).to_bits() == 1591401);  // bomb
    static_assert(ymd::math::artanh<24>(ymd::math::fixed<24, int32_t>::from_bits(2800052)).to_bits() == 2826492);  // bomb
    static_assert(ymd::math::artanh<24>(ymd::math::fixed<24, int32_t>::from_bits(-5656848)).to_bits() == -5887142);  // bomb
    static_assert(ymd::math::artanh<24>(ymd::math::fixed<24, int32_t>::from_bits(1857351)).to_bits() == 1864995);  // bomb
    static_assert(ymd::math::artanh<24>(ymd::math::fixed<24, int32_t>::from_bits(2098948)).to_bits() == 2110002);  // bomb
    static_assert(ymd::math::artanh<24>(ymd::math::fixed<24, int32_t>::from_bits(-6451146)).to_bits() == -6800663);  // bomb
    static_assert(ymd::math::artanh<24>(ymd::math::fixed<24, int32_t>::from_bits(-1743498)).to_bits() == -1749816);  // bomb
    static_assert(ymd::math::artanh<24>(ymd::math::fixed<24, int32_t>::from_bits(-3328234)).to_bits() == -3372954);  // bomb
    static_assert(ymd::math::artanh<24>(ymd::math::fixed<24, int32_t>::from_bits(-3973615)).to_bits() == -4050522);  // bomb
    static_assert(ymd::math::artanh<24>(ymd::math::fixed<24, int32_t>::from_bits(-7182612)).to_bits() == -7677067);  // bomb
    static_assert(ymd::math::artanh<24>(ymd::math::fixed<24, int32_t>::from_bits(-275520)).to_bits() == -275545);  // bomb
    static_assert(ymd::math::artanh<24>(ymd::math::fixed<24, int32_t>::from_bits(4824549)).to_bits() == 4964550);  // bomb
    static_assert(ymd::math::artanh<24>(ymd::math::fixed<24, int32_t>::from_bits(51653)).to_bits() == 51653);  // bomb
    static_assert(ymd::math::artanh<24>(ymd::math::fixed<24, int32_t>::from_bits(4018033)).to_bits() == 4097610);  // bomb
    static_assert(ymd::math::artanh<24>(ymd::math::fixed<24, int32_t>::from_bits(8106124)).to_bits() == 8843301);  // bomb
    static_assert(ymd::math::artanh<24>(ymd::math::fixed<24, int32_t>::from_bits(-6047138)).to_bits() == -6331531);  // bomb
    static_assert(ymd::math::artanh<24>(ymd::math::fixed<24, int32_t>::from_bits(-4681968)).to_bits() == -4809525);  // bomb
    static_assert(ymd::math::artanh<24>(ymd::math::fixed<24, int32_t>::from_bits(-8308397)).to_bits() == -9109218);  // bomb
    static_assert(ymd::math::artanh<24>(ymd::math::fixed<24, int32_t>::from_bits(4674130)).to_bits() == 4801025);  // bomb
    static_assert(ymd::math::artanh<24>(ymd::math::fixed<24, int32_t>::from_bits(-176358)).to_bits() == -176365);  // bomb
    static_assert(ymd::math::artanh<24>(ymd::math::fixed<24, int32_t>::from_bits(2598053)).to_bits() == 2619124);  // bomb
    static_assert(ymd::math::artanh<24>(ymd::math::fixed<24, int32_t>::from_bits(-6664355)).to_bits() == -7052328);  // bomb
    static_assert(ymd::math::artanh<24>(ymd::math::fixed<24, int32_t>::from_bits(-1353490)).to_bits() == -1356438);  // bomb
    static_assert(ymd::math::artanh<24>(ymd::math::fixed<24, int32_t>::from_bits(5803442)).to_bits() == 6053097);  // bomb
    static_assert(ymd::math::artanh<24>(ymd::math::fixed<24, int32_t>::from_bits(-2616656)).to_bits() == -2638188);  // bomb
    static_assert(ymd::math::artanh<24>(ymd::math::fixed<24, int32_t>::from_bits(2521451)).to_bits() == 2540696);  // bomb
    static_assert(ymd::math::artanh<24>(ymd::math::fixed<24, int32_t>::from_bits(333479)).to_bits() == 333522);  // bomb
    static_assert(ymd::math::artanh<24>(ymd::math::fixed<24, int32_t>::from_bits(-2107630)).to_bits() == -2118823);  // bomb
    static_assert(ymd::math::artanh<24>(ymd::math::fixed<24, int32_t>::from_bits(1963980)).to_bits() == 1973025);  // bomb
    static_assert(ymd::math::artanh<24>(ymd::math::fixed<24, int32_t>::from_bits(-7269368)).to_bits() == -7783583);  // bomb
    static_assert(ymd::math::artanh<24>(ymd::math::fixed<24, int32_t>::from_bits(-2879377)).to_bits() == -2908158);  // bomb
    static_assert(ymd::math::artanh<24>(ymd::math::fixed<24, int32_t>::from_bits(7055962)).to_bits() == 7522601);  // bomb
    static_assert(ymd::math::artanh<24>(ymd::math::fixed<24, int32_t>::from_bits(-3666754)).to_bits() == -3726869);  // bomb
    static_assert(ymd::math::artanh<24>(ymd::math::fixed<24, int32_t>::from_bits(-6764246)).to_bits() == -7171269);  // bomb
    static_assert(ymd::math::artanh<24>(ymd::math::fixed<24, int32_t>::from_bits(-6166348)).to_bits() == -6468948);  // bomb
    static_assert(ymd::math::artanh<24>(ymd::math::fixed<24, int32_t>::from_bits(4355530)).to_bits() == 4457538);  // bomb
    static_assert(ymd::math::artanh<24>(ymd::math::fixed<24, int32_t>::from_bits(4488379)).to_bits() == 4600305);  // bomb
    static_assert(ymd::math::artanh<24>(ymd::math::fixed<24, int32_t>::from_bits(-666556)).to_bits() == -666907);  // bomb
    static_assert(ymd::math::artanh<24>(ymd::math::fixed<24, int32_t>::from_bits(6844016)).to_bits() == 7266742);  // bomb
    static_assert(ymd::math::artanh<24>(ymd::math::fixed<24, int32_t>::from_bits(2697657)).to_bits() == 2721272);  // bomb
// ---- arsinh<24>（64 点，域 [-65536, 65536]）----
    static_assert(ymd::math::arsinh<24>(ymd::math::fixed<24, int32_t>::from_bits(-23806)).to_bits() == -23805);  // bomb
    static_assert(ymd::math::arsinh<24>(ymd::math::fixed<24, int32_t>::from_bits(62952)).to_bits() == 62951);  // bomb
    static_assert(ymd::math::arsinh<24>(ymd::math::fixed<24, int32_t>::from_bits(21107)).to_bits() == 21106);  // bomb
    static_assert(ymd::math::arsinh<24>(ymd::math::fixed<24, int32_t>::from_bits(-27081)).to_bits() == -27081);  // bomb
    static_assert(ymd::math::arsinh<24>(ymd::math::fixed<24, int32_t>::from_bits(25069)).to_bits() == 25068);  // bomb
    static_assert(ymd::math::arsinh<24>(ymd::math::fixed<24, int32_t>::from_bits(51796)).to_bits() == 51795);  // bomb
    static_assert(ymd::math::arsinh<24>(ymd::math::fixed<24, int32_t>::from_bits(-22303)).to_bits() == -22302);  // bomb
    static_assert(ymd::math::arsinh<24>(ymd::math::fixed<24, int32_t>::from_bits(-24280)).to_bits() == -24280);  // bomb
    static_assert(ymd::math::arsinh<24>(ymd::math::fixed<24, int32_t>::from_bits(-64263)).to_bits() == -64262);  // bomb
    static_assert(ymd::math::arsinh<24>(ymd::math::fixed<24, int32_t>::from_bits(-33294)).to_bits() == -33293);  // bomb
    static_assert(ymd::math::arsinh<24>(ymd::math::fixed<24, int32_t>::from_bits(-15451)).to_bits() == -15450);  // bomb
    static_assert(ymd::math::arsinh<24>(ymd::math::fixed<24, int32_t>::from_bits(-62384)).to_bits() == -62383);  // bomb
    static_assert(ymd::math::arsinh<24>(ymd::math::fixed<24, int32_t>::from_bits(20958)).to_bits() == 20957);  // bomb
    static_assert(ymd::math::arsinh<24>(ymd::math::fixed<24, int32_t>::from_bits(22891)).to_bits() == 22891);  // bomb
    static_assert(ymd::math::arsinh<24>(ymd::math::fixed<24, int32_t>::from_bits(-49818)).to_bits() == -49817);  // bomb
    static_assert(ymd::math::arsinh<24>(ymd::math::fixed<24, int32_t>::from_bits(-37781)).to_bits() == -37780);  // bomb
    static_assert(ymd::math::arsinh<24>(ymd::math::fixed<24, int32_t>::from_bits(-62895)).to_bits() == -62894);  // bomb
    static_assert(ymd::math::arsinh<24>(ymd::math::fixed<24, int32_t>::from_bits(-63291)).to_bits() == -63290);  // bomb
    static_assert(ymd::math::arsinh<24>(ymd::math::fixed<24, int32_t>::from_bits(-7672)).to_bits() == -7672);  // bomb
    static_assert(ymd::math::arsinh<24>(ymd::math::fixed<24, int32_t>::from_bits(62729)).to_bits() == 62728);  // bomb
    static_assert(ymd::math::arsinh<24>(ymd::math::fixed<24, int32_t>::from_bits(15320)).to_bits() == 15319);  // bomb
    static_assert(ymd::math::arsinh<24>(ymd::math::fixed<24, int32_t>::from_bits(8548)).to_bits() == 8547);  // bomb
    static_assert(ymd::math::arsinh<24>(ymd::math::fixed<24, int32_t>::from_bits(-62547)).to_bits() == -62546);  // bomb
    static_assert(ymd::math::arsinh<24>(ymd::math::fixed<24, int32_t>::from_bits(12441)).to_bits() == 12440);  // bomb
    static_assert(ymd::math::arsinh<24>(ymd::math::fixed<24, int32_t>::from_bits(-56427)).to_bits() == -56426);  // bomb
    static_assert(ymd::math::arsinh<24>(ymd::math::fixed<24, int32_t>::from_bits(-43111)).to_bits() == -43110);  // bomb
    static_assert(ymd::math::arsinh<24>(ymd::math::fixed<24, int32_t>::from_bits(48627)).to_bits() == 48626);  // bomb
    static_assert(ymd::math::arsinh<24>(ymd::math::fixed<24, int32_t>::from_bits(31629)).to_bits() == 31628);  // bomb
    static_assert(ymd::math::arsinh<24>(ymd::math::fixed<24, int32_t>::from_bits(54580)).to_bits() == 54579);  // bomb
    static_assert(ymd::math::arsinh<24>(ymd::math::fixed<24, int32_t>::from_bits(26562)).to_bits() == 26561);  // bomb
    static_assert(ymd::math::arsinh<24>(ymd::math::fixed<24, int32_t>::from_bits(-62175)).to_bits() == -62174);  // bomb
    static_assert(ymd::math::arsinh<24>(ymd::math::fixed<24, int32_t>::from_bits(9998)).to_bits() == 9997);  // bomb
    static_assert(ymd::math::arsinh<24>(ymd::math::fixed<24, int32_t>::from_bits(-7510)).to_bits() == -7510);  // bomb
    static_assert(ymd::math::arsinh<24>(ymd::math::fixed<24, int32_t>::from_bits(-56592)).to_bits() == -56591);  // bomb
    static_assert(ymd::math::arsinh<24>(ymd::math::fixed<24, int32_t>::from_bits(1473)).to_bits() == 1472);  // bomb
    static_assert(ymd::math::arsinh<24>(ymd::math::fixed<24, int32_t>::from_bits(3354)).to_bits() == 3353);  // bomb
    static_assert(ymd::math::arsinh<24>(ymd::math::fixed<24, int32_t>::from_bits(64946)).to_bits() == 64945);  // bomb
    static_assert(ymd::math::arsinh<24>(ymd::math::fixed<24, int32_t>::from_bits(35713)).to_bits() == 35712);  // bomb
    static_assert(ymd::math::arsinh<24>(ymd::math::fixed<24, int32_t>::from_bits(43993)).to_bits() == 43992);  // bomb
    static_assert(ymd::math::arsinh<24>(ymd::math::fixed<24, int32_t>::from_bits(45664)).to_bits() == 45663);  // bomb
    static_assert(ymd::math::arsinh<24>(ymd::math::fixed<24, int32_t>::from_bits(-51471)).to_bits() == -51470);  // bomb
    static_assert(ymd::math::arsinh<24>(ymd::math::fixed<24, int32_t>::from_bits(-12644)).to_bits() == -12643);  // bomb
    static_assert(ymd::math::arsinh<24>(ymd::math::fixed<24, int32_t>::from_bits(-32474)).to_bits() == -32473);  // bomb
    static_assert(ymd::math::arsinh<24>(ymd::math::fixed<24, int32_t>::from_bits(-43590)).to_bits() == -43589);  // bomb
    static_assert(ymd::math::arsinh<24>(ymd::math::fixed<24, int32_t>::from_bits(-13273)).to_bits() == -13272);  // bomb
    static_assert(ymd::math::arsinh<24>(ymd::math::fixed<24, int32_t>::from_bits(11287)).to_bits() == 11287);  // bomb
    static_assert(ymd::math::arsinh<24>(ymd::math::fixed<24, int32_t>::from_bits(43790)).to_bits() == 43789);  // bomb
    static_assert(ymd::math::arsinh<24>(ymd::math::fixed<24, int32_t>::from_bits(-50167)).to_bits() == -50166);  // bomb
    static_assert(ymd::math::arsinh<24>(ymd::math::fixed<24, int32_t>::from_bits(2905)).to_bits() == 2904);  // bomb
    static_assert(ymd::math::arsinh<24>(ymd::math::fixed<24, int32_t>::from_bits(48332)).to_bits() == 48332);  // bomb
    static_assert(ymd::math::arsinh<24>(ymd::math::fixed<24, int32_t>::from_bits(33374)).to_bits() == 33373);  // bomb
    static_assert(ymd::math::arsinh<24>(ymd::math::fixed<24, int32_t>::from_bits(-28303)).to_bits() == -28303);  // bomb
    static_assert(ymd::math::arsinh<24>(ymd::math::fixed<24, int32_t>::from_bits(-5502)).to_bits() == -5501);  // bomb
    static_assert(ymd::math::arsinh<24>(ymd::math::fixed<24, int32_t>::from_bits(-20714)).to_bits() == -20713);  // bomb
    static_assert(ymd::math::arsinh<24>(ymd::math::fixed<24, int32_t>::from_bits(55775)).to_bits() == 55774);  // bomb
    static_assert(ymd::math::arsinh<24>(ymd::math::fixed<24, int32_t>::from_bits(39010)).to_bits() == 39009);  // bomb
    static_assert(ymd::math::arsinh<24>(ymd::math::fixed<24, int32_t>::from_bits(17330)).to_bits() == 17329);  // bomb
    static_assert(ymd::math::arsinh<24>(ymd::math::fixed<24, int32_t>::from_bits(733)).to_bits() == 732);  // bomb
    static_assert(ymd::math::arsinh<24>(ymd::math::fixed<24, int32_t>::from_bits(38750)).to_bits() == 38749);  // bomb
    static_assert(ymd::math::arsinh<24>(ymd::math::fixed<24, int32_t>::from_bits(-20216)).to_bits() == -20215);  // bomb
    static_assert(ymd::math::arsinh<24>(ymd::math::fixed<24, int32_t>::from_bits(47680)).to_bits() == 47680);  // bomb
    static_assert(ymd::math::arsinh<24>(ymd::math::fixed<24, int32_t>::from_bits(-15256)).to_bits() == -15255);  // bomb
    static_assert(ymd::math::arsinh<24>(ymd::math::fixed<24, int32_t>::from_bits(-14926)).to_bits() == -14925);  // bomb
    static_assert(ymd::math::arsinh<24>(ymd::math::fixed<24, int32_t>::from_bits(21195)).to_bits() == 21194);  // bomb


}
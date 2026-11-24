#include "../mc_home_calc.hpp"

using namespace ymd;
using namespace ymd::remnfoc;
using namespace mc_math;

namespace{

// static_assert()


[[maybe_unused]] void test_home_calc(){

}


static_assert(sub_clamp2_downcast_iq20_roundlsb(iiq32(0), iiq32(200), (100)).to_bits() == iq20(-100).to_bits());

}
#include "../moteus_scaling.hpp"

using namespace ymd;
using namespace ymd::robots::moteus;


namespace{
static_assert(nanify_i8(0x80) == FP32_NAN);

[[maybe_unused]] static void test_saturate_i8(){
    {
        static_assert(saturate_i8(0.5, 0.01) == 50);
        static_assert(saturate_i8(2.0, 0.01) == 127); // Clamped
        static_assert(saturate_i8(-2.0, 0.01) == -127); // Clamped
        static_assert(saturate_i8(FP32_NAN, 0.01) == INT8_MIN); // NaN
        static_assert(saturate_i8(math::fp32::from_infinity(), 0.01) == INT8_MIN);
    }
}
}

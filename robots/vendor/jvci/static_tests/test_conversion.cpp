#include "../jvci_primitive.hpp"
#include "../jvci_api_facade.hpp"
#include "core/math/realmath.hpp"

using namespace ymd;
using namespace ymd::robots::jvci;


namespace {
[[maybe_unused]] static void test_degrees(){
    using namespace utils;
    {
        static constexpr auto f_1 = (degree001_to_turns(360 * 100));
        static constexpr auto f_1000 = (degree001_to_turns(1000 * 360 * 100));

        static constexpr auto f_30000 = (degree001_to_turns(30000 * 360 * 100));
        static constexpr auto f_n30000 = (degree001_to_turns(-30000 * 360 * 100));

        static constexpr auto f_32700 = (degree001_to_turns(32700 * 360 * 100));
        static constexpr auto f_n32700 = (degree001_to_turns(-32700 * 360 * 100));

        static constexpr auto f_32767 = (degree001_to_turns(32767 * 360 * 100));
        static constexpr auto f_n32767 = (degree001_to_turns(-32767 * 360 * 100));

        static_assert((float)math::abs(f_1 - 1.0_iq16) < 1E-4);
        static_assert((float)math::abs(f_1000 - 1000.0_iq16) < 1E-4);
        static_assert((float)math::abs(f_30000 - 30000.0_iq16) < 1E-4);
        static_assert((float)math::abs(f_n30000 - -30000.0_iq16) < 1E-4);

        static_assert((float)math::abs(f_32700 - 32700.0_iq16) < 1E-4);
        static_assert((float)math::abs(f_n32700 - -32700.0_iq16) < 1.2E-4);

        static_assert((float)math::abs(f_32767 - 32767.0_iq16) < 1E-4);
        static_assert((float)math::abs(f_n32767 - -32767.0_iq16) < 1.2E-4);
    }

    {
        auto abs_i32 = [](int32_t a){
            // return (a > b) ? (a - b) : (b - a);
            if(a > 0) return a;
            return -a;
        };

        // Test reverse conversion: turns -> degree001
        static constexpr auto b_1 = turns_to_degree001(1.0_iq16);
        static constexpr auto b_1000 = turns_to_degree001(1000.0_iq16);
        static constexpr auto b_30000 = turns_to_degree001(30000.0_iq16);
        static constexpr auto b_n30000 = turns_to_degree001(-30000.0_iq16);
        static constexpr auto b_32700 = turns_to_degree001(32700.0_iq16);
        static constexpr auto b_n32700 = turns_to_degree001(-32700.0_iq16);

        static constexpr auto b_32767 = turns_to_degree001(32767.0_iq16);
        static constexpr auto b_n32767 = turns_to_degree001(-32767.0_iq16);

        static_assert(abs_i32(b_1 - 360 * 100) < 2);
        static_assert(abs_i32(b_1000 - 1000 * 360 * 100) < 2);
        static_assert(abs_i32(b_30000 - 30000 * 360 * 100) < 6);
        static_assert(abs_i32(b_n30000 - (-30000 * 360 * 100)) < 6);

        static_assert(abs_i32(b_32700 - 32700 * 360 * 100) < 6);
        static_assert(abs_i32(b_n32700 - (-32700 * 360 * 100)) < 5);

        static_assert(abs_i32(b_32767 - 32767 * 360 * 100) < 3);
        static_assert(abs_i32(b_n32767 - (-32767 * 360 * 100)) < 5);
    }

}

}
#include "../dr16.hpp"

using namespace ymd::robots::dji::dr16;

namespace{

[[maybe_unused]] static void test_code(){
    {
        constexpr auto ks = []{
            KeySpecifiers ret{0};
            ret.key_a().set(1);
            ret.key_e().set(1);
            return ret;
        }();

        static_assert(ks.key_a().get() == 1);
        static_assert(ks.key_w().get() == 0);
        static_assert(ks.key_e().get() == 1);
    }
}


}
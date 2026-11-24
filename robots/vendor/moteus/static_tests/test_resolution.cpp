#include "../moteus_resolution.hpp"


using namespace ymd::robots::moteus;


namespace{


[[maybe_unused]] static void test_resolution(){
    {
        static_assert(RESOLUTION_INT8.length() == 1);
        static_assert(RESOLUTION_INT16.length() == 2);
        static_assert(RESOLUTION_INT32.length() == 4);
    }
}
}
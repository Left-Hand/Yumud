#include "../rm6623.hpp"


using namespace ymd;
using namespace ymd::robots::dji;


namespace{

[[maybe_unused]] static void test_calibrate_frame(){
    {
        static_assert(RM6623_CALIBRATE_CANFRAME.id_u32() == 0x3f0);
        static_assert(RM6623_CALIBRATE_CANFRAME.length() == 8);
        static_assert(RM6623_CALIBRATE_CANFRAME.payload()[0] == 'c');
        static_assert(RM6623_CALIBRATE_CANFRAME.payload()[1] == 0);
        static_assert(RM6623_CALIBRATE_CANFRAME.payload()[2] == 0);
        static_assert(RM6623_CALIBRATE_CANFRAME.payload()[3] == 0);
        static_assert(RM6623_CALIBRATE_CANFRAME.payload()[4] == 0);
        static_assert(RM6623_CALIBRATE_CANFRAME.payload()[5] == 0);
        static_assert(RM6623_CALIBRATE_CANFRAME.payload()[6] == 0);
        static_assert(RM6623_CALIBRATE_CANFRAME.payload()[7] == 0);
    }
}

}
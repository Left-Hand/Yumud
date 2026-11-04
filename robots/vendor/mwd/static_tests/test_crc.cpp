#include "../mwd_msgs.hpp"
#include "../mwd_utils.hpp"

using namespace ymd::robots::mwd;


namespace{

[[maybe_unused]] static void test_crc(){
    {
        static constexpr uint8_t val = WrapAddAccumulator::from_default()
            .push_byte(0x08)
            .finalize()
        ;
        static_assert(val == 0x08);
    }

    {
        static constexpr uint8_t arr[] = {0x12, 0x34, 0x56};
        static constexpr uint8_t val = WrapAddAccumulator::from_default()
            .push_bytes(std::span(arr))
            .finalize()
        ;
        static_assert(val == 0x12 + 0x34 + 0x56);
    }
}
}
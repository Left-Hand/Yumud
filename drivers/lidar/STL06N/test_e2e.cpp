#include "stl06n_lidar.hpp"

using namespace ymd::drivers::stl06n;


namespace{

[[maybe_unused]] static void test_msg(){
    // 0x54 A1 04 00 00 00 00 4A

    {
        static constexpr uint8_t stop_frame[] = {0x54, 0xA1, 0x04, 0x00, 0x00, 0x00, 0x00, 0x4A};
        // static constexpr uint8_t setmode_frame[] = {0x54, 0xA2, 0x04, 0xD8, 0x09, 0x00, 0x00, 0x16};

        static constexpr auto event = [&]{
            auto state = RxFramingState::from_default();
            state.push_bytes(std::span(stop_frame));
            // state.push_bytes(std::span(setmode_frame));
            // [[assume(state.has_event())]];
            return state.get_event_then_reset();
        }();

        static_assert(event.is<resp_msgs::Stop>());
        // static_assert(event.is<resp_msgs::SetSpeed>());
        // static_assert(event.unwrap_as<resp_msgs::SetSpeed>().)
    }
}
}
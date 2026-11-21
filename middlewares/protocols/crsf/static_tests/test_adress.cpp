#include "../msgs/crsf_boardcast_msgs.hpp"
#include "../msgs/crsf_extended_msgs.hpp"
#include "../crsf_utils.hpp"
#include <charconv>

using namespace ymd;
using namespace ymd::crsf;

namespace{


[[maybe_unused]] static void test_address(){
    {
        static_assert(DeviceAddress(DeviceAddress::RcReceiver).is_rc_receiver());
        static_assert(DeviceAddress(DeviceAddress::Esc1).is_esc());
        static_assert(DeviceAddress(DeviceAddress::Esc7).esc_index().unwrap() == 6);
        static_assert(DeviceAddress(DeviceAddress::RcReceiver).esc_index().is_none() );
    }
}



}
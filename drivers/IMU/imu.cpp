#include "imu.hpp"
#include "core/tmp/reflect/enum.hpp"

using namespace ymd;
using namespace ymd::drivers;

namespace ymd{
OutputStream& operator<<(OutputStream& os, const drivers::details::ImuDeviceErrorKind value){
    DeriveDebugDispatcher<drivers::details::ImuDeviceErrorKind>::call(os, value);
    return os;
}
}

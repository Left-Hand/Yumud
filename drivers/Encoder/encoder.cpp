#include "Encoder.hpp"
#include "core/tmp/reflect/enum.hpp"

using namespace ymd;
using namespace ymd::drivers;

namespace ymd{
OutputStream& operator<<(OutputStream& os, const drivers::details::EncoderDeviceErrorKind value){
    DeriveDebugDispatcher<drivers::details::EncoderDeviceErrorKind>::call(os, value);
    return os;
}
}

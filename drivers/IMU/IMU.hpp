#pragma once


#include "core/utils/reg_base.hpp"
#include "core/math/real.hpp"
#include "core/utils/Result.hpp"
#include "core/utils/Errno.hpp"


#include "middlewares/algebra/vectors/vec3.hpp"
#include "primitive/hal_result.hpp"

namespace ymd::drivers{
template<typename T>
static constexpr T GRAVITY_ACC = T(9.80665);

namespace details{
enum class [[nodiscard]] ImuDeviceErrorKind:uint8_t{
    PackageNotMatch,
    UnknownDevice,
    InvalidChipId,
    CompanyIdMisMatch,
    PmuModeMisMatch,

    AccSetupFailed,
    GyrSetupFailed,
    MagSetupFailed,

    AccSelftestFailed,
    GyrSelftestFailed,
    DmpSelftestFailed,

    MagSelfdriveFailed,
    MagLost,
    MagWeak,

    MagOverflow,
    AccOverflow,
    GyrOverflow,

    AxisXOverflow,
    AxisYOverflow,
    AxisZOverflow,

    InvalidTemperature
};
}
DEF_ERROR_SUMWITH_HALERROR(ImuError, details::ImuDeviceErrorKind)
}

namespace ymd{
OutputStream& operator << (OutputStream& os, const drivers::details::ImuDeviceErrorKind value);
}


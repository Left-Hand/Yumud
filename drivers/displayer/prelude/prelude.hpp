#pragma once

#include <cstdint>
#include <optional>

#include "core/utils/reg_base.hpp"
#include "core/clock/clock.hpp"
#include "core/utils/Result.hpp"
#include "core/utils/Errno.hpp"
#include "hal/conn/i2c/i2cdrv.hpp"
#include "hal/conn/spi/spidrv.hpp"
#include "hal/gpio/pin.hpp"

#include "primitive/colors/rgb/rgb.hpp"


namespace ymd::drivers{
namespace details{
enum class DisplayerDeviceErrorKind:uint8_t{
    CantSetup,
    NoAvailablePhy
};
DEF_DERIVE_DEBUG(DisplayerDeviceErrorKind)
}
DEF_ERROR_SUMWITH_HALERROR(DisplayerError, details::DisplayerDeviceErrorKind)

template<typename T>
struct DrawTarget;
}

namespace ymd::drivers::displayer::prelude{

enum class Orientation:uint8_t{
    Portrait,
    Landscape,
    PortraitSwapped,
    LandscapeSwapped,
};


}
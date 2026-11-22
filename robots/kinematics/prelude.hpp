#pragma once

#include "core/utils/Errno.hpp"

namespace ymd::robots::kinematics::prelude{
enum class ErrorKind:uint8_t{
    OutOfRange
};

DEF_ERROR_WITH_KIND(Error, ErrorKind)


}
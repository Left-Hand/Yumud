#pragma once

#include "core/utils/reg_base.hpp"
#include "core/utils/Result.hpp"
#include "core/utils/Errno.hpp"
#include "core/utils/Option.hpp"



#include "hal/conn/i2c/i2cdrv.hpp"

// https://wiki.lckfb.com/zh-hans/lspi/module/sensor/ads1118-16-bit-adc-module.html

namespace ymd::drivers{


struct ADS111X_Prelude{

    enum class [[nodiscard]] DeviceErrorKind:uint8_t{

    };

    DEF_ERROR_SUMWITH_HALERROR(Error, DeviceErrorKind)
    DEF_FRIEND_DERIVE_DEBUG(DeviceErrorKind)

    using RegAddr = uint8_t;

    // ADDR PIN CONNECTION SLAVE ADDRESS
    // GND 1001000
    // VDD 1001001
    // SDA 1001010
    // SCL 1001011
    static constexpr auto DEFAULT_I2C_ADDR = hal::I2cSlaveAddr<7>::from_u7(0b1001000);

    template<typename T = void>
    using IResult = Result<T, Error>;

    enum class [[nodiscard]] Package:uint8_t{
        ADS1113,
        ADS1114,
        ADS1115
    };

    enum class [[nodiscard]] DataRate:uint8_t{
        _8 = 0b000,
        _16, _32, _64, _128, _250, _475, _860
    };

    enum class [[nodiscard]] MUX:uint8_t{
        P0N1 = 0, P0N3, P1N3, P2N3, P0NG, P1NG, P2NG, P3NG
    };

    enum class [[nodiscard]] PGA:uint8_t{
        _6_144V = 0, _4_096V, _2_048V, _1_024V, _0_512V, _0_256V
    };

};

struct ADS111X_Regs:public ADS111X_Prelude{ 
};

};
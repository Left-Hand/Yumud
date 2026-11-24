#pragma once


#include "core/utils/reg_base.hpp"
#include "core/utils/Result.hpp"
#include "core/utils/Errno.hpp"
#include "core/math/realmath.hpp"

#include "hal/conn/i2c/i2cdrv.hpp"


// 参考来源
// MIT-licensed
// https://github.com/adafruit/Adafruit-BMP085-Library/blob/master/BMP085.cpp

//  * 注意：本实现为完全原创，未使用上述项目的任何代码。
//  * 参考仅用于理解问题领域，未复制任何具体实现。

namespace ymd::drivers{

struct BMP085_Prelude{
static constexpr auto DEFAULT_I2C_ADDR = hal::I2cSlaveAddr<7>::from_u7(0x77); // BMP085 I2C address

enum class [[nodiscard]] Mode:uint8_t{
    UltraLowPower = 0,
    Standard = 1,
    HighRes = 2,
    UltraHighRes = 3
};

enum class [[nodiscard]] RegAddr:uint8_t{
    WHO_AM_I = 0x0d,
    CAL_AC1 = 0xAA,    // R   Calibration data (16 bits)
    CAL_AC2 = 0xAC,    // R   Calibration data (16 bits)
    CAL_AC3 = 0xAE,    // R   Calibration data (16 bits)
    CAL_AC4 = 0xB0,    // R   Calibration data (16 bits)
    CAL_AC5 = 0xB2,    // R   Calibration data (16 bits)
    CAL_AC6 = 0xB4,    // R   Calibration data (16 bits)
    CAL_B1 = 0xB6,     // R   Calibration data (16 bits)
    CAL_B2 = 0xB8,     // R   Calibration data (16 bits)
    CAL_MB = 0xBA,     // R   Calibration data (16 bits)
    CAL_MC = 0xBC,     // R   Calibration data (16 bits)
    CAL_MD = 0xBE,     // R   Calibration data (16 bits)

    CONTROL = 0xF4,         // Control register
    TEMPDATA = 0xF6,        // Temperature data register
    PRESSUREDATA_HIGH = 0xF6,    // Pressure data register
    PRESSUREDATA_LOW = 0xF8,    // Pressure data register
};


enum class [[nodiscard]] DeviceErrorKind:uint8_t{
    InvalidId
};

DEF_ERROR_SUMWITH_HALERROR(Error, DeviceErrorKind)
template<typename T = void>
using IResult = Result<T, Error>;


struct [[nodiscard]] alignas(4) CalibrateCoeffs final{
    using Self = CalibrateCoeffs;
    int16_t ac1, ac2, ac3, b1, b2, mb, mc, md;
    uint16_t ac4, ac5, ac6;

    static constexpr Self from_default(){
        return Self {
            .ac1 = 408,
            .ac2 = -72,
            .ac3 = -14383,
            .b1 = 6190,
            .b2 = 4,
            .mb = 0,
            .mc = -8711,
            .md = 2868,
            .ac4 = 32741,
            .ac5 = 32757,
            .ac6 = 23153,
        };
    }

    constexpr int32_t compute_b5(int32_t raw_temperature) const noexcept {
        int32_t X1 = (raw_temperature - (int32_t)ac6) * ((int32_t)ac5) >> 15;
        int32_t X2 = ((int32_t)mc << 11) / (X1 + (int32_t)md);
        return X1 + X2;
    }

    struct [[nodiscard]] SeaLevelPresure final{
        int32_t count;

        constexpr float to_altitude(const float pressure) const noexcept {
            return 44330 * (1.0 - std::pow(pressure / count, 0.1903));
        }
    };

    constexpr auto curried_to_sea_level_pressure(float altitude_meters) const noexcept {
        return [=](const int32_t pressure) -> SeaLevelPresure{
            return SeaLevelPresure{(int32_t)(pressure / std::pow(1.0 - altitude_meters / 44330, 5.255))};
        };
    }

    constexpr float requalify_temperature(const int32_t raw_temperature) const noexcept {
        float temp;

        const int32_t b5 = compute_b5(raw_temperature);
        temp = (b5 + 8) >> 4;
        temp /= 10;

        return temp;
    }

    constexpr int32_t requalify_pressure(
        const int32_t raw_temperature, 
        const int32_t raw_pressure, 
        const Mode mode
    ) const noexcept {
        int32_t B3, B5, B6, X1, X2, X3, p;
        uint32_t B4, B7;

        B5 = compute_b5(raw_temperature);

        #if BMP085_DEBUG_EN == 1
        DEBUG_PRINT("X1 = ", X1);
        DEBUG_PRINT("X2 = ", X2);
        DEBUG_PRINT("B5 = ", B5);
        #endif

        // do pressure calcs
        B6 = B5 - 4000;
        X1 = ((int32_t)b2 * ((B6 * B6) >> 12)) >> 11;
        X2 = ((int32_t)ac2 * B6) >> 11;
        X3 = X1 + X2;
        B3 = ((((int32_t)ac1 * 4 + X3) << std::bit_cast<uint8_t>(mode)) + 2) / 4;

        #if BMP085_DEBUG_EN == 1
        DEBUG_PRINT("B6 = ", B6);
        DEBUG_PRINT("X1 = ", X1);
        DEBUG_PRINT("X2 = ", X2);
        DEBUG_PRINT("B3 = ", B3);
        #endif

        X1 = ((int32_t)ac3 * B6) >> 13;
        X2 = ((int32_t)b1 * ((B6 * B6) >> 12)) >> 16;
        X3 = ((X1 + X2) + 2) >> 2;
        B4 = ((uint32_t)ac4 * (uint32_t)(X3 + 32768)) >> 15;
        B7 = ((uint32_t)raw_pressure - B3) * (uint32_t)(50000UL >> std::bit_cast<uint8_t>(mode));

        #if BMP085_DEBUG_EN == 1
        DEBUG_PRINT("X1 = ", X1);
        DEBUG_PRINT("X2 = ", X2);
        DEBUG_PRINT("B4 = ", B4);
        DEBUG_PRINT("B7 = ", B7);
        #endif

        if (B7 < 0x80000000) {
            p = (B7 * 2) / B4;
        } else {
            p = (B7 / B4) * 2;
        }
        X1 = (p >> 8) * (p >> 8);
        X1 = (X1 * 3038) >> 16;
        X2 = (-7357 * p) >> 16;

        #if BMP085_DEBUG_EN == 1
        DEBUG_PRINT("p = ", p);
        DEBUG_PRINT("X1 = ", X1);
        DEBUG_PRINT("X2 = ", X2);
        #endif

        p = p + ((X1 + X2 + (int32_t)3791) >> 4);
        #if BMP085_DEBUG_EN == 1
        DEBUG_PRINT("p = ", p);
        #endif
        return p;
    }


    friend OutputStream & operator<<(OutputStream & os, const CalibrateCoeffs & self){ 
        return os << os.field("ac1")(self.ac1) << os.splitter()
            << os.field("ac2")(self.ac2) << os.splitter()
            << os.field("ac3")(self.ac3) << os.splitter()
            << os.field("ac4")(self.ac4) << os.splitter()
            << os.field("ac5")(self.ac5) << os.splitter()
            << os.field("ac6")(self.ac6) << os.splitter()
            << os.field("b1")(self.b1) << os.splitter()
            << os.field("b2")(self.b2) << os.splitter()
            << os.field("mb")(self.mb) << os.splitter()
            << os.field("mc")(self.mc) << os.splitter()
            << os.field("md")(self.md);
    }
};
};


}

#pragma once

#include "port/convert.hpp"

//reference:

// Apache 2.0
// https://github.com/mjbots/moteus/blob/main/lib/rust/moteus-protocol/src/scaling.rs

namespace ymd::robots::moteus{

struct Scaling {
    math::fp32 int8_lsb_value;
    math::fp32 int16_lsb_value;
    math::fp32 int32_lsb_value;

    static constexpr Scaling from(
        math::fp32 int8_lsb_value,
        math::fp32 int16_lsb_value,
        math::fp32 int32_lsb_value
    ){
        return {
            int8_lsb_value,
            int16_lsb_value,
            int32_lsb_value
        };
    }
};

namespace scalings{
/// Position scaling: revolutions
static constexpr auto POSITION = Scaling::from(
    0.01,
    0.0001,
    0.00001
);

/// Velocity scaling: revolutions/second
static constexpr auto VELOCITY = Scaling::from(
    0.1,
    0.00025,
    0.00001
);

/// Acceleration scaling: revolutions/second^2
static constexpr auto ACCELERATION = Scaling::from(
    0.05,
    0.001,
    0.00001
);

/// Torque scaling: Nm
static constexpr auto TORQUE = Scaling::from(
    0.5,
    0.01,
    0.001
);

/// PWM/normalized scaling: 0-1 range
static constexpr auto PWM = Scaling::from(
    1.0 / 127.0,
    1.0 / 32767.0,
    1.0 / 2147483647.0
);

/// Voltage scaling: Volts
static constexpr auto VOLTAGE = Scaling::from(
    0.5,
    0.1,
    0.001
);

/// Temperature scaling: Celsius
static constexpr auto TEMPERATURE = Scaling::from(
    1.0,
    0.1,
    0.001
);

/// Time scaling: seconds
static constexpr auto TIME = Scaling::from(
    0.01,
    0.001,
    0.000001
);

/// Current scaling: Amps
static constexpr auto CURRENT = Scaling::from(
    1.0,
    0.1,
    0.001
);

/// Power scaling: Watts
static constexpr auto POWER = Scaling::from(
    10.0,
    0.05,
    0.0001
);

/// Integer scaling: no scaling applied
static constexpr auto INT = Scaling::from(
    1.0,
    1.0,
    1.0
);

}

static constexpr auto FP32_NAN = math::fp32::from_nan();

template<typename T>
__attribute__((always_inline))
static constexpr math::fp32 nanify_integer(T value){
    if (value == std::numeric_limits<T>::min()) {
        return FP32_NAN;
    } else {
        return convert::i32_to_fp32(static_cast<int32_t>(value));
    }
}

template<typename T>
__attribute__((always_inline))
static constexpr T saturate_integer(math::fp32 value, math::fp32 lsb_value){
    static constexpr T T_MIN = std::numeric_limits<T>::min();
    static constexpr T T_MAX = std::numeric_limits<T>::max();

    static constexpr auto T_MAX_F32 = static_cast<math::fp32>(T_MAX);
    static constexpr auto T_MIN_F32 = T_MAX_F32.flip_sign();

    if(value.is_special())
        return T_MIN;

    const auto scaled = convert::fp32_div(value, lsb_value);

    if(scaled.is_special()) 
        return T_MIN;

    if(scaled < T_MIN_F32) return -T_MAX;
    if(scaled > T_MAX_F32) return T_MAX;
    return static_cast<T>(convert::fp32_to_i32(scaled));
}


static constexpr math::fp32 nanify_i8(int8_t value){return nanify_integer(value);}
static constexpr math::fp32 nanify_i16(int16_t value){return nanify_integer(value);}
static constexpr math::fp32 nanify_i32(int32_t value){return nanify_integer(value);}

static constexpr int8_t     saturate_i8 (math::fp32 value, math::fp32 lsb_value){
    return saturate_integer<int8_t>(value, lsb_value);}
static constexpr int16_t    saturate_i16(math::fp32 value, math::fp32 lsb_value){
    return saturate_integer<int16_t>(value, lsb_value);}
static constexpr int32_t    saturate_i32(math::fp32 value, math::fp32 lsb_value){
    return saturate_integer<int32_t>(value, lsb_value);}


}
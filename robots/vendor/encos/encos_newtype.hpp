#pragma once

#include <bitset>
#include <type_traits>

#include "core/math/fixed/fixed.hpp"
#include "primitive/arithmetic/angular.hpp"
#include "primitive/can/can_id.hpp"
#include "primitive/can/can_frame.hpp"
#include "core/math/float/fp32.hpp"
#include "core/utils/Result.hpp"
#include <span>

namespace ymd::robots::encos{

static constexpr size_t NUM_MAX_MOTORS = 8;
static constexpr float KP_MIN = 0.0f;
static constexpr float KP_MAX = 500.0f;
static constexpr float KD_MIN = 0.0f;
static constexpr float KD_MAX = 5.0f;
static constexpr float POSITION_MAX = 12.5f;
static constexpr float POSITION_MIN = -POSITION_MAX;
static constexpr float SPEED_MAX = 18.0f;
static constexpr float SPEED_MIN = -SPEED_MAX;
static constexpr float TORQUE_MAX = 30.0f;
static constexpr float TORQUE_MIN = -TORQUE_MAX;
static constexpr float CURRENT_MAX = 30.0f;
static constexpr float CURRENT_MIN = -CURRENT_MAX;


// cmd:
// 0x00:NON
// 0x01:set the communication mode to automatic feedback.
// 0x02:set the communication mode to response.
// 0x03:set the current position to zero.
enum class Command:uint8_t{
    Nop = 0x00,
    AutomaticFeedback = 0x01,
    Response = 0x01,
    Home = 0x03,
    GetCommunicationMode = 0x81,
    GetMotorId = 0x82
};

// ack_status:0~3
enum class AckStatus:uint8_t{
    _0,
    _1,
    _2,
    _3
};

// ctrl_status:
// 0:current control
// 1:torque control
// 2:variable damping brake control(also call full brake)
// 3:dynamic brake control
// 4:regenerative brake control
// 5:NON
// 6:NON
// 7:NON


enum class CtrlStatus:uint8_t{
    Current = 0x0,
    Torque = 0x1,
    VariableDampingBrake = 0x02,
    DynamicBrake = 0x03,
    Regenerative = 0x04
};

enum class [[nodiscard]] CommMode :uint8_t{
    Response,          // 0x00
    AutoFeedback,      // 0x01
};



enum class [[nodiscard]] ParseFrameError : uint8_t {
    Unhandled,
    ExtendedFrame,
    DlcShorter,
    DlcLonger,
    BadAckStatus,
    BadInsCode,
    BadMotorId,
    InvalidMotorIndex
};


enum class [[nodiscard]] InsCode :uint8_t {
    GetPosition,      // 1
    GetSpeed,         // 2
    GetCurrent,       // 3
    GetPower,         // 4
    GetAcceleration,  // 5
    GetLinkageKp,     // 6
    GetSpeedKi,       // 7
    GetFeedbackKp,    // 8
    GetFeedbackKd,    // 9
};

static constexpr bool canbe_inscode(const uint8_t b){
    if(b == 0) return false;
    if(b > static_cast<uint8_t>(InsCode::GetFeedbackKd)) return false;
    return true;
}

struct [[nodiscard]] CurrentCode final{
    int16_t bits;
};

struct [[nodiscard]] LinkageCode final{
    int16_t bits;
};

struct [[nodiscard]] AccelerationCode final{
    int16_t bits;
};

struct [[nodiscard]] SpeedCode final{
    int16_t bits;
};



struct [[nodiscard]] MotorId final{
    uint16_t raw;

    static constexpr MotorId from_u16(const uint16_t raw){
        return MotorId{raw};
    } 

    static constexpr MotorId zero(){
        return MotorId{0};
    }

    [[nodiscard]] constexpr uint8_t * push_into(uint8_t * cursor_ptr){
        cursor_ptr[0] = raw >> 8;
        cursor_ptr[1] = raw & 0xff;
        return cursor_ptr;
    }

    [[nodiscard]] constexpr hal::CanStdId bitcast_to_canid() const {
        return hal::CanStdId::from_u11(raw);
    }

    [[nodiscard]] constexpr uint8_t low8() const {return raw & 0xff;}
    [[nodiscard]] constexpr uint8_t high8() const {return raw & 0xff;}
};

static constexpr auto CANID_7FF = hal::CanStdId::from_u11(0x7ff);

}
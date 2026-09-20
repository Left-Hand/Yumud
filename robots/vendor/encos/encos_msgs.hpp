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

static constexpr float KP_MIN = 0.0f;
static constexpr float KP_MAX = 500.0f;
static constexpr float KD_MIN = 0.0f;
static constexpr float KD_MAX = 5.0f;
static constexpr float POSITION_MIN = -12.5f;
static constexpr float POSITION_MAX = 12.5f;
static constexpr float SPEED_MIN = -18.0f;
static constexpr float SPEED_MAX = 18.0f;
static constexpr float TORQUE_MIN = -30.0f;
static constexpr float TORQUE_MAX = 30.0f;
static constexpr float CURRENT_MIN = -30.0f;
static constexpr float CURRENT_MAX = 30.0f;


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


// param_cmd:1~9
enum class ParamCmd:uint8_t{

};

struct CurrentCode{
    int16_t bits;
};

struct LinkageCode{
    int16_t bits;
};

struct AccelerationCode{
    int16_t bits;
};

struct SpeedCode{
    int16_t bits;
};



struct MotorId{
    uint16_t raw;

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


namespace req_msgs{

struct [[nodiscard]] SendCommand final{
    static constexpr auto CAN_ID = CANID_7FF;

    Command command;

    constexpr hal::ClassicCanFrame to_canframe(const MotorId motor_id){
        std::array<uint8_t, 4> payload_bytes = {
            motor_id.high8(),
            motor_id.low8(),
            0x00,
            uint8_t(command)
        };

        return hal::ClassicCanFrame::from_parts(
            CAN_ID, hal::ClassicCanPayload::from_bytes(payload_bytes)
        );
    }
};

struct ResetId{
    static constexpr auto CAN_ID = CANID_7FF;

    constexpr hal::ClassicCanFrame to_canframe(){
        std::array<uint8_t, 6> payload_bytes{
            0x7F,
            0x7F,
            0x00,
            0x05,
            0x7F,
            0x7F,
        };
        return hal::ClassicCanFrame::from_parts(
            CAN_ID, hal::ClassicCanPayload::from_bytes(payload_bytes)
        );
    }
};



struct ReplaceId{
    static constexpr auto CAN_ID = CANID_7FF;
    const MotorId desired_motor_id;

    constexpr hal::ClassicCanFrame to_canframe(const MotorId motor_id){
        std::array<uint8_t, 6> payload_bytes = {
            motor_id.high8(),
            motor_id.low8(),
            0x00,
            0x04,
            desired_motor_id.high8(),
            desired_motor_id.low8(),
        };

        return hal::ClassicCanFrame::from_parts(
            CAN_ID, hal::ClassicCanPayload::from_bytes(payload_bytes)
        );
    }
};


// motor_id:1~0x7FE
// pos:float
// spd:0~18000
// cur:0~3000
// ack_status:0~3
struct SetPosition{
    math::fp32 speed;
    CurrentCode current_code;
    AckStatus ack_status;

    constexpr hal::ClassicCanFrame to_canframe(const MotorId motor_id){

        const auto fp32_leu8x4 = std::bit_cast<std::array<uint8_t, 4>>(speed);
        std::array<uint8_t, 8> payload_bytes;

        payload_bytes[0]=0x40|uint8_t(ack_status);
        payload_bytes[1] = fp32_leu8x4[3];
        payload_bytes[2] = fp32_leu8x4[2];
        payload_bytes[3] = fp32_leu8x4[1];
        payload_bytes[4] = fp32_leu8x4[0];
        payload_bytes[5] = current_code.bits >>8;
        payload_bytes[6] = current_code.bits &0xff;
        
        return hal::ClassicCanFrame::from_parts(
            motor_id.bitcast_to_canid(), hal::ClassicCanPayload::from_bytes(payload_bytes)
        );
    }
};

// motor_id:1~0x7F
// spd:-18000~18000
// cur:0~3000
// ack_status:0~3
struct SetSpeed{
    math::fp32 position;
    SpeedCode speed_code;
    CurrentCode current_code;
    AckStatus ack_status;

    constexpr hal::ClassicCanFrame to_canframe(const MotorId motor_id){

        const auto fp32_leu8x4 = std::bit_cast<std::array<uint8_t, 4>>(position);
        std::array<uint8_t, 7> payload_bytes;


        payload_bytes[0] = 0x20|(fp32_leu8x4[3]>>3);
        payload_bytes[1] = (fp32_leu8x4[3]<<5)|(fp32_leu8x4[2]>>3);
        payload_bytes[2] = (fp32_leu8x4[2]<<5)|(fp32_leu8x4[1]>>3);
        payload_bytes[3] = (fp32_leu8x4[1]<<5)|(fp32_leu8x4[0]>>3);
        payload_bytes[4] = (fp32_leu8x4[0]<<5)|(speed_code.bits>>10);
        payload_bytes[5] = (speed_code.bits&0x3FC)>>2;
        payload_bytes[6] = (speed_code.bits&0x03)<<6|(current_code.bits >>6);
        payload_bytes[7] = (current_code.bits &0x3F)<<2| uint8_t(ack_status);
        
        return hal::ClassicCanFrame::from_parts(
            motor_id.bitcast_to_canid(), hal::ClassicCanPayload::from_bytes(payload_bytes)
        );
    }
};

// This function use in ask communication mode.
// motor_id:1~0x7FE
// cur:-3000~3000
struct SetCurrentTorque{
    CurrentCode current_code;
    CtrlStatus ctrl_status;
    AckStatus ack_status;

    constexpr hal::ClassicCanFrame to_canframe(const MotorId motor_id){

        std::array<uint8_t, 3> payload_bytes;

        payload_bytes[0] = 0x60|uint8_t(ctrl_status)<<2|uint8_t(ack_status);
        payload_bytes[1] = current_code.bits>>8;
        payload_bytes[2] = current_code.bits&0xff;
        
        return hal::ClassicCanFrame::from_parts(
            motor_id.bitcast_to_canid(), hal::ClassicCanPayload::from_bytes(payload_bytes)
        );
    }
};

// This function use in ask communication mode.
// motor_id:1~0x7FE
// acc:0~2000
struct SetAcceleration{
    AccelerationCode acceleration_code;
    AckStatus ack_status;


    constexpr hal::ClassicCanFrame to_canframe(const MotorId motor_id){

        std::array<uint8_t, 4> payload_bytes;

        payload_bytes[0]=0xC0|uint8_t(ack_status);
        payload_bytes[1]=0x01;
        payload_bytes[2]=acceleration_code.bits >>8;
        payload_bytes[3]=acceleration_code.bits &0xff;

        
        return hal::ClassicCanFrame::from_parts(
            motor_id.bitcast_to_canid(), hal::ClassicCanPayload::from_bytes(payload_bytes)
        );
    }
};

// This function use in ask communication mode.
// motor_id:1~0x7FE
// linkage:0~10000
// speed_ki:0~10000
struct SetLinkageKi{
    LinkageCode linkage_code;
    uint16_t speed_ki;
    AckStatus ack_status;


    constexpr hal::ClassicCanFrame to_canframe(const MotorId motor_id){
        if(uint8_t(ack_status) > 2) __builtin_trap();
        if(linkage_code.bits > 10000) __builtin_trap();
        if(speed_ki > 10000) __builtin_trap();

        std::array<uint8_t, 6> payload_bytes;
        payload_bytes[0]=0xC0|uint8_t(ack_status);
        payload_bytes[1]=0x02;
        payload_bytes[2]=linkage_code.bits>>8;
        payload_bytes[3]=linkage_code.bits&0xff;
        payload_bytes[4]=speed_ki>>8;
        payload_bytes[5]=speed_ki&0xff;
        
        return hal::ClassicCanFrame::from_parts(
            motor_id.bitcast_to_canid(), hal::ClassicCanPayload::from_bytes(payload_bytes)
        );
    }
};

// This function use in ask communication mode.
// motor_id:1~0x7FE
// fdbKP:0~10000
// fbdKD:0~10000
// ack_status:0/1
struct SetFeedbackKpKd{
    uint16_t ki;
    uint16_t kd;
    AckStatus ack_status;


    constexpr hal::ClassicCanFrame to_canframe(const MotorId motor_id){
        if(uint8_t(ack_status) > 2) __builtin_trap();
        if(ki > 10000) __builtin_trap();
        if(kd > 10000) __builtin_trap();

        std::array<uint8_t, 6> payload_bytes;
        payload_bytes[0]=0xC0|uint8_t(ack_status);
        payload_bytes[1]=0x03;
        payload_bytes[2]=ki>>8;
        payload_bytes[3]=ki&0xff;
        payload_bytes[4]=kd>>8;
        payload_bytes[5]=kd&0xff;
        
        return hal::ClassicCanFrame::from_parts(
            motor_id.bitcast_to_canid(), hal::ClassicCanPayload::from_bytes(payload_bytes)
        );
    }
};


struct GetParameter{
    ParamCmd param_cmd;

    constexpr hal::ClassicCanFrame to_canframe(const MotorId motor_id){

        std::array<uint8_t, 2> payload_bytes;
        payload_bytes[0]=0xe0;
        payload_bytes[1]=uint8_t(param_cmd);
        
        return hal::ClassicCanFrame::from_parts(
            motor_id.bitcast_to_canid(), hal::ClassicCanPayload::from_bytes(payload_bytes)
        );
    }
};

static constexpr hal::ClassicCanFrame get_comm_mode(const MotorId motor_id){
    return SendCommand{Command::GetCommunicationMode}.to_canframe(motor_id);
}

static constexpr hal::ClassicCanFrame get_motor_id(){
    constexpr auto UNKNOWN_MOTOR_ID = MotorId{0xffff};
    return SendCommand{Command::GetCommunicationMode}.to_canframe(UNKNOWN_MOTOR_ID);
}


static constexpr hal::ClassicCanFrame _set_quad_current(
    const hal::CanStdId can_id, 
    std::span<const CurrentCode> code_list
){
    const size_t len = code_list.size();
    if(len > 4) __builtin_trap();

    std::array<uint8_t, 8> payload_bytes;
    uint8_t * cursor_ptr = payload_bytes.data();

    for(size_t i = 0; i < len; i++){
        const auto code = code_list[i];
        cursor_ptr[0] = static_cast<uint8_t>(code.bits >> 8);
        cursor_ptr[1] = static_cast<uint8_t>(code.bits & 0xff);
        cursor_ptr += 2;
    }

    return hal::ClassicCanFrame::from_parts(
        can_id, hal::ClassicCanPayload::from_bytes(std::span<const uint8_t>(payload_bytes.data(), len * 2))
    );
}

static constexpr hal::ClassicCanFrame set_low_quad_current(
    std::span<const CurrentCode> code_list
){
    return _set_quad_current(hal::CanStdId::from_u11(0x1ff), code_list);
}

static constexpr hal::ClassicCanFrame set_high_quad_current(
    std::span<const CurrentCode> code_list
){
    return _set_quad_current(hal::CanStdId::from_u11(0x1ff), code_list);
}

static constexpr hal::CanStdId motor_id_to_mit_canid(const MotorId motor_id){
    //两者等值
    return motor_id.bitcast_to_canid();
}


}


namespace rx_msgs{

struct [[nodiscard]] Position16 final{
    uint16_t bits;
};

struct [[nodiscard]] Speed12 final{
    uint16_t bits;
};

struct [[nodiscard]] Torque12 final{
    uint16_t bits;
};

struct [[nodiscard]] Temperature8 final{
    uint8_t bits;
};

enum class [[nodiscard]] CommMode :uint8_t{
    Response,          // 0x00
    AutoFeedback,      // 0x01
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

enum class [[nodiscard]] ParseFrameError : uint8_t {
    Unhandled,
    DlcShorter,
    DlcLonger,
    BadAckStatus,
    BadInsCode,
    BadMotorId,
};

static constexpr math::fp32 bytes_to_f32_le(const uint8_t * buf){
    std::array<uint8_t, 4> tempbuf;
    tempbuf[0] = buf[0];
    tempbuf[1] = buf[1];
    tempbuf[2] = buf[2];
    tempbuf[3] = buf[3];
    return math::fp32::from_bits(std::bit_cast<uint32_t>(tempbuf));
};

#define DLC_GUARD(len, expect)\
if(len < expect) return Err(Error::DlcShorter);\
if constexpr(expect < 8) {if(len > expect) return Err(Error::DlcLonger);}\

struct [[nodiscard]] Frame1 final {
    using Error = ParseFrameError;
    static constexpr size_t DLC_LENGTH = 7;

    Position16        position16_code;
    Speed12           speed12_code;
    Torque12          torque12_code;
    Temperature8      temperature8_code;

    static constexpr Result<Frame1, Error>
    try_from_canframe(const hal::ClassicCanFrame& frame) noexcept {
        const auto len = frame.dlc().length();
        DLC_GUARD(len, DLC_LENGTH);

        const uint8_t* __restrict buf = frame.payload_bytes().data();

        Frame1 self;

        self.position16_code.bits = ({
            uint16_t bits = 0;
            bits |= (uint16_t(buf[1]) << 8);
            bits |= (uint16_t(buf[2]));
            bits;
        });

        self.speed12_code.bits = ({
            uint16_t bits = 0;
            bits |= (uint16_t(buf[3]) << 4);
            bits |= (uint16_t(buf[4] & 0xF0) >> 4);
            bits;
        });

        self.torque12_code.bits = ({
            uint16_t bits = 0;
            bits |= (uint16_t(buf[4] & 0x0F) << 8);
            bits |= (uint16_t(buf[5]));
            bits;
        });

        self.temperature8_code.bits = buf[6];
        return Ok(self);
    }
};


struct [[nodiscard]] Frame2 final {
    using Error = ParseFrameError;
    static constexpr size_t DLC_LENGTH = 8;

    math::fp32          angle_actual_float;
    uint16_t     current_actual_int;
    Temperature8 temperature8_code;

    static constexpr Result<Frame2, Error>
    try_from_canframe(const hal::ClassicCanFrame& frame) noexcept {
        const auto len = frame.dlc().length();
        DLC_GUARD(len, DLC_LENGTH);

        const uint8_t* __restrict buf = frame.payload_bytes().data();

        Frame2 self;

        self.angle_actual_float = bytes_to_f32_le(&buf[1]);

        self.current_actual_int = ({
            uint16_t bits = 0;
            bits |= (uint16_t(buf[5]) << 8);
            bits |= (uint16_t(buf[6]));
            bits;
        });

        self.temperature8_code.bits = buf[7];
        return Ok(self);
    }
};


struct [[nodiscard]] Frame3 final {
    using Error = ParseFrameError;
    static constexpr size_t DLC_LENGTH = 8;

    math::fp32          speed_actual_float;
    uint16_t     current_actual_int;
    Temperature8 temperature8_code;

    static constexpr Result<Frame3, Error>
    try_from_canframe(const hal::ClassicCanFrame& frame) noexcept {
        const auto len = frame.dlc().length();
        DLC_GUARD(len, DLC_LENGTH);

        const uint8_t* __restrict buf = frame.payload_bytes().data();

        Frame3 self;

        self.speed_actual_float = bytes_to_f32_le(&buf[1]);

        self.current_actual_int = ({
            uint16_t bits = 0;
            bits |= (uint16_t(buf[5]) << 8);
            bits |= (uint16_t(buf[6]));
            bits;
        });

        self.temperature8_code.bits = buf[7];
        return Ok(self);
    }
};

struct [[nodiscard]] Frame4 final {
    using Error = ParseFrameError;
    static constexpr size_t DLC_LENGTH = 3;

    uint8_t ins_code;
    uint8_t motor_fbd;

    static constexpr Result<Frame4, Error>
    try_from_canframe(const hal::ClassicCanFrame& frame) noexcept {
        const auto len = frame.dlc().length();
        DLC_GUARD(len, DLC_LENGTH);

        const uint8_t* __restrict buf = frame.payload_bytes().data();

        Frame4 self;
        self.ins_code  = buf[1];
        self.motor_fbd = buf[2];
        return Ok(self);
    }
};

struct [[nodiscard]] Frame5 final {
    using Error = ParseFrameError;
    // 长度不固定，按 INS_code 区分
    static constexpr size_t DLC_FLOAT = 6;
    static constexpr size_t DLC_U16   = 4;

    uint8_t ins_code;

    // 仅一个有效，按 ins_code 判定
    union {
        math::fp32      as_f32;   // GetPosition/GetSpeed/GetCurrent/GetPower
        uint16_t as_u16;   // GetAcceleration/GetLinkageKp/GetSpeedKi/GetFeedbackKp/GetFeedbackKd
    } payload;

    static constexpr Result<Frame5, Error>
    try_from_canframe(const hal::ClassicCanFrame& frame) noexcept {
        const auto len = frame.dlc().length();

        if (len < DLC_U16) return Err(Error::DlcShorter);

        const uint8_t* __restrict buf = frame.payload_bytes().data();

        Frame5 self;
        self.ins_code = buf[1];

        switch (static_cast<InsCode>(self.ins_code)) {
            case InsCode::GetPosition:
            case InsCode::GetSpeed:
            case InsCode::GetCurrent:
            case InsCode::GetPower: {
                if (len < DLC_FLOAT) return Err(Error::DlcShorter);
                if (len > DLC_FLOAT) return Err(Error::DlcLonger);
                self.payload.as_f32 = bytes_to_f32_le(&buf[2]);
                break;
            }
            case InsCode::GetAcceleration:
            case InsCode::GetLinkageKp:
            case InsCode::GetSpeedKi:
            case InsCode::GetFeedbackKp:
            case InsCode::GetFeedbackKd: {
                if (len > DLC_U16) return Err(Error::DlcLonger);
                self.payload.as_u16 = ({
                    uint16_t bits = 0;
                    bits |= (uint16_t(buf[2]) << 8);
                    bits |= (uint16_t(buf[3]));
                    bits;
                });
                break;
            }
            default:
                return Err(Error::BadInsCode);
        }

        return Ok(self);
    }
};

#if 0
struct [[nodiscard]] RvCanFrame final {
    using Error = ParseFrameError;

    uint8_t ack_status;
    uint8_t motor_index;

    // 按 ack_status 选择解析分支
    static constexpr Result<void, Error>
    dispatch(const hal::ClassicCanFrame& frame, uint8_t comm_mode) noexcept {
        // 0x7FF 特殊帧
        if (frame.std_id() == 0x7FF) {
            return handle_special_0x7ff(frame);
        }

        switch (comm_mode) {
            case 0x00: return handle_response_mode(frame);
            case 0x01: return handle_auto_feedback_mode(frame);
            default:   return Err(Error::Unhandled);
        }
    }

private:
    // 0x7FF 特殊帧
    static constexpr Result<void, Error>
    handle_special_0x7ff(const hal::ClassicCanFrame& frame) noexcept {
        const auto len = frame.dlc().length();
        if (len < 4) return Err(Error::DlcShorter);

        const uint8_t* __restrict buf = frame.payload_bytes().data();
        if (buf[2] != 0x01) return Err(Error::Unhandled);   // 非电机反馈

        switch (std::pair{buf[0], buf[1]}) {
            case std::pair{0xFF, 0xFF}:
                motor_comm_fbd.motor_id  = uint16_t(buf[3]) << 8 | buf[4];
                motor_comm_fbd.motor_fbd = 0x01;
                break;
            case std::pair{0x80, 0x80}:
                motor_comm_fbd.motor_id  = 0;
                motor_comm_fbd.motor_fbd = 0x80;
                break;
            case std::pair{0x7F, 0x7F}:
                motor_comm_fbd.motor_id  = 1;
                motor_comm_fbd.motor_fbd = 0x05;
                break;
            default:
                motor_comm_fbd.motor_id  = uint16_t(buf[0]) << 8 | buf[1];
                motor_comm_fbd.motor_fbd = buf[3];
                break;
        }
        return Ok();
    }

    #if 0
    // Response mode
    static constexpr Result<void, Error>
    handle_response_mode(const hal::ClassicCanFrame& frame) noexcept {
        const auto len = frame.dlc().length();
        if (len < 1) return Err(Error::DlcShorter);

        const uint8_t* __restrict buf = frame.payload_bytes().data();
        const uint8_t ack_status = buf[0] >> 5;
        const uint8_t motor_index = frame.std_id() - 1;

        motor_id_check = frame.std_id();
        rv_motor_msg[motor_index].motor_id = motor_index;
        rv_motor_msg[motor_index].error    = buf[0] & 0x1F;

        switch (ack_status) {
            case 1: {
                auto r = Frame1::try_from_canframe(frame);
                if (!r) return Err(r.error());
                apply_frame1(*r, motor_index);
                return Ok();
            }
            case 2: {
                auto r = Frame2::try_from_canframe(frame);
                if (!r) return Err(r.error());
                apply_frame2(*r, motor_index);
                return Ok();
            }
            case 3: {
                auto r = Frame3::try_from_canframe(frame);
                if (!r) return Err(r.error());
                apply_frame3(*r, motor_index);
                return Ok();
            }
            case 4: {
                auto r = Frame4::try_from_canframe(frame);
                if (!r) return Err(r.error());
                motor_comm_fbd.INS_code  = r->ins_code;
                motor_comm_fbd.motor_fbd = r->motor_fbd;
                return Ok();
            }
            case 5: {
                auto r = Frame5::try_from_canframe(frame);
                if (!r) return Err(r.error());
                apply_frame5(*r, motor_index);
                return Ok();
            }
            default:
                return Err(Error::BadAckStatus);
        }
    }
    #endif

    #if 0

    // Auto feedback mode
    static constexpr Result<void, Error>
    handle_auto_feedback_mode(const hal::ClassicCanFrame& frame) noexcept {
        const auto len = frame.dlc().length();
        DLC_GUARD(len, 8);

        const uint8_t* __restrict buf = frame.payload_bytes().data();
        const uint8_t motor_index = frame.std_id() - 0x205;

        rv_motor_msg[motor_index].angle_actual_int = ({
            uint16_t bits = 0;
            bits |= (uint16_t(buf[0]) << 8);
            bits |= (uint16_t(buf[1]));
            bits;
        });
        rv_motor_msg[motor_index].speed_actual_int = ({
            int16_t bits = 0;
            bits |= (int16_t(buf[2]) << 8);
            bits |= (int16_t(buf[3]));
            bits;
        });
        rv_motor_msg[motor_index].current_actual_int = ({
            uint16_t bits = 0;
            bits |= (uint16_t(buf[4]) << 8);
            bits |= (uint16_t(buf[5]));
            bits;
        });
        rv_motor_msg[motor_index].temperature = buf[6];
        rv_motor_msg[motor_index].error       = buf[7];

        return Ok();
    }
    #endif
};
#endif

#undef DLC_GUARD
}

}
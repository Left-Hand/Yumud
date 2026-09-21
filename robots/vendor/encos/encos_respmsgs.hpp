#include "encos_newtype.hpp"

namespace ymd::robots::encos{

namespace resp_msgs{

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
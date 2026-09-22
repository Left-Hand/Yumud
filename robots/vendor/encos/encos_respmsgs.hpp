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

    InsCode ins_code;
    uint8_t motor_fbd;

    static constexpr Result<Frame4, Error>
    try_from_canframe(const hal::ClassicCanFrame& frame) noexcept {
        const auto len = frame.dlc().length();
        DLC_GUARD(len, DLC_LENGTH);

        const uint8_t* __restrict buf = frame.payload_bytes().data();

        Frame4 self;
        self.ins_code = ({
            const auto b = buf[1];
            if(not canbe_inscode(b)) return Err(Error::BadInsCode);
            static_cast<InsCode>(b);
        });
        self.motor_fbd = buf[2];
        return Ok(self);
    }
};

struct [[nodiscard]] Frame5 final {
    using Error = ParseFrameError;
    // 长度不固定，按 INS_code 区分
    static constexpr size_t DLC_FLOAT = 6;
    static constexpr size_t DLC_U16   = 4;

    InsCode ins_code;

    // 仅一个有效，按 ins_code 判定
    union {
        math::fp32      f32_value;   // GetPosition/GetSpeed/GetCurrent/GetPower
        uint16_t u16_value;   // GetAcceleration/GetLinkageKp/GetSpeedKi/GetFeedbackKp/GetFeedbackKd
    } payload;

    static constexpr Result<Frame5, Error>
    try_from_canframe(const hal::ClassicCanFrame& frame) noexcept {
        const auto len = frame.dlc().length();

        if (len < DLC_U16) return Err(Error::DlcShorter);

        const uint8_t* __restrict buf = frame.payload_bytes().data();

        Frame5 self;
        const auto unsanitized_inscode = static_cast<InsCode>(buf[1]);
        switch (unsanitized_inscode) {
            case InsCode::GetPosition:
            case InsCode::GetSpeed:
            case InsCode::GetCurrent:
            case InsCode::GetPower: {
                if (len < DLC_FLOAT) return Err(Error::DlcShorter);
                if (len > DLC_FLOAT) return Err(Error::DlcLonger);
                self.payload.f32_value = bytes_to_f32_le(&buf[2]);
                break;
            }
            case InsCode::GetAcceleration:
            case InsCode::GetLinkageKp:
            case InsCode::GetSpeedKi:
            case InsCode::GetFeedbackKp:
            case InsCode::GetFeedbackKd: {
                if (len > DLC_U16) return Err(Error::DlcLonger);
                self.payload.u16_value = ({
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

        self.ins_code = unsanitized_inscode;
        return Ok(self);
    }
};

using MotorIndex = uint8_t;

struct [[nodiscard]] AutoFeedbackState final {
    using Error = ParseFrameError;

    uint16_t angle_actual_int;
    uint16_t speed_actual_int;
    uint16_t current_actual_int;
    uint16_t temperature;
    uint16_t error;


    // Auto feedback mode
    static constexpr Result<MotorIndex, Error>
    try_calc_motor_index(const hal::CanIdentifier id) noexcept {
        const auto stdid = id.id_u32();
        const int32_t unsanitized_motor_index = int32_t(stdid) - int32_t(0x205);
        if(unsanitized_motor_index < 0) return Err(Error::InvalidMotorIndex);
        if(unsanitized_motor_index >= int32_t(NUM_MAX_MOTORS)) return Err(Error::InvalidMotorIndex);
        return Ok(MotorIndex(unsanitized_motor_index));
    }

    // Auto feedback mode
    constexpr Result<void, Error>
    try_update(const std::array<uint8_t, 8> payload_context) noexcept {
        auto & self = *this;
        const uint8_t* __restrict buf = payload_context.data();

        self.angle_actual_int = ({
            uint16_t bits = 0;
            bits |= (uint16_t(buf[0]) << 8);
            bits |= (uint16_t(buf[1]));
            bits;
        });
        self.speed_actual_int = ({
            int16_t bits = 0;
            bits |= (int16_t(buf[2]) << 8);
            bits |= (int16_t(buf[3]));
            bits;
        });
        self.current_actual_int = ({
            uint16_t bits = 0;
            bits |= (uint16_t(buf[4]) << 8);
            bits |= (uint16_t(buf[5]));
            bits;
        });
        self.temperature = buf[6];
        self.error       = buf[7];

        return Ok();
    }
};

#if 1
struct [[nodiscard]] RxDispatcher final {
    using Error = ParseFrameError;

    uint8_t ack_status;

    // 按 ack_status 选择解析分支
    constexpr Result<void, Error>
    dispatch(this auto && self, const hal::ClassicCanFrame& frame, CommMode comm_mode) noexcept {
        if(not frame.is_standard()) return Err(Error::ExtendedFrame);
        const auto stdid = frame.id_u32();

        // 0x7FF 特殊帧
        if (stdid == 0x7FF) {
            return self.handle_special_0x7ff(frame);
        }

        switch (comm_mode) {
            case CommMode::Response : return self.handle_response_mode(frame);
            case CommMode::AutoFeedback : return self.handle_auto_feedback_mode(frame);
        }
        return Err(Error::Unhandled);
    }

private:
    static constexpr uint16_t combine_u16(const uint8_t b1, const uint8_t b2){
        uint16_t r = 0;
        r |= uint16_t(b1) << 8;
        r |= uint16_t(b2);
        return r;
    };


    // 0x7FF 特殊帧
    constexpr Result<void, Error>
    handle_special_0x7ff(this auto && self, const hal::ClassicCanFrame& frame) noexcept {
        const auto len = frame.dlc().length();
        if (len < 4) return Err(Error::DlcShorter);

        const uint8_t* __restrict buf = frame.payload_bytes().data();
        if (buf[2] != 0x01) return Err(Error::Unhandled);   // 非电机反馈

        auto matcher = [&](const uint8_t b1, const uint8_t b2) -> std::tuple<MotorId, uint8_t>{
            switch (combine_u16(b1, b2)) {
                case combine_u16(0xFF, 0xFF):{
                    const auto motor_id  = MotorId::from_u16(combine_u16(buf[3], buf[4]));
                    const uint8_t motor_fbd = 0x01;
                    return {motor_id, motor_fbd};
                }
                case combine_u16(0x80, 0x80):{
                    const auto motor_id  = MotorId::from_u16(0);
                    const uint8_t motor_fbd = 0x80;
                    return {motor_id, motor_fbd};
                }
                case combine_u16(0x7F, 0x7F):{
                    const auto motor_id  = MotorId::from_u16(1);
                    const uint8_t motor_fbd = 0x05;
                    return {motor_id, motor_fbd};
                }
            }
            const auto motor_id  = MotorId::from_u16(combine_u16(buf[0], buf[1]));
            const uint8_t motor_fbd = buf[3];
            return {motor_id, motor_fbd};
        };

        const auto [motor_id, motor_fbd] = matcher(buf[0], buf[1]);
        self.on_nmt(motor_id, motor_fbd);
        return Ok();
    }

    #if 1
    // Response mode
    constexpr Result<void, Error>
    handle_response_mode(this auto && self, const hal::ClassicCanFrame& frame) noexcept {
        const auto len = frame.dlc().length();
        if (len < 1) return Err(Error::DlcShorter);

        const uint8_t* __restrict buf = frame.payload_bytes().data();
        const uint8_t ack_status = buf[0] >> 5;
        const uint8_t errc = buf[0] & 0x1F;
        const int32_t motor_index = int32_t(frame.id_u32()) - 1;

        switch (ack_status) {
            case 1: {
                auto r = ({
                    const auto res = Frame1::try_from_canframe(frame);
                    if(res.is_err()) return Err(res.unwrap_err());
                    res.unwrap();
                });
                self.on_frame1(motor_index, r);
                return Ok();
            }
            case 2: {
                auto r = ({
                    const auto res = Frame2::try_from_canframe(frame);
                    if(res.is_err()) return Err(res.unwrap_err());
                    res.unwrap();
                });
                self.on_frame2(motor_index, r);
                return Ok();
            }
            case 3: {
                auto r = ({
                    const auto res = Frame3::try_from_canframe(frame);
                    if(res.is_err()) return Err(res.unwrap_err());
                    res.unwrap();
                });
                self.on_frame3(motor_index, r);
                return Ok();
            }
            case 4: {
                auto r = ({
                    const auto res = Frame4::try_from_canframe(frame);
                    if(res.is_err()) return Err(res.unwrap_err());
                    res.unwrap();
                });
                self.on_frame4(r);
                return Ok();
            }
            case 5: {
                auto r = ({
                    const auto res = Frame5::try_from_canframe(frame);
                    if(res.is_err()) return Err(res.unwrap_err());
                    res.unwrap();
                });
                self.on_frame5(motor_index, r);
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
        const auto stdid = frame.id_u32();
        const uint8_t* __restrict buf = frame.payload_bytes().data();
        const uint8_t motor_index = stdid - 0x205;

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
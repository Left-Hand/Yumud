#include "encos_newtype.hpp"


namespace ymd::robots::encos{

namespace req_msgs{

struct [[nodiscard]] SendCommand final{
    static constexpr auto CAN_ID = CANID_7FF;

    Command command;

    constexpr hal::CanClassicFrame to_canframe(const MotorId motor_id) const noexcept {
        std::array<uint8_t, 4> payload_bytes = {
            motor_id.high8(),
            motor_id.low8(),
            0x00,
            uint8_t(command)
        };

        return hal::CanClassicFrame::from_parts(
            CAN_ID, hal::CanClassicPayload::from_bytes(payload_bytes)
        );
    }
};

struct [[nodiscard]] ResetId final{
    static constexpr auto CAN_ID = CANID_7FF;

    constexpr hal::CanClassicFrame to_canframe() const noexcept {
        std::array<uint8_t, 6> payload_bytes{
            0x7F,
            0x7F,
            0x00,
            0x05,
            0x7F,
            0x7F,
        };
        return hal::CanClassicFrame::from_parts(
            CAN_ID, hal::CanClassicPayload::from_bytes(payload_bytes)
        );
    }
};



struct [[nodiscard]] ReplaceId final{
    static constexpr auto CAN_ID = CANID_7FF;
    const MotorId desired_motor_id;

    constexpr hal::CanClassicFrame to_canframe(const MotorId motor_id) const noexcept {
        std::array<uint8_t, 6> payload_bytes = {
            motor_id.high8(),
            motor_id.low8(),
            0x00,
            0x04,
            desired_motor_id.high8(),
            desired_motor_id.low8(),
        };

        return hal::CanClassicFrame::from_parts(
            CAN_ID, hal::CanClassicPayload::from_bytes(payload_bytes)
        );
    }
};


// motor_id:1~0x7FE
// pos:float
// spd:0~18000
// cur:0~3000
// ack_status:0~3
struct [[nodiscard]] SetPosition final{
    math::fp32 speed;
    CurrentCode current_code;
    AckStatus ack_status;

    constexpr hal::CanClassicFrame to_canframe(const MotorId motor_id) const noexcept {

        const auto fp32_leu8x4 = std::bit_cast<std::array<uint8_t, 4>>(speed);
        std::array<uint8_t, 8> payload_bytes;

        payload_bytes[0]=0x40|uint8_t(ack_status);
        payload_bytes[1] = fp32_leu8x4[3];
        payload_bytes[2] = fp32_leu8x4[2];
        payload_bytes[3] = fp32_leu8x4[1];
        payload_bytes[4] = fp32_leu8x4[0];
        payload_bytes[5] = current_code.bits >>8;
        payload_bytes[6] = current_code.bits &0xff;
        
        return hal::CanClassicFrame::from_parts(
            motor_id.bitcast_to_canid(), hal::CanClassicPayload::from_bytes(payload_bytes)
        );
    }
};

// motor_id:1~0x7F
// spd:-18000~18000
// cur:0~3000
// ack_status:0~3
struct [[nodiscard]] SetSpeed final{
    math::fp32 position;
    SpeedCode speed_code;
    CurrentCode current_code;
    AckStatus ack_status;

    constexpr hal::CanClassicFrame to_canframe(const MotorId motor_id) const noexcept {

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
        
        return hal::CanClassicFrame::from_parts(
            motor_id.bitcast_to_canid(), hal::CanClassicPayload::from_bytes(payload_bytes)
        );
    }
};

// This function use in ask communication mode.
// motor_id:1~0x7FE
// cur:-3000~3000
struct [[nodiscard]] SetCurrentTorque final{
    CurrentCode current_code;
    CtrlStatus ctrl_status;
    AckStatus ack_status;

    constexpr hal::CanClassicFrame to_canframe(const MotorId motor_id) const noexcept {

        std::array<uint8_t, 3> payload_bytes;

        payload_bytes[0] = 0x60|uint8_t(ctrl_status)<<2|uint8_t(ack_status);
        payload_bytes[1] = current_code.bits>>8;
        payload_bytes[2] = current_code.bits&0xff;
        
        return hal::CanClassicFrame::from_parts(
            motor_id.bitcast_to_canid(), hal::CanClassicPayload::from_bytes(payload_bytes)
        );
    }
};

// This function use in ask communication mode.
// motor_id:1~0x7FE
// acc:0~2000
struct [[nodiscard]] SetAcceleration final{
    AccelerationCode acceleration_code;
    AckStatus ack_status;


    constexpr hal::CanClassicFrame to_canframe(const MotorId motor_id) const noexcept {

        std::array<uint8_t, 4> payload_bytes;

        payload_bytes[0]=0xC0|uint8_t(ack_status);
        payload_bytes[1]=0x01;
        payload_bytes[2]=acceleration_code.bits >>8;
        payload_bytes[3]=acceleration_code.bits &0xff;

        
        return hal::CanClassicFrame::from_parts(
            motor_id.bitcast_to_canid(), hal::CanClassicPayload::from_bytes(payload_bytes)
        );
    }
};

// This function use in ask communication mode.
// motor_id:1~0x7FE
// linkage:0~10000
// speed_ki:0~10000
struct [[nodiscard]] SetLinkageKi final{
    LinkageCode linkage_code;
    uint16_t speed_ki;
    AckStatus ack_status;


    constexpr hal::CanClassicFrame to_canframe(const MotorId motor_id) const noexcept {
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
        
        return hal::CanClassicFrame::from_parts(
            motor_id.bitcast_to_canid(), hal::CanClassicPayload::from_bytes(payload_bytes)
        );
    }
};

// This function use in ask communication mode.
// motor_id:1~0x7FE
// fdbKP:0~10000
// fbdKD:0~10000
// ack_status:0/1
struct [[nodiscard]] SetFeedbackKpKd final{
    uint16_t ki;
    uint16_t kd;
    AckStatus ack_status;


    constexpr hal::CanClassicFrame to_canframe(const MotorId motor_id) const noexcept {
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
        
        return hal::CanClassicFrame::from_parts(
            motor_id.bitcast_to_canid(), hal::CanClassicPayload::from_bytes(payload_bytes)
        );
    }
};


struct [[nodiscard]] GetParameter final{
    InsCode ins_code;

    constexpr hal::CanClassicFrame to_canframe(const MotorId motor_id) const noexcept {

        std::array<uint8_t, 2> payload_bytes;
        payload_bytes[0]=0xe0;
        payload_bytes[1]=uint8_t(ins_code);
        
        return hal::CanClassicFrame::from_parts(
            motor_id.bitcast_to_canid(), hal::CanClassicPayload::from_bytes(payload_bytes)
        );
    }
};

static constexpr hal::CanClassicFrame get_comm_mode(const MotorId motor_id){
    return SendCommand{Command::GetCommunicationMode}.to_canframe(motor_id);
}

static constexpr hal::CanClassicFrame get_motor_id(){
    constexpr auto UNKNOWN_MOTOR_ID = MotorId{0xffff};
    return SendCommand{Command::GetCommunicationMode}.to_canframe(UNKNOWN_MOTOR_ID);
}


static constexpr hal::CanClassicFrame _set_quad_current(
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

    return hal::CanClassicFrame::from_parts(
        can_id, hal::CanClassicPayload::from_bytes(std::span<const uint8_t>(payload_bytes.data(), len * 2))
    );
}

static constexpr hal::CanClassicFrame set_low_quad_current(
    std::span<const CurrentCode> code_list
){
    return _set_quad_current(hal::CanStdId::from_u11(0x1ff), code_list);
}

static constexpr hal::CanClassicFrame set_high_quad_current(
    std::span<const CurrentCode> code_list
){
    return _set_quad_current(hal::CanStdId::from_u11(0x1ff), code_list);
}

static constexpr hal::CanStdId motor_id_to_mit_canid(const MotorId motor_id){
    //两者等值
    return motor_id.bitcast_to_canid();
}


}



}
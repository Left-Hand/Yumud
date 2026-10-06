#pragma once

#include "m1502e_msgs.hpp"
namespace ymd::robots::bmkj::m1502e{

template<typename T>
static constexpr hal::CanClassicFrame serialize_msg(const T & msg){
    std::array<uint8_t, 8> buf;
    msg.fill_bytes(buf);
    return hal::CanClassicFrame::from_parts(
        hal::CanStdId::from_u11(T::NUM_CANID),
        hal::CanClassicPayload::from_u8x8(buf)
    );
}

struct [[nodiscard]] FrameFactory final{
public:
    constexpr hal::CanClassicFrame set_low_quad_motor_setpoint(
        const req_msgs::SetLowQuadMotorSetpoint & msg
    ) const noexcept {
        return serialize_msg(msg);
    }

    constexpr hal::CanClassicFrame set_loop_mode(const req_msgs::SetLoopMode & msg) const noexcept {
        return serialize_msg(msg);
    }

    constexpr hal::CanClassicFrame set_feedback_strategy(
        const req_msgs::SetFeedbackStrategy & msg
    ) const noexcept {
        return serialize_msg(msg);
    }

    constexpr hal::CanClassicFrame set_motor_id(const req_msgs::SetMotorId & msg) const noexcept {
        return serialize_msg(msg);
    }

    constexpr hal::CanClassicFrame query_items(const req_msgs::QueryItems & msg) const noexcept {
        return serialize_msg(msg);
    }

    constexpr hal::CanClassicFrame query_firmware_version(const req_msgs::QueryFirmwareVersion & msg) const noexcept {
        return serialize_msg(msg);
    }
private:
    template<typename T>
    constexpr hal::CanClassicFrame serialize(const T & msg) const noexcept {
        return serialize_msg(msg);
    }
};
}
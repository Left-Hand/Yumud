#pragma once

#include "lkmotor_msgs.hpp"


namespace ymd::robots::lkmotor{



struct [[nodiscard]] FrameFactoryState final{
    using Self = FrameFactoryState;
    using State = Self;

    NodeId motor_id;

    constexpr hal::CanClassicFrame make_can_frame(std::array<uint8_t, 8> && u8x8) const {
        return hal::CanClassicFrame::from_parts(
            motor_id.to_canid(),
            hal::CanClassicPayload::from_u8x8(u8x8)
        );
    }

    static constexpr hal::CanClassicFrame  convert(const State & state, std::array<uint8_t, 8> && u8x8){
        return state.make_can_frame(std::move(u8x8));
    }
};

}
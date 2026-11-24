#pragma once

#include "lkmotor_msgs.hpp"


namespace ymd::robots::lkmotor{

template<typename Backend>
struct [[nodiscard]] ApiFacade final{
    using State = Backend::State;

    State state;

    // 电机状态控制命令
    constexpr auto get_status1_and_errors(this auto && self) const {
        auto && buf = make_head_and_0x00(static_cast<uint8_t>(Command::GetStatus1AndErrors));
        return Backend::convert(self.state, std::move(buf));
    }

    constexpr auto clear_errors(this auto && self) const {
        auto && buf = make_head_and_0x00(static_cast<uint8_t>(Command::ClearErrors));
        return Backend::convert(self.state, std::move(buf));
    }

    constexpr auto get_status2(this auto && self) const {
        auto && buf = make_head_and_0x00(static_cast<uint8_t>(Command::GetStatus2));
        return Backend::convert(self.state, std::move(buf));
    }

    constexpr auto get_status3(this auto && self) const {
        auto && buf = make_head_and_0x00(static_cast<uint8_t>(Command::GetStatus3));
        return Backend::convert(self.state, std::move(buf));
    }

    constexpr auto motor_off(this auto && self) const {
        auto && buf = make_head_and_0x00(static_cast<uint8_t>(Command::MotorOff));
        return Backend::convert(self.state, std::move(buf));
    }

    constexpr auto motor_on(this auto && self) const {
        auto && buf = make_head_and_0x00(static_cast<uint8_t>(Command::MotorOn));
        return Backend::convert(self.state, std::move(buf));
    }

    constexpr auto motor_stop(this auto && self) const {
        auto && buf = make_head_and_0x00(static_cast<uint8_t>(Command::MotorStop));
        return Backend::convert(self.state, std::move(buf));
    }

    constexpr auto manipulate_braker(this auto && self,
        const req_msgs::ManipulateBraker & msg) const {
        return Backend::convert(self.state, msg.to_u8x8());
    }

    constexpr auto openloop_control(this auto && self,
        const req_msgs::OpenloopControl & msg) const {
        return Backend::convert(self.state, msg.to_u8x8());
    }

    constexpr auto torque_closed_loop_control(this auto && self,
        const req_msgs::TorqueClosedLoopControl & msg) const {
        return Backend::convert(self.state, msg.to_u8x8());
    }

    constexpr auto speed_closed_loop_control(this auto && self,
        const req_msgs::SpeedClosedLoopControl & msg) const {
        return Backend::convert(self.state, msg.to_u8x8());
    }

    constexpr auto multi_turn_pos_closed_loop_control1(this auto && self,
        const req_msgs::MultiTurnPosClosedLoopControl1 & msg) const {
        return Backend::convert(self.state, msg.to_u8x8());
    }

    constexpr auto multi_turn_pos_closed_loop_control2(this auto && self,
        const req_msgs::MultiTurnPosClosedLoopControl2 & msg) const {
        return Backend::convert(self.state, msg.to_u8x8());
    }

    constexpr auto solo_turn_pos_closed_loop_control1(this auto && self,
        const req_msgs::SoloTurnPosClosedLoopControl1 & msg) const {
        return Backend::convert(self.state, msg.to_u8x8());
    }

    constexpr auto solo_lap_position_control2(this auto && self,
        const req_msgs::SoloLapPositionControl2 & msg) const {
        return Backend::convert(self.state, msg.to_u8x8());
    }

    constexpr auto incremental_pos_closed_loop_control1(this auto && self,
        const req_msgs::IncrementalPosClosedLoopControl1 & msg) const {
        return Backend::convert(self.state, msg.to_u8x8());
    }

    constexpr auto incremental_pos_closed_loop_control2(this auto && self,
        const req_msgs::IncrementalPosClosedLoopControl2 & msg) const {
        return Backend::convert(self.state, msg.to_u8x8());
    }

    constexpr auto read_param(this auto && self, const req_msgs::ReadParam & msg) const {
        return Backend::convert(self.state, msg.to_u8x8());
    }

    template<typename ParamMsg>
    constexpr auto write_param(this auto && self, const ParamMsg & msg) const {
        alignas(4) std::array<uint8_t, 8> buf;
        buf[0] = static_cast<uint8_t>(Command::WriteParam);
        buf[1] = static_cast<uint8_t>(ParamMsg::PARAM_ID);
        msg.fill_bytes(std::span<uint8_t, 6>(buf.data() + 2, 6));
        return Backend::convert(self.state, std::move(buf));
    }

    constexpr auto read_encoder_data(this auto && self) const {
        auto && buf = make_head_and_0x00(static_cast<uint8_t>(Command::ReadEncoderData));
        return Backend::convert(self.state, std::move(buf));
    }

    constexpr auto calibrate_encoder(this auto && self) const {
        auto && buf = make_head_and_0x00(static_cast<uint8_t>(Command::CalibrateEncoder));
        return Backend::convert(self.state, std::move(buf));
    }

    constexpr auto set_current_as_zero_point_rom(this auto && self) const {
        auto && buf = make_head_and_0x00(static_cast<uint8_t>(Command::SetCurrentAsZeroPointRom));
        return Backend::convert(self.state, std::move(buf));
    }

    constexpr auto read_multi_turn_angle(this auto && self) const {
        auto && buf = make_head_and_0x00(static_cast<uint8_t>(Command::ReadMultiTurnAngle));
        return Backend::convert(self.state, std::move(buf));
    }

    constexpr auto read_single_turn_angle(this auto && self) const {
        auto && buf = make_head_and_0x00(static_cast<uint8_t>(Command::ReadSingleTurnAngle));
        return Backend::convert(self.state, std::move(buf));
    }

    constexpr auto set_current_as_zero_point_ram(this auto && self) const {
        auto && buf = make_head_and_0x00(static_cast<uint8_t>(Command::SetCurrentAsZeroPointRam));
        return Backend::convert(self.state, std::move(buf));
    }

    constexpr auto read_setting_param(this auto && self, const req_msgs::ReadSettingParam & msg) const {
        return Backend::convert(self.state, msg.to_u8x8());
    }

    constexpr auto write_setting_param(this auto && self, const req_msgs::WriteSettingParam & msg) const {
        return Backend::convert(self.state, msg.to_u8x8());
    }

    constexpr auto save_setting_param(this auto && self) const {
        auto && buf = make_head_and_0x00(static_cast<uint8_t>(Command::SaveSettingParam));
        return Backend::convert(self.state, std::move(buf));
    }

    constexpr auto reboot(this auto && self) const {
        auto && buf = make_head_and_0x00(static_cast<uint8_t>(Command::Reboot));
        return Backend::convert(self.state, std::move(buf));
    }

};

}
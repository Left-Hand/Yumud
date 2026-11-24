#pragma once

#include "jvci_primitive.hpp"
#include "jvci_serialize.hpp"


namespace ymd::robots::jvci{




struct [[nodiscard]] FrameFactoryBackend final{
    struct State{
        NodeId node_id;
    };


    static constexpr hal::CanClassicFrame read_with_addr(const State & state, const Command cmd, const RegAddr reg_addr){
        auto frame = make_can_frame_with_nodeid(state.node_id, utils::make_read_u8x8(cmd, reg_addr));
        return frame;
    }

    static constexpr hal::CanClassicFrame read16(const State & state, const RegAddr reg_addr){
        return read_with_addr(state, Command::ReadReg16, reg_addr);
    }

    static constexpr hal::CanClassicFrame read32(const State & state, const RegAddr reg_addr){
        return read_with_addr(state, Command::ReadReg32, reg_addr);
    }

    template<typename T>
    static constexpr hal::CanClassicFrame write16(const State & state, const RegAddr reg_addr, T code){
        auto frame = make_can_frame_with_nodeid(state.node_id, utils::make_write_16_context(reg_addr, code));
        return frame;
    }

    template<typename T>
    static constexpr hal::CanClassicFrame write32(const State & state, const RegAddr reg_addr, T code){
        auto frame = make_can_frame_with_nodeid(state.node_id, utils::make_write_32_context(reg_addr, code));
        return frame;
    }

    /// ========== 特殊指令 ==========

    /// PV指令（位置-速度）：以指定速度转到目标位置
    /// @param p 目标位置
    /// @param s PV指令专用速度码
    static constexpr hal::CanClassicFrame pv_command(
        const PositionCode p, 
        const PvSpeedCode s,
        const NodeId node_id
    ) noexcept {
        return make_can_frame_with_nodeid(node_id, utils::make_triple_context(
            Command::CmdPV,
            std::bit_cast<uint32_t>(p.bits),
            std::bit_cast<uint16_t>(s.bits),
            static_cast<uint8_t>(0)
        ));
    }

    /// PVT指令（位置-速度-力矩）：位置梯形轨迹模式下执行
    /// @param p 目标位置
    /// @param s PVT指令专用速度码
    /// @param t 力矩百分比码（0-100%）
    static constexpr hal::CanClassicFrame pvt_command(
        const PositionCode p, 
        const PvSpeedCode s, 
        const PvTorqueCode t,
        const NodeId node_id
    ) noexcept {
        return make_can_frame_with_nodeid(node_id, utils::make_triple_context(
            Command::CmdPVT,
            std::bit_cast<uint32_t>(p.bits),
            std::bit_cast<uint16_t>(s.bits),
            std::bit_cast<uint8_t>(t.bits)
        ));
    }
private:
    /// 将缓冲区打包为 CAN 标准帧 直接传值
    static constexpr hal::CanClassicFrame make_can_frame_with_nodeid(const NodeId node_id, const U8X8 buf) noexcept {
        return hal::CanClassicFrame::from_parts(
            make_request_canid(node_id),
            hal::CanClassicPayload::from_u8x8(buf)
        );
    }
};

template<typename Backend>
struct [[nodiscard]] CanApiFacade final{
public:


    using State = typename Backend::State;

    State state;

/// ========== 读取方法 ==========

    /// 读取电源电压（寄存器0x0004，倍数×10，范围0-100V）
    constexpr auto read_power_voltage(this auto && self) noexcept {
        return Backend::read16(self.state, RegAddr::PowerVoltage);
    }

    /// 读取母线电流（寄存器0x0005，倍数×100，范围±20A）
    constexpr auto read_bus_current(this auto && self) noexcept {
        return Backend::read16(self.state, RegAddr::BusCurrent);
    }

    /// 读取实时速度（寄存器0x0006，倍数×100，范围±10000rpm）
    constexpr auto read_real_speed(this auto && self) noexcept {
        return Backend::read32(self.state, RegAddr::RealSpeedH);
    }

    /// 读取实时位置（寄存器0x0008，倍数×100，范围-11796120°~11796480°）
    constexpr auto read_real_position(this auto && self) noexcept {
        return Backend::read32(self.state, RegAddr::RealPositionL);
    }

    /// 读取驱动器温度（寄存器0x000A，倍数×10，范围0-150°C）
    constexpr auto read_driver_temperature(this auto && self) noexcept {
        return Backend::read16(self.state, RegAddr::DriverTemperature);
    }

    /// 读取电机温度（寄存器0x000B，倍数×10，范围0-150°C）
    constexpr auto read_motor_temperature(this auto && self) noexcept {
        return Backend::read16(self.state, RegAddr::MotorTemperature);
    }

    /// 读取错误信息（寄存器0x000C，32bit）
    constexpr auto read_error_info(this auto && self) noexcept {
        return Backend::read32(self.state, RegAddr::ErrorInfoH);
    }

    /// ========== 写入方法 ==========

    /// 设置力矩（寄存器0x0020，倍数×100，范围±100Nm）
    constexpr auto set_torque(this auto && self, 
        const TorqueCode code
    ) noexcept {
        return Backend::write16(self.state, RegAddr::SetTorque, code);
    }

    /// 设置速度（寄存器0x0022，倍数×100，范围±10000rpm）
    constexpr auto set_speed(this auto && self, 
        const SpeedCode code
    ) noexcept {
        return Backend::write32(self.state, RegAddr::SetSpeedH, code);
    }

    /// 设置绝对位置（寄存器0x0023，倍数×100，范围-11796120°~11796480°）
    constexpr auto set_absolute_position(this auto && self, 
        const PositionCode code
    ) noexcept {
        return Backend::write32(self.state, RegAddr::SetAbsPositionH, code);
    }

    /// 设置相对位置（寄存器0x0025，倍数×100，范围-11796120°~11796480°）
    constexpr auto set_relative_position(this auto && self, 
        const PositionCode code
    ) noexcept {
        return Backend::write32(self.state, RegAddr::SetRelPositionH, code);
    }

    /// 设置低速（寄存器0x0027，倍数×100，范围±300rpm）
    constexpr auto set_low_speed(this auto && self, 
        const LowSpeedCode code
    ) noexcept {
        return Backend::write16(self.state, RegAddr::SetLowSpeed, code);
    }

    /// ========== 控制模式与状态 ==========

    /// 切换控制模式（寄存器0x0060，范围0-5）
    constexpr auto set_control_mode(this auto && self, 
        const ControlMode mode
    ) noexcept {
        return Backend::write16(self.state, RegAddr::ControlMode, mode);
    }

    static constexpr uint16_t ONE_U16 = uint16_t(1);

    /// 进入空闲状态（寄存器0x00A0，写入1执行）
    constexpr auto idle_state(this auto && self) noexcept {
        return Backend::write16(self.state, RegAddr::IdleState, ONE_U16);
    }

    /// ========== 校准与初始化 ==========

    /// 校准电机（寄存器0x00A1，写入1执行）
    constexpr auto calibrate_motor(this auto && self) noexcept {
        return Backend::write16(self.state, RegAddr::CalibrateMotor, ONE_U16);
    }

    /// 进入闭环（寄存器0x00A2，写入1执行）
    constexpr auto enter_close_loop(this auto && self) noexcept {
        return Backend::write16(self.state, RegAddr::EnterCloseLoop, ONE_U16);
    }

    /// ========== 参数管理 ==========

    /// 擦除参数（寄存器0x00A3，写入1执行）
    constexpr auto erase_param(this auto && self) noexcept {
        return Backend::write16(self.state, RegAddr::EraseParam, ONE_U16);
    }

    /// 保存参数（寄存器0x00A4，写入1执行）
    constexpr auto save_param(this auto && self) noexcept {
        return Backend::write16(self.state, RegAddr::SaveParam, ONE_U16);
    }

    /// 重启驱动器（寄存器0x00A5，写入1执行，重启约1.5秒）
    constexpr auto restart_driver(this auto && self) noexcept {
        return Backend::write16(self.state, RegAddr::RestartDriver, ONE_U16);
    }

    /// ========== 原点设置 ==========

    /// 设置原点（寄存器0x00A6，写入1执行，保存偏置角并重启）
    constexpr auto set_home(this auto && self) noexcept {
        return Backend::write16(self.state, RegAddr::SetOrigin, ONE_U16);
    }

    /// 设置临时原点（寄存器0x00A7，写入1执行，立即执行不保存）
    constexpr auto set_temp_home(this auto && self) noexcept {
        return Backend::write16(self.state, RegAddr::SetTempOrigin, ONE_U16);
    }

    /// ========== 特殊指令 ==========

    /// PV指令（位置-速度）：以指定速度转到目标位置
    /// @param p 目标位置
    /// @param s PV指令专用速度码
    constexpr hal::CanClassicFrame pv_command(
        this auto && self,
        const PositionCode p, 
        const PvSpeedCode s
    ){
        return FrameFactoryBackend::pv_command(p, s, self.state.node_id);
    }

    /// PVT指令（位置-速度-力矩）：位置梯形轨迹模式下执行
    /// @param p 目标位置
    /// @param s PVT指令专用速度码
    /// @param t 力矩百分比码（0-100%）
    constexpr hal::CanClassicFrame pvt_command(
        this auto && self,
        const PositionCode p, 
        const PvSpeedCode s, 
        const PvTorqueCode t
    ) noexcept {
        return FrameFactoryBackend::pvt_command(p, s, t, self.state.node_id);
    }
};


using CanRequestFrameFactory = CanApiFacade<FrameFactoryBackend>;
}
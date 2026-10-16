#pragma once

#include "im6014_utils.hpp"
#include "im6014_scale.hpp"
#include "im6014_crc.hpp"
#include "core/utils/bytes/buffer_cursor.hpp"

namespace ymd::robots::unitree::im6014{


// from official document
#if 0
uint8_t head[2]; // 数据包头 0xFE 0xEE 参与 CRC
uint8_t id : 4; // 电机 ID 0~14 15 表示向所有电机广播数据(此时无返回)
uint8_t status : 3; // 工作模式 0.停机 1.FOC 2~7.保留
uint8_t timeout : 1; // 超时保护 0.关闭 1.开启（开启后超过 1s 未接到指令进入工作模式0）
uint8_t res; // 保留
int16_t tor_des; // 转子前馈扭矩 -32768~32767 系数_Tor 表示：1Nm
int16_t spd_des; // 转子目标速度 -32768~32767 系数_Spd 表示：1rad/s
int32_t pos_des; // 转子目标位置 -2147483648~2147483647 系 数 _Pos 表 示 ：1rad
int16_t k_pos; // 转子位置刚度 0~32767(-32768~-1 保留) 系 数 _Kp 表 示 ：1Nm/rad
int16_t k_spd; // 转子速度刚度 0~32767(-32768~-1 保留) 系数_Kd 表示：1Nm/(rad/s)
uint32_t CRC32; // CRC32-MPEG2 注意包含数据包头
#endif



#if 0
uint8_t head[2]; // 数据包头 0xFC 0xEE 不参与 CRC
uint8_t id : 4; // 电机 ID 0~14 15 保留
uint8_t status : 3; // 工作模式 0.停机（上电默认值） 1.FOC 2~7.保留
uint8_t timeout : 1; // 超时保护 0.没有超时 1.触发超时保护(需要控制位发 0 清除)
int8_t temp1; // 驱动温度 -100~127(-128~-101 保留) 1 表示 1℃
uint8_t temp2; // 绕组温度 0~255 1 表示 1℃
uint8_t vol; // 电机端电压 0~255 2 表示 1V
int16_t torque; // 当前转子扭矩 -32768~32767 系数_Tor 表示：1Nm
int16_t speed; // 当前转子速度 -32768~32767 系数_Spd 表示：1rad/s
int32_t pos; // 当前转子位置 -2147483648~2147483647 系数_Pos 表示：1rad
uint32_t MError; // MError 错误: 0.正常 按位表示，详见表 1，错误触发后 status=0(停机)
uint16_t RES1: 13; // 保留
uint16_t MWarning: 3; // MWarning 警告: 0.正常 按位表示，详见表 2
uint16_t RES2; // 保留
uint32_t CRC32; // CRC32-MPEG2 注意不包含数据包头
#endif

enum class [[nodiscard]] CmdPacketBuildStep:uint8_t{
    Header,
    Identifier,
    Torque,
    Speed,
    Position,
    Kp,
    Kd,
    Crc
};

template<CmdPacketBuildStep Step>
struct [[nodiscard]] CmdPacketBuilder final {
    uint8_t * ptr;

    constexpr CmdPacketBuilder<CmdPacketBuildStep::Identifier>
    push_header() && requires(Step == CmdPacketBuildStep::Header) {
        ptr = u8ptr_push_u16le(ptr, 0xfeee);
        return {ptr};
    }

    constexpr CmdPacketBuilder<CmdPacketBuildStep::Torque>
    push_identifier(const Identifier identifier) && requires(Step == CmdPacketBuildStep::Identifier) {
        uint16_t bits = 0;
        bits |= (std::bit_cast<uint8_t>(identifier) << 0);
        bits |= (0x00 << 8); // reserved byte
        ptr = u8ptr_push_u16le(ptr, bits);
        return {ptr};
    }

    constexpr CmdPacketBuilder<CmdPacketBuildStep::Speed>
    push_tau_code(const TorqueCode code) && requires(Step == CmdPacketBuildStep::Torque) {
        ptr = u8ptr_push_u16le(ptr, code.bits);
        return {ptr};
    }

    constexpr CmdPacketBuilder<CmdPacketBuildStep::Position>
    push_x2_code(const X2Code code) && requires(Step == CmdPacketBuildStep::Speed) {
        ptr = u8ptr_push_u16le(ptr, code.bits);
        return {ptr};
    }

    constexpr CmdPacketBuilder<CmdPacketBuildStep::Kp>
    push_x1_code(const X1Code code) && requires(Step == CmdPacketBuildStep::Position) {
        ptr = u8ptr_push_u32le(ptr, static_cast<uint32_t>(code.bits));
        return {ptr};
    }

    constexpr CmdPacketBuilder<CmdPacketBuildStep::Kd>
    push_kp_code(const KpCode code) && requires(Step == CmdPacketBuildStep::Kp) {
        ptr = u8ptr_push_u16le(ptr, code.bits);
        return {ptr};
    }

    constexpr CmdPacketBuilder<CmdPacketBuildStep::Crc>
    push_kd_code(const KdCode code) && requires(Step == CmdPacketBuildStep::Kd) {
        ptr = u8ptr_push_u16le(ptr, code.bits);
        return {ptr};
    }

    constexpr void finalize() && requires(Step == CmdPacketBuildStep::Crc) {
        auto crc_builder = crc::Crc32Builder::from_default()
            .push_bytes(std::span(ptr - 16, 16));

        const uint32_t crc32 = crc_builder.finalize();
        ptr = u8ptr_push_u32le(ptr, crc32);
    }
};


enum class RecvPacketBuildStep {
    Header,     // 包头 0xFC 0xEE
    Identifier,         // id:4 + status:3 + timeout:1
    Temp1,      // 驱动温度
    Temp2,      // 绕组温度
    Vol,        // 电机端电压
    Torque,     // 当前转子扭矩
    Speed,      // 当前转子速度
    Position,   // 当前转子位置
    MError,     // 错误位
    MWarning,   // RES1:13 + MWarning:3
    Res2,       // 保留
    Crc,        // CRC32-MPEG2（不含包头）
};

template<RecvPacketBuildStep Step>
struct [[nodiscard]] RecvPacketBuilder final {
    uint8_t * ptr;


    constexpr RecvPacketBuilder<RecvPacketBuildStep::Identifier>
    push_header() && requires(Step == RecvPacketBuildStep::Header) {
        ptr = u8ptr_push_u8(ptr, 0xFC);
        ptr = u8ptr_push_u8(ptr, 0xEE);
        return {ptr};
    }

    constexpr RecvPacketBuilder<RecvPacketBuildStep::Torque>
    push_identifier(const Identifier identifier) && requires(Step == RecvPacketBuildStep::Identifier) {
        uint8_t bits = 0;
        bits |= (std::bit_cast<uint8_t>(identifier) << 0);
        ptr = u8ptr_push_u8(ptr, bits);
        return {ptr};
    }

    constexpr RecvPacketBuilder<RecvPacketBuildStep::Temp2>
    push_temp1(const int8_t temp1) && requires(Step == RecvPacketBuildStep::Temp1) {
        ptr = u8ptr_push_u8(ptr, static_cast<uint8_t>(temp1));
        return {ptr};
    }

    constexpr RecvPacketBuilder<RecvPacketBuildStep::Vol>
    push_temp2(const uint8_t temp2) && requires(Step == RecvPacketBuildStep::Temp2) {
        ptr = u8ptr_push_u8(ptr, temp2);
        return {ptr};
    }

    constexpr RecvPacketBuilder<RecvPacketBuildStep::Torque>
    push_vol(const uint8_t vol) && requires(Step == RecvPacketBuildStep::Vol) {
        ptr = u8ptr_push_u8(ptr, vol);
        return {ptr};
    }

    constexpr RecvPacketBuilder<RecvPacketBuildStep::Speed>
    push_torque(const int16_t torque) && requires(Step == RecvPacketBuildStep::Torque) {
        ptr = u8ptr_push_u16le(ptr, static_cast<uint16_t>(torque));
        return {ptr};
    }

    constexpr RecvPacketBuilder<RecvPacketBuildStep::Position>
    push_speed(const int16_t speed) && requires(Step == RecvPacketBuildStep::Speed) {
        ptr = u8ptr_push_u16le(ptr, static_cast<uint16_t>(speed));
        return {ptr};
    }

    constexpr RecvPacketBuilder<RecvPacketBuildStep::MError>
    push_pos(const int32_t pos) && requires(Step == RecvPacketBuildStep::Position) {
        ptr = u8ptr_push_u32le(ptr, static_cast<uint32_t>(pos));
        return {ptr};
    }

    constexpr RecvPacketBuilder<RecvPacketBuildStep::MWarning>
    push_merror(const uint32_t merror) && requires(Step == RecvPacketBuildStep::MError) {
        ptr = u8ptr_push_u32le(ptr, merror);
        return {ptr};
    }

    constexpr RecvPacketBuilder<RecvPacketBuildStep::Res2>
    push_mwarning(const uint16_t mwarning) && requires(Step == RecvPacketBuildStep::MWarning) {
        uint16_t bits = 0;
        bits |= (0x0000 & 0x1FFF) << 0;                       // RES1:13 保留
        bits |= static_cast<uint16_t>(mwarning & 0x07) << 13; // MWarning:3
        ptr = u8ptr_push_u16le(ptr, bits);
        return {ptr};
    }

    constexpr RecvPacketBuilder<RecvPacketBuildStep::Crc>
    push_res2(const uint16_t res2) && requires(Step == RecvPacketBuildStep::Res2) {
        ptr = u8ptr_push_u16le(ptr, res2);
        return {ptr};
    }

    constexpr void finalize() && requires(Step == RecvPacketBuildStep::Crc) {
        auto crc_builder = crc::Crc32Builder::from_default()
            .push_bytes(std::span(ptr - 20, 20));

        const uint32_t crc32 = crc_builder.finalize();
        ptr = u8ptr_push_u32le(ptr, crc32);
    }
};

static constexpr CmdPacketBuilder<CmdPacketBuildStep::Header> 
build_cmd_packet(std::span<uint8_t, 20> buffer){
    if(not std::is_constant_evaluated()){
        if(reinterpret_cast<uintptr_t>(buffer.data()) & 0b11) __builtin_trap();
    }
    return {buffer.data()};
}

static constexpr RecvPacketBuilder<RecvPacketBuildStep::Header> 
build_recv_packet(std::span<uint8_t, 24> buffer){
    if(not std::is_constant_evaluated()){
        if(reinterpret_cast<uintptr_t>(buffer.data()) & 0b11) __builtin_trap();
    }
    return {buffer.data()};
}
}
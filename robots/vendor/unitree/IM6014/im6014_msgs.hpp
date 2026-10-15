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
    Status,
    Torque,
    Speed,
    Position,
    Kp,
    Kd,
    Crc
};


template<CmdPacketBuildStep>
struct CmdPacketBuilder;

template<>
struct [[nodiscard]] CmdPacketBuilder<CmdPacketBuildStep::Crc>final {
    uint8_t * ptr;

    constexpr void finalize() && {
        auto crc_builder = crc::Crc32Builder::from_default();

        if(std::is_constant_evaluated()){
            const uint8_t * origin = ptr - 16;
            for(size_t i = 0; i < 16; i += 4){
                uint32_t word = 0;
                word |= origin[i + 0] << 0;
                word |= origin[i + 1] << 8;
                word |= origin[i + 2] << 16;
                word |= origin[i + 3] << 24;

                crc_builder = crc_builder.push_u32(word);
            }
        }else{
            const uint32_t * origin = reinterpret_cast<const uint32_t *>(std::assume_aligned<4>(ptr - 16));
            if(reinterpret_cast<uintptr_t>(origin) & 0b11) __builtin_trap();
            for(size_t i = 0; i < 4; i ++){
                uint32_t word = origin[i];
                crc_builder = crc_builder.push_u32(word);
            }
        }

        const uint32_t crc32 = crc_builder.finalize();

        ptr = u8ptr_push_u32le(ptr, crc32);
    }
};



template<>
struct [[nodiscard]] CmdPacketBuilder<CmdPacketBuildStep::Kd>final {
    uint8_t * ptr;
    constexpr CmdPacketBuilder<CmdPacketBuildStep::Crc> push_kd_code(const KdCode code) && {
        ptr = u8ptr_push_u16le(ptr, code.bits);
        return {ptr};
    }
};


template<>
struct [[nodiscard]] CmdPacketBuilder<CmdPacketBuildStep::Kp>final {
    uint8_t * ptr;

    constexpr CmdPacketBuilder<CmdPacketBuildStep::Kd> push_kp_code(const KpCode code) && {
        ptr = u8ptr_push_u16le(ptr, code.bits);
        return {ptr};
    }
};



template<>
struct [[nodiscard]] CmdPacketBuilder<CmdPacketBuildStep::Position> final {
    uint8_t* ptr;

    constexpr CmdPacketBuilder<CmdPacketBuildStep::Kp> push_x1_code(const X1Code code) && {
        ptr = u8ptr_push_u32le(ptr, static_cast<uint32_t>(code.bits));
        return {ptr};
    }
};

template<>
struct [[nodiscard]] CmdPacketBuilder<CmdPacketBuildStep::Speed> final {
    uint8_t* ptr;

    constexpr CmdPacketBuilder<CmdPacketBuildStep::Position> push_x2_code(const X2Code code) && {
        ptr = u8ptr_push_u16le(ptr, code.bits);
        return {ptr};
    }
};



template<>
struct [[nodiscard]] CmdPacketBuilder<CmdPacketBuildStep::Torque> final {
    uint8_t* ptr;

    constexpr CmdPacketBuilder<CmdPacketBuildStep::Speed> push_tau_code(const TorqueCode code) && {
        ptr = u8ptr_push_u16le(ptr, code.bits);
        return {ptr};
    }
};

template<>
struct [[nodiscard]] CmdPacketBuilder<CmdPacketBuildStep::Status> final {
    uint8_t* ptr;

    constexpr CmdPacketBuilder<CmdPacketBuildStep::Torque> push_status(const StatusCode status_code) && {
        uint16_t bits = 0;
        bits |= (std::bit_cast<uint8_t>(status_code) << 0);
        bits |= (0x00 << 8);//reserved byte
        
        ptr = u8ptr_push_u16le(ptr, bits);
        return {ptr};
    }
};

template<>
struct [[nodiscard]] CmdPacketBuilder<CmdPacketBuildStep::Header> final {
    uint8_t* ptr;

    constexpr CmdPacketBuilder<CmdPacketBuildStep::Status> push_header() && {
        ptr = u8ptr_push_u16le(ptr, 0xfeee);
        return {ptr};
    }
};

static constexpr auto build_cmd_packet(std::span<uint8_t, 20> buffer){
    if(not std::is_constant_evaluated()){
        if(reinterpret_cast<uintptr_t>(buffer.data()) & 0b11) __builtin_trap();
    }
    return CmdPacketBuilder<CmdPacketBuildStep::Header>{buffer.data()};
}
}
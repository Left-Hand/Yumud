
#pragma once

#include "jvci_primitive.hpp"

namespace ymd::robots::jvci{

using U8X8 = std::array<uint8_t, 8>;

namespace utils{

    /// 生成三参数指令帧（PV/PVT指令）
    /// @param command 命令字（CmdPV=0x24 或 CmdPVT=0x25）
    /// @param arg1 位置参数（32bit）
    /// @param arg2 速度参数（16bit）
    /// @param arg3 力矩/填充参数（8bit）
    __attribute__((always_inline))
    static constexpr U8X8 make_triple_context(
        const Command command,
        const uint32_t arg1,
        const uint16_t arg2,
        const uint8_t arg3
    ){
        return  U8X8{
            static_cast<uint8_t>(command),
            uint8_t(arg1 >> 24),
            uint8_t(arg1 >> 16),
            uint8_t(arg1 >> 8),
            uint8_t(arg1 >> 0),
            uint8_t(arg2 >> 8),
            uint8_t(arg2 >> 0),
            arg3
        };
    }

    /// 生成无参数指令帧的基础模板
    /// @param command 命令字
    /// @param reg_addr 寄存器地址
    /// @return 填充好头部的帧缓冲区
    __attribute__((always_inline))
    static constexpr U8X8 
    make_noarg_u8x8(const Command command, const RegAddr reg_addr){
        return U8X8{
            static_cast<uint8_t>(command),
            static_cast<uint8_t>(static_cast<uint16_t>(reg_addr) >> 8),
            static_cast<uint8_t>(static_cast<uint16_t>(reg_addr)),
            0x00,  // 对齐填充
            0x00, 0x00, 0x00, 0x00
        };
    }

    /// 生成读取指令帧
    /// @param command 读取命令（ReadReg16=0x4B 或 ReadReg32=0x43）
    /// @param reg_addr 寄存器地址
    static constexpr U8X8 
    make_read_u8x8(const Command command, const RegAddr reg_addr){
        return make_noarg_u8x8(command, reg_addr);
    }

    /// 生成写入指令帧
    /// @param command 写入命令（WriteReg16=0x2B 或 WriteReg32=0x23）
    /// @param reg_addr 寄存器地址
    /// @param arg 参数值（会根据命令类型自动分解为高低字节）
    static constexpr U8X8 make_write_context(
        const Command command,
        const RegAddr reg_addr,
        const uint32_t arg
    ){
        auto buf = make_noarg_u8x8(command, reg_addr);

        switch(command){
            case Command::WriteReg16:
                buf[4] = static_cast<uint8_t>(arg >> 8);
                buf[5] = static_cast<uint8_t>(arg);
                break;
            case Command::WriteReg32:
                buf[4] = static_cast<uint8_t>(arg >> 24);
                buf[5] = static_cast<uint8_t>(arg >> 16);
                buf[6] = static_cast<uint8_t>(arg >> 8);
                buf[7] = static_cast<uint8_t>(arg);
                break;
            default:
                __builtin_unreachable();
        }
        return buf;
    }

    /// 生成16位写入指令帧
    /// 自动处理1字节和2字节类型的转换
    template<typename T>
    static constexpr U8X8 make_write_16_context(
        const RegAddr reg_addr, const T code
    ){
        static_assert((sizeof(T) <= 2));
        if constexpr(sizeof(T) == 1){
            return make_write_context(Command::WriteReg16, reg_addr, uint32_t(std::bit_cast<uint8_t>(code)));
        }else{
            return make_write_context(Command::WriteReg16, reg_addr, uint32_t(std::bit_cast<uint16_t>(code)));
        }
    }

    /// 生成32位写入指令帧
    /// 自动处理4字节强类型码的位转换
    template<typename T>
    static constexpr U8X8 make_write_32_context(
        const RegAddr reg_addr, const T code
    ){
        static_assert((sizeof(T) == 4));
        return make_write_context(Command::WriteReg32, reg_addr, std::bit_cast<uint32_t>(code));
    }
}

}
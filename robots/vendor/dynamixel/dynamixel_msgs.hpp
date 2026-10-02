#pragma once

#include "dynamixel_newtype.hpp"
#include "core/utils/bytes/buffer_cursor.hpp"
#include "core/utils/result.hpp"

#include <array>


namespace ymd::robots::dynamixel{



static constexpr std::array<uint8_t, 4> HEADER_BYTES = {0xff, 0xff, 0xfd, 0x00};

__attribute__((always_inline, optimize("Ofast")))
[[nodiscard]] static constexpr 
uint8_t * u8ptr_push_header(uint8_t * __restrict ptr){
    constexpr uint32_t HEADER = std::bit_cast<uint32_t>(HEADER_BYTES);
    return u8ptr_push_u32le(ptr,HEADER);
}

__attribute__((always_inline, optimize("Ofast")))
[[nodiscard]] static constexpr 
uint8_t * u8ptr_push_leading(uint8_t * __restrict ptr, 
    const PacketId packet_id, 
    const size_t len, 
    const Instruction ins
){
    constexpr uint32_t HEADER = std::bit_cast<uint32_t>(HEADER_BYTES);
    ptr = u8ptr_push_u32le(ptr,HEADER);
    ptr = u8ptr_push_u8le(ptr, packet_id.to_u8());
    ptr = u8ptr_push_u16le(ptr, uint16_t(len));
    ptr = u8ptr_push_u8le(ptr, uint8_t(ins));
}

[[nodiscard]] static constexpr 
uint8_t * u8ptr_push_frame(uint8_t * __restrict ptr, 
    const PacketId packet_id, 
    const size_t len, 
    const Instruction ins
){
    constexpr uint32_t HEADER = std::bit_cast<uint32_t>(HEADER_BYTES);
    ptr = u8ptr_push_u32le(ptr,HEADER);
    ptr = u8ptr_push_u8le(ptr, packet_id.to_u8());
    ptr = u8ptr_push_u16le(ptr, uint16_t(len));
    ptr = u8ptr_push_u8le(ptr, uint8_t(ins));
}

template<typename Serializer>
constexpr Result<void, typename Serializer::Error> 
serialize_frame(Serializer & srz) noexcept {
    static constexpr size_t buf_len = CONSTANT_LENGTH;
    if(const auto res = srz.compatible_with_length(buf_len);
        res.is_err()) return Err(res.unwrap_err());
    const auto allocated_ptr = srz.take_cursor_and_inc(buf_len);
    fill_bytes_unchecked(allocated_ptr);
    return Ok();
}

struct req_msgs{


struct [[nodiscard]] Ping final{
    static constexpr Instruction INSTRUCTION = Instruction::Ping;
    static constexpr size_t PAYLOAD_LENGTH = 0;

    [[nodiscard]] static constexpr size_t payload_length() noexcept
    {
        return PAYLOAD_LENGTH;
    }
};

struct [[nodiscard]] ReadData final{
    static constexpr Instruction INSTRUCTION = Instruction::Read;
    static constexpr size_t PAYLOAD_LENGTH = 2;

    uint8_t base_addr;  // 读取首地址
    uint8_t len;        // 读取字节长度

    [[nodiscard]] static constexpr size_t payload_length() noexcept
    {
        return PAYLOAD_LENGTH;
    }
};

struct [[nodiscard]] WriteData final{
    static constexpr Instruction INSTRUCTION = Instruction::Write;

    uint8_t base_addr;               // 写入首地址
    std::span<const uint8_t> buffer;   // 待写入数据

    [[nodiscard]] constexpr size_t payload_length() const noexcept
    {
        // 参数长度 = 地址(1) + 数据长度
        return buffer.size() + 1;
    }
};

struct [[nodiscard]] RegWrite final{
    static constexpr Instruction INSTRUCTION = Instruction::RegWrite;

    uint8_t base_addr;               // 写入首地址
    std::span<const uint8_t> buffer;   // 待写入数据

    [[nodiscard]] constexpr size_t payload_length() const noexcept
    {
        // 参数长度 = 地址(1) + 数据长度
        return buffer.size() + 1;
    }
};

struct [[nodiscard]] Action final{
    static constexpr Instruction INSTRUCTION = Instruction::Action;
    static constexpr size_t PAYLOAD_LENGTH = 0;

    [[nodiscard]] static constexpr size_t payload_length() noexcept
    {
        return PAYLOAD_LENGTH;
    }
};

// 协议规则：固定广播ID 0xFE，参数：首地址、单舵机数据长度、[舵机ID + 对应数据]...
struct [[nodiscard]] SyncWrite final{
    static constexpr Instruction INSTRUCTION = Instruction::SyncWrite;

    uint8_t base_addr;                     // 统一写入首地址
    uint8_t per_dev_data_len;              // 单个舵机的数据长度 L
    std::span<const uint8_t> dev_list;     // 格式: ID + 数据, ID + 数据 ...

    [[nodiscard]] constexpr size_t payload_length() const noexcept
    {
        // 参数总长 = 首地址(1) + 单包长度(1) + 设备列表总字节数
        return 2 + dev_list.size();
    }
};

// 协议规则：固定广播ID 0xFE，参数：首地址、读取长度、[舵机ID]...
struct [[nodiscard]] SyncRead final{
    static constexpr Instruction INSTRUCTION = Instruction::SyncRead;

    uint8_t base_addr;                 // 统一读取首地址
    uint8_t read_len;                  // 单设备读取字节数
    std::span<const uint8_t> dev_ids;  // 待读取的舵机ID列表

    [[nodiscard]] constexpr size_t payload_length() const noexcept
    {
        // 参数总长 = 首地址(1) + 读取长度(1) + ID列表长度
        return 2 + dev_ids.size();
    }
};

struct [[nodiscard]] Reboot final{
    static constexpr Instruction INSTRUCTION = Instruction::Reboot;
    static constexpr size_t PAYLOAD_LENGTH = 0;

    [[nodiscard]] static constexpr size_t payload_length() noexcept
    {
        return PAYLOAD_LENGTH;
    }
};



};

namespace resp_msgs{

struct Ping{
    
};


}



}
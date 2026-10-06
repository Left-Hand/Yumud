#pragma once

#include "dynamixel_newtype.hpp"
#include "core/utils/bytes/buffer_cursor.hpp"
#include "core/utils/result.hpp"

#include <array>

// official document
// https://docs.robotis.com/docs/dxl/protocol/protocol2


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
    const NodeId packet_id, 
    const size_t len, 
    const Instruction ins
){
    constexpr uint32_t HEADER = std::bit_cast<uint32_t>(HEADER_BYTES);
    ptr = u8ptr_push_u32le(ptr,HEADER);
    ptr = u8ptr_push_u8le(ptr, packet_id.to_u8());
    ptr = u8ptr_push_u16le(ptr, uint16_t(len));
    ptr = u8ptr_push_u8le(ptr, uint8_t(ins));
    return ptr;
}

[[nodiscard]] static constexpr 
uint8_t * u8ptr_push_frame(uint8_t * __restrict ptr, 
    const NodeId packet_id, 
    const size_t len, 
    const Instruction ins
){
    constexpr uint32_t HEADER = std::bit_cast<uint32_t>(HEADER_BYTES);
    ptr = u8ptr_push_u32le(ptr,HEADER);
    ptr = u8ptr_push_u8le(ptr, packet_id.to_u8());
    ptr = u8ptr_push_u16le(ptr, uint16_t(len));
    ptr = u8ptr_push_u8le(ptr, uint8_t(ins));

    return ptr + 4;
}

// template<typename Serializer>
// constexpr Result<void, typename Serializer::Error> 
// serialize_frame(Serializer & srz) noexcept {
//     static constexpr size_t buf_len = CONSTANT_LENGTH;
//     if(const auto res = srz.compatible_with_length(buf_len);
//         res.is_err()) return Err(res.unwrap_err());
//     const auto allocated_ptr = srz.take_cursor_and_inc(buf_len);
//     fill_bytes_unchecked(allocated_ptr);
//     return Ok();
// }

struct req_msgs{


#define DEF_DYNAMIXEL_PROTO2_EMPTY_REQUEST(type_name) struct type_name{\
    static constexpr Instruction INSTRUCTION = Instruction::type_name;\
    static constexpr size_t LENGTH = 0;\
}; \


//0x01 Ping
DEF_DYNAMIXEL_PROTO2_EMPTY_REQUEST(Ping)

//0x02
struct [[nodiscard]] Read final{
    static constexpr Instruction INSTRUCTION = Instruction::Read;
    static constexpr size_t LENGTH = 2;

    uint8_t base_addr;  // 读取首地址
    uint8_t len;        // 读取字节长度

    [[nodiscard]] static constexpr size_t length() noexcept
    {
        return LENGTH;
    }
};

//0x03
struct [[nodiscard]] Write final{
    static constexpr Instruction INSTRUCTION = Instruction::Write;

    uint8_t base_addr;               // 写入首地址
    std::span<const uint8_t> buffer;   // 待写入数据

    [[nodiscard]] constexpr size_t length() const noexcept
    {
        // 参数长度 = 地址(1) + 数据长度
        return buffer.size() + 1;
    }
};


// 0x04
struct [[nodiscard]] RegWrite final{
    static constexpr Instruction INSTRUCTION = Instruction::RegWrite;

    uint8_t base_addr;               // 写入首地址
    std::span<const uint8_t> buffer;   // 待写入数据

    [[nodiscard]] constexpr size_t length() const noexcept
    {
        // 参数长度 = 地址(1) + 数据长度
        return buffer.size() + 1;
    }
};

// 0x05
DEF_DYNAMIXEL_PROTO2_EMPTY_REQUEST(Action)

//0x06
// When the Packet ID is the Broadcast ID 0xFE and the configured Option is Reset All 0xFF, 
// the Factory Reset Instruction(0x06) will NOT be executed. 
// This safety feature is present in MX(2.0) FW42, X-series FW42 or above.
struct [[nodiscard]] FactoryReset final{
    static constexpr Instruction INSTRUCTION = Instruction::RegWrite;
    static constexpr size_t LENGTH = 1;

    enum class ParamKind : uint8_t{
        Whole = 0xff,
        WholeExceptId = 0x01,
        WholeExceptIdAndBuad = 0x02,
    };

    struct Param{
        uint8_t bits;

        constexpr uint8_t to_u8() const {
            return bits;
        }
    };

    Param param;


    [[nodiscard]] constexpr size_t length() const noexcept {return LENGTH;}

    constexpr void fill_bytes_unchecked(uint8_t * __restrict ptr) const {
        ptr = u8ptr_push_u8le(ptr, param.to_u8());
    }
};

//0x08
DEF_DYNAMIXEL_PROTO2_EMPTY_REQUEST(Reboot)


//0x10
struct Clear{
    static constexpr Instruction INSTRUCTION = Instruction::Clear;
    static constexpr size_t LENGTH = 5;

    using Context = std::array<uint8_t, LENGTH>;
    Context context;

    [[nodiscard]] constexpr size_t length() const noexcept {return LENGTH;}

    constexpr void fill_bytes_unchecked(uint8_t * __restrict ptr) const {
        ptr = u8ptr_push_u8slice(ptr, std::span(context));
    }
};


//0x20
struct ControlTableBackup{
    static constexpr Instruction INSTRUCTION = Instruction::ControlTableBackup;
    static constexpr size_t LENGTH = 5;

    using Context = std::array<uint8_t, LENGTH>;
    Context context;

    [[nodiscard]] constexpr size_t length() const noexcept {return LENGTH;}

    constexpr void fill_bytes_unchecked(uint8_t * __restrict ptr) const {
        ptr = u8ptr_push_u8slice(ptr, std::span(context));
    }
};

// 0x82
// 协议规则：固定广播ID 0xFE，参数：首地址、读取长度、[舵机ID]...
struct [[nodiscard]] SyncRead final{
    static constexpr Instruction INSTRUCTION = Instruction::SyncRead;

    uint16_t start_address;
    uint16_t data_length;

    std::span<const NodeId> nodeid_list;

    constexpr size_t length() const {
        return 2 + 2 + nodeid_list.size() * 1;
    }

    constexpr void fill_bytes_unchecked(uint8_t * __restrict ptr) const {
        ptr = u8ptr_push_u16le(ptr, start_address);
        ptr = u8ptr_push_u16le(ptr, data_length);
        for(size_t i = 0; i < nodeid_list.size(); i++){
            ptr[i] = nodeid_list[i].to_u8();
        }
    }
};


struct [[nodiscard]] BulkRead final{
    //NodeId always 0xfe

    static constexpr Instruction INSTRUCTION = Instruction::Reboot;
    static constexpr size_t LENGTH = 0;

    [[nodiscard]] static constexpr size_t length() noexcept
    {
        return LENGTH;
    }
};



struct [[nodiscard]] SyncWriteBuilder{
    static constexpr Instruction INSTRUCTION = Instruction::SyncWrite;

    using Self = SyncWriteBuilder;

    uint8_t * ptr;
    uint16_t start_address;
    uint16_t data_length;
    
    static constexpr Self from(
        uint8_t * ptr,
        uint16_t start_address,
        uint16_t data_length
    ) {
        return Self {ptr, start_address, data_length};
    }

    constexpr void add_piece(
        this Self & self, 
        const NodeId node_id, 
        const uint8_t * piece_context
    ){
        auto ptr = self.ptr;
        ptr = u8ptr_push_u8le(ptr, node_id.to_u8());
        const auto len = self.data_length;

        for(size_t i = 0; i < len; i++){
            ptr[i] = piece_context[i];
        }
        ptr += len;

        self.ptr = ptr;
    }
};


};

namespace resp_msgs{


#define DEF_DYNAMIXEL_PROTO2_EMPTY_RESPONSE(type) struct type{};

struct [[nodiscard]] Ping final{
    static constexpr Instruction INSTRUCTION = Instruction::Ping;
    static constexpr size_t LENGTH = 3;

    uint16_t model_number;
    uint8_t firmware_version;


    constexpr void fill_bytes_unchecked(uint8_t * __restrict ptr) const noexcept{
        ptr = u8ptr_push_u16le(ptr, model_number);
        ptr = u8ptr_push_u8le(ptr, firmware_version);
    }
};

struct [[nodiscard]] SyncRead final{
    static constexpr Instruction INSTRUCTION = Instruction::SyncRead;

    std::span<const uint8_t> paraments;

    constexpr size_t length() const {
        return paraments.size();
    }

    constexpr void fill_bytes_unchecked(uint8_t * __restrict ptr) const {
        for(size_t i = 0; i < paraments.size(); i++){
            ptr[i] = paraments[i];
        }
    }
};


DEF_DYNAMIXEL_PROTO2_EMPTY_RESPONSE(SyncWrite)

#undef DEF_DYNAMIXEL_PROTO2_EMPTY_RESPONSE
}



}
#include "moteus_resolution.hpp"
#include "moteus_scaling.hpp"
#include "core/utils/bytes/buffer_cursor.hpp"

namespace ymd::robots::moteus{

// SubFrameType
// b7       b6      b5      b4      b3      b2      b1      b0

//0b0000xxxx -> reg write
//0b0001xxxx -> reg read
//0b0010xxxx -> reg reply

enum class [[nodiscard]] SubframeCategory:uint8_t{
    Write = 0x00,
    Read = 0x01,
    Reply = 0x02,
    Error = 0x03,
    TunneledStream = 0x04,
    Nop = 0x05
};



namespace subframe_alternate{
struct [[nodiscard]] Register final{

    uint8_t inline_quantity:2;
    ResolutionKind resolution_kind:2;

    constexpr uint8_t to_u8() const noexcept{
        return std::bit_cast<uint8_t>(*this);
    }

    constexpr Resolution resolution() const noexcept{return Resolution{resolution_kind};}
    constexpr bool is_quantity_inlined() const noexcept{return inline_quantity != 0;} 
};

struct [[nodiscard]] Error final{
    uint8_t is_read:1;
};

struct [[nodiscard]] TunneledStream final{
    enum class Kind:uint8_t{
        /// Tunneled stream: client to server
        ClientToServer = 0x0,
        /// Tunneled stream: server to client
        ServerToClient = 0x1,
        /// Tunneled stream: client poll server
        ClientPollServer = 0x2,
        /// Tunneled stream: server to client, with flow control packet number
        ServerToClientFlow = 0x3,
        /// Tunneled stream: client poll server, acknowledging a flow control
        /// packet number
        ClientPollServerFlow = 0x4,
    };

    Kind kind :4;
};

}


struct [[nodiscard]] SubframeType final{
    using Self = SubframeType;
    using Category = SubframeCategory;

    uint8_t bits;
    // uint8_t alternate_bits:4;
    // Category category:4;

    static constexpr Self from_u8_unchecked(uint8_t b){
        return std::bit_cast<Self>(b);
    }

    [[nodiscard]] constexpr uint8_t alternate() const noexcept{
        return std::bit_cast<uint8_t>(*this) & 0x0f;
    }

    [[nodiscard]] constexpr Category category() const noexcept{
        return static_cast<Category>((std::bit_cast<uint8_t>(*this) >> 4) & 0x0f);
    }

    [[nodiscard]] constexpr bool is_register_subframe() const noexcept{
        switch(category()){
            case Category::Write: 
            case Category::Read: 
            case Category::Reply: return true;
            default: return false;
        }
        return false;
    }

    [[nodiscard]] constexpr bool is_error_subframe() const noexcept{
        switch(category()){
            case Category::Error: return true;
            default: return false;
        }
        return false;
    }

    template<typename T>
    [[nodiscard]] constexpr T alternate_as() const noexcept{
        uint8_t al = alternate();
        return std::bit_cast<T>(al);
    }
};

static_assert(sizeof(SubframeType) == 1);


struct [[nodiscard]] Value final{
    using Self = Value;
    enum class [[nodiscard]] Kind:uint8_t{
        Int8,
        Int16,
        Int32,
        Fp32
    };

    Kind kind;
    uint32_t detailed;

    static constexpr Self make_int8(const int8_t value){
        return {Kind::Int8, static_cast<uint32_t>(value)};
    }

    static constexpr Self make_int16(const int16_t value){
        return {Kind::Int16, static_cast<uint32_t>(value)};
    }

    static constexpr Self make_int32(const int32_t value){
        return {Kind::Int32, static_cast<uint32_t>(value)};
    }

    static constexpr Self make_fp32(const math::fp32 value){
        return {Kind::Fp32, std::bit_cast<uint32_t>(value)};
    }

    [[nodiscard]] constexpr int32_t to_i32() const {
        switch(kind){
            case Kind::Int8:
            case Kind::Int16:
            case Kind::Int32:
                return std::bit_cast<int32_t>(detailed);
            case Kind::Fp32:
                return convert::fp32_to_i32(std::bit_cast<math::fp32>(detailed));
        }
    }
};


static constexpr uint8_t * u8ptr_push_varuint(
    uint8_t * __restrict cursor, 
    const uint8_t * __restrict sentinel, 
    uint32_t value
){
    while(true){
        uint8_t this_byte = value & 0x7f;
        value >>= 7;
        if(value != 0){
            *cursor++ = this_byte | 0x80;
        }else{
            *cursor++ = this_byte;
            break;
        }

        if(cursor >= sentinel) return cursor;

    }
    return cursor;
}


[[nodiscard]] static constexpr uint32_t
u8ptr_try_pop_varuint(const uint8_t*& cursor, const uint8_t * sentinel) {
    uint32_t result = 0;
    uint32_t shift = 0;

    for (size_t i = 0; i < 5; ++i) {
        if (cursor >= sentinel) {
            return result;
        }

        const uint8_t byte = *cursor++;
        result |= (static_cast<uint32_t>(byte & 0x7f) << shift);
        shift += 7;

        if ((byte & 0x80) == 0) {
            return result;
        }
    }

    return result;
}

struct RegisterSerializeBuilder{
    using Self = RegisterSerializeBuilder;
    uint8_t * cursor;
    const uint8_t * sentinel;


        // let write_command = self.base_command + new_resolution.type_code();

        // let start_size = frame.size();

        // if count <= 3 {
        //     // Short form: command encodes count in lower 2 bits
        //     frame.write_u8(write_command + count as u8);
        // } else {
        //     // Long form: count follows command byte
        //     frame.write_u8(write_command);
        //     frame.write_u8(count as u8);
        // }
};

namespace subframes{

struct Register{

};

struct [[nodiscard]] FrameParser final{
    using Self = FrameParser;


    std::span<uint8_t> data;
    size_t offset;
    uint16_t remaining;
    uint16_t current_register;
    Resolution current_resolution;
    SubframeCategory current_type;

    static constexpr FrameParser from(const std::span<uint8_t> data){
        return FrameParser{
            .data = data,
            .offset = 0,
            .remaining = 0,
            .current_register = 0,
            .current_resolution = Resolution::Fp32,
            .current_type = SubframeCategory::Nop
        };
    } 

    [[nodiscard]] constexpr uint16_t read_varuint(this Self & self) noexcept{
        uint16_t result = 0;
        int32_t shift = 0;

        for(size_t _ = 0; _ < 5; _++){
            if(self.offset >= self.data.size()) return result;
            const auto byte = self.data[self.offset];
            self.offset += 1;
            result |= (uint16_t(byte & 0x7f)) << shift;
            shift += 7;

            if ((byte & 0x80) == 0) {
                return result;
            }
        }
        return result;
    }

    constexpr Option<Value> read_value(const Resolution res){
        switch(res.kind){
            case Resolution::Int8:
                break;
            case Resolution::Int16:
                break;
            case Resolution::Int32:
                break;
            case Resolution::Fp32:
                break;
        }
        return None;
    }
};


}
}
#pragma once

#include "core/utils/bits/bitfield_proxy.hpp"
#include "core/utils/Result.hpp"
#include <array>

namespace ymd::robots::sbus{

// 数据位	8
// 校验位	偶校验（Even）
// 停止位	2

static constexpr uint32_t DEFAULT_BAUDRATE = 100'000;
static constexpr uint8_t HEADER_BYTE = 0x0f;
static constexpr uint8_t TAIL_BYTE = 0x00;
static constexpr size_t PAYLOAD_LENGTH_UPPERBOUND = 22;


#define DEF_SBUS_FLAG_PROPERTY_BIT(prop_name, start_bit, p_type_name, bits)\
[[nodiscard]] constexpr auto prop_name(this auto && self) {\
    return make_bitfield_proxy<start_bit, start_bit + 1, p_type_name>(bits);}

struct FlagCode{
    uint8_t bits;

    // 故障保护激活（连续多帧丢失后触发）
    DEF_SBUS_FLAG_PROPERTY_BIT(failsafe, 4, bool, self.bits);

    // 当前帧丢失（接收机与发射机之间单帧丢包）
    DEF_SBUS_FLAG_PROPERTY_BIT(frame_lost, 5, bool, self.bits);

    // 数字通道 18
    DEF_SBUS_FLAG_PROPERTY_BIT(ch18, 6, bool, self.bits);

    // 数字通道 17
    DEF_SBUS_FLAG_PROPERTY_BIT(ch17, 7, bool, self.bits);
};

#undef DEF_SBUS_FLAG_PROPERTY_BIT

//同时指示帧字节偏移
enum class RxFramingStateTag{
    AwaitingHeader = 0x00,
    AwaitingFirstPayloadByte = 1,
    AwaitingLastPayloadByte = 22,
    AwaitingFlag = 23,
    AwaitingTail = 24,
    FrameReady = 25
};


struct [[nodiscard]] RxFramingState final{
    using Tag = RxFramingStateTag;

    Tag tag;

    alignas(size_t) std::array<uint8_t, PAYLOAD_LENGTH_UPPERBOUND> payload;
    FlagCode flag_code;

    constexpr void push_byte(const uint8_t byte) noexcept{
        auto into_next_state = [&]() -> void{
            tag = static_cast<Tag>(static_cast<uint8_t>(tag) + 1);
        };

        switch(tag){
            case Tag::AwaitingHeader:{
                if(byte != HEADER_BYTE){
                    return reset();
                }
                return into_next_state();
            }
            case Tag::AwaitingFirstPayloadByte ... Tag::AwaitingLastPayloadByte:{
                const size_t index = static_cast<size_t>(tag) 
                    - static_cast<size_t>(Tag::AwaitingFirstPayloadByte);
                payload[index] = byte;
                return into_next_state();
            }

            case Tag::AwaitingFlag:{
                flag_code.bits = byte;
                return into_next_state();
            }

            case Tag::AwaitingTail:{
                if(byte != TAIL_BYTE){
                    return reset();
                }
                return into_next_state();
            }
            case Tag::FrameReady:{
                return reset();
            }
        }
        return reset();
    }

    constexpr bool is_frame_ready() const noexcept{
        return tag == Tag::FrameReady;
    }

    constexpr void reset() noexcept{
        tag = RxFramingStateTag::AwaitingHeader;
    }
};


template<typename Serializer>
static constexpr Result<void, typename Serializer::Error> 
serialize_sbus_frame(
    Serializer & srz,
    const std::span<const uint8_t, PAYLOAD_LENGTH_UPPERBOUND> payload,
    const FlagCode flag_code
){
    if(const auto res = srz.push_byte(HEADER_BYTE);
        res.is_err()) return res;
    if(const auto res = srz.push_bytes(payload);
        res.is_err()) return res;
    if(const auto res = srz.push_byte(flag_code.bits);
        res.is_err()) return res;
    if(const auto res = srz.push_byte(TAIL_BYTE);
        res.is_err()) return res;
    return Ok();
}

}
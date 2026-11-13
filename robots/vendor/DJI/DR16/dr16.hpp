#pragma once

#include <span>
#include "core/utils/bits/bitfield_proxy.hpp"


// 波特率 100Kbps
// 单元数据长度 8
// 奇偶校验位 偶校验
// 结束位 1
// 流控 无

namespace ymd::robots::dji::dr16{


#define DEF_DR16_KEY_SPECIFIER_BIT(KEY_NAME, BIT_INDEX)                     \
    [[nodiscard]] constexpr auto KEY_NAME(this auto && self) {            \
        return make_bitfield_proxy<BIT_INDEX, BIT_INDEX + 1, bool>(&self.bits);       \
    }

struct alignas(2) [[nodiscard]] KeySpecifiers final {
    uint16_t bits;

    DEF_DR16_KEY_SPECIFIER_BIT(key_w,     0)
    DEF_DR16_KEY_SPECIFIER_BIT(key_a,     1)
    DEF_DR16_KEY_SPECIFIER_BIT(key_s,     2)
    DEF_DR16_KEY_SPECIFIER_BIT(key_d,     3)
    DEF_DR16_KEY_SPECIFIER_BIT(key_q,     4)
    DEF_DR16_KEY_SPECIFIER_BIT(key_e,     5)
    DEF_DR16_KEY_SPECIFIER_BIT(key_shift, 6)
    DEF_DR16_KEY_SPECIFIER_BIT(key_ctrl,  7)
};

struct alignas(2) [[nodiscard]] MouseSpeedCode final{
    int16_t bits;
};

#undef DEF_DR16_KEY_SPECIFIER_BIT


struct RcChannelCode{
    int16_t bits;
};

enum class RcSwitch:uint8_t{
    Undefined = 0,
    Up = 1,
    Down = 2,
    Middle = 3,
};


#if 0
#pragma pack(push, 1)
struct [[nodiscard]] alignas(2) FrameContext final{
    using Self =  FrameContext;

    uint16_t ch0:11;
    uint16_t ch1:11;
    uint16_t ch2:11;
    uint16_t ch3:11;
    uint16_t s1:2; 
    uint16_t s2:2; 

    MouseSpeedCode mouse_x;
    MouseSpeedCode mouse_y;
    MouseSpeedCode mouse_z;
    bool mouse_left_pressed;
    bool mouse_right_pressed;
    KeySpecifiers key_specifiers;
    uint16_t __resv__;

    [[nodiscard]] /* constexpr */ std::span<const uint8_t> as_bytes() const noexcept {
        return {reinterpret_cast<const uint8_t*>(this), sizeof(Self)};
    }

    [[nodiscard]] /* constexpr */ std::span<uint8_t> as_bytes_mut() noexcept {
        return {reinterpret_cast<uint8_t*>(this), sizeof(Self)};
    }
};
#pragma pack(pop)

#else


static constexpr size_t FRAME_SIZE = 18;


#define DEF_DR16_FRAME_CONTEXT_MEMBER(KEY_NAME, T, START_BIT, STOP_BIT)

template<typename T>
struct FrameProxy{
    T storage;

    DEF_DR16_FRAME_CONTEXT_MEMBER(ch0, RcChannelCode, 0, 11);
    DEF_DR16_FRAME_CONTEXT_MEMBER(ch1, RcChannelCode, 11, 22);
    DEF_DR16_FRAME_CONTEXT_MEMBER(ch2, RcChannelCode, 22, 33);
    DEF_DR16_FRAME_CONTEXT_MEMBER(ch3, RcChannelCode, 33, 44);

    DEF_DR16_FRAME_CONTEXT_MEMBER(sw1, RcSwitch, 44, 46);
    DEF_DR16_FRAME_CONTEXT_MEMBER(sw2, RcSwitch, 46, 48);

    DEF_DR16_FRAME_CONTEXT_MEMBER(mouse_x, MouseSpeedCode, 6 * 8, 8 * 8);
    DEF_DR16_FRAME_CONTEXT_MEMBER(mouse_y, MouseSpeedCode, 8 * 8, 10 * 8);
    DEF_DR16_FRAME_CONTEXT_MEMBER(mouse_z, MouseSpeedCode, 10 * 8, 12 * 8);

    DEF_DR16_FRAME_CONTEXT_MEMBER(mouse_left_pressed, bool, 12 * 8, 13 * 8);
    DEF_DR16_FRAME_CONTEXT_MEMBER(mouse_right_pressed, bool, 13 * 8, 14 * 8);
    DEF_DR16_FRAME_CONTEXT_MEMBER(key_specifiers, KeySpecifiers, 14 * 8, 16 * 8);
    
    
};



#undef DEF_DR16_FRAME_CONTEXT_MEMBER

#endif


};
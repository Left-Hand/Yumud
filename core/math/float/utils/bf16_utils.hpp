#pragma once

#include <cstdint>
#include <bit>

namespace ymd::math::bf16_utils{


__attribute__((optimize("-Ofast"), const))
static constexpr uint16_t fp32_to_bf16_nonfpu(float value){
    return std::bit_cast<uint32_t>(value) >> 16;
}

__attribute__((optimize("-Ofast"), const))
static constexpr uint16_t bf16_to_fp32_nonfpu(uint16_t bits){
    uint32_t f32_bits = uint32_t(bits) << 16;
    return std::bit_cast<float>(f32_bits);
}


}
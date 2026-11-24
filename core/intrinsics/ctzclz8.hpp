#pragma once

#include <array>
#include <cstdint>
#include <cstddef>


namespace ymd::intrinsics{


__attribute__((section(".data")))
static constexpr auto CLZ8_LUT = []{
    std::array<uint8_t, 256> lut;
    for(size_t i = 0; i < 256; i++){
        // clz(0) is undefined for nonzero version, but we fill all entries
        if (i == 0) {
            lut[i] = 8;  // placeholder, but clz8 should never be called with 0
        } else {
            lut[i] = std::countl_zero(i) - 8 * (sizeof(size_t) - 1);
        }
    }
    return lut;
}();


static constexpr size_t clz8(uint8_t x) {
    // x must be nonzero
    return CLZ8_LUT[x];
}

__attribute__((always_inline, const, optimize( "-Ofast" )))
static constexpr size_t clz16(uint16_t x) {
    // x must be nonzero
    // Use 8-bit LUT on high byte if high byte has any bit set
    if (x >> 8) {
        return CLZ8_LUT[static_cast<uint8_t>(x >> 8)];
    } else {
        // High byte is zero, so we have at least 8 leading zeros
        return 8 + CLZ8_LUT[static_cast<uint8_t>(x & 0xFF)];
    }
}

__attribute__((always_inline, const, optimize( "-Ofast" )))
static constexpr uint32_t clz32(uint32_t x) {
    // x != 0
    // 使用二分法：先检查高16位
    uint32_t high16 = x >> 16;
    if (high16) {
        return clz16(high16);
    } else {
        // 高16位全零，结果至少16，再看低16位
        uint16_t low16 = static_cast<uint16_t>(x);
        return 16 + clz16(low16);
    }
}

}
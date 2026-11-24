#pragma once

#include <cstdint>
#include <cstring>
#include <memory>
#include <algorithm>
#include <iterator>
#include <atomic>
#include <stdexcept>
#include <type_traits>
#include <utility>

#include "core/utils/option.hpp"

namespace ymd::str {


// UTF-8编码验证和工具函数
namespace utf8 {
static constexpr bool is_continuation_byte(uint8_t byte) noexcept {
    return (byte & 0xC0) == 0x80;
}

static constexpr Option<size_t> code_point_length(uint8_t first_byte) noexcept {
    if ((first_byte & 0x80) == 0x00) return Option<size_t>(1); // 1-byte sequence
    if ((first_byte & 0xE0) == 0xC0) return Option<size_t>(2); // 2-byte sequence
    if ((first_byte & 0xF0) == 0xE0) return Option<size_t>(3); // 3-byte sequence
    if ((first_byte & 0xF8) == 0xF0) return Option<size_t>(4); // 4-byte sequence
    return None; // Invalid first byte
}

static constexpr bool validate_byte_sequence(const char* data, size_t length, size_t pos) {
    if (pos >= length) return false;
    
    auto len_opt = code_point_length(static_cast<uint8_t>(data[pos]));
    if (!len_opt.is_some()) return false;
    
    size_t expected_len = len_opt.unwrap();
    if (pos + expected_len > length) return false;
    
    for (size_t i = 1; i < expected_len; ++i) {
        if (!is_continuation_byte(static_cast<uint8_t>(data[pos + i]))) {
            return false;
        }
    }
    return true;
}

static constexpr bool is_valid_utf8(const char* data, size_t length) noexcept {
    size_t pos = 0;
    while (pos < length) {
        auto len_opt = code_point_length(static_cast<uint8_t>(data[pos]));
        if (!len_opt.is_some()) return false;
        
        size_t expected_len = len_opt.unwrap();
        if (pos + expected_len > length) return false;
        
        for (size_t i = 1; i < expected_len; ++i) {
            if (!is_continuation_byte(static_cast<uint8_t>(data[pos + i]))) {
                return false;
            }
        }
        pos += expected_len;
    }
    return pos == length;
}
}


} // namespace ymd
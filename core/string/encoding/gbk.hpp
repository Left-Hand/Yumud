#pragma once

#include "core/string/view/string_view.hpp"
#include "core/intrinsics/ctzclz.hpp"

namespace ymd{

namespace gbk{

struct alignas(4) [[nodiscard]] GbkChar final{

    uint16_t value;

    static constexpr GbkChar zero(){
        return GbkChar{0};
    }

};

struct [[nodiscard]] GbkIterator final {
public:
    constexpr GbkIterator(const std::string_view str) noexcept:
        begin(str.data()),
        cursor(str.data()),
        end(str.end())
        {;}

    
    [[nodiscard]] constexpr bool has_next() const noexcept {
        return cursor < end;
    }
    
    [[nodiscard]] constexpr GbkChar next() noexcept {
        if (!has_next()) {
            return GbkChar::zero();
        }
        
        uint8_t first_byte = static_cast<uint8_t>(cursor[0]);
        uint32_t gbk_value = 0;
        
        if (first_byte < 0x80) { // ASCII字符
            gbk_value = first_byte;
            cursor += 1;
        } else { // GBK双字节字符
            if (cursor + 1 >= end) {
                // 处理不完整的GBK字符
                gbk_value = first_byte;
                cursor += 1;
            } else {
                uint8_t second_byte = static_cast<uint8_t>(cursor[1]);
                
                // 组合成GBK编码值
                gbk_value = (static_cast<uint32_t>(first_byte) << 8) | second_byte;
                cursor += 2;
            }
        }
        
        return GbkChar(gbk_value);
    }

    const char * begin;
    const char * cursor;
    const char * end;
};

}


}
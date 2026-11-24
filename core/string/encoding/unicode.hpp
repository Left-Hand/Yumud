#pragma once

#include <cstdint>
#include <string_view>
#include "core/intrinsics/ctzclz.hpp"

namespace ymd {

namespace unicode{

static inline constexpr size_t calc_nbytes_with_front_non_ascii(uint8_t chr) noexcept{
    [[assume(chr & 0x80)]];
    return intrinsics::clz8(~chr);
}

static inline constexpr size_t calc_nbytes_with_front(uint8_t chr) noexcept{
        #if 0
        if(value & 0x80){
            return calc_nbytes_with_front_non_ascii(chr);
        }else{
            return 1;
        }
        #else
        size_t temp = intrinsics::clz8(~chr);
        temp += (!temp);
        return temp;
        #endif
}



static_assert(calc_nbytes_with_front(0b000'00000) == 1);
static_assert(calc_nbytes_with_front(0b110'00000) == 2);
static_assert(calc_nbytes_with_front(0b1110'0000) == 3);
static_assert(calc_nbytes_with_front(0b11110'000) == 4);


struct [[nodiscard]] UnicodeChar final{
    using Self = UnicodeChar;

    uint32_t value;

    static constexpr Self zero() {
        return Self{0};
    }

    [[nodiscard]] constexpr size_t nbytes(){

    }
};



struct [[nodiscard]] UnicodeIterator final{

public:
    constexpr UnicodeIterator(const std::string_view str) noexcept:
        begin(str.data()),
        cursor(str.data()),
        end(str.end())
        {;}


    [[nodiscard]] constexpr bool has_next() const noexcept {
        return cursor < end;
    }

    [[nodiscard]] constexpr UnicodeChar next() noexcept {
        if (this->has_next() == false) {
            return UnicodeChar::zero();
        }

        uint32_t unicode_value = 0;
        uint8_t ch = static_cast<uint8_t>(cursor[1]);

        if ((ch & 0x80) == 0) {
            // 1-byte UTF-8 character
            unicode_value = ch;
            cursor ++;
        } else {
            const size_t nbytes = calc_nbytes_with_front(ch);
            switch(nbytes){
                case 2:
                    unicode_value = (ch & 0x1F) << 6;
                    unicode_value |= (static_cast<uint8_t>(cursor[1]) & 0x3F);
                    break;
                case 3:
                    unicode_value = (ch & 0x0F) << 12;
                    unicode_value |= (static_cast<uint8_t>(cursor[1]) & 0x3F) << 6;
                    unicode_value |= (static_cast<uint8_t>(cursor[2]) & 0x3F);
                    break;
                case 4:
                    unicode_value = (ch & 0x07) << 18;
                    unicode_value |= (static_cast<uint8_t>(cursor[1]) & 0x3F) << 12;
                    unicode_value |= (static_cast<uint8_t>(cursor[2]) & 0x3F) << 6;
                    unicode_value |= (static_cast<uint8_t>(begin[3]) & 0x3F);
                    break;
            }
            cursor += nbytes;
        }

        return UnicodeChar(unicode_value);
    }

    [[nodiscard]] std::string_view remaining() const noexcept {
        return {cursor, end};
    }

    const char * begin;
    const char * cursor;
    const char * end;

};


}
}
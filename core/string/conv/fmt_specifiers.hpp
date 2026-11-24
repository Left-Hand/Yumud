#pragma once

#include <cstdint>
#include <cstddef>
#include <string_view>

#include "core/utils/Option.hpp"

namespace ymd::fmt::specifiers{

// Format specifiers matching std::println/std::format syntax
// Grammar: [[fill]align][sign][#][0][width][,][.precision][type]
//
// Supported format specifiers:
// - fill: any character (default: space)
// - align: '<' (left), '>' (right), '^' (center), '=' (sign-aware, numeric only)
// - sign: '+' (always), '-' (negative only), ' ' (space for positive)
// - '#': alternate form (0x/0o/0b prefix, trailing decimal point)
// - '0': zero padding (numeric types only)
// - width: minimum field width
// - precision: decimal places (floats) or max length (strings)
// - type: 'b'/'o'/'d'/'x'/'X' (int), 'f'/'e'/'g'/'a' (float)

// - **填充字符与对齐方式（[fill][align]）**  
// 若字符串至少包含两个字符，则检查第二个字符是否为有效的对齐符号（`<`、`>`、`^` 或 `=`）。  
// 如果是，则将第一个字符视为填充字符（fill），第二个字符决定对齐方式，并消耗这两个字符。  

// - **单独的对齐符号（align）**  
// 若尚未设置对齐方式（即仍为默认值），且当前仍有剩余字符，则尝试将当前字符作为对齐符号解析。  
// 若成功，则设置对齐方式，并消耗该字符。

// - **符号显示策略（sign）**  
// 若当前位置存在字符且为 `+`、`-` 或空格 `' '`，则将其解释为符号显示规则：  
// - `+` 表示总是显示正负号，  
// - `-` 表示仅负数显示符号，  
// - 空格表示正数前加空格、负数显示负号。  
// 解析后消耗该字符。

// - **替代形式标志（#）**  
// 若当前字符是 `#`，则启用“替代形式”：例如整数输出时添加 `0x`、`0o`、`0b` 前缀，浮点数保留小数点等。  
// 解析后消耗该字符。

// - **零填充标志（0）**  
// 若当前字符是 `0`，且尚未显式指定对齐方式（即对齐仍为默认），则启用零填充（zero padding）。  
// 注意：一旦用户已写出对齐符号（如 `<`），则 `0` 不再表示零填充，而会被后续当作宽度的一部分处理。  
// 若条件满足，则消耗该字符。

// - **最小字段宽度（width）**  
// 从当前位置开始，连续读取十进制数字字符，将其组合成一个整数，作为最小输出宽度。  
// 每读取一个数字字符，游标前移一位，直到遇到非数字字符或字符串结束。


struct [[nodiscard]] Alignment final{
    enum class [[nodiscard]] Kind:uint8_t{
        NotSet,
        Left,
        Right,
        Center,
        Default = NotSet,
        Scattered = NotSet
    };

    using enum Kind;

    Kind kind;

    static constexpr Option<Alignment> try_from_char(const char c){
        Kind kind;
        switch(c){
            default: return None;
            case '<':
                kind = Kind::Left;
                break;
            case '>':
                kind = Kind::Right;
                break;
            case '^':
                kind = Kind::Center;
                break;
        }

        return Some(Alignment{kind});
    }

    [[nodiscard]] static constexpr char conv_char(Kind k) noexcept {
        switch(k){
            case Kind::Left:   return '<';
            case Kind::Right:  return '>';
            case Kind::Center: return '^';
            case Kind::NotSet:
            default:
                return '\0'; // 调用方应先检查 NotSet，不应把此值写入缓冲区
        }
    }

    [[nodiscard]] constexpr char to_char() const noexcept {
        return conv_char(kind);
    }

    [[nodiscard]] constexpr bool is_set() const noexcept {
        return kind != Kind::NotSet;
    }
};

static_assert(Alignment::try_from_char('<').unwrap().kind == Alignment::Kind::Left);
static_assert(Alignment::try_from_char('>').unwrap().kind == Alignment::Kind::Right);

struct [[nodiscard]] Signment final{
    enum class [[nodiscard]] Kind:uint8_t{
        NegativeOnly, // '-'
        PositiveExplicit,       // '+'
        Space,        // ' '
        Default = NegativeOnly,
    };

    using enum Kind;

    Kind kind;

    static constexpr Option<Signment> try_from_char(const char c){
        Kind kind;
        switch(c){
            default: return None;
            case '+':
                kind = Kind::PositiveExplicit;
                break;
            case '-':
                kind = Kind::NegativeOnly;
                break;
            case ' ':
                kind = Kind::Space;
                break;
        }

        return Some(Signment{kind});
    }

    // 新增：枚举 -> 字符
    [[nodiscard]] static constexpr char conv_char(Kind k) noexcept {
        switch(k){
            case Kind::NegativeOnly:     return '\0';
            case Kind::PositiveExplicit: return '+';
            case Kind::Space:            return ' ';
        }
        __builtin_unreachable();
    }
};


struct [[nodiscard]] FloatingOwnSpecifier final{
    enum class [[nodiscard]] Kind:uint8_t{
        Scientific,  // 'e'
        ScientificUpper,  // 'E'
        fittest,    // 'g'
        fittestUpper,
        Fixed,       // 'f'

        Default = Fixed, // fixed
    };

    using enum Kind;

    Kind kind;

    static constexpr Option<FloatingOwnSpecifier> try_from_char(const char c){
        switch(c){
            case 'e':
                return Some(FloatingOwnSpecifier{Kind::Scientific});
                break;
            case 'E':
                return Some(FloatingOwnSpecifier{Kind::ScientificUpper});
                break;
            case 'g':
                return Some(FloatingOwnSpecifier{Kind::fittest});
                break;
            case 'G':
                return Some(FloatingOwnSpecifier{Kind::fittestUpper});
                break;
            case 'f':
                return Some(FloatingOwnSpecifier{Kind::Fixed});
                break;
        }

        return None;
    }
    [[nodiscard]] constexpr char to_char() const noexcept{
        switch(kind){

            case Kind::Scientific: 
                return 'e';
            case Kind::ScientificUpper: 
                return 'E';
            case Kind::fittest: 
                return 'g';
            case Kind::fittestUpper: 
                return 'G';
            case Kind::Fixed: 
                return 'f';
        }
        return '\0';
    }

    [[nodiscard]] constexpr bool is_upper() const noexcept{
        switch(kind){
            case Kind::Fixed: 
                return false;
            case Kind::Scientific: 
                return false;
            case Kind::ScientificUpper: 
                return true;
            case Kind::fittest: 
                return false;
            case Kind::fittestUpper: 
                return true;
        }
        return false;
    }
};

struct [[nodiscard]] BoolOwnSpecifier final{
    enum class [[nodiscard]] Kind:uint8_t{
        Numeric = 0, // '0'/'1'
        Text,        // 's' -> "true"/"false"
    };

    using enum Kind;

    Kind kind;

    static constexpr Option<BoolOwnSpecifier> try_from_char(const char c){
        if(c == 's') return Some(BoolOwnSpecifier{Kind::Text});
        return None;
    }
};


struct [[nodiscard]] CommonSpecifier final {
    using Self = CommonSpecifier;



    using Bits = uint32_t;

    struct [[nodiscard]] alignas(4) Fields final{


        Signment::Kind sign_kind:2;

        Alignment::Kind align_kind:2;


        // '0' flag: zero padding (only valid with numeric types)
        uint8_t zero_padding_flag:1;


        // '#' flag: alternate form (0x/0o/0b prefix for ints, trailing decimal point for floats)
        uint8_t alternate:1;

        uint8_t upper : 1;

        
        // minimum field width, 0 = no padding
        uint8_t width ;

        uint8_t pad_char;

        uint8_t precision;

        static constexpr Fields from_default() {
            return std::bit_cast<Fields>(Bits(0));
        }
    };
    
    Fields fields_;
    __attribute__((always_inline))
    constexpr Fields fields() const noexcept {
        return fields_;
    }
    
    __attribute__((always_inline))
    [[nodiscard]] constexpr uint8_t width() const noexcept{
        return fields().width;
    }
    
    __attribute__((always_inline))
    [[nodiscard]] constexpr auto alternate() const noexcept{
        return fields().alternate;
    }

    __attribute__((always_inline))
    [[nodiscard]] constexpr auto precision() const noexcept{
        return fields().precision;
    }
    
    __attribute__((always_inline))
    [[nodiscard]] constexpr auto zero_padding_flag() const noexcept{
        return fields().zero_padding_flag;
    }

    __attribute__((always_inline))
    [[nodiscard]] constexpr auto pad_char() const noexcept{
        return fields().pad_char;
    }
    
    __attribute__((always_inline))
    [[nodiscard]] constexpr auto upper() const noexcept{
        return fields().upper;
    }
    
    __attribute__((always_inline))
    [[nodiscard]] constexpr auto sign_kind() const noexcept{
        return fields().sign_kind;
    }
    
    __attribute__((always_inline))
    [[nodiscard]] constexpr auto align_kind() const noexcept{
        return fields().align_kind;
    }

    __attribute__((always_inline))
    static constexpr Self from_default() noexcept {
        return std::bit_cast<Self>(Bits(0));
    }

    [[nodiscard]] constexpr const char* parse_own_specified(
        this Self & self, 
        const char * __restrict begin, 
        const size_t length
    ) noexcept {
        const auto end = begin + length;
        const char* __restrict cursor = begin;
        Fields fields = Fields::from_default();

        // Step 1: Parse [[fill]align]
        if (cursor + 1 < end) {
            Alignment::try_from_char(*(cursor + 1)).inspect([&](auto align) {
                fields.pad_char = *cursor;
                fields.align_kind = align.kind;
                cursor += 2;
            });
        }

        // If no fill+align found, check for align-only
        if (fields.align_kind == Alignment::Kind::NotSet and cursor < end) {
            Alignment::try_from_char(*cursor).inspect([&](auto align) {
                fields.align_kind = align.kind;
                cursor += 1;
            });
        }

        // Step 2: Parse [sign]
        if (cursor < end) {
            Signment::try_from_char(*cursor).inspect([&](auto slgn) {
                fields.sign_kind = slgn.kind;
                cursor += 1;
            });
        }

        // Step 3: Parse [#] flag
        if (cursor < end and *cursor == '#') {
            fields.alternate = true;
            cursor += 1;
        }

        // Step 4: Parse [0] flag
        if (cursor < end and *cursor == '0') {
            fields.zero_padding_flag = true;
            cursor += 1;
        }

        // Step 5: Parse [width]
        while (cursor < end) {
            const char chr = *cursor;
            if(chr < '0' || chr > '9') break;
            fields.width = fields.width * 10 + (chr - '0');
            cursor += 1;
        }

        if(cursor < end and *cursor == '.'){
            cursor++;
            uint8_t prec = 0;
            while(cursor < end and *cursor >= '0' and *cursor <= '9'){
                prec = prec * 10 + (*cursor - '0');
                cursor++;
            }
            fields.precision = prec;
        }

        self.fields_ = fields;

        return cursor;
    }


    //返回编码后的游标位置，可用空间不足返回nullptr
    constexpr char * serialize_minimize_str(
        this const Self & self, 
        char * __restrict begin, 
        const size_t capacity
    ) noexcept {
        char * __restrict cursor = begin;
        const char * __restrict const end = begin + capacity;

        // 小工具：写入一个字符，失败返回 false
        auto put = [&](char c) -> bool {
            if (cursor >= end) return false;
            *cursor++ = c;
            return true;
        };

        // 小工具：写入一个非负整数（十进制），失败返回 false
        auto put_uint = [&](size_t value) -> bool {
            char buf[20];
            size_t n = 0;
            if (value == 0) {
                buf[n++] = '0';
            } else {
                while (value > 0) {
                    buf[n++] = static_cast<char>('0' + (value % 10));
                    value /= 10;
                }
            }
            // 逆序写出
            while (n > 0) {
                if (!put(buf[--n])) return false;
            }
            return true;
        };

        const auto & f = self.fields_;

        // Step 1: [fill]align
        // 只有当 align 被设置时才需要输出；fill 只有在非默认（空格）时才需要输出
        if (f.align_kind != Alignment::Kind::NotSet) {
            // 若填充字符不是默认空格，则必须先写填充字符
            if (f.pad_char != ' ') {
                if (!put(f.pad_char)) return nullptr;
            }
            if (!put(Alignment::conv_char(f.align_kind))) return nullptr;
        }

        // Step 2: [sign]
        if (f.sign_kind != Signment::Kind::NegativeOnly) {
            if (!put(Signment::conv_char(f.sign_kind))) return nullptr;
        }

        // Step 3: [#]
        if (f.alternate) {
            if (!put('#')) return nullptr;
        }

        // Step 4: [0]
        if (f.zero_padding_flag) {
            if (!put('0')) return nullptr;
        }

        // Step 5: [width]
        if (f.width > 0) {
            if (!put_uint(static_cast<size_t>(f.width))) return nullptr;
        }

        // Step 6: [.precision]
        if (f.precision != 0) {
            if (!put('.')) return nullptr;
            if (!put_uint(static_cast<size_t>(f.precision))) return nullptr;
        }

        return cursor;
    }

    static constexpr Self from_str(std::string_view str){
        auto self = from_default();
        (void)self.parse_own_specified(str.begin(), str.size());
        return self;
    }

    static constexpr std::pair<Self, char> from_typed_str(std::string_view str){
        auto self = from_default();
        char type = '\0';
        const auto end = str.end();
        auto cursor = str.begin();
        cursor = self.parse_own_specified(cursor, str.size());
        if(cursor != end) type = *cursor;
        return {self, type};
    }
};

static_assert(CommonSpecifier::from_str("<").align_kind() == Alignment::Kind::Left);
static_assert(CommonSpecifier::from_str(">").align_kind() == Alignment::Kind::Right);


}



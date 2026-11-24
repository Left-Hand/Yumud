#pragma once

#include "core/string/view/string_view.hpp"

namespace ymd::fmt{


enum class [[nodiscard]] TokenKind : uint8_t {
    Literal,    // 裸字面量
    // BraceBegin,
    // Rank,
    // Colon,
    // Specifier,
    Brace,
    Unknown,    // 无法识别 / 非法
    End
};

struct [[nodiscard]] Token final {
    TokenKind kind;
    StringView lexeme;
};


// "your name is {2:^16}, you are {1:>6} years old"
// => [
// {Literal, "your name is"}
// {BraceBegin, "{"}
// {Rank, "2"}
// {Colon, ":"}
// {Specifier, "^16"}
// {Literal, ", you are "}
// {BraceBegin, "{"}
// {Rank, "1"}
// {Colon, ":"}
// {Specifier, ">6"}
// {Literal, " years old"}
// {End, ""}
// ]

class [[nodiscard]] Lexer final {
public:
    const char* cursor_;
    const char* end_;

    static constexpr Lexer from_raw_str(StringView str){
        return Lexer{.cursor_ = str.data(), .end_ = str.end()};
    }


    constexpr bool has_next() const { return cursor_ < end_; }

    constexpr Token next() {
        // skip_whitespace();
        if (!has_next()) {
            __builtin_trap();
        }

        const char c = *cursor_;
        switch(c){
            // case ':':{
            //     auto start = cursor_;
            //     ++cursor_;
            //     return Token{TokenKind::Colon, StringView(start, cursor_)};
            // }
            case '{':{
                return advance_brace();
            }
            default:
                return scan_literal();
        }
    }

private:


    // 裸字面量/选项的公共结束条件
    constexpr bool is_delim(char c) const {
        return c == '\t' || c == '\r' || c == '\n' || c == ':' || c == '"' || c == '{';
    }


    constexpr Token scan_literal() {
        auto start = cursor_;
        while (cursor_ < end_ and !is_delim(*cursor_)) {
            ++cursor_;
        }
        if (start == cursor_) {
            // 不应发生：调用前已排除所有分隔符
            return Token{TokenKind::Unknown, StringView(start, cursor_)};
        }
        return Token{TokenKind::Literal, StringView(start, cursor_)};
    }

    constexpr Token advance_brace() {
        auto start = cursor_;  // 含开引号
        ++cursor_;             // 跳过开引号

        while (cursor_ < end_) {
            char c = *cursor_;
            if (c == '\\' and cursor_ + 1 < end_) {
                cursor_ += 2;
                continue;
            }
            if (c == '}') {
                ++cursor_;  // 跳过闭引号
                // lexeme 含引号，content 由调用方按需截取
                return Token{TokenKind::Brace, StringView(start, cursor_)};
            }
            if ((c == '\n' || c == '\r')) {
                // 单行字符串遇到换行：未闭合
                return Token{TokenKind::Unknown, StringView(start, cursor_)};
            }
            ++cursor_;
        }
        // EOF 仍未闭合
        return Token{TokenKind::Unknown, StringView(start, cursor_)};
    }
};

}
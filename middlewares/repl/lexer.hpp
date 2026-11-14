#include "core/string/view/string_view.hpp"
#include "core/utils/scope_guard.hpp"

namespace ymd::str {

enum class [[nodiscard]] TokenKind : uint8_t {
    Specific,   // -v, --help
    Equals,     // =
    Colon,      // :
    Literal,    // 裸字面量
    String,     // 引号字符串
    Unknown,    // 无法识别 / 非法
};

struct [[nodiscard]] Token final {
    TokenKind kind;
    StringView lexeme;
};

struct [[nodiscard]] StringLexSpecifier final {
    char quote;
    bool allow_escape;
    bool allow_multiline;

    static constexpr StringLexSpecifier from_default() {
        return {
            .quote = '"',
            .allow_escape = true,
            .allow_multiline = true
        };
    }
};

class [[nodiscard]] Lexer final {
public:
    const char* cursor_;
    const char* end_;

    static constexpr Lexer from_raw_str(StringView str){
        return Lexer{.cursor_ = str.data(), .end_ = str.end()};
    }

    static constexpr Lexer from_trimmed_str(StringView str){
        return from_raw_str(str.trim());
    }

    constexpr bool has_next() const { return cursor_ < end_; }

    constexpr Token next() {
        skip_whitespace();
        if (!has_next()) {
            __builtin_trap();
        }

        const char c = *cursor_;
        switch(c){
            case '-':
                return scan_specific();
            case '=':{
                auto start = cursor_;
                ++cursor_;
                return Token{TokenKind::Equals, StringView(start, cursor_)};
            }
            case ':':{
                auto start = cursor_;
                ++cursor_;
                return Token{TokenKind::Colon, StringView(start, cursor_)};
            }
            case '"':{
                return advance_string(StringLexSpecifier::from_default());
            }
            default:
                return scan_literal();
        }
    }

private:


    constexpr void skip_whitespace() {
        while (cursor_ < end_ and StringView::is_ascii_whitespace(*cursor_)) {
            ++cursor_;
        }
    }

    // 裸字面量/选项的公共结束条件
    constexpr bool is_delim(char c) const {
        return c == ' ' || c == '\t' || c == '\r' || c == '\n'
            || c == '=' || c == ':' || c == '"';
    }

    constexpr Token scan_specific() {
        auto start = cursor_;
        ++cursor_;  // 吃掉前导 '-'
        if (cursor_ >= end_ || is_delim(*cursor_)) {
            // 单独的 '-'，不是合法选项
            return Token{TokenKind::Unknown, StringView(start, cursor_)};
        }
        while (cursor_ < end_ and !is_delim(*cursor_)) {
            ++cursor_;
        }
        return Token{TokenKind::Specific, StringView(start, cursor_)};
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

    constexpr Token advance_string(const StringLexSpecifier& spec) {
        auto start = cursor_;  // 含开引号
        ++cursor_;             // 跳过开引号

        while (cursor_ < end_) {
            char c = *cursor_;
            if (spec.allow_escape and c == '\\' and cursor_ + 1 < end_) {
                cursor_ += 2;
                continue;
            }
            if (c == spec.quote) {
                ++cursor_;  // 跳过闭引号
                // lexeme 含引号，content 由调用方按需截取
                return Token{TokenKind::String, StringView(start, cursor_)};
            }
            if (!spec.allow_multiline and (c == '\n' || c == '\r')) {
                // 单行字符串遇到换行：未闭合
                return Token{TokenKind::Unknown, StringView(start, cursor_)};
            }
            ++cursor_;
        }
        // EOF 仍未闭合
        return Token{TokenKind::Unknown, StringView(start, cursor_)};
    }
};


} // namespace ymd::str
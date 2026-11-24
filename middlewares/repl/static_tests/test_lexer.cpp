#include "../lexer.hpp"


using namespace ymd::str;

namespace{


static constexpr auto count_toks(Lexer && lexer) -> size_t{
    size_t n = 0;
    while(true){
        if(lexer.has_next()){
            std::ignore = lexer.next();
            n++;
        }else{
            break;
        }
    }
    return n;
}
static constexpr auto get_nth(Lexer && lexer, const size_t n) -> Token{
    for(size_t i = 0; i < n; i++){
        (void)lexer.next();
    }
    return lexer.next();
};


#define NTH_TOK(s, n) get_nth(Lexer::from_trimmed_str(s), n)
#define COUNT_TOKS(s) count_toks(Lexer::from_trimmed_str(s))

[[maybe_unused]] static void test_lexer(){
    {
        // 空字符串
        static constexpr std::string_view s = "\"\"";
        static_assert(COUNT_TOKS(s) == 1);
        static constexpr auto tok = NTH_TOK(s, 0);
        static_assert(tok.kind == TokenKind::String);
        static_assert(tok.lexeme.size() == 2);       // 两个引号
    }

    {
        // 字符串内含 = : 和空白，都不应切断
        static constexpr std::string_view s = "\"a=b:c d\"";
        static constexpr auto tok = NTH_TOK(s, 0);
        static_assert(tok.kind == TokenKind::String);
        static_assert(tok.lexeme == "\"a=b:c d\"");
    }

    {
        // 转义引号不应提前闭合
        static constexpr std::string_view s = "\"a\\\"b\"";
        static constexpr auto tok = NTH_TOK(s, 0);
        static_assert(tok.kind == TokenKind::String);
        static_assert(tok.lexeme == "\"a\\\"b\"");
        static_assert(COUNT_TOKS(s) == 1);
    }

    {
        // 未闭合字符串 -> Unknown，且不越界
        static constexpr std::string_view s = "\"abc";
        static constexpr auto tok = NTH_TOK(s, 0);
        static_assert(tok.kind == TokenKind::Unknown);
    }

    {
        static constexpr std::string_view s = "\"ab\ncd\"";
        static constexpr auto tok = NTH_TOK(s, 0);
        static_assert(tok.kind == TokenKind::String);
        static_assert(tok.lexeme == s);
    }

    {
        // Literal 后紧跟引号：引号不能被吞进 Literal
        static constexpr std::string_view s = "abc\"def\"";
        static_assert(COUNT_TOKS(s) == 2);

        static constexpr auto tok0 = NTH_TOK(s, 0);
        static_assert(tok0.kind == TokenKind::Literal);
        static_assert(tok0.lexeme == "abc");

        static constexpr auto tok1 = NTH_TOK(s, 1);
        static_assert(tok1.kind == TokenKind::String);
        static_assert(tok1.lexeme == "\"def\"");
    }

    {
        // '=' 和 ':' 紧贴 Literal，应切开
        static constexpr std::string_view s = "a=b:c";
        static_assert(COUNT_TOKS(s) == 5);

        static_assert(NTH_TOK(s, 0).kind == TokenKind::Literal);
        static_assert(NTH_TOK(s, 0).lexeme == "a");
        static_assert(NTH_TOK(s, 1).kind == TokenKind::Equals);
        static_assert(NTH_TOK(s, 1).lexeme == "=");
        static_assert(NTH_TOK(s, 2).kind == TokenKind::Literal);
        static_assert(NTH_TOK(s, 2).lexeme == "b");
        static_assert(NTH_TOK(s, 3).kind == TokenKind::Colon);
        static_assert(NTH_TOK(s, 3).lexeme == ":");
        static_assert(NTH_TOK(s, 4).kind == TokenKind::Literal);
        static_assert(NTH_TOK(s, 4).lexeme == "c");
    }

    {
        // 纯空白 -> 无 token（COUNT_TOKS 为 0）
        static constexpr std::string_view s = "   \t\r\n  ";
        static_assert(COUNT_TOKS(s) == 0);
    }

    {
        // 前后空白不影响 token
        static constexpr std::string_view s = "  a  =  b  ";
        static_assert(COUNT_TOKS(s) == 3);
        static_assert(NTH_TOK(s, 0).lexeme == "a");
        static_assert(NTH_TOK(s, 1).kind == TokenKind::Equals);
        static_assert(NTH_TOK(s, 2).lexeme == "b");
    }

    {
        static constexpr std::string_view s = "filter";
        static constexpr auto tok = NTH_TOK(s, 0);
        static_assert(tok.kind == TokenKind::Literal);
        static_assert(tok.lexeme == s);
    }

    {
        static constexpr std::array s_buf = {'"', 'f', 'i', '\\', '"', 'v', 'e', '"'};
        static constexpr auto s = std::string_view{s_buf.begin(), s_buf.end()};
        static constexpr auto tok = NTH_TOK(s, 0);
        static_assert(tok.kind == TokenKind::String);
        static_assert(tok.lexeme == s);
        static_assert(tok.lexeme.length() == 8);
        static_assert(tok.lexeme[0] == '"');
        static_assert(tok.lexeme[1] == 'f');
        static_assert(tok.lexeme[2] == 'i');
        static_assert(tok.lexeme[3] == '\\');
        static_assert(tok.lexeme[4] == '"');
    }


    {
        static constexpr std::string_view s = "  --filter  ";
        static constexpr auto tok = NTH_TOK(s, 0);
        // lexeme.data() 指向 s 内部
        static_assert(tok.kind == TokenKind::Specific);
        static_assert(tok.lexeme.data() == s.data() + 2);
        static_assert(tok.lexeme.size() == 8);
    }

    {
        static constexpr std::string_view s = "--out=a:b \"x y\" tail";
        static_assert(COUNT_TOKS(s) == 7);

        static_assert(NTH_TOK(s, 0).kind == TokenKind::Specific);
        static_assert(NTH_TOK(s, 0).lexeme == "--out");
        static_assert(NTH_TOK(s, 1).kind == TokenKind::Equals);
        static_assert(NTH_TOK(s, 2).kind == TokenKind::Literal);
        static_assert(NTH_TOK(s, 2).lexeme == "a");

        static_assert(NTH_TOK(s, 3).kind == TokenKind::Colon);
        static_assert(NTH_TOK(s, 4).lexeme == "b");
        static_assert(NTH_TOK(s, 5).kind == TokenKind::String);
        static_assert(NTH_TOK(s, 6).kind == TokenKind::Literal);
        static_assert(NTH_TOK(s, 6).lexeme == "tail");

    }
}
}


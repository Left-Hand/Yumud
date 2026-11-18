#include "../fmt_lexer.hpp"


using namespace ymd::fmt;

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


#define NTH_TOK(s, n) get_nth(Lexer::from_raw_str(s), n)
#define COUNT_TOKS(s) count_toks(Lexer::from_raw_str(s))

[[maybe_unused]] static void test_lexer(){
    {
        // 空字符串
        static constexpr std::string_view s = "your name is {2:^16}, you are {1:>6} years old";
        static_assert(COUNT_TOKS(s) == 5);
        static_assert(NTH_TOK(s, 0).kind == TokenKind::Literal);
        static_assert(NTH_TOK(s, 0).lexeme == "your name is ");
        static_assert(NTH_TOK(s, 0).lexeme.length() == 13);
        static_assert(NTH_TOK(s, 1).kind == TokenKind::Brace);
        static_assert(NTH_TOK(s, 1).lexeme == "{2:^16}");
        static_assert(NTH_TOK(s, 2).lexeme == ", you are ");
        static_assert(NTH_TOK(s, 3).lexeme == "{1:>6}");
        static_assert(NTH_TOK(s, 4).lexeme == " years old");
    }

}
}


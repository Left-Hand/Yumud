#include "../thrifty_string.hpp"


using namespace ymd;

namespace {
using ThriftyString8 = ThriftyInlineString<8>;


[[maybe_unused]] static void test_thrifty_string(){

    {
        static constexpr auto STRING_HELLO = ThriftyString8::try_from_sv("hello").unwrap();
        static_assert(STRING_HELLO.view()[0] == 'h');
        static_assert(STRING_HELLO.view()[1] == 'e');
        static_assert(STRING_HELLO.view()[2] == 'l');
        static_assert(STRING_HELLO.view()[3] == 'l');
        static_assert(STRING_HELLO.view()[4] == 'o');
    }
}
}


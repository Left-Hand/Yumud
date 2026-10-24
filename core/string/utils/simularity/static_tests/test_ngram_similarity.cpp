#include "../ngram.hpp"

using namespace ymd;
using namespace ymd::str;

namespace{

[[maybe_unused]] static void test_ngram_similarity(){
    {
        static constexpr auto str1 = StringView("");
        static constexpr auto str2 = StringView("");
        static constexpr auto distance = (float)ngram_similarity(str1, str2);
        static_assert(distance == 1.0f);
    }

    {
        static constexpr auto str1 = StringView("apple");
        static constexpr auto str2 = StringView("penapple");
        static constexpr auto distance = (float)ngram_similarity(str1, str2);
        static_assert(distance > 0.7);
    }

    {
        static constexpr auto similarity = (float)ngram_similarity("add", "add2");
        static constexpr auto similarity2 = (float)ngram_similarity("add", "adopt");
        static_assert(similarity > similarity2);
    }

    {
        static constexpr auto similarity = (float)ngram_similarity("i love rusty", "i love rust");
        static constexpr auto similarity2 = (float)ngram_similarity("i love code", "i love cpp");
        static_assert(similarity > similarity2);
    }
}


}
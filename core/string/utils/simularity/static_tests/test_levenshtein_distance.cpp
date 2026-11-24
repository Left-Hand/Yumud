#include "../levenshtein_distance.hpp"

using namespace ymd;
using namespace ymd::str;

namespace{

[[maybe_unused]] static void test_levenshtein_distance(){
    {
        static constexpr auto str1 = StringView("kitten");
        static constexpr auto str2 = StringView("sitting");
        static constexpr auto distance = levenshtein_distance(str1, str2);
        static_assert(distance == 3);
    }

    {
        static constexpr auto str1 = StringView("");
        static constexpr auto str2 = StringView("");
        static constexpr auto distance = levenshtein_distance(str1, str2);
        static_assert(distance == 0);
    }

    {
        static constexpr auto str1 = StringView("");
        static constexpr auto str2 = StringView("sitting");
        static constexpr auto distance = levenshtein_distance(str1, str2);
        static_assert(distance == 7);
    }

    {
        static constexpr auto str1 = StringView("sitting");
        static constexpr auto str2 = StringView("");
        static constexpr auto distance = levenshtein_distance(str1, str2);
        static_assert(distance == 7);
    }

    {
        static constexpr auto str1 = StringView("apple");
        static constexpr auto str2 = StringView("penapple");
        static constexpr auto distance = levenshtein_distance(str1, str2);
        static_assert(distance == 3);
    }
}

}
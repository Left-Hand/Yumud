#include "../simhash.hpp"

using namespace ymd;
using namespace ymd::str;

namespace{


[[maybe_unused]] static void test_simhash(){
    {
        static constexpr auto str1 = StringView("apple");
        static constexpr auto str2 = StringView("apple");
        static constexpr auto similarity = simhash_similarity(str1, str2);
        static_assert(similarity == 1);
    }

    {
        static constexpr auto str1 = StringView("apple");
        static constexpr auto str2 = StringView("penapple");
        static constexpr auto similarity = simhash_similarity(str1, str2);
        static_assert(similarity > 0.9f);
    }

    {
        static constexpr auto str1 = StringView("pig");
        static constexpr auto str2 = StringView("duck");
        static constexpr auto similarity = simhash_similarity(str1, str2);
        static_assert(similarity < 0.9f);
    }

    {
        static constexpr auto similarity = simhash_similarity("add", "add2");
        static constexpr auto similarity2 = simhash_similarity("add", "add9");
        static_assert(similarity > similarity2);
    }
}
}
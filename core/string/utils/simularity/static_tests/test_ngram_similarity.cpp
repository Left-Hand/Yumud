#include "../ngram.hpp"

using namespace ymd;
using namespace ymd::str;


template<typename T>
static constexpr float fraction_to_float(const T frac){
    return static_cast<float>(frac.num) / static_cast<float>(frac.num);
}

namespace{

[[maybe_unused]] static void test_ngram_similarity(){
    {
        static constexpr auto str1 = StringView("");
        static constexpr auto str2 = StringView("");
        static constexpr auto distance = fraction_to_float(ngram_similarity(str1, str2));
        static_assert(distance == 1.0f);
    }

    {
        static constexpr auto str1 = StringView("apple");
        static constexpr auto str2 = StringView("penapple");
        static constexpr auto distance = fraction_to_float(ngram_similarity(str1, str2));
        static_assert(distance > 0.7);
    }


}


}
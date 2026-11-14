#include "../script_primitive.hpp"

using namespace ymd;
using namespace ymd::script;

struct StringSliceProvider{
    std::span<const StringView> strings;
    size_t ind;

    constexpr bool has_next() const {return ind < strings.size();}
    constexpr StringView next(){return strings[ind++];}

    static constexpr StringSliceProvider from(
        std::span<const StringView> strings
    ){
        return StringSliceProvider{.strings = strings, .ind = 0};
    }
};


template<typename T>
static constexpr T _abs(T x){
    return x < 0 ? -x : x;
}

[[maybe_unused]] static void test_params_parse(){

    #define TEST_CASE(...)\
    static constexpr auto result = [&]{\
        auto tp = StringSliceProvider::from(std::span(strings));\
        std::tuple<__VA_ARGS__> tup;\
        if(const auto res = convert_params_to_tuple(tup, tp);\
            res.is_err()) __builtin_unreachable();\
        return tup;\
    }();\

    {

        static constexpr StringView strings[] = {"114", "514"};
        TEST_CASE(int, int)

        static_assert(std::get<0>(result) == 114);
        static_assert(std::get<1>(result) == 514);
    }

    {

        static constexpr StringView strings[] = {"1919"};
        TEST_CASE(int)

        static_assert(std::get<0>(result) == 1919);
    }

    {
        static constexpr StringView strings[] = {"1919", "19.19"};
        TEST_CASE(int, iq16)

        static_assert(std::get<0>(result) == 1919);
        static_assert(_abs(static_cast<float>(std::get<1>(result)) - 19.19) < 1e-4);
    }
}

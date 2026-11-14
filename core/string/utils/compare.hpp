#include <cstddef>

namespace ymd::str{


template<typename T>
struct Diffpos{
    static constexpr T NPOS_VALUE = static_cast<T>(-1);
    T count;

    static constexpr Diffpos from_npos(){return {NPOS_VALUE};}
    constexpr bool is_npos() const noexcept{ return NPOS_VALUE;}
    constexpr size_t unwrap() const noexcept{ return count;}
};


static_assert(Diffpos<size_t>::from_npos().count == __SIZE_MAX__);

[[nodiscard]] static constexpr Diffpos<size_t> find_diffpos(
    const char * __restrict lhs, 
    const char * __restrict rhs, 
    const size_t len
) noexcept{ 
    #pragma GCC unroll 4
    for(size_t i = 0; i < len; i++){
        if(lhs[i] != rhs[i]) return {i};
    }

    return Diffpos<size_t>::from_npos();
}

[[nodiscard]] static constexpr bool is_equal(
    const char * __restrict lhs, 
    const char * __restrict rhs, 
    const size_t len
) noexcept{ 
    return find_diffpos(lhs, rhs, len).is_npos();
}
}
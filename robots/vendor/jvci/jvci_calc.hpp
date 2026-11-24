
#pragma once

#include "jvci_common.hpp"

namespace ymd::robots::jvci{



namespace utils{
static constexpr iq16 degree001_to_turns(const int32_t bits){
    constexpr uint32_t S = 32;
    constexpr int64_t M = static_cast<int64_t>(((1ULL << (16 + S)) + 36000 - 1) / 36000);
    
    const int64_t product = static_cast<int64_t>(bits) * M;
    const int32_t turns_bits = static_cast<int32_t>(product >> S);
    
    return iq16::from_bits(turns_bits);
}

static constexpr int32_t turns_to_degree001(const iq16 turns){
    const int32_t turns_bits = turns.to_bits();
    const int32_t degree001 = static_cast<int32_t>((static_cast<int64_t>(turns_bits) * (36000LL << 16)) >> 32);
    return degree001;
}


template<typename T, uint32_t SCALE>
struct mul;

template<std::floating_point T, uint32_t SCALE>
struct mul<T, SCALE>{
    static constexpr int32_t calc(const T x){
        return static_cast<int32_t>(x * SCALE);
    }
};

template<size_t Q>
struct mul<math::fixed<Q, int32_t>, 100u>{
    static constexpr int32_t calc(const math::fixed<Q, int32_t> x){
        constexpr int32_t FACTOR = 100 * (1u << (32 - x.NUM_Q));
        return static_cast<int32_t>(
            (int64_t(x.to_bits()) * FACTOR) >> 32
        );
    }
};

template<size_t Q>
struct mul<math::fixed<Q, int32_t>, 6000u>{
    static constexpr int32_t calc(const math::fixed<Q, int32_t> x){
        constexpr int32_t FACTOR = 60 * 100 * (1u << (32 - x.NUM_Q));
        return static_cast<int32_t>(
            (int64_t(x.to_bits()) * FACTOR) >> 32
        );
    }
};


template<typename Meta, typename T>
static constexpr int32_t bounded_encode(T x){
    if constexpr(std::is_floating_point_v<T>){
        constexpr T min = static_cast<T>((Meta::MIN_VALUE));

        constexpr T max = static_cast<T>((Meta::MAX_VALUE));

        x = std::clamp(x, min, max);
    }else{
        constexpr T min = static_cast<T>(std::max(
            static_cast<double>(std::numeric_limits<T>::min()), 
            static_cast<double>(Meta::MIN_VALUE)
        ));
    
        constexpr T max = static_cast<T>(std::min(
            static_cast<double>(std::numeric_limits<T>::max()), 
            static_cast<double>(Meta::MAX_VALUE)
        ));

        x = std::clamp(x, min, max);
    }


    int32_t bits = utils::mul<T, Meta::RATIO>::calc(x);
    return bits;
}

template<typename T, uint32_t SCALE>
struct div;

template<>
struct div<iq16, 100>{
    static constexpr iq16 calc(int32_t bits){
        constexpr int32_t FACTOR = int32_t(0.01 * (1ull << 32));
        return iq16::from_bits((int64_t(bits) * FACTOR) >> 16);
    }
};

template<uint32_t SCALE>
struct div<float, SCALE>{
    static constexpr float INV_SCALE = 1.0f / SCALE;
    static constexpr float calc(int32_t bits){
        return static_cast<float>(bits) * INV_SCALE;
    }
};


template<typename Meta, typename T>
static constexpr T bounded_decode(int32_t x){
    return div<T, Meta::RATIO>::calc(x);
}


}

}
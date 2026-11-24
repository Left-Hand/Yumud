#pragma once



#include "core/math/float/fp32.hpp"

namespace ymd::robots::moteus::convert{


static constexpr int32_t fp32_to_i32(const math::fp32 value){
    return static_cast<int32_t>(static_cast<float>(value));
}


static constexpr math::fp32 i32_to_fp32(const int32_t value){
    return static_cast<math::fp32>(static_cast<float>(value));
}

static constexpr math::fp32 fp32_div(const math::fp32 dividend, const math::fp32 divisor){
    return static_cast<math::fp32>(static_cast<float>(dividend) / static_cast<float>(divisor));
}

}
#pragma once

#include <cmath>


namespace math_port{

static constexpr float pow2(float x){
    return std::powf(2.0f, x);
}

static constexpr float sqrt(float x){
    return std::sqrtf(x);
}
}
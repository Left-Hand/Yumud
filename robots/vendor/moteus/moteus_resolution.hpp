
#pragma once


#include <cstdint>
#include <cstddef>
#include "core/utils/Option.hpp"

namespace ymd::robots::moteus{

enum class ResolutionKind:uint8_t{
    Int8 = 0,
    Int16,
    Int32,
    Fp32,
    // Ignore,
};

struct Resolution final{
    using Self = Resolution;
    using Kind = ResolutionKind;

    [[nodiscard]] constexpr bool operator ==(const Self &) const noexcept = default;
    
    [[nodiscard]] constexpr size_t length() const noexcept {
        switch (kind){
            case Kind::Int8: return 1;
            case Kind::Int16: return 2;
            case Kind::Int32: return 4;
            case Kind::Fp32: return 4;
            // case Kind::Ignore: return 0;
        }
        return 0;
    }

    // [[nodiscard]] constexpr uint8_t type_code() const noexcept {
    //     switch (kind){
    //         case Kind::Int8: return 0x00;
    //         case Kind::Int16: return 0x04;
    //         case Kind::Int32: return 0x08;
    //         case Kind::Fp32: return 0x0c;
    //         // case Kind::Ignore: return 0;
    //     }
    //     return 0;
    // }

    // [[nodiscard]] constexpr Option<Self> from_type_code(const uint8_t b) const noexcept {
    //     switch (b){
    //         case 0x00: return Some(Self{Kind::Int8}); 
    //         case 0x04: return Some(Self{Kind::Int16}); 
    //         case 0x08: return Some(Self{Kind::Int32}); 
    //         case 0x0c: return Some(Self{Kind::Fp32}); 
    //     }
    //     return None;
    // }

    [[nodiscard]] constexpr int32_t nan_representer() const noexcept {
        switch (kind){
            case Kind::Int8: return -128;
            case Kind::Int16: return -32768;
            case Kind::Int32: return std::numeric_limits<int32_t>::min();
            case Kind::Fp32: return 0; // NaN represented differently
            // case Kind::Ignore: return 0;
        }
        return 0;
    }

    [[nodiscard]] constexpr int32_t max_representer() const noexcept {
        switch (kind){
            case Kind::Int8: return 127;
            case Kind::Int16: return 32767;
            case Kind::Int32: return std::numeric_limits<int32_t>::max();
            case Kind::Fp32: return 0; // NaN represented differently
            // case Kind::Ignore: return 0;
        }
        return 0;
    }


    Kind kind;

    using enum Kind;
};


static constexpr auto RESOLUTION_INT8         = Resolution(Resolution::Int8);
static constexpr auto RESOLUTION_INT16        = Resolution(Resolution::Int16);
static constexpr auto RESOLUTION_INT32        = Resolution(Resolution::Int32);
static constexpr auto RESOLUTION_FP32         = Resolution(Resolution::Fp32);
// static constexpr auto RESOLUTION_IGNORE       = Resolution(Resolution::Ignore);

}
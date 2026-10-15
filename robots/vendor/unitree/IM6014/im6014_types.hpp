#pragma once

#include <cstdint>
#include <span>

#include "core/utils/Result.hpp"
#include "core/utils/strong_flag.hpp"

namespace ymd::robots::unitree::im6014{

struct [[nodiscard]] StatusCode final{
    uint8_t id:4;
    uint8_t status:3;
    uint8_t timeout:1;
};

struct [[nodiscard]] TorqueCode final{
    using Self = TorqueCode;
    int16_t bits;

    static constexpr Self zero(){
        return Self{0};
    }

};



struct [[nodiscard]] X2Code final{
    using Self = X2Code;
    int16_t bits;


    static constexpr Self zero(){
        return Self{0};
    }
};



struct [[nodiscard]] X1Code final{
    using Self = X1Code;
    int32_t bits;


    static constexpr Self zero(){
        return Self{0};
    }
};


struct [[nodiscard]] KpCode final{
    using Self = KpCode;
    uint16_t bits;


    static constexpr Self zero(){
        return Self{0};
    }
};


struct [[nodiscard]] KdCode final{
    using Self = KdCode;
    uint16_t bits;


    static constexpr Self zero(){
        return Self{0};
    }
};



struct [[nodiscard]] FaultFlags:public StrongFlag32Base<FaultFlags>{
    using Self = FaultFlags;
    using Super = StrongFlag32Base<FaultFlags>;
};



// static inline constexpr auto FAULTFLAG_             = FaultFlags::from_bits(0x00000001);
// static inline constexpr auto FAULTFLAG_             = FaultFlags::from_bits(0x00000002);
// static inline constexpr auto FAULTFLAG_             = FaultFlags::from_bits(0x00000004);
// static inline constexpr auto FAULTFLAG_              = FaultFlags::from_bits(0x00000040);
// static inline constexpr auto FAULTFLAG_             = FaultFlags::from_bits(0x00000100);
// static inline constexpr auto FAULTFLAG_              = FaultFlags::from_bits(0x00000200);
// static inline constexpr auto FAULTFLAG_             = FaultFlags::from_bits(0x00000400);
// static inline constexpr auto FAULTFLAG_            = FaultFlags::from_bits(0x00000800);
// static inline constexpr auto FAULTFLAG_           = FaultFlags::from_bits(0x00001000);


}
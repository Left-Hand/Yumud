#pragma once

#include "core/math/float/fp16.hpp"
#include "core/utils/bytes/buffer_cursor.hpp"
#include "core/utils/Result.hpp"

// https://github.com/pollen-robotics/microduck/blob/main/duck-control/src/imu.rs

// #include ""
namespace ymd::robots::microduck{
// using namespace ymd::robots::



struct [[nodiscard]] GyroCode final{
    using Self = GyroCode;


    int16_t bits;

    [[nodiscard]] constexpr bool is_zero() const noexcept{
        return bits == 0;
    }

    static constexpr Self from_radians(const float x) noexcept {
        const auto bits = pack_gyro_radians(x);
        return Self{bits};
    }
    
    static constexpr float FACTOR = 0.1f;
    static constexpr float INV_FACTOR = 1.0f / FACTOR;

    [[nodiscard]] static constexpr int16_t pack_gyro_radians(const float x) noexcept {
        int32_t bits = (x * FACTOR);
        constexpr int32_t MIN_BVALUE = std::numeric_limits<int16_t>::min();
        constexpr int32_t MAX_BVALUE = std::numeric_limits<int16_t>::max();

        if(bits > MAX_BVALUE) bits = MAX_BVALUE;
        else if(bits < MIN_BVALUE) bits = MIN_BVALUE;

        return int16_t(bits);
    }

    [[nodiscard]] static constexpr float unpack_gyro_bits(const int16_t bits) noexcept {
        return static_cast<float>(bits) * INV_FACTOR;
    } 

};

struct [[nodiscard]] NestQuat final{
    using Self = NestQuat;

    math::fp16 x, y, z;

    static constexpr auto FP16_ZERO = math::fp16::zero();

    static constexpr Self zero(){
        return Self{FP16_ZERO, FP16_ZERO, FP16_ZERO};
    }
};



struct [[nodiscard]] ImuBlockExtension final{
    static constexpr size_t LENGTH = 6 + 1 + 1;

    struct {
        int16_t x, y, z;

        constexpr uint8_t * encode_bytes(uint8_t * __restrict buf) const noexcept {
            auto cursor = buf;
            cursor = u8ptr_push_u16le(cursor, x);
            cursor = u8ptr_push_u16le(cursor, y);
            cursor = u8ptr_push_u16le(cursor, z);
        }

    } raw_acc;

    uint8_t sample_counter;

    struct [[nodiscard]] StatusFlag final{
        uint8_t fusion_valid : 1;
        uint8_t error : 1;

        [[nodiscard]] constexpr uint8_t to_u8() const noexcept{
            return std::bit_cast<uint8_t>(*this);
        }
    };

    StatusFlag status_flag;

    constexpr std::array<uint8_t, LENGTH> to_bytes() const noexcept{
        auto & self = *this;
        std::array<uint8_t, LENGTH> r;
        auto cursor = r.data();
        cursor = self.raw_acc.encode_bytes(cursor);
        cursor = u8ptr_push_u8le(cursor, sample_counter);
        cursor = u8ptr_push_u8le(cursor, status_flag.to_u8());
        return r;
    }

    template<typename Serializer>
    constexpr Result<void, typename Serializer::Error> 
    serialize(Serializer & srz) const noexcept {
        auto & self = *this;

        auto buf = self.to_bytes();

        if(const auto res = srz.push_bytes(std::span(buf)); 
            res.is_err()) return Err(res.unwrap_err());


        return Ok();
    }
};

struct [[nodiscard]] ImuBlock final{
    static constexpr size_t LENGTH = 12;


    struct GyroVec3{
        GyroCode x, y, z;

        [[nodiscard]] constexpr bool is_invalid() const noexcept{
            return x.is_zero() and y.is_zero() and z.is_zero();
        }
    };

    GyroVec3 gyro;

    NestQuat quat;

    constexpr std::array<uint8_t, LENGTH> to_bytes() const noexcept{
        auto & self = *this;
        std::array<uint8_t, LENGTH> r;
        auto cursor = r.data();
        cursor = u8ptr_push_u16le(cursor, gyro.x.bits);
        cursor = u8ptr_push_u16le(cursor, gyro.y.bits);
        cursor = u8ptr_push_u16le(cursor, gyro.z.bits);
        cursor = u8ptr_push_u16le(cursor, quat.x.to_bits());
        cursor = u8ptr_push_u16le(cursor, quat.y.to_bits());
        cursor = u8ptr_push_u16le(cursor, quat.z.to_bits());
        return r;
    }

    template<typename Serializer>
    constexpr Result<void, typename Serializer::Error> 
    serialize(Serializer & srz) const noexcept {
        auto & self = *this;

        auto buf = self.to_bytes();

        if(const auto res = srz.push_bytes(std::span(buf)); 
            res.is_err()) return Err(res.unwrap_err());


        return Ok();
    }

    template<typename Serializer>
    constexpr Result<void, typename Serializer::Error> 
    serialize_with_extension(Serializer & srz, const ImuBlockExtension & ex) const noexcept {
        auto & self = *this;

        if(const auto res = self.serialize(srz);
            res.is_err()) return Err(res.unwrap_err());

        if(const auto res = ex.serialize(srz);
            res.is_err()) return Err(res.unwrap_err());

        return Ok();
    }
};

}
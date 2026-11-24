#pragma once

#include "core/math/real.hpp"
#include "core/utils/sumtype.hpp"
#include "primitive/arithmetic/angular.hpp"
#include "core/utils/scope_guard.hpp"
#include "stl06n_crc.hpp"

namespace ymd::drivers::stl06n{



static constexpr size_t DEFAULT_UART_BAUD = 230400;

static constexpr uint8_t HEADER_TOKEN = 0x54;
static constexpr uint8_t SECTOR_COMMAND = 0x2C;
static constexpr size_t POINTS_PER_FRAME = 12;

static constexpr size_t SECTOR_PAYLOAD_LENGTH = 2 + 2 + 12 * 3 + 2 + 2 ;

struct alignas(2) [[nodiscard]] LidarDistanceCode final{
    using Self = LidarDistanceCode;
    uint16_t bits;

    __attribute__((always_inline))
    static constexpr Self zero() {
        return Self{0};
    }

    __attribute__((always_inline))
    [[nodiscard]] constexpr uq16 to_meters() const noexcept {
        constexpr uint64_t FACTOR = static_cast<uint64_t>(static_cast<double>(0.001f) * (1ull << 48));
        return uq16::from_bits(static_cast<uint32_t>((static_cast<uint64_t>(bits) * FACTOR) >> 32u));
    }

    __attribute__((always_inline))
    [[nodiscard]] constexpr uint16_t to_milimeters() const noexcept {
        return bits;
    }
};

struct alignas(1) [[nodiscard]] LidarIntensityCode final{
    using Self = LidarIntensityCode;

    uint8_t bits;

    static constexpr Self zero() {
        return Self{0};
    }
};

struct alignas(4) [[nodiscard]] PackedLidarPoint final{
    using Self = PackedLidarPoint;
    LidarDistanceCode distance_code;
    LidarIntensityCode intensity_code;

    __attribute__((always_inline))
    static constexpr PackedLidarPoint from_bytes(const std::span<const uint8_t, 3> bytes){
        return PackedLidarPoint{
            .distance_code = LidarDistanceCode{static_cast<uint16_t>((bytes[1] << 8) | bytes[0])},
            .intensity_code = {bytes[2]}
        };
    }

    __attribute__((always_inline))
    static constexpr Self zero() {
        return PackedLidarPoint{
            LidarDistanceCode::zero(),
            LidarIntensityCode::zero()
        };

    }
    friend OutputStream & operator<<(OutputStream & os, const PackedLidarPoint & self){
        return os << os.field("meters")(self.distance_code.to_meters());
    }
};

struct [[nodiscard]] PackedClusterIterator final{
    using Self = PackedClusterIterator;
    std::span<const uint8_t, 3 * POINTS_PER_FRAME> bytes;
    size_t idx;

    [[nodiscard]] constexpr PackedLidarPoint next() {
        auto guard = make_scope_guard([&]{
            idx++;
        });
        return PackedLidarPoint::from_bytes(
            std::span<const uint8_t, 3>(bytes.data() + idx * 3, 3)
        );
    }

    [[nodiscard]] constexpr bool has_next() const noexcept {
        return (idx < POINTS_PER_FRAME);
    }
};


struct alignas(4) [[nodiscard]] LidarPackedPoints final{
    std::array<uint8_t, 3 * POINTS_PER_FRAME> bytes;

    using Iterator = PackedClusterIterator;
    //3字节对齐 必须值语义返回
    [[nodiscard]] constexpr PackedLidarPoint operator[](size_t idx) const noexcept {
        return PackedLidarPoint::from_bytes(std::span<const uint8_t, 3>(bytes.data() + idx * 3, 3));
    }

    constexpr void clone_to(std::span<PackedLidarPoint, 12> points) const noexcept {
        for(size_t i = 0; i < POINTS_PER_FRAME; i++){
            points[i] = PackedLidarPoint::from_bytes(std::span<const uint8_t, 3>(bytes.data() + i * 3, 3));
        }
    }

    constexpr Iterator iter() const noexcept {
        return Iterator(std::span(bytes), 0);
    }
};

struct alignas(1) [[nodiscard]] Command final{
    using Self = Command;

    enum class [[nodiscard]] Kind:uint8_t{
        Sector = 0x2c,
        Start = 0xA0,
        Stop = 0xA1,
        SetSpeed = 0xa2,
        GetSpeed = 0xa3
    };

    using enum Kind;

    constexpr Command(Kind kind):kind_(kind){}

    [[nodiscard]] static constexpr bool is_valid(const uint8_t bits){ 
        switch(bits){
            case static_cast<uint8_t>(Sector):
            case static_cast<uint8_t>(Start):
            case static_cast<uint8_t>(Stop):
            case static_cast<uint8_t>(SetSpeed):
            case static_cast<uint8_t>(GetSpeed):{
                return true;
            }
        }
        return false;
    }

    [[nodiscard]] static constexpr Option<Self> try_from_u8(const uint8_t bits){
        if(not is_valid(bits))
            return None;
        return Some(Self(static_cast<Kind>(bits)));
    }


    [[nodiscard]] constexpr uint8_t to_u8() const noexcept {
        return static_cast<uint8_t>(kind_);
    }

    [[nodiscard]] constexpr size_t payload_length() const noexcept {
        switch(kind_){
            case Kind::Sector: return SECTOR_PAYLOAD_LENGTH;
            default: return 1 + 4 + 1;
        }
        __builtin_unreachable();
    }

    [[nodiscard]] constexpr Kind kind() const noexcept {
        return kind_;
    }
private:
    Kind kind_;

    friend OutputStream & operator << (OutputStream & os, const Self self){
        switch(self.kind()){
            case Kind::Sector: return os << "Sector";
            case Kind::Start: return os << "Start";
            case Kind::Stop: return os << "Stop";
            case Kind::SetSpeed: return os << "SetSpeed";
            case Kind::GetSpeed: return os << "GetSpeed";
        }
        __builtin_unreachable();
    }
};

struct alignas(2) [[nodiscard]] LidarSpinSpeedCode final{
public:
    using Self = LidarSpinSpeedCode;
    static constexpr Self from_bits(const uint16_t bits){
        return Self{bits};
    }

    static constexpr Self from_bytes(const uint8_t b0, const uint8_t b1){
        return Self{
            static_cast<uint16_t>(static_cast<uint16_t>(b0) | (static_cast<uint16_t>(b1) << 8))
        };
    }

    static constexpr Self from_tps(const uq16 tps){
        return Self::from_bits(static_cast<uint16_t>(tps * 360));
    }

    [[nodiscard]] constexpr uq16 to_tps() const noexcept {
        constexpr uq16 RATIO = uq16(1.0 / 360);
        return RATIO * bits;
    }

    uint16_t bits;
};

struct alignas(2) [[nodiscard]] LidarAngleCode final{
public:
    static constexpr LidarAngleCode from_bits(const uint16_t bits){
        return LidarAngleCode{bits};
    }

    [[nodiscard]] constexpr uq32 to_turns() const noexcept {
        constexpr auto RATIO = uq32::from_rcp(36000u);
        return RATIO * bits;
    }

    [[nodiscard]] constexpr Angular<uq32> to_angle() const noexcept {
        return make_angular_from_turns(to_turns());
    }

    uint16_t bits;
};



struct alignas(2) [[nodiscard]] TimeStamp final{
    // 最大为 30000，到达 30000 会重新计数；
    uint16_t bits;

    static constexpr TimeStamp from_bits(const uint16_t bits){
        return TimeStamp{bits};
    }

    [[nodiscard]] constexpr std::chrono::duration<uint16_t, std::milli>
    to_ms() const noexcept {
        return std::chrono::duration<uint16_t, std::milli>(bits);
    }
};

struct [[nodiscard]] LidarSectorPacket final{
    using Self = LidarSectorPacket;
    LidarSpinSpeedCode spin_speed_code;//[0:2]
    LidarAngleCode start_angle_code;//[2:4]

    LidarPackedPoints packed_points;//[4:40]
    LidarAngleCode stop_angle_code;//[40:42]
    TimeStamp timestamp;//[42:44]

    static constexpr size_t PAYLOAD_LEN = 44;


    [[nodiscard]] uint8_t calc_crc() const noexcept {
        const auto payload_bytes = std::span<const uint8_t, PAYLOAD_LEN>(
            reinterpret_cast<const uint8_t *>(this),
            PAYLOAD_LEN
        );

        return Crc8Builder::from_default()
            .push_bytes(payload_bytes)
            .finalize();
    }
};


}

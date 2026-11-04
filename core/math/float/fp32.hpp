#pragma once

#include <cstdint>
#include <compare>
#include <limits>
#include <bit>



static_assert(sizeof(float) == 4);
namespace ymd{
class OutputStream;

namespace math{
struct alignas(4) [[nodiscard]] fp32 final{

    static constexpr uint32_t NONSIGN_MASK = 0x7fffffff;
    static constexpr uint32_t NAN_BITS = 0x7fc00000;
    static constexpr uint32_t INFINITY_BITS = 0x7F800000;

    struct [[nodiscard]] Fields final{
        uint32_t mant:23;
        uint32_t exp:8;
        uint32_t sign:1;
    };

    constexpr fp32() = default;
    constexpr fp32(float fv){
		*this = std::bit_cast<fp32>(fv);
	}

	static constexpr fp32 from_fields(const Fields fields) noexcept{
        return from_bits(std::bit_cast<uint32_t>(fields));
	}

    constexpr Fields fields() const noexcept {
        return std::bit_cast<Fields>(*this);
    }

	static constexpr fp32 from_bits(const uint32_t bits){
		return fp32(std::bit_cast<float>(bits));
	}

	[[nodiscard]] constexpr uint32_t to_bits() const noexcept {
		return std::bit_cast<uint32_t>(*this);
	}

    [[nodiscard]] constexpr fp32 zero() const noexcept {
        return std::bit_cast<fp32>(uint32_t(0));
    }

    
	[[nodiscard]] constexpr std::partial_ordering operator <=> (const fp32 other) const noexcept {
        return float(*this) <=> float(other);
	}

	[[nodiscard]] constexpr bool operator == (const fp32 & other) const noexcept = default;

    [[nodiscard]] constexpr std::partial_ordering compare(const fp32 other) const noexcept {
        return *this <=> other;
    }


	[[nodiscard]] static consteval fp32 from_nan(){
		return fp32::from_bits(NAN_BITS);
	}

	[[nodiscard]] static consteval fp32 from_infinity(){
		return fp32::from_bits(INFINITY_BITS);
	}


	[[nodiscard]] constexpr bool is_nan() const noexcept {
		return (std::bit_cast<uint32_t>(*this) & NONSIGN_MASK) == NAN_BITS;
	}

	[[nodiscard]] constexpr fp32 flip_sign() const noexcept {
		return fp32::from_bits(std::bit_cast<uint32_t>(*this) ^ 0x80000000);
	}


	[[nodiscard]] constexpr bool is_infinity() const noexcept {
		return (std::bit_cast<uint32_t>(*this) & NONSIGN_MASK) == INFINITY_BITS;
	}

    [[nodiscard]] constexpr bool is_special() const noexcept {
        //keep arithmetic 'or' for branchless
        return is_nan() | is_infinity();
    }

    [[nodiscard]] explicit constexpr operator float() const noexcept {
        return std::bit_cast<float>(*this);
    }
private:

    uint32_t bits;
};

}
OutputStream & operator << (OutputStream & os, const math::fp32 v);
}

namespace std{
	//建立元函数偏特化
    template<>
    struct is_arithmetic<ymd::math::fp32> : std::true_type {};
    template<>
    struct is_floating_point<ymd::math::fp32> : std::true_type {};
    template<>
    struct is_signed<ymd::math::fp32> : std::true_type {};
    template<>
    struct is_integral<ymd::math::fp32> : std::false_type {};
    template<>
    struct is_scalar<ymd::math::fp32> : std::true_type {};
    template<>
    struct is_trivially_copyable<ymd::math::fp32> : std::true_type {};
    template<>
    struct is_trivially_destructible<ymd::math::fp32> : std::true_type {};
    template<>
    struct is_trivially_default_constructible<ymd::math::fp32> : std::true_type {};

    template<>
    struct numeric_limits<ymd::math::fp32> {
        static constexpr bool is_specialized = true;
        static constexpr bool is_signed = true;
        static constexpr bool is_integer = false;
        static constexpr bool is_exact = false;
        static constexpr bool has_infinity = true;
        static constexpr bool has_quiet_NaN = true;
        static constexpr bool has_signaling_NaN = true;
        static constexpr bool has_denorm_loss = false;
        static constexpr bool is_iec559 = true;
        static constexpr bool is_bounded = true;
        static constexpr bool is_modulo = false;
        static constexpr int digits = 24;      // 1 + 23 bits
        static constexpr int digits10 = 6;
        static constexpr int max_digits10 = 9;
        static constexpr int radix = 2;
        static constexpr int min_exponent = -126;
        static constexpr int min_exponent10 = -38;
        static constexpr int max_exponent = 127;
        static constexpr int max_exponent10 = 38;

        static constexpr ymd::math::fp32 min() noexcept { return ymd::math::fp32::from_bits(0x00800000); }
        static constexpr ymd::math::fp32 lowest() noexcept { return ymd::math::fp32::from_bits(0xFF7FFFFF); }
        static constexpr ymd::math::fp32 max() noexcept { return ymd::math::fp32::from_bits(0x7F7FFFFF); }
        static constexpr ymd::math::fp32 epsilon() noexcept { return ymd::math::fp32::from_bits(0x34000000); }
        static constexpr ymd::math::fp32 round_error() noexcept { return ymd::math::fp32(0.5f); }
        static constexpr ymd::math::fp32 infinity() noexcept { return ymd::math::fp32::from_bits(0x7F800000); }
        static constexpr ymd::math::fp32 quiet_NaN() noexcept { return ymd::math::fp32::from_bits(0x7FC00000); }
        static constexpr ymd::math::fp32 signaling_NaN() noexcept { return ymd::math::fp32::from_bits(0x7F800001); }
        static constexpr ymd::math::fp32 denorm_min() noexcept { return ymd::math::fp32::from_bits(0x00000001); }
    };

}
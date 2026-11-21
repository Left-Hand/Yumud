#pragma once

#include <array>
#include <cstddef>
#include <cstdint>
#include <span>
#include <type_traits>

namespace ymd::encrypt::crc{

template<typename Profile>
using profile_word_t = std::remove_cv_t<decltype(Profile::POLYNOMIAL)>;

// 自述位宽必须和存贮宽度一致。24 位 CRC 用 uint32_t 存会按 32 位算，结果静默错误
template<typename Profile>
[[nodiscard]] static constexpr bool width_is_consistent() {
    return Profile::WIDTH == sizeof(profile_word_t<Profile>) * 8;
}

// 一次步进 8 位，所以表长与 CRC 位宽无关
static constexpr size_t LUT_STEP_BITS = 8;
static constexpr size_t LUT_ENTRIES = size_t{1} << LUT_STEP_BITS;


namespace details{

template<typename D, size_t Bits>
[[nodiscard]] static constexpr D reflect_bits(D value) {
    D ret = 0;
    for (size_t i = 0; i < Bits; ++i) {
        if (value & (static_cast<D>(1) << i)) {
            ret = static_cast<D>(ret | (static_cast<D>(1) << ((Bits - 1) - i)));
        }
    }
    return ret;
}

// LSB-first 方向要用反射后的多项式
template<typename Profile>
[[nodiscard]] static constexpr profile_word_t<Profile> reversed_polynomial() {
    using D = profile_word_t<Profile>;
    return reflect_bits<D, sizeof(D) * 8>(Profile::POLYNOMIAL);
}

// 无符号掩码：select 为 1 时全 1，为 0 时全 0；用来消掉移位前的分支
template<typename D>
[[nodiscard]] static constexpr D mask_of(D select) {
    return static_cast<D>(static_cast<D>(0) - select);
}

// 未反射 profile：MSB-first，输入异或进高字节
template<typename Profile>
[[nodiscard]] static constexpr profile_word_t<Profile>
step_msb(profile_word_t<Profile> crc, uint8_t byte) {
    using D = profile_word_t<Profile>;
    constexpr size_t WIDTH = sizeof(D) * 8;
    static_assert(width_is_consistent<Profile>(),
        "WIDTH 与 POLYNOMIAL 的存贮宽度不一致；非 8 倍数宽度需要专用步进");
    constexpr D POLYNOMIAL = Profile::POLYNOMIAL;

    crc = static_cast<D>(crc ^ static_cast<D>(static_cast<D>(byte) << (WIDTH - 8)));

    for (size_t i = 0; i < 8; ++i) {
        const D top = static_cast<D>(crc >> (WIDTH - 1));
        crc = static_cast<D>(
            static_cast<D>(crc << 1) ^ static_cast<D>(POLYNOMIAL & mask_of(top)));
    }
    return crc;
}

// 反射 profile：LSB-first，寄存器是镜像表示，反射由表的索引顺序吸收
template<typename Profile>
[[nodiscard]] static constexpr profile_word_t<Profile>
step_lsb(profile_word_t<Profile> crc, uint8_t byte) {
    using D = profile_word_t<Profile>;
    static_assert(width_is_consistent<Profile>(),
        "WIDTH 与 POLYNOMIAL 的存贮宽度不一致；非 8 倍数宽度需要专用步进");
    constexpr D POLYNOMIAL = reversed_polynomial<Profile>();

    crc = static_cast<D>(crc ^ static_cast<D>(byte));

    for (size_t i = 0; i < 8; ++i) {
        const D low = static_cast<D>(crc & static_cast<D>(1));
        crc = static_cast<D>(
            static_cast<D>(crc >> 1) ^ static_cast<D>(POLYNOMIAL & mask_of(low)));
    }
    return crc;
}

template<typename Profile>
[[nodiscard]] static constexpr profile_word_t<Profile>
step(profile_word_t<Profile> crc, uint8_t byte) {
    if constexpr (Profile::REFIN) {
        return step_lsb<Profile>(crc, byte);
    } else {
        return step_msb<Profile>(crc, byte);
    }
}

// REFIN 与 REFOUT 相同时，LSB-first 的镜像寄存器已经是输出方向，不必再反射
template<typename Profile>
[[nodiscard]] static constexpr profile_word_t<Profile>
finish(profile_word_t<Profile> crc) {
    using D = profile_word_t<Profile>;
    static_assert(width_is_consistent<Profile>(),
        "WIDTH 与 POLYNOMIAL 的存贮宽度不一致；非 8 倍数宽度需要专用步进");
    if constexpr (Profile::REFIN != Profile::REFOUT) {
        crc = reflect_bits<D, sizeof(D) * 8>(crc);
    }
    return static_cast<D>(crc ^ Profile::XOROUT);
}

}

// 表项 i 对应该方向的单字节处理（REFIN 时是 LSB-first 表，索引用原始字节）。
// 外部存储（SRAM/ITCM）先 fill_lut，再交给 TabledCrcBuilder。
template<typename Profile>
constexpr void fill_lut(std::span<profile_word_t<Profile>, LUT_ENTRIES> out) {
    using D = profile_word_t<Profile>;

    for (size_t i = 0; i < LUT_ENTRIES; ++i) {
        const uint8_t index = static_cast<uint8_t>(i);
        if constexpr (Profile::REFIN) {
            out[i] = details::step_lsb<Profile>(static_cast<D>(0), index);
        } else {
            out[i] = details::step_msb<Profile>(static_cast<D>(0), index);
        }
    }
}


// 表组：t[n] 是"处理字节 i 之后再推 n 个零字节"的表，共 sizeof(D) 张。
// 一张表管一个字节，sizeof(D) 张表让一次循环吃掉 sizeof(D) 个字节。
template<typename Profile>
constexpr void fill_slice_tables(
    std::span<profile_word_t<Profile>, sizeof(profile_word_t<Profile>) * LUT_ENTRIES> out) {
    using D = profile_word_t<Profile>;
    constexpr size_t SLICES = sizeof(D);

    fill_lut<Profile>(std::span<D, LUT_ENTRIES>(out.data(), LUT_ENTRIES));

    for (size_t n = 1; n < SLICES; ++n) {
        for (size_t i = 0; i < LUT_ENTRIES; ++i) {
            out[n * LUT_ENTRIES + i] = details::step<Profile>(out[(n - 1) * LUT_ENTRIES + i], 0);
        }
    }
}


namespace details{

template<typename Profile>
[[nodiscard]] static constexpr auto make_lut() {
    std::array<profile_word_t<Profile>, LUT_ENTRIES> lut{};
    fill_lut<Profile>(std::span(lut));
    return lut;
}



// 查表一步：每字节一次查表 + 两次异或，没有反射、没有分支
template<typename Profile>
[[nodiscard]] static constexpr profile_word_t<Profile>
step_tabled(
    profile_word_t<Profile> crc,
    uint8_t byte,
    std::span<const profile_word_t<Profile>, LUT_ENTRIES> lut
) {
    using D = profile_word_t<Profile>;

    if constexpr (Profile::REFIN) {
        const uint8_t index = static_cast<uint8_t>(crc ^ static_cast<D>(byte));
        return static_cast<D>(static_cast<D>(crc >> 8) ^ lut[index]);
    } else {
        constexpr size_t WIDTH = sizeof(D) * 8;
        const uint8_t index = static_cast<uint8_t>((crc >> (WIDTH - 8)) ^ static_cast<D>(byte));
        return static_cast<D>(static_cast<D>(crc << 8) ^ lut[index]);
    }
}

template<typename Profile>
[[nodiscard]] static constexpr auto make_slice_lut() {
    std::array<profile_word_t<Profile>, sizeof(profile_word_t<Profile>) * LUT_ENTRIES> lut{};
    fill_slice_tables<Profile>(std::span(lut));
    return lut;
}



// 第 k 个输入字节落在寄存器的哪个位置：反射方向从低字节起，否则从高字节起
template<typename Profile>
[[nodiscard]] static constexpr size_t byte_shift(size_t k) {
    constexpr size_t WIDTH = sizeof(profile_word_t<Profile>) * 8;
    return Profile::REFIN ? (8 * k) : (WIDTH - 8 * (k + 1));
}

// 一次处理 sizeof(D) 个字节：先折叠成一次异或，再按字节分派到 N 张表
template<typename Profile>
[[nodiscard]] static constexpr profile_word_t<Profile>
step_sliced(
    profile_word_t<Profile> crc,
    const uint8_t * bytes,
    std::span<const profile_word_t<Profile>, sizeof(profile_word_t<Profile>) * LUT_ENTRIES> lut
) {
    using D = profile_word_t<Profile>;
    constexpr size_t SLICES = sizeof(D);

    D folded = 0;
    for (size_t k = 0; k < SLICES; ++k) {
        folded = static_cast<D>(folded | static_cast<D>(
            static_cast<D>(bytes[k]) << byte_shift<Profile>(k)));
    }

    crc = static_cast<D>(crc ^ folded);

    D ret = 0;
    for (size_t k = 0; k < SLICES; ++k) {
        const uint8_t index = static_cast<uint8_t>(crc >> byte_shift<Profile>(k));
        ret = static_cast<D>(ret ^ lut[(SLICES - 1 - k) * LUT_ENTRIES + index]);
    }
    return ret;
}

}

template<typename Profile>
static constexpr auto static_readonly_lut = details::make_lut<Profile>();

template<typename Profile>
static constexpr auto static_readonly_slice_lut = details::make_slice_lut<Profile>();


template<typename Profile>
[[nodiscard]] static constexpr profile_word_t<Profile>
crc_of(std::span<const uint8_t> bytes) {
    using D = profile_word_t<Profile>;

    D crc = Profile::INITIAL_VALUE;
    for (const uint8_t byte : bytes) {
        crc = details::step<Profile>(crc, byte);
    }
    return details::finish<Profile>(crc);
}

// 空间优先：不占表
template<typename Profile>
struct [[nodiscard]] GenericCrcBuilder final {
    using D = profile_word_t<Profile>;

    D checksum;

    [[nodiscard]] static constexpr GenericCrcBuilder from_default() noexcept {
        return GenericCrcBuilder{Profile::INITIAL_VALUE};
    }

    constexpr void add_byte(uint8_t byte) noexcept {
        checksum = details::step<Profile>(checksum, byte);
    }

    constexpr void add_bytes(std::span<const uint8_t> bytes) noexcept {
        for (const uint8_t byte : bytes) {
            add_byte(byte);
        }
    }

    [[nodiscard]] constexpr D finish() const noexcept {
        return details::finish<Profile>(checksum);
    }

    constexpr void reset() noexcept {
        checksum = Profile::INITIAL_VALUE;
    }
};

// 速度优先：一张 256 项的表由调用方提供
template<typename Profile>
struct [[nodiscard]] TabledCrcBuilder final {
    using D = profile_word_t<Profile>;

    D checksum;
    std::span<const D, LUT_ENTRIES> lut;

    [[nodiscard]] static constexpr TabledCrcBuilder
    with_lut(std::span<const D, LUT_ENTRIES> lut) noexcept {
        return TabledCrcBuilder{Profile::INITIAL_VALUE, lut};
    }

    constexpr void add_byte(uint8_t byte) noexcept {
        checksum = details::step_tabled<Profile>(checksum, byte, lut);
    }

    constexpr void add_bytes(std::span<const uint8_t> bytes) noexcept {
        for (const uint8_t byte : bytes) {
            add_byte(byte);
        }
    }

    [[nodiscard]] constexpr D finish() const noexcept {
        return details::finish<Profile>(checksum);
    }

    constexpr void reset() noexcept {
        checksum = Profile::INITIAL_VALUE;
    }
};

// 打得最开的一档：一次 sizeof(D) 个字节，表也是 sizeof(D) 张。
// 32 位 profile 表组 4 KiB，16 位 1 KiB，8 位 256 B。
template<typename Profile>
struct [[nodiscard]] SliceCrcBuilder final {
    using D = profile_word_t<Profile>;
    static constexpr size_t SLICES = sizeof(D);
    static constexpr size_t TABLE_ENTRIES = SLICES * LUT_ENTRIES;

    D checksum;
    std::span<const D, TABLE_ENTRIES> lut;



    [[nodiscard]] static constexpr SliceCrcBuilder
    with_lut(std::span<const D, TABLE_ENTRIES> lut) noexcept {
        return SliceCrcBuilder{Profile::INITIAL_VALUE, lut};
    }

    // 尾部不足一个 slice 时退回单字节路径
    constexpr void add_byte(uint8_t byte) noexcept {
        checksum = details::step_tabled<Profile>(
            checksum, byte, std::span<const D, LUT_ENTRIES>(lut.data(), LUT_ENTRIES));
    }

    constexpr void add_bytes(std::span<const uint8_t> bytes) noexcept {
        size_t i = 0;
        for (; i + SLICES <= bytes.size(); i += SLICES) {
            checksum = details::step_sliced<Profile>(checksum, bytes.data() + i, lut);
        }
        for (; i < bytes.size(); ++i) {
            add_byte(bytes[i]);
        }
    }

    [[nodiscard]] constexpr D finish() const noexcept {
        return details::finish<Profile>(checksum);
    }

    constexpr void reset() noexcept {
        checksum = Profile::INITIAL_VALUE;
    }
};

}

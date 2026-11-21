#include "../crc_generic.hpp"
#include "../crc_profiles.hpp"

#include <tuple>
#include <type_traits>

using namespace ymd::encrypt::crc;

namespace {

// 新增 profile 只需往这里加一行，下面所有扫描自动覆盖
using ProfileList = std::tuple<
    crc8_profiles::Standard,
    crc8_profiles::Rohc,
    crc8_profiles::Maxim,
    crc8_profiles::SaeJ1850,
    crc8_profiles::DvbS2,
    crc8_profiles::Autosar,
    crc8_profiles::Itu,
    crc16_profiles::Ibm,
    crc16_profiles::Modbus,
    crc16_profiles::Ccitt,
    crc16_profiles::Xmodem,
    crc16_profiles::Kermit,
    crc16_profiles::X25,
    crc16_profiles::Profibus,
    crc16_profiles::Dnp,
    crc32_profiles::Standard,
    crc32_profiles::Castagnoli,
    crc32_profiles::Mpeg2,
    crc32_profiles::Bzip2>;

static constexpr std::array<uint8_t, 9> KAT{'1', '2', '3', '4', '5', '6', '7', '8', '9'};
static constexpr std::span<const uint8_t> KAT_SPAN(KAT.data(), KAT.size());

// 0x00..0x1F，覆盖长度超过 KAT 的输入
static constexpr std::array<uint8_t, 32> ASC = [] {
    std::array<uint8_t, 32> ret{};
    for (size_t i = 0; i < ret.size(); ++i) ret[i] = static_cast<uint8_t>(i);
    return ret;
}();

template<typename Tuple, typename Fn, size_t... Is>
static constexpr bool all_of_profiles(Fn fn, std::index_sequence<Is...>) {
    return (fn(std::type_identity<std::tuple_element_t<Is, Tuple>>{}) && ...);
}

template<typename Tuple, typename Fn>
static constexpr bool all_of_profiles(Fn fn) {
    return all_of_profiles<Tuple>(fn, std::make_index_sequence<std::tuple_size_v<Tuple>>{});
}

template<typename Profile>
static constexpr auto crc_via_bitwise(std::span<const uint8_t> bytes) {
    auto builder = GenericCrcBuilder<Profile>::from_default();
    builder.add_bytes(bytes);
    return builder.finish();
}

template<typename Profile>
static constexpr auto crc_via_table(std::span<const uint8_t> bytes) {
    auto builder = TabledCrcBuilder<Profile>::with_lut(static_readonly_lut<Profile>);
    builder.add_bytes(bytes);
    return builder.finish();
}

// 表放在调用方自己的存储里
template<typename Profile>
static constexpr auto crc_via_table_local(std::span<const uint8_t> bytes) {
    using D = profile_word_t<Profile>;

    std::array<D, LUT_ENTRIES> table{};
    fill_lut<Profile>(std::span(table));

    auto builder = TabledCrcBuilder<Profile>::with_lut(
        std::span<const D, LUT_ENTRIES>(table.data(), LUT_ENTRIES));
    builder.add_bytes(bytes);
    return builder.finish();
}

// 外部表组路径：slice 表也支持从外部填
template<typename Profile>
static constexpr auto crc_via_slice_dyn(std::span<const uint8_t> bytes) {
    using D = profile_word_t<Profile>;
    constexpr size_t ENTRIES = SliceCrcBuilder<Profile>::TABLE_ENTRIES;

    std::array<D, ENTRIES> tables{};
    fill_slice_tables<Profile>(std::span(tables));

    auto builder = SliceCrcBuilder<Profile>::with_lut(
        std::span<const D, ENTRIES>(tables.data(), ENTRIES));
    builder.add_bytes(bytes);
    return builder.finish();
}

template<typename Profile>
static constexpr auto crc_via_slice(std::span<const uint8_t> bytes) {
    auto builder = SliceCrcBuilder<Profile>::with_lut(static_readonly_slice_lut<Profile>);
    builder.add_bytes(bytes);
    return builder.finish();
}


// 每个 profile 自带的 CHECK 必须被参考路径复现
[[maybe_unused]] static void test_known_answers() {
    static_assert(std::tuple_size_v<ProfileList> == 19);
    static_assert(all_of_profiles<ProfileList>([](auto id) {
        using P = typename decltype(id)::type;
        return crc_of<P>(KAT_SPAN) == P::CHECK;
    }));
}

// 五条实现路径互相一致，且都等于 CHECK
[[maybe_unused]] static void test_paths_agree() {
    static_assert(all_of_profiles<ProfileList>([](auto id) {
        using P = typename decltype(id)::type;
        return crc_via_bitwise<P>(KAT_SPAN) == P::CHECK;
    }));
    static_assert(all_of_profiles<ProfileList>([](auto id) {
        using P = typename decltype(id)::type;
        return crc_via_table<P>(KAT_SPAN) == P::CHECK;
    }));
    static_assert(all_of_profiles<ProfileList>([](auto id) {
        using P = typename decltype(id)::type;
        return crc_via_table_local<P>(KAT_SPAN) == P::CHECK;
    }));
    static_assert(all_of_profiles<ProfileList>([](auto id) {
        using P = typename decltype(id)::type;
        auto builder = SliceCrcBuilder<P>::with_lut(static_readonly_slice_lut<P>);
        builder.add_bytes(KAT_SPAN);
        return builder.finish() == P::CHECK;
    }));
    static_assert(all_of_profiles<ProfileList>([](auto id) {
        using P = typename decltype(id)::type;
        return crc_via_slice_dyn<P>(KAT_SPAN) == P::CHECK;
    }));
}

// 长度超过 KAT 的固定向量，值由独立实现算出
[[maybe_unused]] static void test_longer_vectors() {
    static_assert(crc_of<crc8_profiles::DvbS2>(ASC) == 0xFA);
    static_assert(crc_of<crc16_profiles::Modbus>(ASC) == 0x576B);
    static_assert(crc_of<crc32_profiles::Standard>(ASC) == 0x91267E8A);
}

// 单字节输入
[[maybe_unused]] static void test_single_byte() {
    static constexpr std::array<uint8_t, 1> ff{0xFF};
    static constexpr std::array<uint8_t, 1> zero{0x00};

    static_assert(crc_of<crc16_profiles::Modbus>(ff) == 0x00FF);
    static_assert(crc_of<crc32_profiles::Standard>(zero) == 0xD202EF8D);
    static_assert(crc_of<crc8_profiles::Itu>(zero) == 0x55);
}

// 任意切分点分块喂入，结果与一次性相同
[[maybe_unused]] static void test_streaming_splits() {
    static_assert([] {
        for (size_t split = 0; split <= KAT.size(); ++split) {
            auto builder = TabledCrcBuilder<crc16_profiles::Modbus>::with_lut(static_readonly_lut<crc16_profiles::Modbus>);
            builder.add_bytes(std::span(KAT.data(), split));
            builder.add_bytes(std::span(KAT.data() + split, KAT.size() - split));
            if (builder.finish() != crc16_profiles::Modbus::CHECK) return false;
        }
        return true;
    }());

    static_assert([] {
        for (size_t split = 0; split <= KAT.size(); ++split) {
            auto builder = GenericCrcBuilder<crc32_profiles::Castagnoli>::from_default();
            builder.add_bytes(std::span(KAT.data(), split));
            builder.add_bytes(std::span(KAT.data() + split, KAT.size() - split));
            if (builder.finish() != crc32_profiles::Castagnoli::CHECK) return false;
        }
        return true;
    }());
}

// finish 是只读的，重复调用结果不变
[[maybe_unused]] static void test_finish_idempotent() {
    static constexpr auto ok = [] {
        auto builder = GenericCrcBuilder<crc32_profiles::Standard>::from_default();
        builder.add_bytes(KAT_SPAN);
        const auto first = builder.finish();
        const auto second = builder.finish();
        return first == second && first == crc32_profiles::Standard::CHECK;
    }();
    static_assert(ok);
}

// 空输入：寄存器停在初值，只走终值变换
[[maybe_unused]] static void test_empty_input() {
    static constexpr std::span<const uint8_t> none{};

    static_assert(crc_of<crc16_profiles::Modbus>(none) == 0xFFFF);
    static_assert(crc_of<crc32_profiles::Standard>(none) == 0x00000000);
    static_assert(crc_of<crc16_profiles::Xmodem>(none) == 0x0000);
    static_assert(crc_of<crc8_profiles::Itu>(none) == 0x55);
    static_assert(crc_of<crc16_profiles::X25>(none) == 0x0000);

    // 全部 profile：初值异或终值异或
    static_assert(all_of_profiles<ProfileList>([](auto id) {
        using P = typename decltype(id)::type;
        using D = profile_word_t<P>;
        return crc_of<P>(none) == static_cast<D>(P::INITIAL_VALUE ^ P::XOROUT);
    }));
}

// 工厂函数把状态置为初值
[[maybe_unused]] static void test_from_default() {
    static_assert(GenericCrcBuilder<crc16_profiles::Modbus>::from_default().checksum == 0xFFFF);
    static_assert(SliceCrcBuilder<crc32_profiles::Standard>::with_lut(static_readonly_slice_lut<crc32_profiles::Standard>).checksum == 0xFFFFFFFF);
    static_assert(GenericCrcBuilder<crc8_profiles::Standard>::from_default().checksum == 0x00);
}

// reset 后复用，三个 builder 都要能重来
[[maybe_unused]] static void test_reset() {
    static_assert(all_of_profiles<ProfileList>([](auto id) {
        using P = typename decltype(id)::type;
        auto builder = TabledCrcBuilder<P>::with_lut(static_readonly_lut<P>);
        builder.add_bytes(KAT_SPAN);
        builder.reset();
        builder.add_bytes(KAT_SPAN);
        return builder.finish() == P::CHECK;
    }));
}

// 外部表与内置表逐项一致，含非反射方向
// 传进去的表必须真的被读到：塞全零表，结果不允许仍等于 CHECK
[[maybe_unused]] static void test_table_is_used() {
    static_assert([] {
        using P = crc16_profiles::Modbus;
        std::array<uint16_t, LUT_ENTRIES> zeros{};

        auto builder = TabledCrcBuilder<P>::with_lut(
            std::span<const uint16_t, LUT_ENTRIES>(zeros.data(), LUT_ENTRIES));
        builder.add_bytes(KAT_SPAN);
        return builder.finish() != P::CHECK;
    }());

    static_assert([] {
        using P = crc32_profiles::Standard;
        std::array<uint32_t, SliceCrcBuilder<P>::TABLE_ENTRIES> zeros{};

        auto builder = SliceCrcBuilder<P>::with_lut(
            std::span<const uint32_t, SliceCrcBuilder<P>::TABLE_ENTRIES>(zeros.data(), zeros.size()));
        builder.add_bytes(KAT_SPAN);
        return builder.finish() != P::CHECK;
    }());
}

[[maybe_unused]] static void test_external_table_matches() {
    static_assert([] {
        std::array<uint16_t, LUT_ENTRIES> table{};
        fill_lut<crc16_profiles::Modbus>(std::span(table));
        for (size_t i = 0; i < LUT_ENTRIES; ++i) {
            if (table[i] != static_readonly_lut<crc16_profiles::Modbus>[i]) return false;
        }
        return true;
    }());

    static_assert([] {
        std::array<uint32_t, LUT_ENTRIES> table{};
        fill_lut<crc32_profiles::Mpeg2>(std::span(table));
        for (size_t i = 0; i < LUT_ENTRIES; ++i) {
            if (table[i] != static_readonly_lut<crc32_profiles::Mpeg2>[i]) return false;
        }
        return true;
    }());
}

// slice 路径：长度 0..40 全覆盖，尾部余数必须与位式一致
[[maybe_unused]] static void test_slice_tail() {
    static constexpr std::array<uint8_t, 40> pattern = [] {
        std::array<uint8_t, 40> ret{};
        for (size_t i = 0; i < ret.size(); ++i) ret[i] = static_cast<uint8_t>(i * 7 + 3);
        return ret;
    }();

    static_assert([] {
        for (size_t len = 0; len <= pattern.size(); ++len) {
            const std::span<const uint8_t> bytes(pattern.data(), len);
            if (crc_via_bitwise<crc32_profiles::Standard>(bytes) !=
                crc_via_slice<crc32_profiles::Standard>(bytes)) return false;
            if (crc_via_bitwise<crc16_profiles::Kermit>(bytes) !=
                crc_via_slice<crc16_profiles::Kermit>(bytes)) return false;
            if (crc_via_bitwise<crc8_profiles::Itu>(bytes) !=
                crc_via_slice<crc8_profiles::Itu>(bytes)) return false;
        }
        return true;
    }());
}

// 外部表组与内置表组逐项一致，含非反射方向
[[maybe_unused]] static void test_slice_tables_match() {
    static_assert([] {
        std::array<uint32_t, SliceCrcBuilder<crc32_profiles::Mpeg2>::TABLE_ENTRIES> tables{};
        fill_slice_tables<crc32_profiles::Mpeg2>(std::span(tables));
        for (size_t i = 0; i < tables.size(); ++i) {
            if (tables[i] != static_readonly_slice_lut<crc32_profiles::Mpeg2>[i]) return false;
        }
        return true;
    }());

    static_assert([] {
        std::array<uint16_t, SliceCrcBuilder<crc16_profiles::Modbus>::TABLE_ENTRIES> tables{};
        fill_slice_tables<crc16_profiles::Modbus>(std::span(tables));
        for (size_t i = 0; i < tables.size(); ++i) {
            if (tables[i] != static_readonly_slice_lut<crc16_profiles::Modbus>[i]) return false;
        }
        return true;
    }());
}

// 表长与字宽
[[maybe_unused]] static void test_layout() {
    static_assert(LUT_STEP_BITS == 8);
    static_assert(LUT_ENTRIES == 256);

    static_assert(sizeof(profile_word_t<crc8_profiles::Standard>) == 1);
    static_assert(sizeof(profile_word_t<crc16_profiles::Ccitt>) == 2);
    static_assert(sizeof(profile_word_t<crc32_profiles::Castagnoli>) == 4);

    static_assert(std::tuple_size_v<decltype(static_readonly_lut<crc8_profiles::Standard>)> == LUT_ENTRIES);
    static_assert(sizeof(static_readonly_lut<crc8_profiles::Standard>) == 256);
    static_assert(sizeof(static_readonly_lut<crc16_profiles::Modbus>) == 512);
    static_assert(sizeof(static_readonly_lut<crc32_profiles::Standard>) == 1024);

    // slice 表组：8 位 1 张、16 位 2 张、32 位 4 张
    static_assert(SliceCrcBuilder<crc8_profiles::Standard>::SLICES == 1);
    static_assert(SliceCrcBuilder<crc16_profiles::Modbus>::SLICES == 2);
    static_assert(SliceCrcBuilder<crc32_profiles::Standard>::SLICES == 4);

    static_assert(sizeof(static_readonly_slice_lut<crc8_profiles::Standard>) == 256);
    static_assert(sizeof(static_readonly_slice_lut<crc16_profiles::Modbus>) == 1024);
    static_assert(sizeof(static_readonly_slice_lut<crc32_profiles::Standard>) == 4096);
}

}

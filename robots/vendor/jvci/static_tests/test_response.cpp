#include "../jvci_primitive.hpp"
#include "../jvci_response.hpp"
#include "core/math/realmath.hpp"

using namespace ymd;
using namespace ymd::robots::jvci;

namespace{

[[maybe_unused]]static void test_parse_i24be(){

    // 正数边界
    {
        static constexpr uint8_t buf[] = {0x7f, 0xff, 0xff};
        static constexpr auto bits = parse_i24be(buf);
        static_assert(bits == 8388607);
    }

    // 负数边界
    {
        static constexpr uint8_t buf[] = {0x80, 0x00, 0x00};
        static constexpr auto bits = parse_i24be(buf);
        static_assert(bits == -8388608);
    }

    // 零
    {
        static constexpr uint8_t buf[] = {0x00, 0x00, 0x00};
        static constexpr auto bits = parse_i24be(buf);
        static_assert(bits == 0);
    }

    // 全 1 => -1
    {
        static constexpr uint8_t buf[] = {0xff, 0xff, 0xff};
        static constexpr auto bits = parse_i24be(buf);
        static_assert(bits == -1);
    }

    // 正 1（验证大端字节序）
    {
        static constexpr uint8_t buf[] = {0x00, 0x00, 0x01};
        static constexpr auto bits = parse_i24be(buf);
        static_assert(bits == 1);
    }

    // -1 的另一种表示：0xffffff 为 -1 已测，这里测 0xFFFFFE = -2
    {
        static constexpr uint8_t buf[] = {0xff, 0xff, 0xfe};
        static constexpr auto bits = parse_i24be(buf);
        static_assert(bits == -2);
    }

    // 符号位刚置位的非边界值：0x800001 = -8388607
    {
        static constexpr uint8_t buf[] = {0x80, 0x00, 0x01};
        static constexpr auto bits = parse_i24be(buf);
        static_assert(bits == -8388607);
    }

    // 符号位刚清零的非边界值：0x7FFFFE = 8388606
    {
        static constexpr uint8_t buf[] = {0x7f, 0xff, 0xfe};
        static constexpr auto bits = parse_i24be(buf);
        static_assert(bits == 8388606);
    }

    // 普通正数：0x123456 = 1193046
    {
        static constexpr uint8_t buf[] = {0x12, 0x34, 0x56};
        static constexpr auto bits = parse_i24be(buf);
        static_assert(bits == 1193046);
    }

    // 普通负数：0x89ABCD = 9022413 - 16777216 = -7754803
    {
        static constexpr uint8_t buf[] = {0x89, 0xab, 0xcd};
        static constexpr auto bits = parse_i24be(buf);
        static_assert(bits == -7754803);
    }

    // 仅第 23 位（符号位）之外全 0：0x800000 已测，这里测只有最低字节置位 0x0000FF = 255
    {
        static constexpr uint8_t buf[] = {0x00, 0x00, 0xff};
        static constexpr auto bits = parse_i24be(buf);
        static_assert(bits == 255);
    }

    // 只有高字节置位：0x010000 = 65536
    {
        static constexpr uint8_t buf[] = {0x01, 0x00, 0x00};
        static constexpr auto bits = parse_i24be(buf);
        static_assert(bits == 65536);
    }
}
}


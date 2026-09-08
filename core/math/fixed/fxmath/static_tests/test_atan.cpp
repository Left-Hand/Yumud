#include "setup_test.hpp"
#include "core/math/fixed/fxmath/atan2.hpp"

namespace {


// ---- atan2pu 8 个精确象限点（Q=16，1.0 = from_bits(0x00010000)）----
    static_assert(ymd::math::atan2pu<16>(ymd::math::fixed<16, int32_t>::from_bits(0x00010000), ymd::math::fixed<16, int32_t>::from_bits(0x00010000)).to_bits() == 0x20000000u);
    static_assert(ymd::math::atan2pu<16>(ymd::math::fixed<16, int32_t>::from_bits(0x00000000), ymd::math::fixed<16, int32_t>::from_bits(0x00010000)).to_bits() == 0x00000000u);
    static_assert(ymd::math::atan2pu<16>(ymd::math::fixed<16, int32_t>::from_bits(0x00010000), ymd::math::fixed<16, int32_t>::from_bits(0x00000000)).to_bits() == 0x40000000u);
    static_assert(ymd::math::atan2pu<16>(ymd::math::fixed<16, int32_t>::from_bits(0x00000000), ymd::math::fixed<16, int32_t>::from_bits(0xFFFF0000)).to_bits() == 0x80000000u);
    static_assert(ymd::math::atan2pu<16>(ymd::math::fixed<16, int32_t>::from_bits(0xFFFF0000), ymd::math::fixed<16, int32_t>::from_bits(0x00000000)).to_bits() == 0xBFFFFFFFu);
    static_assert(ymd::math::atan2pu<16>(ymd::math::fixed<16, int32_t>::from_bits(0x00010000), ymd::math::fixed<16, int32_t>::from_bits(0xFFFF0000)).to_bits() == 0x60000000u);
    static_assert(ymd::math::atan2pu<16>(ymd::math::fixed<16, int32_t>::from_bits(0xFFFF0000), ymd::math::fixed<16, int32_t>::from_bits(0xFFFF0000)).to_bits() == 0x9FFFFFFFu);
    static_assert(ymd::math::atan2pu<16>(ymd::math::fixed<16, int32_t>::from_bits(0xFFFF0000), ymd::math::fixed<16, int32_t>::from_bits(0x00010000)).to_bits() == 0xDFFFFFFFu);

// ---- atan_transform_ratio_to_pu 抽查（最坏点/接缝点/边界）----
    static_assert(ymd::fxmath::impl::atan_transform_ratio_to_pu(0x00000000u) == 0x00000000u);
    static_assert(ymd::fxmath::impl::atan_transform_ratio_to_pu(0x00000001u) == 0x00000000u);
    static_assert(ymd::fxmath::impl::atan_transform_ratio_to_pu(0x00000002u) == 0x00000000u);
    static_assert(ymd::fxmath::impl::atan_transform_ratio_to_pu(0x00000008u) == 0x00000001u);
    static_assert(ymd::fxmath::impl::atan_transform_ratio_to_pu(0x08000000u) == 0x0145D7E1u);
    static_assert(ymd::fxmath::impl::atan_transform_ratio_to_pu(0x0FFFFFFFu) == 0x028B0D42u);
    static_assert(ymd::fxmath::impl::atan_transform_ratio_to_pu(0x10000000u) == 0x028B0D43u);
    static_assert(ymd::fxmath::impl::atan_transform_ratio_to_pu(0x18000000u) == 0x03CEFF8Au);
    static_assert(ymd::fxmath::impl::atan_transform_ratio_to_pu(0x20000000u) == 0x051111D4u);
    static_assert(ymd::fxmath::impl::atan_transform_ratio_to_pu(0x28000000u) == 0x0650ACB6u);
    static_assert(ymd::fxmath::impl::atan_transform_ratio_to_pu(0x30000000u) == 0x078D3FCEu);
    static_assert(ymd::fxmath::impl::atan_transform_ratio_to_pu(0x38000000u) == 0x08C64325u);
    static_assert(ymd::fxmath::impl::atan_transform_ratio_to_pu(0x40000000u) == 0x09FB385Au);
    static_assert(ymd::fxmath::impl::atan_transform_ratio_to_pu(0x48000000u) == 0x0B2BAB94u);
    static_assert(ymd::fxmath::impl::atan_transform_ratio_to_pu(0x50000000u) == 0x0C57342Au);
    static_assert(ymd::fxmath::impl::atan_transform_ratio_to_pu(0x58000000u) == 0x0D7D7514u);
    static_assert(ymd::fxmath::impl::atan_transform_ratio_to_pu(0x60000000u) == 0x0E9E1D23u);
    static_assert(ymd::fxmath::impl::atan_transform_ratio_to_pu(0x68000000u) == 0x0FB8E6F8u);
    static_assert(ymd::fxmath::impl::atan_transform_ratio_to_pu(0x70000000u) == 0x10CD98D1u);
    static_assert(ymd::fxmath::impl::atan_transform_ratio_to_pu(0x78000000u) == 0x11DC0422u);
    static_assert(ymd::fxmath::impl::atan_transform_ratio_to_pu(0x7FFFFFFFu) == 0x12E4051Cu);
    static_assert(ymd::fxmath::impl::atan_transform_ratio_to_pu(0x80000000u) == 0x12E4051Du);
    static_assert(ymd::fxmath::impl::atan_transform_ratio_to_pu(0x88000000u) == 0x13E58203u);
    static_assert(ymd::fxmath::impl::atan_transform_ratio_to_pu(0x90000000u) == 0x14E06A79u);
    static_assert(ymd::fxmath::impl::atan_transform_ratio_to_pu(0x98000000u) == 0x15D4B6C4u);
    static_assert(ymd::fxmath::impl::atan_transform_ratio_to_pu(0xA0000000u) == 0x16C266F6u);
    static_assert(ymd::fxmath::impl::atan_transform_ratio_to_pu(0xA8000000u) == 0x17A9822Cu);
    static_assert(ymd::fxmath::impl::atan_transform_ratio_to_pu(0xB0000000u) == 0x188A15BBu);
    static_assert(ymd::fxmath::impl::atan_transform_ratio_to_pu(0xB8000000u) == 0x1964346Du);
    static_assert(ymd::fxmath::impl::atan_transform_ratio_to_pu(0xC0000000u) == 0x1A37F5C4u);
    static_assert(ymd::fxmath::impl::atan_transform_ratio_to_pu(0xC8000000u) == 0x1B057547u);
    static_assert(ymd::fxmath::impl::atan_transform_ratio_to_pu(0xD0000000u) == 0x1BCCD1DFu);
    static_assert(ymd::fxmath::impl::atan_transform_ratio_to_pu(0xD8000000u) == 0x1C8E2D39u);
    static_assert(ymd::fxmath::impl::atan_transform_ratio_to_pu(0xE0000000u) == 0x1D49AB3Au);
    static_assert(ymd::fxmath::impl::atan_transform_ratio_to_pu(0xE8000000u) == 0x1DFF718Au);
    static_assert(ymd::fxmath::impl::atan_transform_ratio_to_pu(0xF0000000u) == 0x1EAFA71Du);
    static_assert(ymd::fxmath::impl::atan_transform_ratio_to_pu(0xF7EC104Eu) == 0x1F58D0B1u);
    static_assert(ymd::fxmath::impl::atan_transform_ratio_to_pu(0xF8000000u) == 0x1F5A73CBu);
    static_assert(ymd::fxmath::impl::atan_transform_ratio_to_pu(0xFFFFFFFEu) == 0x1FFFFFFEu);
    static_assert(ymd::fxmath::impl::atan_transform_ratio_to_pu(0xFFFFFFFFu) == 0x1FFFFFFEu);

// ---- atanpu Q=16 边界值 ----
    static_assert(ymd::math::atanpu<16>(ymd::math::fixed<16, int32_t>::from_bits(0x00000000)).to_bits() == 0x00000000u);
    static_assert(ymd::math::atanpu<16>(ymd::math::fixed<16, int32_t>::from_bits(0x00000001)).to_bits() == 0x000028BEu);
    static_assert(ymd::math::atanpu<16>(ymd::math::fixed<16, int32_t>::from_bits(0xFFFFFFFF)).to_bits() == 0xFFFFD741u);
    static_assert(ymd::math::atanpu<16>(ymd::math::fixed<16, int32_t>::from_bits(0x0000FFFF)).to_bits() == 0x1FFFEB9Fu);
    static_assert(ymd::math::atanpu<16>(ymd::math::fixed<16, int32_t>::from_bits(0x00010000)).to_bits() == 0x20000000u);
    static_assert(ymd::math::atanpu<16>(ymd::math::fixed<16, int32_t>::from_bits(0x00010001)).to_bits() == 0x20001461u);
    static_assert(ymd::math::atanpu<16>(ymd::math::fixed<16, int32_t>::from_bits(0xFFFEFFFF)).to_bits() == 0xDFFFEB9Eu);
    static_assert(ymd::math::atanpu<16>(ymd::math::fixed<16, int32_t>::from_bits(0xFFFF0000)).to_bits() == 0xDFFFFFFFu);
    static_assert(ymd::math::atanpu<16>(ymd::math::fixed<16, int32_t>::from_bits(0xFFFF0001)).to_bits() == 0xE0001460u);
    static_assert(ymd::math::atanpu<16>(ymd::math::fixed<16, int32_t>::from_bits(0x7FFFFFFF)).to_bits() == 0x3FFFAE84u);
    static_assert(ymd::math::atanpu<16>(ymd::math::fixed<16, int32_t>::from_bits(0x80000000)).to_bits() == 0xC000517Bu);
    static_assert(ymd::math::atanpu<16>(ymd::math::fixed<16, int32_t>::from_bits(0xFFFEF42B)).to_bits() == 0xDF1471BEu);

// ---- atanpu Q=29 边界值 ----
    static_assert(ymd::math::atanpu<29>(ymd::math::fixed<29, int32_t>::from_bits(0x00000000)).to_bits() == 0x00000000u);
    static_assert(ymd::math::atanpu<29>(ymd::math::fixed<29, int32_t>::from_bits(0x00000001)).to_bits() == 0x00000001u);
    static_assert(ymd::math::atanpu<29>(ymd::math::fixed<29, int32_t>::from_bits(0xFFFFFFFF)).to_bits() == 0xFFFFFFFEu);
    static_assert(ymd::math::atanpu<29>(ymd::math::fixed<29, int32_t>::from_bits(0x1FFFFFFF)).to_bits() == 0x1FFFFFFDu);
    static_assert(ymd::math::atanpu<29>(ymd::math::fixed<29, int32_t>::from_bits(0x20000000)).to_bits() == 0x20000000u);
    static_assert(ymd::math::atanpu<29>(ymd::math::fixed<29, int32_t>::from_bits(0x20000001)).to_bits() == 0x20000002u);
    static_assert(ymd::math::atanpu<29>(ymd::math::fixed<29, int32_t>::from_bits(0xDFFFFFFF)).to_bits() == 0xDFFFFFFDu);
    static_assert(ymd::math::atanpu<29>(ymd::math::fixed<29, int32_t>::from_bits(0xE0000000)).to_bits() == 0xDFFFFFFFu);
    static_assert(ymd::math::atanpu<29>(ymd::math::fixed<29, int32_t>::from_bits(0xE0000001)).to_bits() == 0xE0000002u);
    static_assert(ymd::math::atanpu<29>(ymd::math::fixed<29, int32_t>::from_bits(0x7FFFFFFF)).to_bits() == 0x3604C7A6u);
    static_assert(ymd::math::atanpu<29>(ymd::math::fixed<29, int32_t>::from_bits(0x80000000)).to_bits() == 0xC9FB3859u);
    static_assert(ymd::math::atanpu<29>(ymd::math::fixed<29, int32_t>::from_bits(0xDEF079B7)).to_bits() == 0xDF55F99Fu);

// 段 1 统计：72 条 static_assert


// ============ atan2pu Q=16（原始位型，量纲无关） ============
    static_assert(ymd::math::atan2pu<16>(ymd::math::fixed<16, int32_t>::from_bits(0x80000000), ymd::math::fixed<16, int32_t>::from_bits(0x80000000)).to_bits() == 0x9FFFFFFFu);
    static_assert(ymd::math::atan2pu<16>(ymd::math::fixed<16, int32_t>::from_bits(0x80000000), ymd::math::fixed<16, int32_t>::from_bits(0xC0000000)).to_bits() == 0xAD1BFAE2u);
    static_assert(ymd::math::atan2pu<16>(ymd::math::fixed<16, int32_t>::from_bits(0x80000000), ymd::math::fixed<16, int32_t>::from_bits(0xE0000000)).to_bits() == 0xB604C7A5u);
    static_assert(ymd::math::atan2pu<16>(ymd::math::fixed<16, int32_t>::from_bits(0x80000000), ymd::math::fixed<16, int32_t>::from_bits(0xFFFFFC18)).to_bits() == 0xBFFFFEC1u);
    static_assert(ymd::math::atan2pu<16>(ymd::math::fixed<16, int32_t>::from_bits(0x80000000), ymd::math::fixed<16, int32_t>::from_bits(0xFFFFFFFF)).to_bits() == 0xBFFFFFFFu);
    static_assert(ymd::math::atan2pu<16>(ymd::math::fixed<16, int32_t>::from_bits(0x80000000), ymd::math::fixed<16, int32_t>::from_bits(0x00000000)).to_bits() == 0xBFFFFFFFu);
    static_assert(ymd::math::atan2pu<16>(ymd::math::fixed<16, int32_t>::from_bits(0x80000000), ymd::math::fixed<16, int32_t>::from_bits(0x00000001)).to_bits() == 0xBFFFFFFFu);
    static_assert(ymd::math::atan2pu<16>(ymd::math::fixed<16, int32_t>::from_bits(0x80000000), ymd::math::fixed<16, int32_t>::from_bits(0x000003E8)).to_bits() == 0xC000013Du);
    static_assert(ymd::math::atan2pu<16>(ymd::math::fixed<16, int32_t>::from_bits(0x80000000), ymd::math::fixed<16, int32_t>::from_bits(0x20000000)).to_bits() == 0xC9FB3859u);
    static_assert(ymd::math::atan2pu<16>(ymd::math::fixed<16, int32_t>::from_bits(0x80000000), ymd::math::fixed<16, int32_t>::from_bits(0x40000000)).to_bits() == 0xD2E4051Cu);
    static_assert(ymd::math::atan2pu<16>(ymd::math::fixed<16, int32_t>::from_bits(0x80000000), ymd::math::fixed<16, int32_t>::from_bits(0x7FFFFFFF)).to_bits() == 0xDFFFFFFDu);
    static_assert(ymd::math::atan2pu<16>(ymd::math::fixed<16, int32_t>::from_bits(0xC0000000), ymd::math::fixed<16, int32_t>::from_bits(0x80000000)).to_bits() == 0x92E4051Cu);
    static_assert(ymd::math::atan2pu<16>(ymd::math::fixed<16, int32_t>::from_bits(0xC0000000), ymd::math::fixed<16, int32_t>::from_bits(0xC0000000)).to_bits() == 0x9FFFFFFFu);
    static_assert(ymd::math::atan2pu<16>(ymd::math::fixed<16, int32_t>::from_bits(0xC0000000), ymd::math::fixed<16, int32_t>::from_bits(0xE0000000)).to_bits() == 0xAD1BFAE2u);
    static_assert(ymd::math::atan2pu<16>(ymd::math::fixed<16, int32_t>::from_bits(0xC0000000), ymd::math::fixed<16, int32_t>::from_bits(0xFFFFFC18)).to_bits() == 0xBFFFFD83u);
    static_assert(ymd::math::atan2pu<16>(ymd::math::fixed<16, int32_t>::from_bits(0xC0000000), ymd::math::fixed<16, int32_t>::from_bits(0xFFFFFFFF)).to_bits() == 0xBFFFFFFFu);
    static_assert(ymd::math::atan2pu<16>(ymd::math::fixed<16, int32_t>::from_bits(0xC0000000), ymd::math::fixed<16, int32_t>::from_bits(0x00000000)).to_bits() == 0xBFFFFFFFu);
    static_assert(ymd::math::atan2pu<16>(ymd::math::fixed<16, int32_t>::from_bits(0xC0000000), ymd::math::fixed<16, int32_t>::from_bits(0x00000001)).to_bits() == 0xBFFFFFFFu);
    static_assert(ymd::math::atan2pu<16>(ymd::math::fixed<16, int32_t>::from_bits(0xC0000000), ymd::math::fixed<16, int32_t>::from_bits(0x000003E8)).to_bits() == 0xC000027Bu);
    static_assert(ymd::math::atan2pu<16>(ymd::math::fixed<16, int32_t>::from_bits(0xC0000000), ymd::math::fixed<16, int32_t>::from_bits(0x20000000)).to_bits() == 0xD2E4051Cu);
    static_assert(ymd::math::atan2pu<16>(ymd::math::fixed<16, int32_t>::from_bits(0xC0000000), ymd::math::fixed<16, int32_t>::from_bits(0x40000000)).to_bits() == 0xDFFFFFFFu);
    static_assert(ymd::math::atan2pu<16>(ymd::math::fixed<16, int32_t>::from_bits(0xC0000000), ymd::math::fixed<16, int32_t>::from_bits(0x7FFFFFFF)).to_bits() == 0xED1BFAE2u);
    static_assert(ymd::math::atan2pu<16>(ymd::math::fixed<16, int32_t>::from_bits(0xE0000000), ymd::math::fixed<16, int32_t>::from_bits(0x80000000)).to_bits() == 0x89FB3859u);
    static_assert(ymd::math::atan2pu<16>(ymd::math::fixed<16, int32_t>::from_bits(0xE0000000), ymd::math::fixed<16, int32_t>::from_bits(0xC0000000)).to_bits() == 0x92E4051Cu);
    static_assert(ymd::math::atan2pu<16>(ymd::math::fixed<16, int32_t>::from_bits(0xE0000000), ymd::math::fixed<16, int32_t>::from_bits(0xE0000000)).to_bits() == 0x9FFFFFFFu);
    static_assert(ymd::math::atan2pu<16>(ymd::math::fixed<16, int32_t>::from_bits(0xE0000000), ymd::math::fixed<16, int32_t>::from_bits(0xFFFFFC18)).to_bits() == 0xBFFFFB06u);
    static_assert(ymd::math::atan2pu<16>(ymd::math::fixed<16, int32_t>::from_bits(0xE0000000), ymd::math::fixed<16, int32_t>::from_bits(0xFFFFFFFF)).to_bits() == 0xBFFFFFFEu);
    static_assert(ymd::math::atan2pu<16>(ymd::math::fixed<16, int32_t>::from_bits(0xE0000000), ymd::math::fixed<16, int32_t>::from_bits(0x00000000)).to_bits() == 0xBFFFFFFFu);
    static_assert(ymd::math::atan2pu<16>(ymd::math::fixed<16, int32_t>::from_bits(0xE0000000), ymd::math::fixed<16, int32_t>::from_bits(0x00000001)).to_bits() == 0xC0000000u);
    static_assert(ymd::math::atan2pu<16>(ymd::math::fixed<16, int32_t>::from_bits(0xE0000000), ymd::math::fixed<16, int32_t>::from_bits(0x000003E8)).to_bits() == 0xC00004F8u);
    static_assert(ymd::math::atan2pu<16>(ymd::math::fixed<16, int32_t>::from_bits(0xE0000000), ymd::math::fixed<16, int32_t>::from_bits(0x20000000)).to_bits() == 0xDFFFFFFFu);
    static_assert(ymd::math::atan2pu<16>(ymd::math::fixed<16, int32_t>::from_bits(0xE0000000), ymd::math::fixed<16, int32_t>::from_bits(0x40000000)).to_bits() == 0xED1BFAE2u);
    static_assert(ymd::math::atan2pu<16>(ymd::math::fixed<16, int32_t>::from_bits(0xE0000000), ymd::math::fixed<16, int32_t>::from_bits(0x7FFFFFFF)).to_bits() == 0xF604C7A5u);
    static_assert(ymd::math::atan2pu<16>(ymd::math::fixed<16, int32_t>::from_bits(0xFFFFFC18), ymd::math::fixed<16, int32_t>::from_bits(0x80000000)).to_bits() == 0x8000013Du);
    static_assert(ymd::math::atan2pu<16>(ymd::math::fixed<16, int32_t>::from_bits(0xFFFFFC18), ymd::math::fixed<16, int32_t>::from_bits(0xC0000000)).to_bits() == 0x8000027Bu);
    static_assert(ymd::math::atan2pu<16>(ymd::math::fixed<16, int32_t>::from_bits(0xFFFFFC18), ymd::math::fixed<16, int32_t>::from_bits(0xE0000000)).to_bits() == 0x800004F8u);
    static_assert(ymd::math::atan2pu<16>(ymd::math::fixed<16, int32_t>::from_bits(0xFFFFFC18), ymd::math::fixed<16, int32_t>::from_bits(0xFFFFFC18)).to_bits() == 0x9FFFFFFFu);
    static_assert(ymd::math::atan2pu<16>(ymd::math::fixed<16, int32_t>::from_bits(0xFFFFFC18), ymd::math::fixed<16, int32_t>::from_bits(0xFFFFFFFF)).to_bits() == 0xBFF591D2u);
    static_assert(ymd::math::atan2pu<16>(ymd::math::fixed<16, int32_t>::from_bits(0xFFFFFC18), ymd::math::fixed<16, int32_t>::from_bits(0x00000000)).to_bits() == 0xBFFFFFFFu);
    static_assert(ymd::math::atan2pu<16>(ymd::math::fixed<16, int32_t>::from_bits(0xFFFFFC18), ymd::math::fixed<16, int32_t>::from_bits(0x00000001)).to_bits() == 0xC00A6E2Cu);
    static_assert(ymd::math::atan2pu<16>(ymd::math::fixed<16, int32_t>::from_bits(0xFFFFFC18), ymd::math::fixed<16, int32_t>::from_bits(0x000003E8)).to_bits() == 0xDFFFFFFFu);
    static_assert(ymd::math::atan2pu<16>(ymd::math::fixed<16, int32_t>::from_bits(0xFFFFFC18), ymd::math::fixed<16, int32_t>::from_bits(0x20000000)).to_bits() == 0xFFFFFB06u);
    static_assert(ymd::math::atan2pu<16>(ymd::math::fixed<16, int32_t>::from_bits(0xFFFFFC18), ymd::math::fixed<16, int32_t>::from_bits(0x40000000)).to_bits() == 0xFFFFFD83u);
    static_assert(ymd::math::atan2pu<16>(ymd::math::fixed<16, int32_t>::from_bits(0xFFFFFC18), ymd::math::fixed<16, int32_t>::from_bits(0x7FFFFFFF)).to_bits() == 0xFFFFFEC1u);
    static_assert(ymd::math::atan2pu<16>(ymd::math::fixed<16, int32_t>::from_bits(0xFFFFFFFF), ymd::math::fixed<16, int32_t>::from_bits(0x80000000)).to_bits() == 0x7FFFFFFFu);
    static_assert(ymd::math::atan2pu<16>(ymd::math::fixed<16, int32_t>::from_bits(0xFFFFFFFF), ymd::math::fixed<16, int32_t>::from_bits(0xC0000000)).to_bits() == 0x7FFFFFFFu);
    static_assert(ymd::math::atan2pu<16>(ymd::math::fixed<16, int32_t>::from_bits(0xFFFFFFFF), ymd::math::fixed<16, int32_t>::from_bits(0xE0000000)).to_bits() == 0x80000000u);
    static_assert(ymd::math::atan2pu<16>(ymd::math::fixed<16, int32_t>::from_bits(0xFFFFFFFF), ymd::math::fixed<16, int32_t>::from_bits(0xFFFFFC18)).to_bits() == 0x800A6E2Cu);
    static_assert(ymd::math::atan2pu<16>(ymd::math::fixed<16, int32_t>::from_bits(0xFFFFFFFF), ymd::math::fixed<16, int32_t>::from_bits(0xFFFFFFFF)).to_bits() == 0x9FFFFFFFu);
    static_assert(ymd::math::atan2pu<16>(ymd::math::fixed<16, int32_t>::from_bits(0xFFFFFFFF), ymd::math::fixed<16, int32_t>::from_bits(0x00000000)).to_bits() == 0xBFFFFFFFu);
    static_assert(ymd::math::atan2pu<16>(ymd::math::fixed<16, int32_t>::from_bits(0xFFFFFFFF), ymd::math::fixed<16, int32_t>::from_bits(0x00000001)).to_bits() == 0xDFFFFFFFu);
    static_assert(ymd::math::atan2pu<16>(ymd::math::fixed<16, int32_t>::from_bits(0xFFFFFFFF), ymd::math::fixed<16, int32_t>::from_bits(0x000003E8)).to_bits() == 0xFFF591D2u);
    static_assert(ymd::math::atan2pu<16>(ymd::math::fixed<16, int32_t>::from_bits(0xFFFFFFFF), ymd::math::fixed<16, int32_t>::from_bits(0x20000000)).to_bits() == 0xFFFFFFFEu);
    static_assert(ymd::math::atan2pu<16>(ymd::math::fixed<16, int32_t>::from_bits(0xFFFFFFFF), ymd::math::fixed<16, int32_t>::from_bits(0x40000000)).to_bits() == 0xFFFFFFFFu);
    static_assert(ymd::math::atan2pu<16>(ymd::math::fixed<16, int32_t>::from_bits(0xFFFFFFFF), ymd::math::fixed<16, int32_t>::from_bits(0x7FFFFFFF)).to_bits() == 0xFFFFFFFFu);
    static_assert(ymd::math::atan2pu<16>(ymd::math::fixed<16, int32_t>::from_bits(0x00000000), ymd::math::fixed<16, int32_t>::from_bits(0x80000000)).to_bits() == 0x80000000u);
    static_assert(ymd::math::atan2pu<16>(ymd::math::fixed<16, int32_t>::from_bits(0x00000000), ymd::math::fixed<16, int32_t>::from_bits(0xC0000000)).to_bits() == 0x80000000u);
    static_assert(ymd::math::atan2pu<16>(ymd::math::fixed<16, int32_t>::from_bits(0x00000000), ymd::math::fixed<16, int32_t>::from_bits(0xE0000000)).to_bits() == 0x80000000u);
    static_assert(ymd::math::atan2pu<16>(ymd::math::fixed<16, int32_t>::from_bits(0x00000000), ymd::math::fixed<16, int32_t>::from_bits(0xFFFFFC18)).to_bits() == 0x80000000u);
    static_assert(ymd::math::atan2pu<16>(ymd::math::fixed<16, int32_t>::from_bits(0x00000000), ymd::math::fixed<16, int32_t>::from_bits(0xFFFFFFFF)).to_bits() == 0x80000000u);
    static_assert(ymd::math::atan2pu<16>(ymd::math::fixed<16, int32_t>::from_bits(0x00000000), ymd::math::fixed<16, int32_t>::from_bits(0x00000001)).to_bits() == 0x00000000u);
    static_assert(ymd::math::atan2pu<16>(ymd::math::fixed<16, int32_t>::from_bits(0x00000000), ymd::math::fixed<16, int32_t>::from_bits(0x000003E8)).to_bits() == 0x00000000u);
    static_assert(ymd::math::atan2pu<16>(ymd::math::fixed<16, int32_t>::from_bits(0x00000000), ymd::math::fixed<16, int32_t>::from_bits(0x20000000)).to_bits() == 0x00000000u);
    static_assert(ymd::math::atan2pu<16>(ymd::math::fixed<16, int32_t>::from_bits(0x00000000), ymd::math::fixed<16, int32_t>::from_bits(0x40000000)).to_bits() == 0x00000000u);
    static_assert(ymd::math::atan2pu<16>(ymd::math::fixed<16, int32_t>::from_bits(0x00000000), ymd::math::fixed<16, int32_t>::from_bits(0x7FFFFFFF)).to_bits() == 0x00000000u);
    static_assert(ymd::math::atan2pu<16>(ymd::math::fixed<16, int32_t>::from_bits(0x00000001), ymd::math::fixed<16, int32_t>::from_bits(0x80000000)).to_bits() == 0x80000000u);
    static_assert(ymd::math::atan2pu<16>(ymd::math::fixed<16, int32_t>::from_bits(0x00000001), ymd::math::fixed<16, int32_t>::from_bits(0xC0000000)).to_bits() == 0x80000000u);
    static_assert(ymd::math::atan2pu<16>(ymd::math::fixed<16, int32_t>::from_bits(0x00000001), ymd::math::fixed<16, int32_t>::from_bits(0xE0000000)).to_bits() == 0x7FFFFFFFu);
    static_assert(ymd::math::atan2pu<16>(ymd::math::fixed<16, int32_t>::from_bits(0x00000001), ymd::math::fixed<16, int32_t>::from_bits(0xFFFFFC18)).to_bits() == 0x7FF591D3u);
    static_assert(ymd::math::atan2pu<16>(ymd::math::fixed<16, int32_t>::from_bits(0x00000001), ymd::math::fixed<16, int32_t>::from_bits(0xFFFFFFFF)).to_bits() == 0x60000000u);
    static_assert(ymd::math::atan2pu<16>(ymd::math::fixed<16, int32_t>::from_bits(0x00000001), ymd::math::fixed<16, int32_t>::from_bits(0x00000000)).to_bits() == 0x40000000u);
    static_assert(ymd::math::atan2pu<16>(ymd::math::fixed<16, int32_t>::from_bits(0x00000001), ymd::math::fixed<16, int32_t>::from_bits(0x00000001)).to_bits() == 0x20000000u);
    static_assert(ymd::math::atan2pu<16>(ymd::math::fixed<16, int32_t>::from_bits(0x00000001), ymd::math::fixed<16, int32_t>::from_bits(0x000003E8)).to_bits() == 0x000A6E2Du);
    static_assert(ymd::math::atan2pu<16>(ymd::math::fixed<16, int32_t>::from_bits(0x00000001), ymd::math::fixed<16, int32_t>::from_bits(0x20000000)).to_bits() == 0x00000001u);
    static_assert(ymd::math::atan2pu<16>(ymd::math::fixed<16, int32_t>::from_bits(0x00000001), ymd::math::fixed<16, int32_t>::from_bits(0x40000000)).to_bits() == 0x00000000u);
    static_assert(ymd::math::atan2pu<16>(ymd::math::fixed<16, int32_t>::from_bits(0x00000001), ymd::math::fixed<16, int32_t>::from_bits(0x7FFFFFFF)).to_bits() == 0x00000000u);
    static_assert(ymd::math::atan2pu<16>(ymd::math::fixed<16, int32_t>::from_bits(0x000003E8), ymd::math::fixed<16, int32_t>::from_bits(0x80000000)).to_bits() == 0x7FFFFEC2u);
    static_assert(ymd::math::atan2pu<16>(ymd::math::fixed<16, int32_t>::from_bits(0x000003E8), ymd::math::fixed<16, int32_t>::from_bits(0xC0000000)).to_bits() == 0x7FFFFD84u);
    static_assert(ymd::math::atan2pu<16>(ymd::math::fixed<16, int32_t>::from_bits(0x000003E8), ymd::math::fixed<16, int32_t>::from_bits(0xE0000000)).to_bits() == 0x7FFFFB07u);
    static_assert(ymd::math::atan2pu<16>(ymd::math::fixed<16, int32_t>::from_bits(0x000003E8), ymd::math::fixed<16, int32_t>::from_bits(0xFFFFFC18)).to_bits() == 0x60000000u);
    static_assert(ymd::math::atan2pu<16>(ymd::math::fixed<16, int32_t>::from_bits(0x000003E8), ymd::math::fixed<16, int32_t>::from_bits(0xFFFFFFFF)).to_bits() == 0x400A6E2Du);
    static_assert(ymd::math::atan2pu<16>(ymd::math::fixed<16, int32_t>::from_bits(0x000003E8), ymd::math::fixed<16, int32_t>::from_bits(0x00000000)).to_bits() == 0x40000000u);
    static_assert(ymd::math::atan2pu<16>(ymd::math::fixed<16, int32_t>::from_bits(0x000003E8), ymd::math::fixed<16, int32_t>::from_bits(0x00000001)).to_bits() == 0x3FF591D3u);
    static_assert(ymd::math::atan2pu<16>(ymd::math::fixed<16, int32_t>::from_bits(0x000003E8), ymd::math::fixed<16, int32_t>::from_bits(0x000003E8)).to_bits() == 0x20000000u);
    static_assert(ymd::math::atan2pu<16>(ymd::math::fixed<16, int32_t>::from_bits(0x000003E8), ymd::math::fixed<16, int32_t>::from_bits(0x20000000)).to_bits() == 0x000004F9u);
    static_assert(ymd::math::atan2pu<16>(ymd::math::fixed<16, int32_t>::from_bits(0x000003E8), ymd::math::fixed<16, int32_t>::from_bits(0x40000000)).to_bits() == 0x0000027Cu);
    static_assert(ymd::math::atan2pu<16>(ymd::math::fixed<16, int32_t>::from_bits(0x000003E8), ymd::math::fixed<16, int32_t>::from_bits(0x7FFFFFFF)).to_bits() == 0x0000013Eu);
    static_assert(ymd::math::atan2pu<16>(ymd::math::fixed<16, int32_t>::from_bits(0x20000000), ymd::math::fixed<16, int32_t>::from_bits(0x80000000)).to_bits() == 0x7604C7A6u);
    static_assert(ymd::math::atan2pu<16>(ymd::math::fixed<16, int32_t>::from_bits(0x20000000), ymd::math::fixed<16, int32_t>::from_bits(0xC0000000)).to_bits() == 0x6D1BFAE3u);
    static_assert(ymd::math::atan2pu<16>(ymd::math::fixed<16, int32_t>::from_bits(0x20000000), ymd::math::fixed<16, int32_t>::from_bits(0xE0000000)).to_bits() == 0x60000000u);
    static_assert(ymd::math::atan2pu<16>(ymd::math::fixed<16, int32_t>::from_bits(0x20000000), ymd::math::fixed<16, int32_t>::from_bits(0xFFFFFC18)).to_bits() == 0x400004F9u);
    static_assert(ymd::math::atan2pu<16>(ymd::math::fixed<16, int32_t>::from_bits(0x20000000), ymd::math::fixed<16, int32_t>::from_bits(0xFFFFFFFF)).to_bits() == 0x40000001u);
    static_assert(ymd::math::atan2pu<16>(ymd::math::fixed<16, int32_t>::from_bits(0x20000000), ymd::math::fixed<16, int32_t>::from_bits(0x00000000)).to_bits() == 0x40000000u);
    static_assert(ymd::math::atan2pu<16>(ymd::math::fixed<16, int32_t>::from_bits(0x20000000), ymd::math::fixed<16, int32_t>::from_bits(0x00000001)).to_bits() == 0x3FFFFFFFu);
    static_assert(ymd::math::atan2pu<16>(ymd::math::fixed<16, int32_t>::from_bits(0x20000000), ymd::math::fixed<16, int32_t>::from_bits(0x000003E8)).to_bits() == 0x3FFFFB07u);
    static_assert(ymd::math::atan2pu<16>(ymd::math::fixed<16, int32_t>::from_bits(0x20000000), ymd::math::fixed<16, int32_t>::from_bits(0x20000000)).to_bits() == 0x20000000u);
    static_assert(ymd::math::atan2pu<16>(ymd::math::fixed<16, int32_t>::from_bits(0x20000000), ymd::math::fixed<16, int32_t>::from_bits(0x40000000)).to_bits() == 0x12E4051Du);
    static_assert(ymd::math::atan2pu<16>(ymd::math::fixed<16, int32_t>::from_bits(0x20000000), ymd::math::fixed<16, int32_t>::from_bits(0x7FFFFFFF)).to_bits() == 0x09FB385Au);
    static_assert(ymd::math::atan2pu<16>(ymd::math::fixed<16, int32_t>::from_bits(0x40000000), ymd::math::fixed<16, int32_t>::from_bits(0x80000000)).to_bits() == 0x6D1BFAE3u);
    static_assert(ymd::math::atan2pu<16>(ymd::math::fixed<16, int32_t>::from_bits(0x40000000), ymd::math::fixed<16, int32_t>::from_bits(0xC0000000)).to_bits() == 0x60000000u);
    static_assert(ymd::math::atan2pu<16>(ymd::math::fixed<16, int32_t>::from_bits(0x40000000), ymd::math::fixed<16, int32_t>::from_bits(0xE0000000)).to_bits() == 0x52E4051Du);
    static_assert(ymd::math::atan2pu<16>(ymd::math::fixed<16, int32_t>::from_bits(0x40000000), ymd::math::fixed<16, int32_t>::from_bits(0xFFFFFC18)).to_bits() == 0x4000027Cu);
    static_assert(ymd::math::atan2pu<16>(ymd::math::fixed<16, int32_t>::from_bits(0x40000000), ymd::math::fixed<16, int32_t>::from_bits(0xFFFFFFFF)).to_bits() == 0x40000000u);
    static_assert(ymd::math::atan2pu<16>(ymd::math::fixed<16, int32_t>::from_bits(0x40000000), ymd::math::fixed<16, int32_t>::from_bits(0x00000000)).to_bits() == 0x40000000u);
    static_assert(ymd::math::atan2pu<16>(ymd::math::fixed<16, int32_t>::from_bits(0x40000000), ymd::math::fixed<16, int32_t>::from_bits(0x00000001)).to_bits() == 0x40000000u);
    static_assert(ymd::math::atan2pu<16>(ymd::math::fixed<16, int32_t>::from_bits(0x40000000), ymd::math::fixed<16, int32_t>::from_bits(0x000003E8)).to_bits() == 0x3FFFFD84u);
    static_assert(ymd::math::atan2pu<16>(ymd::math::fixed<16, int32_t>::from_bits(0x40000000), ymd::math::fixed<16, int32_t>::from_bits(0x20000000)).to_bits() == 0x2D1BFAE3u);
    static_assert(ymd::math::atan2pu<16>(ymd::math::fixed<16, int32_t>::from_bits(0x40000000), ymd::math::fixed<16, int32_t>::from_bits(0x40000000)).to_bits() == 0x20000000u);
    static_assert(ymd::math::atan2pu<16>(ymd::math::fixed<16, int32_t>::from_bits(0x40000000), ymd::math::fixed<16, int32_t>::from_bits(0x7FFFFFFF)).to_bits() == 0x12E4051Du);
    static_assert(ymd::math::atan2pu<16>(ymd::math::fixed<16, int32_t>::from_bits(0x7FFFFFFF), ymd::math::fixed<16, int32_t>::from_bits(0x80000000)).to_bits() == 0x60000002u);
    static_assert(ymd::math::atan2pu<16>(ymd::math::fixed<16, int32_t>::from_bits(0x7FFFFFFF), ymd::math::fixed<16, int32_t>::from_bits(0xC0000000)).to_bits() == 0x52E4051Du);
    static_assert(ymd::math::atan2pu<16>(ymd::math::fixed<16, int32_t>::from_bits(0x7FFFFFFF), ymd::math::fixed<16, int32_t>::from_bits(0xE0000000)).to_bits() == 0x49FB385Au);
    static_assert(ymd::math::atan2pu<16>(ymd::math::fixed<16, int32_t>::from_bits(0x7FFFFFFF), ymd::math::fixed<16, int32_t>::from_bits(0xFFFFFC18)).to_bits() == 0x4000013Eu);
    static_assert(ymd::math::atan2pu<16>(ymd::math::fixed<16, int32_t>::from_bits(0x7FFFFFFF), ymd::math::fixed<16, int32_t>::from_bits(0xFFFFFFFF)).to_bits() == 0x40000000u);
    static_assert(ymd::math::atan2pu<16>(ymd::math::fixed<16, int32_t>::from_bits(0x7FFFFFFF), ymd::math::fixed<16, int32_t>::from_bits(0x00000000)).to_bits() == 0x40000000u);
    static_assert(ymd::math::atan2pu<16>(ymd::math::fixed<16, int32_t>::from_bits(0x7FFFFFFF), ymd::math::fixed<16, int32_t>::from_bits(0x00000001)).to_bits() == 0x40000000u);
    static_assert(ymd::math::atan2pu<16>(ymd::math::fixed<16, int32_t>::from_bits(0x7FFFFFFF), ymd::math::fixed<16, int32_t>::from_bits(0x000003E8)).to_bits() == 0x3FFFFEC2u);
    static_assert(ymd::math::atan2pu<16>(ymd::math::fixed<16, int32_t>::from_bits(0x7FFFFFFF), ymd::math::fixed<16, int32_t>::from_bits(0x20000000)).to_bits() == 0x3604C7A6u);
    static_assert(ymd::math::atan2pu<16>(ymd::math::fixed<16, int32_t>::from_bits(0x7FFFFFFF), ymd::math::fixed<16, int32_t>::from_bits(0x40000000)).to_bits() == 0x2D1BFAE3u);
    static_assert(ymd::math::atan2pu<16>(ymd::math::fixed<16, int32_t>::from_bits(0x7FFFFFFF), ymd::math::fixed<16, int32_t>::from_bits(0x7FFFFFFF)).to_bits() == 0x20000000u);
    static_assert(ymd::math::atan2pu<16>(ymd::math::fixed<16, int32_t>::from_bits(0x00000002), ymd::math::fixed<16, int32_t>::from_bits(0x00000001)).to_bits() == 0x2D1BFAE3u);
    static_assert(ymd::math::atan2pu<16>(ymd::math::fixed<16, int32_t>::from_bits(0x00000002), ymd::math::fixed<16, int32_t>::from_bits(0xFFFFFFFF)).to_bits() == 0x52E4051Du);
    static_assert(ymd::math::atan2pu<16>(ymd::math::fixed<16, int32_t>::from_bits(0xFFFFFFFE), ymd::math::fixed<16, int32_t>::from_bits(0x00000001)).to_bits() == 0xD2E4051Cu);
    static_assert(ymd::math::atan2pu<16>(ymd::math::fixed<16, int32_t>::from_bits(0xFFFFFFFE), ymd::math::fixed<16, int32_t>::from_bits(0xFFFFFFFF)).to_bits() == 0xAD1BFAE2u);
    static_assert(ymd::math::atan2pu<16>(ymd::math::fixed<16, int32_t>::from_bits(0x00000001), ymd::math::fixed<16, int32_t>::from_bits(0x00000002)).to_bits() == 0x12E4051Du);
    static_assert(ymd::math::atan2pu<16>(ymd::math::fixed<16, int32_t>::from_bits(0x00000001), ymd::math::fixed<16, int32_t>::from_bits(0xFFFFFFFE)).to_bits() == 0x6D1BFAE3u);
    static_assert(ymd::math::atan2pu<16>(ymd::math::fixed<16, int32_t>::from_bits(0xFFFFFFFF), ymd::math::fixed<16, int32_t>::from_bits(0x00000002)).to_bits() == 0xED1BFAE2u);
    static_assert(ymd::math::atan2pu<16>(ymd::math::fixed<16, int32_t>::from_bits(0xFFFFFFFF), ymd::math::fixed<16, int32_t>::from_bits(0xFFFFFFFE)).to_bits() == 0x92E4051Cu);
    static_assert(ymd::math::atan2pu<16>(ymd::math::fixed<16, int32_t>::from_bits(0x10000001), ymd::math::fixed<16, int32_t>::from_bits(0x10000000)).to_bits() == 0x20000003u);
    static_assert(ymd::math::atan2pu<16>(ymd::math::fixed<16, int32_t>::from_bits(0x10000001), ymd::math::fixed<16, int32_t>::from_bits(0xF0000000)).to_bits() == 0x5FFFFFFDu);
    static_assert(ymd::math::atan2pu<16>(ymd::math::fixed<16, int32_t>::from_bits(0xEFFFFFFF), ymd::math::fixed<16, int32_t>::from_bits(0x10000000)).to_bits() == 0xDFFFFFFCu);
    static_assert(ymd::math::atan2pu<16>(ymd::math::fixed<16, int32_t>::from_bits(0xEFFFFFFF), ymd::math::fixed<16, int32_t>::from_bits(0xF0000000)).to_bits() == 0xA0000002u);
    static_assert(ymd::math::atan2pu<16>(ymd::math::fixed<16, int32_t>::from_bits(0x10000000), ymd::math::fixed<16, int32_t>::from_bits(0x10000001)).to_bits() == 0x1FFFFFFDu);
    static_assert(ymd::math::atan2pu<16>(ymd::math::fixed<16, int32_t>::from_bits(0x10000000), ymd::math::fixed<16, int32_t>::from_bits(0xEFFFFFFF)).to_bits() == 0x60000003u);
    static_assert(ymd::math::atan2pu<16>(ymd::math::fixed<16, int32_t>::from_bits(0xF0000000), ymd::math::fixed<16, int32_t>::from_bits(0x10000001)).to_bits() == 0xE0000002u);
    static_assert(ymd::math::atan2pu<16>(ymd::math::fixed<16, int32_t>::from_bits(0xF0000000), ymd::math::fixed<16, int32_t>::from_bits(0xEFFFFFFF)).to_bits() == 0x9FFFFFFCu);
    static_assert(ymd::math::atan2pu<16>(ymd::math::fixed<16, int32_t>::from_bits(0x7FFFFFFF), ymd::math::fixed<16, int32_t>::from_bits(0x7FFFFFFE)).to_bits() == 0x20000002u);
    static_assert(ymd::math::atan2pu<16>(ymd::math::fixed<16, int32_t>::from_bits(0x7FFFFFFF), ymd::math::fixed<16, int32_t>::from_bits(0x80000002)).to_bits() == 0x5FFFFFFEu);
    static_assert(ymd::math::atan2pu<16>(ymd::math::fixed<16, int32_t>::from_bits(0x80000001), ymd::math::fixed<16, int32_t>::from_bits(0x7FFFFFFE)).to_bits() == 0xDFFFFFFDu);
    static_assert(ymd::math::atan2pu<16>(ymd::math::fixed<16, int32_t>::from_bits(0x80000001), ymd::math::fixed<16, int32_t>::from_bits(0x80000002)).to_bits() == 0xA0000001u);
    static_assert(ymd::math::atan2pu<16>(ymd::math::fixed<16, int32_t>::from_bits(0x7FFFFFFE), ymd::math::fixed<16, int32_t>::from_bits(0x7FFFFFFF)).to_bits() == 0x1FFFFFFEu);
    static_assert(ymd::math::atan2pu<16>(ymd::math::fixed<16, int32_t>::from_bits(0x7FFFFFFE), ymd::math::fixed<16, int32_t>::from_bits(0x80000001)).to_bits() == 0x60000002u);
    static_assert(ymd::math::atan2pu<16>(ymd::math::fixed<16, int32_t>::from_bits(0x80000002), ymd::math::fixed<16, int32_t>::from_bits(0x7FFFFFFF)).to_bits() == 0xE0000001u);
    static_assert(ymd::math::atan2pu<16>(ymd::math::fixed<16, int32_t>::from_bits(0x80000002), ymd::math::fixed<16, int32_t>::from_bits(0x80000001)).to_bits() == 0x9FFFFFFDu);

// ============ atan2pu Q=29（原始位型，量纲无关） ============
    static_assert(ymd::math::atan2pu<29>(ymd::math::fixed<29, int32_t>::from_bits(0x80000000), ymd::math::fixed<29, int32_t>::from_bits(0x80000000)).to_bits() == 0x9FFFFFFFu);
    static_assert(ymd::math::atan2pu<29>(ymd::math::fixed<29, int32_t>::from_bits(0x80000000), ymd::math::fixed<29, int32_t>::from_bits(0xC0000000)).to_bits() == 0xAD1BFAE2u);
    static_assert(ymd::math::atan2pu<29>(ymd::math::fixed<29, int32_t>::from_bits(0x80000000), ymd::math::fixed<29, int32_t>::from_bits(0xE0000000)).to_bits() == 0xB604C7A5u);
    static_assert(ymd::math::atan2pu<29>(ymd::math::fixed<29, int32_t>::from_bits(0x80000000), ymd::math::fixed<29, int32_t>::from_bits(0xFFFFFC18)).to_bits() == 0xBFFFFEC1u);
    static_assert(ymd::math::atan2pu<29>(ymd::math::fixed<29, int32_t>::from_bits(0x80000000), ymd::math::fixed<29, int32_t>::from_bits(0xFFFFFFFF)).to_bits() == 0xBFFFFFFFu);
    static_assert(ymd::math::atan2pu<29>(ymd::math::fixed<29, int32_t>::from_bits(0x80000000), ymd::math::fixed<29, int32_t>::from_bits(0x00000000)).to_bits() == 0xBFFFFFFFu);
    static_assert(ymd::math::atan2pu<29>(ymd::math::fixed<29, int32_t>::from_bits(0x80000000), ymd::math::fixed<29, int32_t>::from_bits(0x00000001)).to_bits() == 0xBFFFFFFFu);
    static_assert(ymd::math::atan2pu<29>(ymd::math::fixed<29, int32_t>::from_bits(0x80000000), ymd::math::fixed<29, int32_t>::from_bits(0x000003E8)).to_bits() == 0xC000013Du);
    static_assert(ymd::math::atan2pu<29>(ymd::math::fixed<29, int32_t>::from_bits(0x80000000), ymd::math::fixed<29, int32_t>::from_bits(0x20000000)).to_bits() == 0xC9FB3859u);
    static_assert(ymd::math::atan2pu<29>(ymd::math::fixed<29, int32_t>::from_bits(0x80000000), ymd::math::fixed<29, int32_t>::from_bits(0x40000000)).to_bits() == 0xD2E4051Cu);
    static_assert(ymd::math::atan2pu<29>(ymd::math::fixed<29, int32_t>::from_bits(0x80000000), ymd::math::fixed<29, int32_t>::from_bits(0x7FFFFFFF)).to_bits() == 0xDFFFFFFDu);
    static_assert(ymd::math::atan2pu<29>(ymd::math::fixed<29, int32_t>::from_bits(0xC0000000), ymd::math::fixed<29, int32_t>::from_bits(0x80000000)).to_bits() == 0x92E4051Cu);
    static_assert(ymd::math::atan2pu<29>(ymd::math::fixed<29, int32_t>::from_bits(0xC0000000), ymd::math::fixed<29, int32_t>::from_bits(0xC0000000)).to_bits() == 0x9FFFFFFFu);
    static_assert(ymd::math::atan2pu<29>(ymd::math::fixed<29, int32_t>::from_bits(0xC0000000), ymd::math::fixed<29, int32_t>::from_bits(0xE0000000)).to_bits() == 0xAD1BFAE2u);
    static_assert(ymd::math::atan2pu<29>(ymd::math::fixed<29, int32_t>::from_bits(0xC0000000), ymd::math::fixed<29, int32_t>::from_bits(0xFFFFFC18)).to_bits() == 0xBFFFFD83u);
    static_assert(ymd::math::atan2pu<29>(ymd::math::fixed<29, int32_t>::from_bits(0xC0000000), ymd::math::fixed<29, int32_t>::from_bits(0xFFFFFFFF)).to_bits() == 0xBFFFFFFFu);
    static_assert(ymd::math::atan2pu<29>(ymd::math::fixed<29, int32_t>::from_bits(0xC0000000), ymd::math::fixed<29, int32_t>::from_bits(0x00000000)).to_bits() == 0xBFFFFFFFu);
    static_assert(ymd::math::atan2pu<29>(ymd::math::fixed<29, int32_t>::from_bits(0xC0000000), ymd::math::fixed<29, int32_t>::from_bits(0x00000001)).to_bits() == 0xBFFFFFFFu);
    static_assert(ymd::math::atan2pu<29>(ymd::math::fixed<29, int32_t>::from_bits(0xC0000000), ymd::math::fixed<29, int32_t>::from_bits(0x000003E8)).to_bits() == 0xC000027Bu);
    static_assert(ymd::math::atan2pu<29>(ymd::math::fixed<29, int32_t>::from_bits(0xC0000000), ymd::math::fixed<29, int32_t>::from_bits(0x20000000)).to_bits() == 0xD2E4051Cu);
    static_assert(ymd::math::atan2pu<29>(ymd::math::fixed<29, int32_t>::from_bits(0xC0000000), ymd::math::fixed<29, int32_t>::from_bits(0x40000000)).to_bits() == 0xDFFFFFFFu);
    static_assert(ymd::math::atan2pu<29>(ymd::math::fixed<29, int32_t>::from_bits(0xC0000000), ymd::math::fixed<29, int32_t>::from_bits(0x7FFFFFFF)).to_bits() == 0xED1BFAE2u);
    static_assert(ymd::math::atan2pu<29>(ymd::math::fixed<29, int32_t>::from_bits(0xE0000000), ymd::math::fixed<29, int32_t>::from_bits(0x80000000)).to_bits() == 0x89FB3859u);
    static_assert(ymd::math::atan2pu<29>(ymd::math::fixed<29, int32_t>::from_bits(0xE0000000), ymd::math::fixed<29, int32_t>::from_bits(0xC0000000)).to_bits() == 0x92E4051Cu);
    static_assert(ymd::math::atan2pu<29>(ymd::math::fixed<29, int32_t>::from_bits(0xE0000000), ymd::math::fixed<29, int32_t>::from_bits(0xE0000000)).to_bits() == 0x9FFFFFFFu);
    static_assert(ymd::math::atan2pu<29>(ymd::math::fixed<29, int32_t>::from_bits(0xE0000000), ymd::math::fixed<29, int32_t>::from_bits(0xFFFFFC18)).to_bits() == 0xBFFFFB06u);
    static_assert(ymd::math::atan2pu<29>(ymd::math::fixed<29, int32_t>::from_bits(0xE0000000), ymd::math::fixed<29, int32_t>::from_bits(0xFFFFFFFF)).to_bits() == 0xBFFFFFFEu);
    static_assert(ymd::math::atan2pu<29>(ymd::math::fixed<29, int32_t>::from_bits(0xE0000000), ymd::math::fixed<29, int32_t>::from_bits(0x00000000)).to_bits() == 0xBFFFFFFFu);
    static_assert(ymd::math::atan2pu<29>(ymd::math::fixed<29, int32_t>::from_bits(0xE0000000), ymd::math::fixed<29, int32_t>::from_bits(0x00000001)).to_bits() == 0xC0000000u);
    static_assert(ymd::math::atan2pu<29>(ymd::math::fixed<29, int32_t>::from_bits(0xE0000000), ymd::math::fixed<29, int32_t>::from_bits(0x000003E8)).to_bits() == 0xC00004F8u);
    static_assert(ymd::math::atan2pu<29>(ymd::math::fixed<29, int32_t>::from_bits(0xE0000000), ymd::math::fixed<29, int32_t>::from_bits(0x20000000)).to_bits() == 0xDFFFFFFFu);
    static_assert(ymd::math::atan2pu<29>(ymd::math::fixed<29, int32_t>::from_bits(0xE0000000), ymd::math::fixed<29, int32_t>::from_bits(0x40000000)).to_bits() == 0xED1BFAE2u);
    static_assert(ymd::math::atan2pu<29>(ymd::math::fixed<29, int32_t>::from_bits(0xE0000000), ymd::math::fixed<29, int32_t>::from_bits(0x7FFFFFFF)).to_bits() == 0xF604C7A5u);
    static_assert(ymd::math::atan2pu<29>(ymd::math::fixed<29, int32_t>::from_bits(0xFFFFFC18), ymd::math::fixed<29, int32_t>::from_bits(0x80000000)).to_bits() == 0x8000013Du);
    static_assert(ymd::math::atan2pu<29>(ymd::math::fixed<29, int32_t>::from_bits(0xFFFFFC18), ymd::math::fixed<29, int32_t>::from_bits(0xC0000000)).to_bits() == 0x8000027Bu);
    static_assert(ymd::math::atan2pu<29>(ymd::math::fixed<29, int32_t>::from_bits(0xFFFFFC18), ymd::math::fixed<29, int32_t>::from_bits(0xE0000000)).to_bits() == 0x800004F8u);
    static_assert(ymd::math::atan2pu<29>(ymd::math::fixed<29, int32_t>::from_bits(0xFFFFFC18), ymd::math::fixed<29, int32_t>::from_bits(0xFFFFFC18)).to_bits() == 0x9FFFFFFFu);
    static_assert(ymd::math::atan2pu<29>(ymd::math::fixed<29, int32_t>::from_bits(0xFFFFFC18), ymd::math::fixed<29, int32_t>::from_bits(0xFFFFFFFF)).to_bits() == 0xBFF591D2u);
    static_assert(ymd::math::atan2pu<29>(ymd::math::fixed<29, int32_t>::from_bits(0xFFFFFC18), ymd::math::fixed<29, int32_t>::from_bits(0x00000000)).to_bits() == 0xBFFFFFFFu);
    static_assert(ymd::math::atan2pu<29>(ymd::math::fixed<29, int32_t>::from_bits(0xFFFFFC18), ymd::math::fixed<29, int32_t>::from_bits(0x00000001)).to_bits() == 0xC00A6E2Cu);
    static_assert(ymd::math::atan2pu<29>(ymd::math::fixed<29, int32_t>::from_bits(0xFFFFFC18), ymd::math::fixed<29, int32_t>::from_bits(0x000003E8)).to_bits() == 0xDFFFFFFFu);
    static_assert(ymd::math::atan2pu<29>(ymd::math::fixed<29, int32_t>::from_bits(0xFFFFFC18), ymd::math::fixed<29, int32_t>::from_bits(0x20000000)).to_bits() == 0xFFFFFB06u);
    static_assert(ymd::math::atan2pu<29>(ymd::math::fixed<29, int32_t>::from_bits(0xFFFFFC18), ymd::math::fixed<29, int32_t>::from_bits(0x40000000)).to_bits() == 0xFFFFFD83u);
    static_assert(ymd::math::atan2pu<29>(ymd::math::fixed<29, int32_t>::from_bits(0xFFFFFC18), ymd::math::fixed<29, int32_t>::from_bits(0x7FFFFFFF)).to_bits() == 0xFFFFFEC1u);
    static_assert(ymd::math::atan2pu<29>(ymd::math::fixed<29, int32_t>::from_bits(0xFFFFFFFF), ymd::math::fixed<29, int32_t>::from_bits(0x80000000)).to_bits() == 0x7FFFFFFFu);
    static_assert(ymd::math::atan2pu<29>(ymd::math::fixed<29, int32_t>::from_bits(0xFFFFFFFF), ymd::math::fixed<29, int32_t>::from_bits(0xC0000000)).to_bits() == 0x7FFFFFFFu);
    static_assert(ymd::math::atan2pu<29>(ymd::math::fixed<29, int32_t>::from_bits(0xFFFFFFFF), ymd::math::fixed<29, int32_t>::from_bits(0xE0000000)).to_bits() == 0x80000000u);
    static_assert(ymd::math::atan2pu<29>(ymd::math::fixed<29, int32_t>::from_bits(0xFFFFFFFF), ymd::math::fixed<29, int32_t>::from_bits(0xFFFFFC18)).to_bits() == 0x800A6E2Cu);
    static_assert(ymd::math::atan2pu<29>(ymd::math::fixed<29, int32_t>::from_bits(0xFFFFFFFF), ymd::math::fixed<29, int32_t>::from_bits(0xFFFFFFFF)).to_bits() == 0x9FFFFFFFu);
    static_assert(ymd::math::atan2pu<29>(ymd::math::fixed<29, int32_t>::from_bits(0xFFFFFFFF), ymd::math::fixed<29, int32_t>::from_bits(0x00000000)).to_bits() == 0xBFFFFFFFu);
    static_assert(ymd::math::atan2pu<29>(ymd::math::fixed<29, int32_t>::from_bits(0xFFFFFFFF), ymd::math::fixed<29, int32_t>::from_bits(0x00000001)).to_bits() == 0xDFFFFFFFu);
    static_assert(ymd::math::atan2pu<29>(ymd::math::fixed<29, int32_t>::from_bits(0xFFFFFFFF), ymd::math::fixed<29, int32_t>::from_bits(0x000003E8)).to_bits() == 0xFFF591D2u);
    static_assert(ymd::math::atan2pu<29>(ymd::math::fixed<29, int32_t>::from_bits(0xFFFFFFFF), ymd::math::fixed<29, int32_t>::from_bits(0x20000000)).to_bits() == 0xFFFFFFFEu);
    static_assert(ymd::math::atan2pu<29>(ymd::math::fixed<29, int32_t>::from_bits(0xFFFFFFFF), ymd::math::fixed<29, int32_t>::from_bits(0x40000000)).to_bits() == 0xFFFFFFFFu);
    static_assert(ymd::math::atan2pu<29>(ymd::math::fixed<29, int32_t>::from_bits(0xFFFFFFFF), ymd::math::fixed<29, int32_t>::from_bits(0x7FFFFFFF)).to_bits() == 0xFFFFFFFFu);
    static_assert(ymd::math::atan2pu<29>(ymd::math::fixed<29, int32_t>::from_bits(0x00000000), ymd::math::fixed<29, int32_t>::from_bits(0x80000000)).to_bits() == 0x80000000u);
    static_assert(ymd::math::atan2pu<29>(ymd::math::fixed<29, int32_t>::from_bits(0x00000000), ymd::math::fixed<29, int32_t>::from_bits(0xC0000000)).to_bits() == 0x80000000u);
    static_assert(ymd::math::atan2pu<29>(ymd::math::fixed<29, int32_t>::from_bits(0x00000000), ymd::math::fixed<29, int32_t>::from_bits(0xE0000000)).to_bits() == 0x80000000u);
    static_assert(ymd::math::atan2pu<29>(ymd::math::fixed<29, int32_t>::from_bits(0x00000000), ymd::math::fixed<29, int32_t>::from_bits(0xFFFFFC18)).to_bits() == 0x80000000u);
    static_assert(ymd::math::atan2pu<29>(ymd::math::fixed<29, int32_t>::from_bits(0x00000000), ymd::math::fixed<29, int32_t>::from_bits(0xFFFFFFFF)).to_bits() == 0x80000000u);
    static_assert(ymd::math::atan2pu<29>(ymd::math::fixed<29, int32_t>::from_bits(0x00000000), ymd::math::fixed<29, int32_t>::from_bits(0x00000001)).to_bits() == 0x00000000u);
    static_assert(ymd::math::atan2pu<29>(ymd::math::fixed<29, int32_t>::from_bits(0x00000000), ymd::math::fixed<29, int32_t>::from_bits(0x000003E8)).to_bits() == 0x00000000u);
    static_assert(ymd::math::atan2pu<29>(ymd::math::fixed<29, int32_t>::from_bits(0x00000000), ymd::math::fixed<29, int32_t>::from_bits(0x20000000)).to_bits() == 0x00000000u);
    static_assert(ymd::math::atan2pu<29>(ymd::math::fixed<29, int32_t>::from_bits(0x00000000), ymd::math::fixed<29, int32_t>::from_bits(0x40000000)).to_bits() == 0x00000000u);
    static_assert(ymd::math::atan2pu<29>(ymd::math::fixed<29, int32_t>::from_bits(0x00000000), ymd::math::fixed<29, int32_t>::from_bits(0x7FFFFFFF)).to_bits() == 0x00000000u);
    static_assert(ymd::math::atan2pu<29>(ymd::math::fixed<29, int32_t>::from_bits(0x00000001), ymd::math::fixed<29, int32_t>::from_bits(0x80000000)).to_bits() == 0x80000000u);
    static_assert(ymd::math::atan2pu<29>(ymd::math::fixed<29, int32_t>::from_bits(0x00000001), ymd::math::fixed<29, int32_t>::from_bits(0xC0000000)).to_bits() == 0x80000000u);
    static_assert(ymd::math::atan2pu<29>(ymd::math::fixed<29, int32_t>::from_bits(0x00000001), ymd::math::fixed<29, int32_t>::from_bits(0xE0000000)).to_bits() == 0x7FFFFFFFu);
    static_assert(ymd::math::atan2pu<29>(ymd::math::fixed<29, int32_t>::from_bits(0x00000001), ymd::math::fixed<29, int32_t>::from_bits(0xFFFFFC18)).to_bits() == 0x7FF591D3u);
    static_assert(ymd::math::atan2pu<29>(ymd::math::fixed<29, int32_t>::from_bits(0x00000001), ymd::math::fixed<29, int32_t>::from_bits(0xFFFFFFFF)).to_bits() == 0x60000000u);
    static_assert(ymd::math::atan2pu<29>(ymd::math::fixed<29, int32_t>::from_bits(0x00000001), ymd::math::fixed<29, int32_t>::from_bits(0x00000000)).to_bits() == 0x40000000u);
    static_assert(ymd::math::atan2pu<29>(ymd::math::fixed<29, int32_t>::from_bits(0x00000001), ymd::math::fixed<29, int32_t>::from_bits(0x00000001)).to_bits() == 0x20000000u);
    static_assert(ymd::math::atan2pu<29>(ymd::math::fixed<29, int32_t>::from_bits(0x00000001), ymd::math::fixed<29, int32_t>::from_bits(0x000003E8)).to_bits() == 0x000A6E2Du);
    static_assert(ymd::math::atan2pu<29>(ymd::math::fixed<29, int32_t>::from_bits(0x00000001), ymd::math::fixed<29, int32_t>::from_bits(0x20000000)).to_bits() == 0x00000001u);
    static_assert(ymd::math::atan2pu<29>(ymd::math::fixed<29, int32_t>::from_bits(0x00000001), ymd::math::fixed<29, int32_t>::from_bits(0x40000000)).to_bits() == 0x00000000u);
    static_assert(ymd::math::atan2pu<29>(ymd::math::fixed<29, int32_t>::from_bits(0x00000001), ymd::math::fixed<29, int32_t>::from_bits(0x7FFFFFFF)).to_bits() == 0x00000000u);
    static_assert(ymd::math::atan2pu<29>(ymd::math::fixed<29, int32_t>::from_bits(0x000003E8), ymd::math::fixed<29, int32_t>::from_bits(0x80000000)).to_bits() == 0x7FFFFEC2u);
    static_assert(ymd::math::atan2pu<29>(ymd::math::fixed<29, int32_t>::from_bits(0x000003E8), ymd::math::fixed<29, int32_t>::from_bits(0xC0000000)).to_bits() == 0x7FFFFD84u);
    static_assert(ymd::math::atan2pu<29>(ymd::math::fixed<29, int32_t>::from_bits(0x000003E8), ymd::math::fixed<29, int32_t>::from_bits(0xE0000000)).to_bits() == 0x7FFFFB07u);
    static_assert(ymd::math::atan2pu<29>(ymd::math::fixed<29, int32_t>::from_bits(0x000003E8), ymd::math::fixed<29, int32_t>::from_bits(0xFFFFFC18)).to_bits() == 0x60000000u);
    static_assert(ymd::math::atan2pu<29>(ymd::math::fixed<29, int32_t>::from_bits(0x000003E8), ymd::math::fixed<29, int32_t>::from_bits(0xFFFFFFFF)).to_bits() == 0x400A6E2Du);
    static_assert(ymd::math::atan2pu<29>(ymd::math::fixed<29, int32_t>::from_bits(0x000003E8), ymd::math::fixed<29, int32_t>::from_bits(0x00000000)).to_bits() == 0x40000000u);
    static_assert(ymd::math::atan2pu<29>(ymd::math::fixed<29, int32_t>::from_bits(0x000003E8), ymd::math::fixed<29, int32_t>::from_bits(0x00000001)).to_bits() == 0x3FF591D3u);
    static_assert(ymd::math::atan2pu<29>(ymd::math::fixed<29, int32_t>::from_bits(0x000003E8), ymd::math::fixed<29, int32_t>::from_bits(0x000003E8)).to_bits() == 0x20000000u);
    static_assert(ymd::math::atan2pu<29>(ymd::math::fixed<29, int32_t>::from_bits(0x000003E8), ymd::math::fixed<29, int32_t>::from_bits(0x20000000)).to_bits() == 0x000004F9u);
    static_assert(ymd::math::atan2pu<29>(ymd::math::fixed<29, int32_t>::from_bits(0x000003E8), ymd::math::fixed<29, int32_t>::from_bits(0x40000000)).to_bits() == 0x0000027Cu);
    static_assert(ymd::math::atan2pu<29>(ymd::math::fixed<29, int32_t>::from_bits(0x000003E8), ymd::math::fixed<29, int32_t>::from_bits(0x7FFFFFFF)).to_bits() == 0x0000013Eu);
    static_assert(ymd::math::atan2pu<29>(ymd::math::fixed<29, int32_t>::from_bits(0x20000000), ymd::math::fixed<29, int32_t>::from_bits(0x80000000)).to_bits() == 0x7604C7A6u);
    static_assert(ymd::math::atan2pu<29>(ymd::math::fixed<29, int32_t>::from_bits(0x20000000), ymd::math::fixed<29, int32_t>::from_bits(0xC0000000)).to_bits() == 0x6D1BFAE3u);
    static_assert(ymd::math::atan2pu<29>(ymd::math::fixed<29, int32_t>::from_bits(0x20000000), ymd::math::fixed<29, int32_t>::from_bits(0xE0000000)).to_bits() == 0x60000000u);
    static_assert(ymd::math::atan2pu<29>(ymd::math::fixed<29, int32_t>::from_bits(0x20000000), ymd::math::fixed<29, int32_t>::from_bits(0xFFFFFC18)).to_bits() == 0x400004F9u);
    static_assert(ymd::math::atan2pu<29>(ymd::math::fixed<29, int32_t>::from_bits(0x20000000), ymd::math::fixed<29, int32_t>::from_bits(0xFFFFFFFF)).to_bits() == 0x40000001u);
    static_assert(ymd::math::atan2pu<29>(ymd::math::fixed<29, int32_t>::from_bits(0x20000000), ymd::math::fixed<29, int32_t>::from_bits(0x00000000)).to_bits() == 0x40000000u);
    static_assert(ymd::math::atan2pu<29>(ymd::math::fixed<29, int32_t>::from_bits(0x20000000), ymd::math::fixed<29, int32_t>::from_bits(0x00000001)).to_bits() == 0x3FFFFFFFu);
    static_assert(ymd::math::atan2pu<29>(ymd::math::fixed<29, int32_t>::from_bits(0x20000000), ymd::math::fixed<29, int32_t>::from_bits(0x000003E8)).to_bits() == 0x3FFFFB07u);
    static_assert(ymd::math::atan2pu<29>(ymd::math::fixed<29, int32_t>::from_bits(0x20000000), ymd::math::fixed<29, int32_t>::from_bits(0x20000000)).to_bits() == 0x20000000u);
    static_assert(ymd::math::atan2pu<29>(ymd::math::fixed<29, int32_t>::from_bits(0x20000000), ymd::math::fixed<29, int32_t>::from_bits(0x40000000)).to_bits() == 0x12E4051Du);
    static_assert(ymd::math::atan2pu<29>(ymd::math::fixed<29, int32_t>::from_bits(0x20000000), ymd::math::fixed<29, int32_t>::from_bits(0x7FFFFFFF)).to_bits() == 0x09FB385Au);
    static_assert(ymd::math::atan2pu<29>(ymd::math::fixed<29, int32_t>::from_bits(0x40000000), ymd::math::fixed<29, int32_t>::from_bits(0x80000000)).to_bits() == 0x6D1BFAE3u);
    static_assert(ymd::math::atan2pu<29>(ymd::math::fixed<29, int32_t>::from_bits(0x40000000), ymd::math::fixed<29, int32_t>::from_bits(0xC0000000)).to_bits() == 0x60000000u);
    static_assert(ymd::math::atan2pu<29>(ymd::math::fixed<29, int32_t>::from_bits(0x40000000), ymd::math::fixed<29, int32_t>::from_bits(0xE0000000)).to_bits() == 0x52E4051Du);
    static_assert(ymd::math::atan2pu<29>(ymd::math::fixed<29, int32_t>::from_bits(0x40000000), ymd::math::fixed<29, int32_t>::from_bits(0xFFFFFC18)).to_bits() == 0x4000027Cu);
    static_assert(ymd::math::atan2pu<29>(ymd::math::fixed<29, int32_t>::from_bits(0x40000000), ymd::math::fixed<29, int32_t>::from_bits(0xFFFFFFFF)).to_bits() == 0x40000000u);
    static_assert(ymd::math::atan2pu<29>(ymd::math::fixed<29, int32_t>::from_bits(0x40000000), ymd::math::fixed<29, int32_t>::from_bits(0x00000000)).to_bits() == 0x40000000u);
    static_assert(ymd::math::atan2pu<29>(ymd::math::fixed<29, int32_t>::from_bits(0x40000000), ymd::math::fixed<29, int32_t>::from_bits(0x00000001)).to_bits() == 0x40000000u);
    static_assert(ymd::math::atan2pu<29>(ymd::math::fixed<29, int32_t>::from_bits(0x40000000), ymd::math::fixed<29, int32_t>::from_bits(0x000003E8)).to_bits() == 0x3FFFFD84u);
    static_assert(ymd::math::atan2pu<29>(ymd::math::fixed<29, int32_t>::from_bits(0x40000000), ymd::math::fixed<29, int32_t>::from_bits(0x20000000)).to_bits() == 0x2D1BFAE3u);
    static_assert(ymd::math::atan2pu<29>(ymd::math::fixed<29, int32_t>::from_bits(0x40000000), ymd::math::fixed<29, int32_t>::from_bits(0x40000000)).to_bits() == 0x20000000u);
    static_assert(ymd::math::atan2pu<29>(ymd::math::fixed<29, int32_t>::from_bits(0x40000000), ymd::math::fixed<29, int32_t>::from_bits(0x7FFFFFFF)).to_bits() == 0x12E4051Du);
    static_assert(ymd::math::atan2pu<29>(ymd::math::fixed<29, int32_t>::from_bits(0x7FFFFFFF), ymd::math::fixed<29, int32_t>::from_bits(0x80000000)).to_bits() == 0x60000002u);
    static_assert(ymd::math::atan2pu<29>(ymd::math::fixed<29, int32_t>::from_bits(0x7FFFFFFF), ymd::math::fixed<29, int32_t>::from_bits(0xC0000000)).to_bits() == 0x52E4051Du);
    static_assert(ymd::math::atan2pu<29>(ymd::math::fixed<29, int32_t>::from_bits(0x7FFFFFFF), ymd::math::fixed<29, int32_t>::from_bits(0xE0000000)).to_bits() == 0x49FB385Au);
    static_assert(ymd::math::atan2pu<29>(ymd::math::fixed<29, int32_t>::from_bits(0x7FFFFFFF), ymd::math::fixed<29, int32_t>::from_bits(0xFFFFFC18)).to_bits() == 0x4000013Eu);
    static_assert(ymd::math::atan2pu<29>(ymd::math::fixed<29, int32_t>::from_bits(0x7FFFFFFF), ymd::math::fixed<29, int32_t>::from_bits(0xFFFFFFFF)).to_bits() == 0x40000000u);
    static_assert(ymd::math::atan2pu<29>(ymd::math::fixed<29, int32_t>::from_bits(0x7FFFFFFF), ymd::math::fixed<29, int32_t>::from_bits(0x00000000)).to_bits() == 0x40000000u);
    static_assert(ymd::math::atan2pu<29>(ymd::math::fixed<29, int32_t>::from_bits(0x7FFFFFFF), ymd::math::fixed<29, int32_t>::from_bits(0x00000001)).to_bits() == 0x40000000u);
    static_assert(ymd::math::atan2pu<29>(ymd::math::fixed<29, int32_t>::from_bits(0x7FFFFFFF), ymd::math::fixed<29, int32_t>::from_bits(0x000003E8)).to_bits() == 0x3FFFFEC2u);
    static_assert(ymd::math::atan2pu<29>(ymd::math::fixed<29, int32_t>::from_bits(0x7FFFFFFF), ymd::math::fixed<29, int32_t>::from_bits(0x20000000)).to_bits() == 0x3604C7A6u);
    static_assert(ymd::math::atan2pu<29>(ymd::math::fixed<29, int32_t>::from_bits(0x7FFFFFFF), ymd::math::fixed<29, int32_t>::from_bits(0x40000000)).to_bits() == 0x2D1BFAE3u);
    static_assert(ymd::math::atan2pu<29>(ymd::math::fixed<29, int32_t>::from_bits(0x7FFFFFFF), ymd::math::fixed<29, int32_t>::from_bits(0x7FFFFFFF)).to_bits() == 0x20000000u);
    static_assert(ymd::math::atan2pu<29>(ymd::math::fixed<29, int32_t>::from_bits(0x00000002), ymd::math::fixed<29, int32_t>::from_bits(0x00000001)).to_bits() == 0x2D1BFAE3u);
    static_assert(ymd::math::atan2pu<29>(ymd::math::fixed<29, int32_t>::from_bits(0x00000002), ymd::math::fixed<29, int32_t>::from_bits(0xFFFFFFFF)).to_bits() == 0x52E4051Du);
    static_assert(ymd::math::atan2pu<29>(ymd::math::fixed<29, int32_t>::from_bits(0xFFFFFFFE), ymd::math::fixed<29, int32_t>::from_bits(0x00000001)).to_bits() == 0xD2E4051Cu);
    static_assert(ymd::math::atan2pu<29>(ymd::math::fixed<29, int32_t>::from_bits(0xFFFFFFFE), ymd::math::fixed<29, int32_t>::from_bits(0xFFFFFFFF)).to_bits() == 0xAD1BFAE2u);
    static_assert(ymd::math::atan2pu<29>(ymd::math::fixed<29, int32_t>::from_bits(0x00000001), ymd::math::fixed<29, int32_t>::from_bits(0x00000002)).to_bits() == 0x12E4051Du);
    static_assert(ymd::math::atan2pu<29>(ymd::math::fixed<29, int32_t>::from_bits(0x00000001), ymd::math::fixed<29, int32_t>::from_bits(0xFFFFFFFE)).to_bits() == 0x6D1BFAE3u);
    static_assert(ymd::math::atan2pu<29>(ymd::math::fixed<29, int32_t>::from_bits(0xFFFFFFFF), ymd::math::fixed<29, int32_t>::from_bits(0x00000002)).to_bits() == 0xED1BFAE2u);
    static_assert(ymd::math::atan2pu<29>(ymd::math::fixed<29, int32_t>::from_bits(0xFFFFFFFF), ymd::math::fixed<29, int32_t>::from_bits(0xFFFFFFFE)).to_bits() == 0x92E4051Cu);
    static_assert(ymd::math::atan2pu<29>(ymd::math::fixed<29, int32_t>::from_bits(0x10000001), ymd::math::fixed<29, int32_t>::from_bits(0x10000000)).to_bits() == 0x20000003u);
    static_assert(ymd::math::atan2pu<29>(ymd::math::fixed<29, int32_t>::from_bits(0x10000001), ymd::math::fixed<29, int32_t>::from_bits(0xF0000000)).to_bits() == 0x5FFFFFFDu);
    static_assert(ymd::math::atan2pu<29>(ymd::math::fixed<29, int32_t>::from_bits(0xEFFFFFFF), ymd::math::fixed<29, int32_t>::from_bits(0x10000000)).to_bits() == 0xDFFFFFFCu);
    static_assert(ymd::math::atan2pu<29>(ymd::math::fixed<29, int32_t>::from_bits(0xEFFFFFFF), ymd::math::fixed<29, int32_t>::from_bits(0xF0000000)).to_bits() == 0xA0000002u);
    static_assert(ymd::math::atan2pu<29>(ymd::math::fixed<29, int32_t>::from_bits(0x10000000), ymd::math::fixed<29, int32_t>::from_bits(0x10000001)).to_bits() == 0x1FFFFFFDu);
    static_assert(ymd::math::atan2pu<29>(ymd::math::fixed<29, int32_t>::from_bits(0x10000000), ymd::math::fixed<29, int32_t>::from_bits(0xEFFFFFFF)).to_bits() == 0x60000003u);
    static_assert(ymd::math::atan2pu<29>(ymd::math::fixed<29, int32_t>::from_bits(0xF0000000), ymd::math::fixed<29, int32_t>::from_bits(0x10000001)).to_bits() == 0xE0000002u);
    static_assert(ymd::math::atan2pu<29>(ymd::math::fixed<29, int32_t>::from_bits(0xF0000000), ymd::math::fixed<29, int32_t>::from_bits(0xEFFFFFFF)).to_bits() == 0x9FFFFFFCu);
    static_assert(ymd::math::atan2pu<29>(ymd::math::fixed<29, int32_t>::from_bits(0x7FFFFFFF), ymd::math::fixed<29, int32_t>::from_bits(0x7FFFFFFE)).to_bits() == 0x20000002u);
    static_assert(ymd::math::atan2pu<29>(ymd::math::fixed<29, int32_t>::from_bits(0x7FFFFFFF), ymd::math::fixed<29, int32_t>::from_bits(0x80000002)).to_bits() == 0x5FFFFFFEu);
    static_assert(ymd::math::atan2pu<29>(ymd::math::fixed<29, int32_t>::from_bits(0x80000001), ymd::math::fixed<29, int32_t>::from_bits(0x7FFFFFFE)).to_bits() == 0xDFFFFFFDu);
    static_assert(ymd::math::atan2pu<29>(ymd::math::fixed<29, int32_t>::from_bits(0x80000001), ymd::math::fixed<29, int32_t>::from_bits(0x80000002)).to_bits() == 0xA0000001u);
    static_assert(ymd::math::atan2pu<29>(ymd::math::fixed<29, int32_t>::from_bits(0x7FFFFFFE), ymd::math::fixed<29, int32_t>::from_bits(0x7FFFFFFF)).to_bits() == 0x1FFFFFFEu);
    static_assert(ymd::math::atan2pu<29>(ymd::math::fixed<29, int32_t>::from_bits(0x7FFFFFFE), ymd::math::fixed<29, int32_t>::from_bits(0x80000001)).to_bits() == 0x60000002u);
    static_assert(ymd::math::atan2pu<29>(ymd::math::fixed<29, int32_t>::from_bits(0x80000002), ymd::math::fixed<29, int32_t>::from_bits(0x7FFFFFFF)).to_bits() == 0xE0000001u);
    static_assert(ymd::math::atan2pu<29>(ymd::math::fixed<29, int32_t>::from_bits(0x80000002), ymd::math::fixed<29, int32_t>::from_bits(0x80000001)).to_bits() == 0x9FFFFFFDu);

// 段 2 统计：288 条 static_assert


static constexpr bool atan2_bomb_q16() {
    struct C { int32_t y, x; uint32_t r; };
    constexpr C cs[] = {
        { -1445047413, -946376937, 0xA860431Du },
        { 986289135, -746015185, 0x5A62754Au },
        { 595279651, 1333247974, 0x111C06C6u },
        { 1811869446, 516294499, 0x34B096B1u },
        { -1272970338, -447070518, 0xB23D2EFEu },
        { -1129752362, -1774822043, 0x97188A09u },
        { 1680758347, 1257517263, 0x25D42B8Du },
        { 1761945225, -1962164552, 0x62303AA8u },
        { 887845860, -1357067546, 0x68652B80u },
        { -195675634, -1872264217, 0x843E2A44u },
        { 1000553445, 618446469, 0x29717A8Du },
        { -1824002906, -19459610, 0xBF90B9F4u },
        { -443191395, 275575217, 0xD6AA5889u },
        { 2107716756, -2005699420, 0x5EFD5E2Eu },
        { 1924359170, -2011651287, 0x60E748FFu },
        { -1336127532, -1666038642, 0x9B8A6031u },
        { 119473065, 1119071065, 0x04555AD6u },
        { -2114608390, 437605213, 0xC8507534u },
        { -1879721708, 569741851, 0xCBFDA26Eu },
        { 63078218, -212503547, 0x743E5204u },
        { -1951252113, -1444944737, 0xA6079977u },
        { 1190488192, -634132243, 0x53F10472u },
        { 1401630379, -1692196541, 0x63D0BC53u },
        { -2127190907, -1025896187, 0xADB0E87Cu },
        { -31234840, 1883379660, 0xFF53089Cu },
        { 1668388064, -860865956, 0x53689006u },
        { -1106048620, -2097361958, 0x93C5C019u },
        { 1152796209, 957653822, 0x23C1B563u },
        { 378830951, 1224156184, 0x0C3A51C0u },
        { -1693506005, -1104957332, 0xA8721E06u },
        { 1118000121, -319089593, 0x4B53D8ADu },
        { -48529102, 403136620, 0xFB1E6A95u },
        { 1358312615, 1747239799, 0x1AEC8188u },
        { -1014787073, 632794997, 0xD6B7B36Au },
        { 967472730, -1583128588, 0x69A665A0u },
        { 924590574, -2125752499, 0x6F48C55Eu },
        { -1689660906, -1660390225, 0xA05B21C5u },
        { -1776685065, -1518765403, 0xA32EAD3Eu },
        { -531833818, 1652384175, 0xF3501B57u },
        { -1417517697, 606769504, 0xD07A95DEu },
        { 1528518448, 2007758228, 0x1A83062Cu },
        { -1752392077, -1054546114, 0xA9ED9DB1u },
        { -1429150037, 720018163, 0xD303C08Cu },
        { 1171309128, 1208462521, 0x1F5D2C22u },
        { 1627036245, 1307966184, 0x246978D7u },
        { 1126000988, 134435179, 0x3B2890F4u },
        { -850343913, -693517588, 0xA41FE6E0u },
        { 1789611988, -1129410716, 0x56EFF955u },
        { -1405826136, 640201951, 0xD1693395u },
        { -834836517, 1129938857, 0xE612FB90u },
        { -775168687, 885558016, 0xE2B44B47u },
        { -395032371, -1374833485, 0x8B665ADFu },
        { 370075852, 1548693951, 0x098E904Eu },
        { -610511330, -655298478, 0x9E8F1AA0u },
        { -1716522907, -1739665337, 0x9FBA28EAu },
        { 1151207646, -1479475203, 0x650EDA5Cu },
        { 231066043, -1049827228, 0x772C4FF5u },
        { 434697560, 763174830, 0x15186E47u },
        { -829549614, 125326342, 0xC61BF80Au },
        { 1028087339, 1397458595, 0x19D7BBA8u },
        { -564802366, -300569745, 0xAC130705u },
        { 491599361, -430012052, 0x5D480486u },
        { 1678759432, -251244153, 0x460D8426u },
        { -1863923588, 1205791881, 0xD765206Bu },
        { -942968664, -1038594348, 0x9E090B45u },
        { 1797544153, -1870478129, 0x60CF5E18u },
        { 152401214, 436662112, 0x0DAE7B40u },
        { 285906626, -1346428070, 0x77799532u },
        { -1587759555, 68058256, 0xC1BED153u },
        { 1044246670, -1033289567, 0x5FC8FD62u },
        { 1527571879, -774653850, 0x531F3767u },
        { 795262883, -846544354, 0x6145AF44u },
        { 532190204, 1034631010, 0x135B4B17u },
        { 948302983, 1829411936, 0x137C2259u },
        { 1779775282, -2037577269, 0x62BF56F4u },
        { 1784914336, -1697634555, 0x5EFAA5EAu },
        { -1538449834, -26364900, 0xBF4D44D0u },
        { 1672660187, 576986772, 0x3277569Cu },
        { 923106479, -1514398745, 0x69B2431Fu },
        { 2047220758, -818653307, 0x4F7FCB16u },
        { 1330389458, 421666185, 0x337E91D1u },
        { -904510212, 614300788, 0xD84EBC14u },
        { -1417918604, -312970836, 0xB72614CEu },
        { 763553817, -1445337755, 0x6C329EE6u },
        { -56566532, -1351187025, 0x81B467E8u },
        { -1643563348, 928396589, 0xD4F32921u },
        { 1937579246, -689861699, 0x4DEFB14Bu },
        { -1018474566, -456558937, 0xAED46D30u },
        { -2791902, -1639919629, 0x8011C1DEu },
        { -812202902, -1063359934, 0x9A938696u },
        { -1933175531, -99505728, 0xBDE79806u },
        { 757766275, -368005772, 0x526B8E21u },
        { 1934846344, 380392243, 0x3817341Fu },
        { -1864155749, -368518124, 0xB80C4DDAu },
        { 1765741705, -753020048, 0x506C9059u },
        { 616101972, -1839598663, 0x72D53757u },
        { -138144999, 54122884, 0xCF36BBBBu },
        { -1053964049, 324355304, 0xCC29FCBAu },
        { 1363790184, 86935276, 0x3D6802A5u },
        { -65981097, -856613537, 0x8321D26Eu },
        { 2024837957, 171733516, 0x3C8D79BEu },
        { -1746093104, -1530580918, 0xA2AD094Cu },
        { -164775466, -1787513342, 0x83BEC6F6u },
        { 814637691, 38114784, 0x3E185866u },
        { 1226475790, -1970446952, 0x6950DB36u },
        { 615981682, 713630430, 0x1D03598Fu },
        { -235448895, -518942681, 0x915AA6EFu },
        { -1342052927, 829034888, 0xD68BBE4Bu },
        { -1714319616, -840348640, 0xAD6E20A1u },
        { -235318848, 327295327, 0xE69A3661u },
        { -169741496, 342920965, 0xED45E457u },
        { 803989692, 1939540754, 0x1002C790u },
        { -1312064531, 1618509450, 0xE43EBC95u },
        { 876823677, -1108548629, 0x64BBE8F6u },
        { 30640047, -1626528846, 0x7F3B89FCu },
        { -1527423999, -1238569269, 0xA43D5172u },
        { -2036244417, 1108607568, 0xD45031EBu },
        { -828777865, -1969054607, 0x903B6668u },
        { 1957873030, -437979032, 0x48F77F81u },
        { 2043633432, 564648271, 0x350445EFu },
        { -1327549258, -338359512, 0xB5D4F99Du },
        { 504855913, 406058738, 0x2466DDE8u },
        { 1592537230, -2076837248, 0x6558BC51u },
        { 812310267, 1059975736, 0x1AA43C89u },
        { -89601019, -1731423373, 0x821B4A46u },
        { 2061132792, 34791520, 0x3F4FF437u },
        { 1443711054, -1600673895, 0x62194B94u },
        { 333390392, -306025556, 0x5E41E329u },
        { -1063662726, 1206593624, 0xE28FCF87u },
        { -1796965520, 1244704880, 0xD8AE9DFCu },
        { -663475226, 1194492645, 0xEB57A674u },
        { -931043907, 670446618, 0xD96D7F58u },
        { -1815516699, 77016774, 0xC1BA34C8u },
        { 1590867041, -432572862, 0x4AD12CC6u },
        { -1576722741, 873166747, 0xD49B1D0Au },
        { 1651757215, 9146309, 0x3FC63E87u },
        { -1644293252, -102603538, 0xBD75FD4Du },
        { 688505729, -1234082177, 0x6B4407CEu },
        { 1104718743, -1895967005, 0x6A812A52u },
        { -548874525, 893820502, 0xE98FEDCEu },
        { -1348551392, 587329457, 0xD0BC4DECu },
        { -1801890040, -1125350766, 0xA9410E39u },
        { 1561408714, -1518888988, 0x5F7007D3u },
        { -186186422, 591083838, 0xF391231Eu },
        { 1111464600, 475476486, 0x2F87B06Bu },
        { -905089690, -779430098, 0xA308A219u },
        { 16551578, 697107743, 0x00F79AABu },
        { 653799622, 1919082749, 0x0D60D322u },
        { -600622706, 1674142129, 0xF1F72339u },
        { 1665049796, -270674031, 0x4690E17Du },
        { 695360990, 1476860794, 0x11EDD9ACu },
        { 879803008, 1905067165, 0x11A09E90u },
        { 1931168345, 2078647415, 0x1E808C6Fu },
        { -1800870672, 726032272, 0xCF9D2CB5u },
        { 806232080, -429460061, 0x53F118C3u },
        { 2017871945, 1254273440, 0x29574594u },
        { -641089473, -157473767, 0xB62FAD88u },
        { -14213201, 534791616, 0xFEEADB30u },
        { 584140898, 953476151, 0x166534E8u },
        { 289452156, 982905317, 0x0BAB29DBu },
        { 1247391563, 888160475, 0x26CA44C8u },
        { -352141974, 1888718783, 0xF87D6258u },
        { 1700738695, -1244208009, 0x59BBD576u },
        { -638875545, -900052956, 0x99268741u },
        { 1553037795, 303291904, 0x3824600Cu },
        { -281533121, 135469267, 0xD245D606u },
        { -1056973193, 419183953, 0xCF621E6Au },
        { 1675813576, 1460358363, 0x22CB7189u },
        { -1207121428, -940300921, 0xA50961D7u },
        { -993315187, 684770478, 0xD8976169u },
        { 1239756621, -1539779987, 0x6461837Bu },
        { 1662463806, 245405094, 0x3A075B21u },
        { -99914374, 511774150, 0xF824F56Bu },
        { -306481096, 825992075, 0xF18616F9u },
        { 1835283182, 685999656, 0x316D0269u },
        { 595831678, -1439049079, 0x70017F40u },
        { -2124496402, -1234449539, 0xAA8DBB17u },
        { 1341242572, 1318712993, 0x2058579Fu },
        { 17696992, 1890787292, 0x00619F07u },
        { 1476047380, -1688648802, 0x62BBA6F1u },
        { 1149711363, -354744400, 0x4C31A297u },
        { -883775833, -362594208, 0xB023150Cu },
        { -171091219, 1127223753, 0xF9DCDB9Eu },
        { 1192948473, 982989375, 0x23EB55B1u },
        { 1075222266, 639155265, 0x2A25F731u },
        { -1397082065, -1864429193, 0x9A3384FDu },
        { 483512845, 1562830730, 0x0C398E57u },
        { -1248836875, -502215683, 0xB06BE2CBu },
        { -1997987627, 426073646, 0xC88F7767u },
        { 48675742, 1761204080, 0x012032EFu },
        { 401148677, 1770126367, 0x09147C4Fu },
        { -635448462, -989786138, 0x9740FB06u },
        { 1616517547, 1963316399, 0x1C10B17Bu },
        { -2058989812, 169227943, 0xC357591Au },
        { -2001669515, -1904706461, 0xA102D8D7u },
        { -1325171083, -190032946, 0xBA32629Au },
        { 2126285188, -1806476689, 0x5CB1AC77u },
        { -656534033, 1951369585, 0xF2C6CF86u },
        { -644893427, 35587995, 0xC23F028Bu },
        { 1370635641, 457098147, 0x32E2841Cu },
        { 1688735349, 473801198, 0x34DAF202u },
        { 126806141, -2110769987, 0x7D8E23A0u },
        { 297159141, -454955557, 0x686D0BA1u },
        { -380911122, -969664390, 0x8F402D0Eu },
        { 907955512, -615420358, 0x58452293u },
        { 1241033973, 366454974, 0x344D3383u },
        { 1766975899, 2057605804, 0x1CE8EA83u },
        { -1504021120, -1162615432, 0xA5302944u },
        { 1056043362, -1949317021, 0x6BC57282u },
        { 1869880471, 1239527683, 0x2826381Fu },
        { 222453480, 974395972, 0x09251ED3u },
        { 887367966, -1558870472, 0x6AEA5A13u },
        { -1871922263, -1063649218, 0xAAF26F1Bu },
        { -841954514, 1645560262, 0xECBB3457u },
        { -188891777, -1746284789, 0x8463DC88u },
        { -2096355237, 1229373303, 0xD59C1C81u },
        { -2106683631, 685549468, 0xCCD17C54u },
        { -1735200089, -1347582642, 0xA518A13Fu },
        { -121553969, 430265170, 0xF4C8290Au },
        { 1276708218, -1953869812, 0x686B1C69u },
        { 1343166586, -4305364, 0x40216EE9u },
        { 1392283783, 341344851, 0x36344225u },
        { -17267685, -148511698, 0x84B755C4u },
        { 1462612700, -830164921, 0x5508A94Bu },
        { 133577494, 685648533, 0x07D6E64Bu },
        { -1785604125, 97852285, 0xC23B053Cu },
        { 1324706576, 201238718, 0x39DB8616u },
        { -1795356717, 1022546715, 0xD5181CF3u },
        { 648875192, -2041729830, 0x73767282u },
        { 1113699383, -780140545, 0x58E590B5u },
        { 1278379379, 508177162, 0x309585CDu },
        { 1230752147, -1913987507, 0x68B77493u },
        { -1322265570, -1199452719, 0xA1FB946Cu },
        { -1007788183, -829494022, 0xA3F10760u },
        { -2057940523, 293640522, 0xC5C64BEDu },
        { 394224703, 1678932958, 0x09658B97u },
        { 1623333722, 632451897, 0x30DD042Cu },
        { 18841340, -864261070, 0x7F1CA5FBu },
        { 317539192, -644087581, 0x6D568051u },
        { 1559066443, 974069663, 0x293F4446u },
        { -203311429, 1820793284, 0xFB782396u },
        { -906450997, -774242100, 0xA332CD53u },
        { 1384524767, 616096002, 0x2EF108CAu },
        { 1198114158, 586626515, 0x2D72E96Fu },
        { 1675650640, -583394725, 0x4DA68A24u },
        { -1052244037, -947274691, 0xA2231088u },
        { 1774179197, 910364972, 0x2CAF1641u },
        { -1861168691, -1173578396, 0xA913FFEEu },
        { -2109966184, -864700348, 0xB027338Fu },
        { 1285769367, -479764311, 0x4E8D0A48u },
        { 1725176205, 1130148870, 0x285EF08Au },
        { 1596990635, 170286764, 0x3BABFF67u },
        { 999932157, 1069842167, 0x1E9FD4AEu },
        { 2092145312, 2049799858, 0x206AA1C9u },
        { -278404661, 1504419194, 0xF88B5E55u },
        { -1996826264, 27419422, 0xC08F373Au },
    };
    for (const auto& e : cs)
        if (ymd::math::atan2pu<16>(ymd::math::fixed<16, int32_t>::from_bits(e.y), ymd::math::fixed<16, int32_t>::from_bits(e.x)).to_bits() != e.r) return false;
    return true;
}
static_assert(atan2_bomb_q16());

static constexpr bool atan_bomb_q16() {
    struct C { int32_t y; uint32_t r; };
    constexpr C cs[] = {
        { -1489418631, 0xC000757Cu },
        { 910320722, 0x3FFF3FC5u },
        { 1120584970, 0x3FFF63D7u },
        { 402333044, 0x3FFE4D0Fu },
        { -1368306630, 0xC0007FE2u },
        { 336661668, 0x3FFDF837u },
        { -198650686, 0xC00370E7u },
        { -907485645, 0xC000C0D4u },
        { -1611872061, 0xC0006C8Fu },
        { -1219593456, 0xC0008F7Bu },
        { 382301390, 0x3FFE3644u },
        { 214406852, 0x3FFCCFD5u },
        { -1052914820, 0xC000A631u },
        { -1398528802, 0xC0007D1Fu },
        { -1861256162, 0xC0005E03u },
        { 1834930067, 0x3FFFA0A2u },
        { -53115605, 0xC00CDE8Eu },
        { -1797362772, 0xC000615Bu },
        { -907411238, 0xC000C0D8u },
        { 1024036088, 0x3FFF551Eu },
        { -1904237449, 0xC0005BE4u },
        { 903502664, 0x3FFF3E52u },
        { 552263674, 0x3FFEC323u },
        { 357622958, 0x3FFE16AEu },
        { 1929636909, 0x3FFFA551u },
        { 475096798, 0x3FFE8FACu },
        { -43982672, 0xC00F8AAAu },
        { 274122014, 0x3FFD81A0u },
        { 1366913231, 0x3FFF7FFBu },
        { -367803996, 0xC001DBC6u },
        { 2002744902, 0x3FFFA8A0u },
        { 1157001247, 0x3FFF68C1u },
        { 504587015, 0x3FFEA533u },
        { 195979703, 0x3FFC8317u },
        { -1222453011, 0xC0008F25u },
        { -1904723515, 0xC0005BDEu },
        { 1096060495, 0x3FFF6058u },
        { 1313028231, 0x3FFF7ABAu },
        { -1672314750, 0xC00068A3u },
        { -2054093878, 0xC0005530u },
        { -413757159, 0xC001A6EEu },
        { -1703936048, 0xC00066B2u },
        { -1292899124, 0xC0008758u },
        { -1569947546, 0xC0006F75u },
        { -974924542, 0xC000B37Du },
        { 1364295172, 0x3FFF7FBCu },
        { -1311759230, 0xC0008566u },
        { 938093095, 0x3FFF4576u },
        { -818341129, 0xC000D5D5u },
        { 890861249, 0x3FFF3B92u },
        { 1204297462, 0x3FFF6EB2u },
        { -1637836923, 0xC0006AD7u },
        { 1676221813, 0x3FFF979Bu },
        { 376214704, 0x3FFE2EDCu },
        { 212073729, 0x3FFCC6DAu },
        { -1016033568, 0xC000AC3Au },
        { -434616176, 0xC00192A2u },
        { 612893740, 0x3FFEE27Cu },
        { -2038486606, 0xC00055D7u },
        { -1751853065, 0xC00063E2u },
        { 1897950265, 0x3FFFA3CDu },
        { 1821674896, 0x3FFF9FF1u },
        { 1067401052, 0x3FFF5C0Fu },
        { -612404904, 0xC0011DBEu },
        { 1819962918, 0x3FFF9FDAu },
        { -1544905941, 0xC0007144u },
        { 774580031, 0x3FFF1E15u },
        { 1901523474, 0x3FFFA3F9u },
        { 738280729, 0x3FFF12F9u },
        { 151996268, 0x3FFB80B5u },
        { -2002501874, 0xC0005762u },
        { -1874395188, 0xC0005D5Bu },
        { 551573875, 0x3FFEC2BEu },
        { -1122591144, 0xC0009BE1u },
        { -164048522, 0xC0042AB5u },
        { 213981418, 0x3FFCCE35u },
        { -2014401782, 0xC00056DEu },
        { 1081876324, 0x3FFF5E41u },
        { 69080759, 0x3FF61AD7u },
        { 180951760, 0x3FFC38EFu },
        { -1596806769, 0xC0006D95u },
        { 1006595028, 0x3FFF5228u },
        { -1842168163, 0xC0005EFDu },
        { 493917468, 0x3FFE9DB5u },
        { 1298018395, 0x3FFF7930u },
        { 1614587148, 0x3FFF939Fu },
        { 2120773009, 0x3FFFAD7Du },
        { 375855149, 0x3FFE2E6Au },
        { -2057056486, 0xC0005510u },
        { -837887493, 0xC000D0D8u },
        { -66901481, 0xC00A37ACu },
        { -1722408718, 0xC0006598u },
        { -1426681905, 0xC0007AA7u },
        { 266100721, 0x3FFD6E62u },
        { -958192970, 0xC000B69Fu },
        { 1447172206, 0x3FFF8715u },
        { 1146010561, 0x3FFF674Eu },
        { 1109954775, 0x3FFF6258u },
        { 1845221192, 0x3FFFA12Bu },
        { 1486899746, 0x3FFF8A50u },
        { -1674163839, 0xC0006885u },
        { 1583271021, 0x3FFF917Au },
        { -1595264036, 0xC0006DB1u },
        { -1490151032, 0xC000756Du },
        { -1466185996, 0xC0007759u },
        { -569506493, 0xC0013344u },
        { 829239640, 0x3FFF2CF9u },
        { 371056467, 0x3FFE2865u },
        { -490140458, 0xC0016505u },
        { -787501687, 0xC000DE35u },
        { 2008134635, 0x3FFFA8DCu },
        { 1085403518, 0x3FFF5EC7u },
        { -841147039, 0xC000D009u },
        { 336871884, 0x3FFDF88Au },
        { -1285770839, 0xC0008818u },
        { -1861246543, 0xC0005E04u },
        { -2737617, 0xC0F9A555u },
        { -1513449017, 0xC000739Fu },
        { 498635845, 0x3FFEA10Fu },
        { 1112418695, 0x3FFF62B2u },
        { -664681642, 0xC0010744u },
        { 1089514581, 0x3FFF5F63u },
        { 551389556, 0x3FFEC2A3u },
        { -317670699, 0xC00226DBu },
        { 151286737, 0x3FFB7B4Eu },
        { -1339497374, 0xC00082A3u },
        { 240329399, 0x3FFD27DDu },
        { -932048252, 0xC000BBBFu },
        { -276857771, 0xC0027810u },
        { -205945708, 0xC00351B3u },
        { 1480705987, 0x3FFF89D2u },
        { 857383172, 0x3FFF33E7u },
        { -1378105968, 0xC0007EFAu },
        { 1410948898, 0x3FFF83FAu },
        { 1645038681, 0x3FFF95A0u },
        { 1554845443, 0x3FFF8F75u },
        { 168220125, 0x3FFBEFBEu },
        { -953493068, 0xC000B786u },
        { -1554106034, 0xC0007098u },
        { 1921539174, 0x3FFFA4EFu },
        { 592191503, 0x3FFED880u },
        { -1830024382, 0xC0005F9Eu },
        { 1220522100, 0x3FFF70A0u },
        { -523986577, 0xC0014DF5u },
        { -2032164965, 0xC000561Bu },
        { -2043927960, 0xC000559Cu },
        { -1267869493, 0xC0008A04u },
        { -2016480378, 0xC00056C7u },
        { 127589193, 0x3FFAA478u },
        { 122558818, 0x3FFA6C2Du },
        { -2094137441, 0xC000538Fu },
        { -891118513, 0xC000C45Eu },
        { -1087974731, 0xC000A0D6u },
        { 1786032924, 0x3FFF9E06u },
        { -1286093595, 0xC000880Fu },
        { -1784527883, 0xC000620Eu },
        { 978134768, 0x3FFF4D19u },
        { 339785215, 0x3FFDFCFEu },
        { 1199828602, 0x3FFF6E27u },
        { 418096977, 0x3FFE5D75u },
        { 2132340666, 0x3FFFADF0u },
        { -1977903606, 0xC0005878u },
        { 1239092711, 0x3FFF72C6u },
        { -1340512301, 0xC0008289u },
        { 529047193, 0x3FFEB53Bu },
        { -1687733291, 0xC00067AEu },
        { -506065493, 0xC00159C9u },
        { -2110273760, 0xC00052EBu },
        { 422127238, 0x3FFE6174u },
        { -1586411622, 0xC0006E4Du },
        { -266119017, 0xC0029191u },
        { 926584804, 0x3FFF4325u },
        { -1849005042, 0xC0005EA3u },
        { -2097959934, 0xC0005368u },
        { -1928679549, 0xC0005ABAu },
        { -1473696093, 0xC00076BDu },
        { 1296086699, 0x3FFF78FCu },
        { -2049675428, 0xC000555Fu },
        { 912356724, 0x3FFF4033u },
        { -2110586798, 0xC00052E8u },
        { 606774078, 0x3FFEDF9Au },
        { -1078367286, 0xC000A245u },
        { -1261575125, 0xC0008AB4u },
        { 324078017, 0x3FFDE408u },
        { 923942488, 0x3FFF429Bu },
        { -985338680, 0xC000B197u },
        { -1455179972, 0xC0007840u },
        { 1142538666, 0x3FFF66D7u },
        { -1826619502, 0xC0005FCCu },
        { 1923062455, 0x3FFFA501u },
        { 1871308106, 0x3FFFA27Du },
        { -443854074, 0xC0018A41u },
        { 1962188311, 0x3FFFA6D2u },
        { -581244851, 0xC0012D0Fu },
        { 1867584402, 0x3FFFA24Du },
        { -112361586, 0xC0061567u },
        { 1891359889, 0x3FFFA37Bu },
        { 647227836, 0x3FFEF1A1u },
        { -1755565768, 0xC00063ACu },
        { 1766798851, 0x3FFF9CF5u },
        { -92445735, 0xC00764EBu },
        { 2064702931, 0x3FFFAB3Fu },
        { 2125987505, 0x3FFFADB1u },
        { -1933474944, 0xC0005A80u },
        { 920335605, 0x3FFF41DDu },
        { -1446722391, 0xC00078F4u },
        { 482028374, 0x3FFE94F8u },
        { 1024941882, 0x3FFF5544u },
        { -1876494262, 0xC0005D40u },
        { 899769139, 0x3FFF3D84u },
        { 1425392292, 0x3FFF853Cu },
        { 1414566364, 0x3FFF844Bu },
        { -1906664595, 0xC0005BC6u },
        { 1768441903, 0x3FFF9D0Cu },
        { -1437835494, 0xC00079B3u },
        { 1986470317, 0x3FFFA7E9u },
        { 1359094826, 0x3FFF7F3Fu },
        { 77849916, 0x3FF7382Eu },
        { 1032097726, 0x3FFF5673u },
        { -1692518435, 0xC0006763u },
        { 215179397, 0x3FFCD2C3u },
        { -1211872355, 0xC0009065u },
        { 2004673908, 0x3FFFA8B6u },
        { -737530684, 0xC000ED43u },
        { 1141151106, 0x3FFF66A7u },
        { 1078653209, 0x3FFF5DC5u },
        { -1624905054, 0xC0006BB0u },
        { 1340253877, 0x3FFF7D6Fu },
        { -480456287, 0xC0016C37u },
        { -1380064062, 0xC0007ECBu },
        { -1362356412, 0xC0008071u },
        { 194412963, 0x3FFC7BE5u },
        { 537807459, 0x3FFEBA9Fu },
        { 1546110531, 0x3FFF8ED2u },
        { 1484342968, 0x3FFF8A1Cu },
        { -865512312, 0xC000CA2Eu },
        { 189280963, 0x3FFC637Du },
        { 903475511, 0x3FFF3E50u },
        { 1401145357, 0x3FFF831Cu },
        { 1834933995, 0x3FFFA0A2u },
        { 2071261051, 0x3FFFAB84u },
        { 1421397466, 0x3FFF84E4u },
        { -128473712, 0xC0055215u },
        { -585780978, 0xC0012ABBu },
        { -2074180828, 0xC000545Du },
        { 893085638, 0x3FFF3C0Fu },
        { -485063274, 0xC00168C2u },
        { -380053912, 0xC001CC70u },
        { -73515913, 0xC0094C55u },
        { 824365593, 0x3FFF2BBAu },
        { 1990052878, 0x3FFFA811u },
        { 481390902, 0x3FFE947Du },
        { -1810388035, 0xC00060A8u },
        { -1017809722, 0xC000ABEDu },
        { -1929054556, 0xC0005AB5u },
        { -433951875, 0xC001933Fu },
    };
    for (const auto& e : cs)
        if (ymd::math::atanpu<16>(ymd::math::fixed<16, int32_t>::from_bits(e.y)).to_bits() != e.r) return false;
    return true;
}
static_assert(atan_bomb_q16());

static constexpr bool atan2_bomb_q29() {
    struct C { int32_t y, x; uint32_t r; };
    constexpr C cs[] = {
        { 1948728277, -1131346568, 0x556E6102u },
        { 1994311896, 1955393959, 0x2066C569u },
        { -1360880798, -656269538, 0xADB13C2Bu },
        { -1265861676, 1006150825, 0xDB5CDE8Fu },
        { 641447045, -225135212, 0x4DC0C047u },
        { -1521692667, -839274150, 0xAB76D4FDu },
        { -1680435491, 658695071, 0xCF388090u },
        { -456871060, 1465306466, 0xF3AF8618u },
        { -403621700, -1663603018, 0x89B2A323u },
        { -1343631287, -308109920, 0xB6D0D815u },
        { 4640023, -459850908, 0x7F96C218u },
        { -37646906, 1779488845, 0xFF235E1Au },
        { -1055769110, 145192978, 0xC5917AC7u },
        { -1420934989, 1324517907, 0xDE91D909u },
        { -1608251545, -503979440, 0xB3A0857Bu },
        { -855163424, -544062316, 0xA8E9F374u },
        { -2114489285, -2122191485, 0x9FED09ABu },
        { -1533217250, -17949437, 0xBF85E58Eu },
        { -1340127637, -263471005, 0xB8173261u },
        { 1315711736, 1992834955, 0x17C66859u },
        { -755407206, -558877280, 0xA60C38E9u },
        { 814543621, -1563882692, 0x6C6F7B08u },
        { -912995085, -448437064, 0xAD65E891u },
        { -1999769909, -1969612233, 0xA04F3E7Bu },
        { -1782183432, -1452412914, 0xA423BA03u },
        { -1933972366, -802360573, 0xAFFA1862u },
        { 1098106982, 304470880, 0x34FAD9B1u },
        { -597649188, -1799118537, 0x8D113E53u },
        { -1300868430, -1813323103, 0x995AE0C0u },
        { -573581361, -1012677320, 0x94FF45D6u },
        { 1619861589, 1161102940, 0x26A9470Fu },
        { -407407318, -243410032, 0xAA0EB6B0u },
        { 876072010, -1713918142, 0x6CBF57E4u },
        { 746400787, -303954433, 0x4FC1A50Cu },
        { -2058708209, -869458509, 0xAFB7EE0Bu },
        { -355115848, 473709200, 0xE5CA615Eu },
        { -1107858332, -467401286, 0xAFBBC9C1u },
        { -1815664458, 1161656645, 0xD730A64Bu },
        { 1450615388, 409962475, 0x34C72972u },
        { -983810848, 1134980477, 0xE2E6EB1Du },
        { -1409210004, 1491610611, 0xE1283490u },
        { -1987572625, -431026252, 0xB74C8D50u },
        { 1568285085, -1602463884, 0x60706DD1u },
        { -1845030186, 1763162040, 0xDF13615Bu },
        { -787926914, 348245229, 0xD0F4B92Bu },
        { -2146927616, 71803007, 0xC15CB58Fu },
        { 534668856, -580978112, 0x61B0B478u },
        { -1684469009, 593413432, 0xCDCCDD50u },
        { -1283800758, 1911243840, 0xE7E69487u },
        { -2052442769, -634649044, 0xB3C806ECu },
        { -1339559887, -1487677676, 0x9DDE0E51u },
        { -708891478, 1724653961, 0xF01C56B7u },
        { 1790187525, -890540064, 0x52CEC5E3u },
        { -1072411457, 691513158, 0xD755BEC4u },
        { 987658027, -1620602753, 0x69B321E5u },
        { -674178984, 402011015, 0xD5E855BDu },
        { -2099694950, -1731528424, 0xA3E740B8u },
        { -1740845324, 371208677, 0xC88F4CD6u },
        { 2043174779, 1144246133, 0x2B3325FDu },
        { 1364582006, -1950396694, 0x672064FBu },
        { -446598300, 1792287710, 0xF60CDA54u },
        { 718482931, 576917707, 0x246F5B73u },
        { 1720279924, -91467360, 0x422A0FDBu },
        { -790731031, 1002228806, 0xE4C8B592u },
        { -130585034, -879586114, 0x860148FCu },
        { -2024683751, -1510422918, 0xA5E2C387u },
        { -1458313627, -1407795926, 0xA0B7D358u },
        { 899876973, 2030124449, 0x10FFEF2Eu },
        { 853761925, 865047911, 0x1FBB836Eu },
        { -1352994431, -2008673396, 0x9826D2F0u },
        { 1363741544, 634499182, 0x2E41D68Eu },
        { -1875651585, 1119110710, 0xD5EB0FFFu },
        { -1486611474, 90687435, 0xC27B7E9Bu },
        { 1709043242, 258206711, 0x39E3FACFu },
        { 64564780, -936984557, 0x7D32688Du },
        { -1769413378, -1388538032, 0xA4E3F19Du },
        { -1380182684, -1062108391, 0xA546CEE0u },
        { -1025832171, -291477837, 0xB4B86FC3u },
        { -582090601, 199774847, 0xCD785901u },
        { -110231505, 148615878, 0xE5FF86C8u },
        { 1371738986, -2044688202, 0x67EC8CCAu },
        { 31861880, 1382488511, 0x00F05808u },
        { -1005987291, 306990224, 0xCC115744u },
        { 1688389463, 1442897974, 0x2330114Eu },
        { -1076729568, -247488133, 0xB6CB7D7Fu },
        { 2080638037, 680611431, 0x331E7C76u },
        { -1645950579, -1531435234, 0xA177C187u },
        { 1102128759, -1334466896, 0x63DF9377u },
        { -310245429, -2087246356, 0x860316A9u },
        { 644830262, -1208949438, 0x6C092CE1u },
        { 462837426, 588484259, 0x1B275112u },
        { 1507004611, -290709935, 0x47C3AA44u },
        { -105202191, 669416795, 0xF9A61CB6u },
        { -653627431, 508223088, 0xDAED66A3u },
        { 393456369, -1628728609, 0x7657ABFCu },
        { -1319087001, -1753464057, 0x9A472121u },
        { -769249431, 115716269, 0xC61556CEu },
        { 1220158304, 551848314, 0x2EB1BFA4u },
        { 2126315528, -200093332, 0x43D2A6B1u },
        { 798815469, -791639851, 0x5FD0F11Bu },
        { -2022192171, -1138090934, 0xAB1D33E6u },
        { 1179479717, 564123152, 0x2DD2C6C9u },
        { 342048467, -662547307, 0x6C9529E4u },
        { -359882712, -134579920, 0xB16B7225u },
        { 1344981505, 779647308, 0x2A9886FAu },
        { 47340482, -616017695, 0x7CE00184u },
        { 1491332934, 1911747011, 0x1AFDEF35u },
        { 1075536394, -1816284127, 0x6A378851u },
        { -1369111366, -587077371, 0xAF7ECBC3u },
        { 1128014475, -1526605961, 0x6612826Du },
        { -1973690054, -784009063, 0xB0981AC5u },
        { -519280382, 1447398947, 0xF1F71AEFu },
        { -1548011039, 1972898175, 0xE4E4A20Du },
        { -1133911110, 138900935, 0xC4F75BB5u },
        { -1800158503, -482837959, 0xB552B37Cu },
        { -1480545650, -1304079600, 0xA2941B4Eu },
        { -690060421, -16754282, 0xBF02CE54u },
        { 1535342035, -1544050124, 0x601D7EDFu },
        { 901508685, 800149125, 0x226C8DE1u },
        { -230599913, -1936869454, 0x84D400A0u },
        { -247939930, -1897744631, 0x854B0D31u },
        { 1532289518, 177564280, 0x3B4CAD6Au },
        { 1835359718, 186772622, 0x3BDE35AAu },
        { 2127919251, -1590697699, 0x5A277F31u },
        { -1795137463, -107524471, 0xBD8FFD9Bu },
        { -1578540483, -2111804395, 0x9A272557u },
        { 1844131478, -1066326912, 0x555C30C1u },
        { 1065093098, 1086375251, 0x1F98D3AFu },
        { 1309993501, 593159577, 0x2EAD3F91u },
        { -692854821, -654867371, 0xA125EAC9u },
        { -330956048, 373834909, 0xE279CB39u },
        { 636768536, -754009869, 0x636D3281u },
        { -768093209, -1324546466, 0x956930D5u },
        { 483784431, -1292598829, 0x716889E7u },
        { 2078139009, -1641374109, 0x5B3CCB09u },
        { -232343008, 1955070177, 0xFB2E3A2Bu },
        { -722609968, 563389365, 0xDAFB2526u },
        { 1731480862, -1666910318, 0x5F39D7DCu },
        { 267781513, 1498776388, 0x07341A90u },
        { -773936926, 1760644899, 0xEF203E66u },
        { -1855754490, -550952635, 0xB43DCAF6u },
        { -1709093850, 459630017, 0xCAB43A84u },
        { 584519710, 1632925025, 0x0E016A15u },
        { -1345335287, -57989605, 0xBE3EAF5Bu },
        { -2061880095, -1976494703, 0xA0DC807Du },
        { 482401121, -1767071720, 0x75244B7Au },
        { 950035251, 1250702097, 0x1A77C281u },
        { 1267729580, -1537925755, 0x63E96677u },
        { -839254816, -509274290, 0xA9C717DFu },
        { 2011933176, 454297663, 0x36F3A674u },
        { 228839257, -356580477, 0x68C0D4EDu },
        { 1387901682, 1649885271, 0x1C7EB011u },
        { -1282154168, 223096626, 0xC704E8EEu },
        { -244470112, 1921776373, 0xFAD83C2Au },
        { -123543536, -2095981905, 0x8266166Fu },
        { 1369640831, -514227462, 0x4EA23344u },
        { -876861305, -466720493, 0xAC124223u },
        { 724729494, 1141361268, 0x170CD7CAu },
        { 2037017068, -292613829, 0x45D02002u },
        { -2074012844, 1851758672, 0xDDB21F6Du },
        { -1921275642, 1609517664, 0xDC69699Bu },
        { -5267769, 1401508173, 0xFFD8CBCDu },
        { -1046928684, -426338801, 0xB03E5803u },
        { -750552643, 816955416, 0xE1B99671u },
        { -1137437016, 356973640, 0xCC63EF7Eu },
        { 1158610981, 1621542942, 0x1946FEE1u },
        { -746075359, -94117916, 0xBAE31D57u },
        { 2090695986, -365255737, 0x470C0918u },
        { -1606892441, -569804790, 0xB21DAAF8u },
        { -1903967086, 1537637888, 0xDBADF0CFu },
        { -1513460037, 1666200778, 0xE1F4A83Du },
        { -1362809623, 1243458469, 0xDE22AF92u },
        { -1329129818, -1673115484, 0x9B5A1DC1u },
        { 668668114, -384595044, 0x55443A8Au },
        { -1567184426, 122022139, 0xC32A7B57u },
        { -974750110, 1787424654, 0xEBA89057u },
        { 2085465037, -586427138, 0x4B2B292Du },
        { -452118233, -157583248, 0xB255E2F5u },
        { -789122627, -532936018, 0xA7CC70AEu },
        { -698143085, -583119779, 0xA3A5DDF3u },
        { -215059576, 1492282451, 0xFA2B1C11u },
        { -740118564, -2080587928, 0x8DECC109u },
        { 1108588279, 151546491, 0x3A76ED79u },
        { 746330524, 1239078380, 0x16169BF5u },
        { 1576524076, -2095423261, 0x65B84477u },
        { 2097184928, 144150624, 0x3D3430D5u },
        { -891319629, 900551955, 0xE035BD87u },
        { 1230061235, -1748383661, 0x670524D6u },
        { -414823487, 530326963, 0xE4F45ECBu },
        { -1662772751, -311113036, 0xB876BB41u },
        { 1876299756, 385938844, 0x37BC125Du },
        { -1602242655, 58003640, 0xC1796E4Cu },
        { 1344905724, 1680282110, 0x1B806074u },
        { 350336888, -1481719723, 0x768A522Cu },
        { 181482130, -676534874, 0x755261EBu },
        { 1870886332, -908288863, 0x526A3539u },
        { -1570991511, -1307540102, 0xA3B7F73Fu },
        { 1963856749, 359146904, 0x38A15B94u },
        { -410542459, -905698750, 0x9157030Cu },
        { 1331621236, 1579386359, 0x1C8A5F2Au },
        { 1010851380, 906341759, 0x22380432u },
        { 1288266990, -1732640311, 0x65F36051u },
        { -1049426114, -2089414745, 0x92F6D906u },
        { -1884799408, -682261603, 0xB1D971ACu },
        { 1914270514, 737098113, 0x3106401Au },
        { 1510081639, 1430068964, 0x211BC7BEu },
        { -2044410801, -1153903283, 0xAB106540u },
        { -116680128, 921071948, 0xFADDB1D0u },
        { 1379965374, 2139942920, 0x17560A5Fu },
        { 48073840, -730721688, 0x7D52C719u },
        { 937789333, -1092751569, 0x631A764Du },
        { 937725143, 848311423, 0x2209BC9Fu },
        { -1876551839, -1113742595, 0xAA2D2D48u },
        { -1071607624, -913856638, 0xA33AFCACu },
        { 19969099, -171663338, 0x7B4817DEu },
        { -1098856536, 413996329, 0xCEAE2005u },
        { 260283039, -1703824923, 0x79D2D698u },
        { 1128716779, -1161664548, 0x60960897u },
        { -1083047940, -1510685090, 0x9957A487u },
        { -1382367575, -1431081444, 0x9F4B6B71u },
        { -185672813, -1893709500, 0x83FB691Au },
        { 2007335653, 1856122424, 0x219807ACu },
        { 772622353, 354573766, 0x2E7856F8u },
        { -333162574, -817456025, 0x8FC4A090u },
        { -924735149, 1290263506, 0xE6A9E3DFu },
        { -1982256986, 1769281856, 0xDDB08064u },
        { 619769411, -58130898, 0x43CF750Du },
        { -1858045555, -2121834605, 0x9D4DAD6Bu },
        { -1598110714, -900644400, 0xAB171FC3u },
        { -1287164946, -1174042482, 0xA1DF10D9u },
        { 519242987, 1650455035, 0x0C6B3414u },
        { -820292598, -1372936009, 0x95F16143u },
        { 1330189498, 2103065673, 0x16FA77D1u },
        { 1463115154, 992484599, 0x27B71830u },
        { -1874287239, -106265997, 0xBDB1438Cu },
        { -1537590071, 2040491281, 0xE5B07465u },
        { -154491888, -721341638, 0x8898A8B8u },
        { -458954518, -589753391, 0x9AF1C441u },
        { 1055188590, -1968085201, 0x6BF2B6FEu },
        { 503455280, 2021725747, 0x09F19F55u },
        { 256156558, 1018950329, 0x0A08E2EDu },
        { -1593837722, 1301013522, 0xDBE481FCu },
        { -61719006, 482653667, 0xFAD16C02u },
        { -1682469224, 29785552, 0xC0B8A277u },
        { -635860065, 447094219, 0xD8F800ACu },
        { 1041470851, -325174786, 0x4C549AC3u },
        { 1494974697, -1834423194, 0x6423C43Au },
        { 558203238, 377352716, 0x27C7B5CBu },
        { -1718796609, 1112712265, 0xD7689160u },
        { -1450463698, 1665324749, 0xE2CE212Au },
        { -2061326860, 1463146989, 0xD92672A2u },
        { 756823071, -1778498314, 0x6F9B901Au },
        { -2018825842, -569856808, 0xB4CA75ADu },
        { -1739035480, -538155230, 0xB3C5BEBEu },
        { 877947949, 1552070608, 0x14F97053u },
        { 2110496583, 87820060, 0x3E4E3B19u },
    };
    for (const auto& e : cs)
        if (ymd::math::atan2pu<29>(ymd::math::fixed<29, int32_t>::from_bits(e.y), ymd::math::fixed<29, int32_t>::from_bits(e.x)).to_bits() != e.r) return false;
    return true;
}
static_assert(atan2_bomb_q29());

static constexpr bool atan_bomb_q29() {
    struct C { int32_t y; uint32_t r; };
    constexpr C cs[] = {
        { -41319083, 0xFCDED40Fu },
        { 48899379, 0x03B36858u },
        { 1969700018, 0x352877BBu },
        { -1807852294, 0xCBC2F2ECu },
        { 404186847, 0x1A4B00E0u },
        { -796768540, 0xD828812Fu },
        { 1264490218, 0x2FA417B3u },
        { 1555859926, 0x32764ADFu },
        { 197142252, 0x0E56A91Fu },
        { 2079953464, 0x35B5408Eu },
        { 942887494, 0x2AE926ADu },
        { -4658939, 0xFFA57CEBu },
        { -50379474, 0xFC3014AAu },
        { -271466741, 0xECECF90Bu },
        { 1673530155, 0x335A1992u },
        { -1943477435, 0xCAFB3480u },
        { 1255741463, 0x2F89FABDu },
        { 701178527, 0x25603971u },
        { 1702561132, 0x338DE9CAu },
        { -1595001151, 0xCD3A93C2u },
        { -1287393677, 0xD018F96Fu },
        { -1921970520, 0xCB192326u },
        { -1465295466, 0xCE4F2A98u },
        { 1555642916, 0x3275D804u },
        { -842686975, 0xD71C9F13u },
        { -1529340321, 0xCDC15FFAu },
        { 507965874, 0x1EDF8555u },
        { 1885443199, 0x34B2939Fu },
        { -1951995305, 0xCAEF8511u },
        { 1154384013, 0x2E437C6Du },
        { 1807012866, 0x343BBA95u },
        { 1544114632, 0x325DD92Bu },
        { -903973482, 0xD5D5E130u },
        { -757728253, 0xD91D8E19u },
        { -1234849766, 0xD0B5A3A1u },
        { 1806899968, 0x343B8D09u },
        { -589656697, 0xDE179EC5u },
        { 1281833032, 0x2FD6F651u },
        { -1169608648, 0xD1887ABEu },
        { -973170649, 0xD48A395Du },
        { -1808899370, 0xCBC14D1Au },
        { -273531232, 0xECCD1482u },
        { 1759158219, 0x33EE7039u },
        { 1954852957, 0x35146118u },
        { 1020808516, 0x2C45E303u },
        { -268127929, 0xED20C2C7u },
        { -1993944425, 0xCAB75409u },
        { 1456046850, 0x319B72CAu },
        { 1406397244, 0x31246FA0u },
        { -1956729235, 0xCAE91100u },
        { 149718716, 0x0B14ADCCu },
        { -406087663, 0xE59D7779u },
        { 602410579, 0x22575EADu },
        { 802795129, 0x27FBDDB5u },
        { -947969673, 0xD4FEC5EDu },
        { 1086699756, 0x2D4DD908u },
        { 133375035, 0x09EBCE3Cu },
        { -1195004195, 0xD134214Fu },
        { 433758593, 0x1BB0188Du },
        { 1272842864, 0x2FBCBD43u },
        { -1129331644, 0xD214A30Cu },
        { 2005200873, 0x3557607Bu },
        { 1868054376, 0x3499058Du },
        { 1556089059, 0x3276C41Cu },
        { -960960108, 0xD4C21D0Bu },
        { 1716762704, 0x33A6ADC8u },
        { 1829596247, 0x345EE98Du },
        { 2131196730, 0x35F2086Cu },
        { 1389154238, 0x30F95E25u },
        { 1054608654, 0x2CD08FE0u },
        { 1829319586, 0x345E7C73u },
        { -1849140594, 0xCB83472Du },
        { -717113355, 0xDA2EFAC7u },
        { 1717217471, 0x33A77739u },
        { -1478205593, 0xCE31B5B3u },
        { -1579815876, 0xCD58DC04u },
        { -1415921062, 0xCEC42B36u },
        { 66157843, 0x04FEDF99u },
        { -2106785456, 0xCA2A9358u },
        { -2109397881, 0xCA277BF7u },
        { -714085167, 0xDA442AF3u },
        { -611606308, 0xDD5A36F6u },
        { 367461836, 0x18747584u },
        { -464677623, 0xE2EE8A7Du },
        { -1438138751, 0xCE8EA59Bu },
        { 2083270115, 0x35B94561u },
        { 1349656112, 0x30931EB8u },
        { -1347534998, 0xCF728476u },
        { 1458691599, 0x31A19690u },
        { -461272115, 0xE3147C52u },
        { -457458901, 0xE33F419Eu },
        { -1745682097, 0xCC2806C6u },
        { 1176542295, 0x2E8ED970u },
        { -429502970, 0xE4821F6Eu },
        { 1296617519, 0x30016981u },
        { 1303436808, 0x3014B700u },
        { 2119215435, 0x35E411A8u },
        { -618084174, 0xDD23C50Eu },
        { 325260407, 0x16317D60u },
        { -563027953, 0xDF07FFA4u },
        { -1942358625, 0xCAFCBF3Cu },
        { -1615220617, 0xCD130CFEu },
        { -1327804472, 0xCFA7B313u },
        { 78606744, 0x05EC6782u },
        { 2061785670, 0x359F05E2u },
        { -1250636504, 0xD085667Eu },
        { -1551783184, 0xCD922790u },
        { 2013700116, 0x356260DFu },
        { -1977121385, 0xCACD98A7u },
        { 992290807, 0x2BCB2994u },
        { 1149749687, 0x2E336C0Bu },
        { 1665737170, 0x334BE999u },
        { 1427897697, 0x3158DD2Au },
        { -1014654683, 0xD3D423F2u },
        { 1575712169, 0x329EDE00u },
        { -332988080, 0xE9616308u },
        { -985555519, 0xD4529FE3u },
        { -347495725, 0xE8984B9Eu },
        { 1596544655, 0x32C878CDu },
        { -1129442852, 0xD2143D19u },
        { 1907361988, 0x34D22CA2u },
        { 1275163995, 0x2FC38A2Du },
        { -675246773, 0xDB5E6577u },
        { -1673393067, 0xCCA6260Eu },
        { -1352679233, 0xCF64DF22u },
        { 839348246, 0x28D09946u },
        { -113458882, 0xF783AC83u },
        { 1088809550, 0x2D55E07Cu },
        { 1159246391, 0x2E543A18u },
        { -2046630304, 0xCA73CD90u },
        { 825720674, 0x2882D5A3u },
        { 2057479460, 0x3599B341u },
        { 1745872286, 0x33D84AF4u },
        { 59548811, 0x048035CAu },
        { 1829069117, 0x345E19A6u },
        { -312197799, 0xEA8A27D9u },
        { -767575281, 0xD8DE29F8u },
        { 575486168, 0x2169F177u },
        { 526775337, 0x1F9D00D4u },
        { 829490031, 0x28988634u },
        { 1482952357, 0x31D901BEu },
        { 933703699, 0x2ABD24EBu },
        { -427958284, 0xE494727Du },
        { 1369396163, 0x30C6DC10u },
        { -1273172471, 0xD0424B31u },
        { 1012675272, 0x2C236F6Eu },
        { -2094863777, 0xCA38C646u },
        { 1558572115, 0x327BE3E7u },
        { -1055272105, 0xD32CC953u },
        { -1831404928, 0xCB9E4DEEu },
        { -2138963460, 0xCA04FE65u },
        { -2094745512, 0xCA38EA86u },
        { -1470538555, 0xCE4325FAu },
        { -331293482, 0xE979325Au },
        { -1827589992, 0xCBA42E50u },
        { 118158918, 0x08D39415u },
        { -1528388648, 0xCDC36791u },
        { -573044320, 0xDEAC2EA9u },
        { 1250061307, 0x2F78DC2Eu },
        { -1677816581, 0xCC9E25C1u },
        { -720464738, 0xDA17A9CFu },
        { 1105824910, 0x2D95BA11u },
        { 639990923, 0x238F9C85u },
        { 481453607, 0x1DC8EFF1u },
        { 1838130731, 0x346C004Fu },
        { 13143963, 0x00FF4FA7u },
        { 742914792, 0x2680FD70u },
        { -2095696036, 0xCA37C741u },
        { -883851857, 0xD63D83B3u },
        { 1817892789, 0x344CC789u },
        { 1639101889, 0x331A804Du },
        { 405911008, 0x1A605993u },
        { 1898371590, 0x34C54BB2u },
        { -563677892, 0xDF01FD22u },
        { 106363587, 0x07F80656u },
        { 441136438, 0x1C063DB9u },
        { -796990925, 0xD82727E3u },
        { -1403403662, 0xCEE2F992u },
        { 1882717893, 0x34AE99AFu },
        { -1585443963, 0xCD4D9346u },
        { -940383434, 0xD522C899u },
        { -1126422216, 0xD21F140Du },
        { -1993396091, 0xCAB80C6Du },
        { -1606478049, 0xCD240811u },
        { 855670443, 0x292B6995u },
        { 810677579, 0x282ADF01u },
        { -624935766, 0xDCEAE31Bu },
        { 307956536, 0x15380E58u },
        { 1330794775, 0x306072A6u },
        { -1327092702, 0xCFA9A4B8u },
        { -891829250, 0xD6140447u },
        { -1405984496, 0xCEDC9588u },
        { 980827360, 0x2B9846D8u },
        { -255822818, 0xEDE1D8F6u },
        { -1985809051, 0xCAC20D88u },
        { 1295058917, 0x2FFCF9D9u },
        { -631252576, 0xDCB7138Fu },
        { -7610706, 0xFF6C25FDu },
        { -1514811537, 0xCDE09B84u },
        { -649998241, 0xDC20D0A5u },
        { -1384972489, 0xCF1137B9u },
        { 497678384, 0x1E750C3Cu },
        { -843611434, 0xD71770ACu },
        { -787359839, 0xD8620C83u },
        { -2039420042, 0xCA7CD9F8u },
        { -799741120, 0xD816848Cu },
        { 2008340994, 0x355B739Du },
        { -180191613, 0xF2CE7262u },
        { 1801213688, 0x34329032u },
        { 477350080, 0x1D9C94D8u },
        { 633690096, 0x235CC17Fu },
        { 488747509, 0x1E16F382u },
        { 1163472241, 0x2E62AEC3u },
        { -337090514, 0xE9280634u },
        { -1974410938, 0xCAD13793u },
        { 1764869102, 0x33F7DD21u },
        { 216701683, 0x0FA17FCFu },
        { 576533451, 0x217366E2u },
        { 902011497, 0x2A202A4Fu },
        { -2002959231, 0xCAAB8A0Cu },
        { 1760826835, 0x33F132B6u },
        { -953061192, 0xD4E6D92Cu },
        { -1552370862, 0xCD90EF37u },
        { 814715260, 0x2842B427u },
        { -1390160150, 0xCF04181Du },
        { -323476684, 0xE9E7E5B7u },
        { -1838923582, 0xCB92C9DBu },
        { 59650656, 0x04822A28u },
        { 1917199414, 0x34E0235Au },
        { 752980600, 0x26C37CD3u },
        { -746576178, 0xD966AF5Cu },
        { -2078107594, 0xCA4CFD5Du },
        { -1351262415, 0xCF689EF8u },
        { 1240179492, 0x2F5AC324u },
        { -887299461, 0xD62B8365u },
        { -1330149278, 0xCFA14EE6u },
        { 1227340575, 0x2F330C9Du },
        { -60163635, 0xFB73FDDEu },
        { 1765674724, 0x33F9305Du },
        { 1448054245, 0x3188C61Au },
        { 612093973, 0x22A9E81Eu },
        { -430654022, 0xE4748058u },
        { 721832527, 0x25F1D00Au },
        { 1958658565, 0x35198E2Bu },
        { 1091767791, 0x2D6117C4u },
        { -556805240, 0xDF41E854u },
        { 113767988, 0x088212F4u },
        { -244062837, 0xEE9D9EFFu },
        { 1326636532, 0x30551C19u },
        { -1671444979, 0xCCA9AF3Bu },
        { -1619701827, 0xCD0A692Eu },
        { -2009156073, 0xCAA37E1Du },
        { -1249405028, 0xD0892058u },
        { 1966674581, 0x352465A8u },
        { -2141609809, 0xCA01F343u },
        { 738995261, 0x2666C65Bu },
    };
    for (const auto& e : cs)
        if (ymd::math::atanpu<29>(ymd::math::fixed<29, int32_t>::from_bits(e.y)).to_bits() != e.r) return false;
    return true;
}
static_assert(atan_bomb_q29());

// 段 3 统计：2 个 Q × (atan2 256 对 + atan 256 点)



}
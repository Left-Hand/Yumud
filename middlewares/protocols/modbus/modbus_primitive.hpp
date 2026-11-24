#pragma once

#include "core/utils/Result.hpp"
#include "core/utils/sumtype.hpp"
#include "core/stream/ostream.hpp"
#include "core/container/bitarray.hpp"
#include "core/container/heapless_vector.hpp"

// https://blog.csdn.net/u011041241/article/details/109240555

namespace ymd::modbus{


enum class [[nodiscard]] ExceptionCode:uint8_t{
    IllegalFunction = 1,      /**< Modbus exception 1 */
    IllegalDataAddress = 2,  /**< Modbus exception 2 */
    IllegalDataValue = 3,    /**< Modbus exception 3 */
    ServerDeviceFailure = 4, /**< Modbus exception 4 */
    Acknowledge,
    ServerDeviceBusy,
    MemoryParityError,
    GatewayPathUnavailable,
    GatewayTargetDevice,
};


// 0x49~0x77	非法功能
// 0x78~0x7F	保留
// 0x80~0xFF	保留
struct [[nodiscard]] FunctionCode final{

    uint8_t bits;
};

static constexpr auto FUNCCODE_NONE                             = FunctionCode{0};
static constexpr auto FUNCCODE_READ_COILS                       = FunctionCode{1};
static constexpr auto FUNCCODE_READ_DISCRETE_INPUTS             = FunctionCode{2};
static constexpr auto FUNCCODE_READ_HOLDING_REGISTERS           = FunctionCode{3};
static constexpr auto FUNCCODE_READ_INPUT_REGISTERS             = FunctionCode{4};
static constexpr auto FUNCCODE_WRITE_SINGLE_COIL                = FunctionCode{5};
static constexpr auto FUNCCODE_WRITE_SINGLE_HOLDING_REGISTER    = FunctionCode{6};
static constexpr auto FUNCCODE_WRITE_MULTIPLE_COILS             = FunctionCode{15};
static constexpr auto FUNCCODE_WRITE_MULTIPLE_REGISTERS         = FunctionCode{16};
static constexpr auto FUNCCODE_REPORT_SLAVE_ID                  = FunctionCode{17};
static constexpr auto FUNCCODE_READ_FILE_RECORD                 = FunctionCode{20};
static constexpr auto FUNCCODE_WRITE_FILE_RECORD                = FunctionCode{21};
static constexpr auto FUNCCODE_MASK_WRITE_REGISTER              = FunctionCode{22};
static constexpr auto FUNCCODE_READ_WRITE_REGISTERS             = FunctionCode{23};
static constexpr auto FUNCCODE_RESET_SLAVE                      = FunctionCode{41};
static constexpr auto FUNCCODE_READ_DEVICE_IDENTIFICATION       = FunctionCode{43};

struct [[nodiscard]] NodeId final{
    using Self = NodeId;

    uint8_t bits;

    [[nodiscard]] constexpr uint8_t to_u8() const noexcept {
        return bits;
    }

    [[nodiscard]] constexpr bool is_boardcast() const noexcept {
        return bits == 0;
    }

    [[nodiscard]] constexpr bool is_preserved() const noexcept {
        return bits >= 248;
    }

};  


enum class [[nodiscard]] TransportKind:uint8_t{
    RTU = 1,
    TCP = 2,
};


}
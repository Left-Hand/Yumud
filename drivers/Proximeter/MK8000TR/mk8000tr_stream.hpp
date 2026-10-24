#pragma once

#include "core/math/real.hpp"
#include "core/utils/sumtype.hpp"

namespace ymd::drivers::mk8000tr{


static constexpr size_t DEFAULT_UART_BAUD = 115200;
static constexpr uint8_t HEADER_TOKEN = 0xF0;
static constexpr uint8_t LEN_TOKEN = 0x05;
static constexpr uint8_t TAIL_CHAR = 0xAA;


struct [[nodiscard]] SignalStrengthCode final{
    using Self = SignalStrengthCode;
    uint8_t bits;

    static constexpr SignalStrengthCode from_bits(const uint8_t bits) {
        return SignalStrengthCode{bits};
    }

    template<typename T = int16_t>
    constexpr T to_dbm() const noexcept {
        return static_cast<T>(bits) - 256;
    }

    friend OutputStream & operator<<(OutputStream & os, const Self & self) noexcept {
        return os << self.to_dbm() << "dBm";
    }
};

#pragma pack(push, 1)
struct [[nodiscard]] Packet final{
    using Self = Packet;

    uint16_t sender_addr;
    uint16_t dist_cm;
    SignalStrengthCode signal_strength;

    friend OutputStream & operator<<(OutputStream & os, const Self & self) noexcept {
        return os
            << os.field("sender_addr")(self.sender_addr) << os.splitter()
            << os.field("dist_cm")(self.dist_cm) << os.splitter()
            << os.field("signal_strength")(self.signal_strength)
        ;
    }
};
#pragma pack(pop)

static_assert(sizeof(Packet) == 5);


using Event = Packet;

using Callback = std::function<void(Event)>;


class MK8000TR_ParseReceiver final{
public:
    explicit MK8000TR_ParseReceiver(Callback callback):
        callback_(callback)
    {
        reset();
    }

    void push_byte(const uint8_t byte);

    void push_bytes(const std::span<const uint8_t> bytes);

    void flush();

    void reset();
private:

    struct TransportFrame{
        #pragma pack(push, 1)
        uint8_t header;
        uint8_t length;
        // uint16_t sender_addr;
        // uint16_t dist_cm;
        // SignalStrengthCode signal_strength;
        Packet packet;
        uint8_t tail;
        #pragma pack(pop)
    };

    union{
        TransportFrame frame_;
        alignas(4) std::array<uint8_t, sizeof(TransportFrame)> bytes_;
    };

    Callback callback_;

    static_assert(8 == sizeof(TransportFrame));

    size_t bytes_count_ = 0;

    enum class FsmState:uint8_t{
        AwaitingHeader,
        AwaitingLen,
        Remaining
    };

    volatile FsmState state_ = FsmState::AwaitingHeader;

};

}

#pragma once

#include "jvci_primitive.hpp"


namespace ymd::robots::jvci{



static constexpr int32_t parse_i24be(const uint8_t * __restrict buf){
    uint32_t bits = (static_cast<uint32_t>(buf[0]) << 16)
                | (static_cast<uint32_t>(buf[1]) << 8)
                |  static_cast<uint32_t>(buf[2]);
    // 把第 23 位符号扩展到高 8 位
    bits = (bits ^ 0x800000u) - 0x800000u;
    return static_cast<int32_t>(bits);
}

struct WriteResponse{

    PositionCode position_code;
    int16_t rpm;
    BusCurrentCode bus_current;

    static constexpr WriteResponse parse(std::span<const uint8_t, 7> buf){
        WriteResponse self;
        self.position_code = PositionCode{parse_i24be(buf.data())};
        self.rpm = parse_i16be(buf.data() + 3);
        self.bus_current = BusCurrentCode{parse_i16be(buf.data() + 5)};
        return self;
    }


    static constexpr int16_t parse_i16be(const uint8_t * __restrict buf){
        uint16_t bits = (static_cast<uint16_t>(buf[0]) << 8)
                    |  static_cast<uint16_t>(buf[1]);
        return static_cast<int16_t>(bits);
    }
};


}
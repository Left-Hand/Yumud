#pragma once

#include <cstdint>
#include <cstddef>

namespace ymd::encrypt::crc{
// 常用 CRC-8 算法预定义
namespace crc8_profiles {
// CRC-8 (标准)
struct Standard {
    static constexpr size_t WIDTH = 8;
    static constexpr uint8_t POLYNOMIAL = 0x07;
    static constexpr uint8_t INITIAL_VALUE = 0x00;
    static constexpr bool REFIN = false;
    static constexpr bool REFOUT = false;
    static constexpr uint8_t XOROUT = 0x00;
    static constexpr uint8_t CHECK = 0xF4;
};

// CRC-8/ROHC
struct Rohc {
    static constexpr size_t WIDTH = 8;
    static constexpr uint8_t POLYNOMIAL = 0x07;
    static constexpr uint8_t INITIAL_VALUE = 0xFF;
    static constexpr bool REFIN = true;
    static constexpr bool REFOUT = true;
    static constexpr uint8_t XOROUT = 0x00;
    static constexpr uint8_t CHECK = 0xD0;
};

// CRC-8/MAXIM
struct Maxim {
    static constexpr size_t WIDTH = 8;
    static constexpr uint8_t POLYNOMIAL = 0x31;
    static constexpr uint8_t INITIAL_VALUE = 0x00;
    static constexpr bool REFIN = true;
    static constexpr bool REFOUT = true;
    static constexpr uint8_t XOROUT = 0x00;
    static constexpr uint8_t CHECK = 0xA1;
};

// CRC-8/SAE-J1850（汽车 CAN / AUTOSAR）
struct SaeJ1850 {
    static constexpr size_t WIDTH = 8;
    static constexpr uint8_t POLYNOMIAL = 0x1D;
    static constexpr uint8_t INITIAL_VALUE = 0xFF;
    static constexpr bool REFIN = false;
    static constexpr bool REFOUT = false;
    static constexpr uint8_t XOROUT = 0xFF;
    static constexpr uint8_t CHECK = 0x4B;
};

// CRC-8/DVB-S2（CRSF 帧校验）
struct DvbS2 {
    static constexpr size_t WIDTH = 8;
    static constexpr uint8_t POLYNOMIAL = 0xD5;
    static constexpr uint8_t INITIAL_VALUE = 0x00;
    static constexpr bool REFIN = false;
    static constexpr bool REFOUT = false;
    static constexpr uint8_t XOROUT = 0x00;
    static constexpr uint8_t CHECK = 0xBC;
};

// CRC-8/AUTOSAR
struct Autosar {
    static constexpr size_t WIDTH = 8;
    static constexpr uint8_t POLYNOMIAL = 0x2F;
    static constexpr uint8_t INITIAL_VALUE = 0xFF;
    static constexpr bool REFIN = false;
    static constexpr bool REFOUT = false;
    static constexpr uint8_t XOROUT = 0xFF;
    static constexpr uint8_t CHECK = 0xDF;
};

// CRC-8/ITU：xorout 非零，覆盖终值异或
struct Itu {
    static constexpr size_t WIDTH = 8;
    static constexpr uint8_t POLYNOMIAL = 0x07;
    static constexpr uint8_t INITIAL_VALUE = 0x00;
    static constexpr bool REFIN = false;
    static constexpr bool REFOUT = false;
    static constexpr uint8_t XOROUT = 0x55;
    static constexpr uint8_t CHECK = 0xA1;
};
}

namespace crc16_profiles {
// CRC-16/IBM (ARC)
struct Ibm {
    static constexpr size_t WIDTH = 16;
    static constexpr uint16_t POLYNOMIAL = 0x8005;
    static constexpr uint16_t INITIAL_VALUE = 0x0000;
    static constexpr bool REFIN = true;
    static constexpr bool REFOUT = true;
    static constexpr uint16_t XOROUT = 0x0000;
    static constexpr uint16_t CHECK = 0xBB3D;
};

// CRC-16/MODBUS
struct Modbus {
    static constexpr size_t WIDTH = 16;
    static constexpr uint16_t POLYNOMIAL = 0x8005;
    static constexpr uint16_t INITIAL_VALUE = 0xFFFF;
    static constexpr bool REFIN = true;
    static constexpr bool REFOUT = true;
    static constexpr uint16_t XOROUT = 0x0000;
    static constexpr uint16_t CHECK = 0x4B37;
};

// CRC-16/CCITT
struct Ccitt {
    static constexpr size_t WIDTH = 16;
    static constexpr uint16_t POLYNOMIAL = 0x1021;
    static constexpr uint16_t INITIAL_VALUE = 0xFFFF;
    static constexpr bool REFIN = false;
    static constexpr bool REFOUT = false;
    static constexpr uint16_t XOROUT = 0x0000;
    static constexpr uint16_t CHECK = 0x29B1;
};

// CRC-16/XMODEM
struct Xmodem {
    static constexpr size_t WIDTH = 16;
    static constexpr uint16_t POLYNOMIAL = 0x1021;
    static constexpr uint16_t INITIAL_VALUE = 0x0000;
    static constexpr bool REFIN = false;
    static constexpr bool REFOUT = false;
    static constexpr uint16_t XOROUT = 0x0000;
    static constexpr uint16_t CHECK = 0x31C3;
};

// CRC-16/KERMIT
struct Kermit {
    static constexpr size_t WIDTH = 16;
    static constexpr uint16_t POLYNOMIAL = 0x1021;
    static constexpr uint16_t INITIAL_VALUE = 0x0000;
    static constexpr bool REFIN = true;
    static constexpr bool REFOUT = true;
    static constexpr uint16_t XOROUT = 0x0000;
    static constexpr uint16_t CHECK = 0x2189;
};

// CRC-16/X-25
struct X25 {
    static constexpr size_t WIDTH = 16;
    static constexpr uint16_t POLYNOMIAL = 0x1021;
    static constexpr uint16_t INITIAL_VALUE = 0xFFFF;
    static constexpr bool REFIN = true;
    static constexpr bool REFOUT = true;
    static constexpr uint16_t XOROUT = 0xFFFF;
    static constexpr uint16_t CHECK = 0x906E;
};

// CRC-16/PROFIBUS
struct Profibus {
    static constexpr size_t WIDTH = 16;
    static constexpr uint16_t POLYNOMIAL = 0x1DCF;
    static constexpr uint16_t INITIAL_VALUE = 0xFFFF;
    static constexpr bool REFIN = false;
    static constexpr bool REFOUT = false;
    static constexpr uint16_t XOROUT = 0xFFFF;
    static constexpr uint16_t CHECK = 0xA819;
};

// CRC-16/DNP
struct Dnp {
    static constexpr size_t WIDTH = 16;
    static constexpr uint16_t POLYNOMIAL = 0x3D65;
    static constexpr uint16_t INITIAL_VALUE = 0x0000;
    static constexpr bool REFIN = true;
    static constexpr bool REFOUT = true;
    static constexpr uint16_t XOROUT = 0xFFFF;
    static constexpr uint16_t CHECK = 0xEA82;
};
}

namespace crc32_profiles {
// CRC-32 (Ethernet, ZIP等)
struct Standard {
    static constexpr size_t WIDTH = 32;
    static constexpr uint32_t POLYNOMIAL = 0x04C11DB7;
    static constexpr uint32_t INITIAL_VALUE = 0xFFFFFFFF;
    static constexpr bool REFIN = true;
    static constexpr bool REFOUT = true;
    static constexpr uint32_t XOROUT = 0xFFFFFFFF;
    static constexpr uint32_t CHECK = 0xCBF43926;
};

// CRC-32C (Castagnoli)
struct Castagnoli {
    static constexpr size_t WIDTH = 32;
    static constexpr uint32_t POLYNOMIAL = 0x1EDC6F41;
    static constexpr uint32_t INITIAL_VALUE = 0xFFFFFFFF;
    static constexpr bool REFIN = true;
    static constexpr bool REFOUT = true;
    static constexpr uint32_t XOROUT = 0xFFFFFFFF;
    static constexpr uint32_t CHECK = 0xE3069283;
};

// CRC-32/MPEG-2（非反射）
struct Mpeg2 {
    static constexpr size_t WIDTH = 32;
    static constexpr uint32_t POLYNOMIAL = 0x04C11DB7;
    static constexpr uint32_t INITIAL_VALUE = 0xFFFFFFFF;
    static constexpr bool REFIN = false;
    static constexpr bool REFOUT = false;
    static constexpr uint32_t XOROUT = 0x00000000;
    static constexpr uint32_t CHECK = 0x0376E6E7;
};

// CRC-32/BZIP2（非反射）
struct Bzip2 {
    static constexpr size_t WIDTH = 32;
    static constexpr uint32_t POLYNOMIAL = 0x04C11DB7;
    static constexpr uint32_t INITIAL_VALUE = 0xFFFFFFFF;
    static constexpr bool REFIN = false;
    static constexpr bool REFOUT = false;
    static constexpr uint32_t XOROUT = 0xFFFFFFFF;
    static constexpr uint32_t CHECK = 0xFC891918;
};
}
}
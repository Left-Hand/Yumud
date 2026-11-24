#pragma once

#include <cstdint>
#include <cstddef>
#include <bit>

// official document
// https://docs.robotis.com/docs/dxl/protocol/protocol2

// MIT license
// https://github.com/orcahand/orca_core/blob/main/orca_core/hardware/dynamixel_client.py

namespace ymd::robots::dynamixel{

enum class [[nodiscard]] Instruction:uint8_t{
    /// `0x01` - Checks device presence and ID matching
    Ping = 0x01,
    
    /// `0x02` - Reads data from device memory
    Read = 0x02,
    
    /// `0x03` - Writes data to device memory
    Write = 0x03,
    
    /// `0x04` - Registers instruction for later execution (standby mode)
    RegWrite = 0x04,
    
    /// `0x05` - Executes previously registered instruction (via REG_WRITE)
    Action = 0x05,
    
    /// `0x06` - Restores control table to factory default settings
    FactoryReset = 0x06,
    
    /// `0x08` - Reboots the device
    Reboot = 0x08,
    
    /// `0x10` - Resets specific memory-stored information
    Clear = 0x10,
    
    /// `0x20` - Manages control table backup/restore operations
    ControlTableBackup = 0x20,
    
    /// `0x55` - Status packet response (used in return packets only)
    Status = 0x55,
    
    /// `0x82` - Synchronized read from multiple devices (same address/length)
    SyncRead = 0x82,
    
    /// `0x83` - Synchronized write to multiple devices (same address/length)
    SyncWrite = 0x83,
    
    /// `0x8A` - High-speed synchronized read (same address/length)
    FastSyncRead = 0x8A,
    
    /// `0x92` - Bulk read from multiple devices (different addresses/lengths)
    BulkRead = 0x92,
    
    /// `0x93` - Bulk write to multiple devices (different addresses/lengths)
    BulkWrite = 0x93,
    
    /// `0x9A` - High-speed bulk read (different addresses/lengths)
    FastBulkRead = 0x9A
};



enum class UartBaudrate:uint8_t{
    // 2.4.4 Baud Rate(8)
    // The Baud Rate(8) determines serial communication speed between a controller and DYNAMIXEL.

    // Value	    Baud Rate	    Margin of Error
    // 6	        4M [bps]	    0.000 [%]
    // 5	        3M [bps]	    0.000 [%]
    // 4	        2M [bps]	    0.000 [%]
    // 3	        1M [bps]	    0.000 [%]
    // 2	        115,200 [bps]	0.0064 [%]
    // 1(Default)	57,600 [bps]	0.0016 [%]
    // 0	        9,600 [bps]	    0.000 [%]

    _9600 = 0b000,
    _57600 = 0b001,
    _115200 = 0b010,
    _1000000 = 0b011,
    _2000000 = 0b100,
    _3000000 = 0b101,
    _4000000 = 0b110
};




enum class ErrorKind:uint8_t{
    // 0x01	Result Fail	Failed to process the sent Instruction Packet
    FailedToProcess = 0x01,

    // 0x02	Instruction Error	An undefined Instruction has been used
    // Action has been used without Reg Write
    UndefinedInstruction = 0x02,

    // 0x03	CRC Error	The CRC of the sent Packet does not match the expected value
    CrcError = 0x03,

    // 0x04	Data Range Error	Data to be written to the specified Address is outside the range of the minimum/maximum value
    DataRangeError = 0x04,

    // 0x05	Data Length Error	Attempted to write Data that is shorter than the required data length of the specified Address
    // (ex: when you attempt to only use 2 bytes of a register that has been defined as 4 bytes)
    DataLengthError = 0x05,

    // 0x06	Data Limit Error	Data to be written to the specified Address is outside of the configured Limit value
    DataLimitError = 0x06,

    // 0x07	Access Error	Attempted to write a value to an Address that is Read Only or has not been defined
    // Attempted to read a value from an Address that is Write Only or has not been defined
    // Attempted to write a value to an EEPROM register while Torque was Enabled.
    Access = 0x07
};

struct ErrorCode{
    ErrorKind kind : 7;
    uint8_t alert : 1;

    constexpr uint8_t to_u8() const noexcept {
        return std::bit_cast<uint8_t> (*this);
    }
};


//equally to Packetid
struct NodeId{
    uint8_t bits;

    constexpr uint8_t to_u8() const noexcept{
        return bits;
    }
};

}
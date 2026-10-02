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
    CtrlTableBackup = 0x20,
    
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

enum class CtrlMode:uint8_t{
    // see https://emanual.robotis.com/docs/en/dxl/x/xc330-t288/#operating-mode11
    // 0	Current Control Mode	
    // DYNAMIXEL only controls current(torque) regardless of speed and position. 
    // This mode is ideal for a gripper or a system that only uses current(torque) control 
    // or a system that has additional velocity/position controllers.

    // 1	Velocity Control Mode	
    // This mode controls velocity. This mode is identical to the Wheel Mode(endless) from 
    // existing DYNAMIXEL. This mode is ideal for wheel-type robots.

    
    // 3(Default)	Position Control Mode	
    // This mode controls position. This mode is identical to the Joint Mode from existing DYNAMIXEL. 
    // Operating position range is limited by the Max Position Limit(48) and the Min Position Limit(52). 
    // This mode is ideal for articulated robots that each joint rotates less than 360 degrees.

    // 4	Extended Position Control Mode(Multi-turn)	
    // This mode controls position. This mode is identical to the Multi-turn Position Control 
    // from existing DYNAMIXEL. 512 turns are supported(-256[rev] ~ 256[rev]). 
    // This mode is ideal for multi-turn wrists or conveyer systems or a system that 
    // requires an additional reduction gear. Note that Max Position Limit(48), Min Position Limit(52) 
    // are not used on Extended Position Control Mode.

    // 5	Current-based Position Control Mode	This mode controls both position and current(torque). 
    // Up to 512 turns are supported(-256[rev] ~ 256[rev]). This mode is ideal for a system that 
    // requires both position and current control such as articulated robots or grippers.

    // 16	PWM Control Mode (Voltage Control Mode)	This mode directly controls PWM output. (Voltage Control Mode)
    Current = 0b000,
    Velocity = 0b001,
    Position = 0b011,
    MultiTurn = 0b101,
    CurrentBasedPosition = 0b101,
    Voltage = 16
};


//Data Byte Length
static constexpr size_t LEN_OPERATING_MODE = 1;
static constexpr size_t LEN_PRESENT_POSITION = 4;
static constexpr size_t LEN_PRESENT_VELOCITY = 4;
static constexpr size_t LEN_PRESENT_CURRENT = 2;
static constexpr size_t LEN_PRESENT_POS_VEL_CUR = 10;
static constexpr size_t LEN_GOAL_POSITION = 4;
static constexpr size_t LEN_GOAL_PWM = 2;
static constexpr size_t LEN_GOAL_CURRENT = 2;
static constexpr size_t LEN_PROFILE_VELOCITY = 4;
static constexpr size_t LEN_MOVING_STATUS = 1;
static constexpr size_t LEN_PRESENT_TEMPERATURE = 1;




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


struct PacketId{
    uint8_t bits;

    constexpr uint8_t to_u8() const noexcept{
        return bits;
    }
};

}
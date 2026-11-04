#pragma once

#include "dynamixel_types.hpp"

namespace ymd::robots::dxl{


//dxl servo serialize error
enum class DxlDeError:uint8_t{
    H1, //H1 is not 0xff
    H2, //H2 is not 0xff
    H3, //H3 is not 0xfd
    RSRV, // reserved is not 0x00,
    CRC // CRC error
};


#ifndef M_PI
#define M_PI 3.1415926535897932384626433833
#endif


//See http://emanual.robotis.com/docs/en/dxl/x/xh430-v210/#goal-velocity
static constexpr double DEFAULT_POS_SCALE = 2.0 * M_PI / 4096;  //0.088 degrees
static constexpr double DEFAULT_VEL_SCALE = 0.229 * 2.0 * M_PI / 60.0;  //0.229 rpm
static constexpr double DEFAULT_CUR_SCALE = 1.34;



//The following addresses assume XH motors.
//see https://emanual.robotis.com/docs/en/dxl/x/xc330-t288/ for control table

static constexpr uint8_t ADDR_OPERATING_MODE = 11;
static constexpr uint8_t ADDR_TORQUE_ENABLE = 64;
static constexpr uint8_t ADDR_GOAL_POSITION = 116;
static constexpr uint8_t ADDR_GOAL_PWM = 100;
static constexpr uint8_t ADDR_GOAL_CURRENT = 102;
static constexpr uint8_t ADDR_PROFILE_VELOCITY = 112;
static constexpr uint8_t ADDR_PRESENT_POSITION = 132;
static constexpr uint8_t ADDR_PRESENT_VELOCITY = 128;
static constexpr uint8_t ADDR_PRESENT_CURRENT = 126;
static constexpr uint8_t ADDR_PRESENT_POS_VEL_CUR = 126;
static constexpr uint8_t ADDR_MOVING_STATUS = 123;
static constexpr uint8_t ADDR_PRESENT_TEMPERATURE = 146;


enum class [[nodiscard]] CtrlMode:uint8_t{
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


}


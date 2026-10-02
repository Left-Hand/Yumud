#pragma once

#include "dynamixel_newtype.hpp"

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



}


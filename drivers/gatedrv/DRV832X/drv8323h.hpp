#pragma once

#include <cstdint>

namespace ymd::drivers::drv8323{


enum class [[nodiscard]] FourLevel:uint8_t{
    Gnd,
    PullDown47k,//47k to gnd
    HiZ,
    Vdd
};

enum class [[nodiscard]] SevenLevel:uint8_t{
    Gnd,
    PullDown18k,
    PullDown75k,
    HiZ,
    PullUp75k,
    PullUp18k,
    Vdd
};

static constexpr auto PWMMODE_6X_LVL = FourLevel::Gnd;
static constexpr auto PWMMODE_3X_LVL = FourLevel::PullDown47k;
static constexpr auto PWMMODE_1X_LVL = FourLevel::HiZ;
static constexpr auto PWMMODE_INDENDENT_LVL = FourLevel::Vdd;



// Source 10 mA / Sink 20 mA
static constexpr auto IDRIVE_MINIMAL_LVL =          SevenLevel::Gnd;
// Source 30 mA / Sink 60 mA
static constexpr auto IDRIVE_VERYLOW_LVL =          SevenLevel::PullDown18k;
// Source 60 mA / Sink 120 mA
static constexpr auto IDRIVE_LOW_LVL =              SevenLevel::PullDown75k;
// Source 120 mA / Sink 240 mA
static constexpr auto IDRIVE_MEDIUM_LVL =           SevenLevel::HiZ;
// Source 260 mA / Sink 520 mA
static constexpr auto IDRIVE_HIGH_LVL =             SevenLevel::PullUp75k;
// Source 570 mA / Sink 1140 mA
static constexpr auto IDRIVE_VERYHIGH_LVL =         SevenLevel::PullUp18k;
// Source 1000 mA / Sink 2000 mA
static constexpr auto IDRIVE_MAXIUM_LVL =           SevenLevel::Vdd;

static constexpr auto AMPLIFIER_GAIN_5X_LVL =       FourLevel::Gnd;
static constexpr auto AMPLIFIER_GAIN_10X_LVL =      FourLevel::PullDown47k;
static constexpr auto AMPLIFIER_GAIN_20X_LVL =      FourLevel::HiZ;
static constexpr auto AMPLIFIER_GAIN_40X_LVL =      FourLevel::Vdd;

static constexpr auto VDS_OCP_60mV_LVL =            SevenLevel::Gnd;
static constexpr auto VDS_OCP_130mV_LVL =           SevenLevel::PullDown18k;
static constexpr auto VDS_OCP_260mV_LVL =           SevenLevel::PullDown75k;
static constexpr auto VDS_OCP_600mV_LVL =           SevenLevel::HiZ;
static constexpr auto VDS_OCP_1130mV_LVL =          SevenLevel::PullUp75k;
static constexpr auto VDS_OCP_1880mV_LVL =          SevenLevel::PullUp18k;
static constexpr auto VDS_OCP_DISABLED_LVL =        SevenLevel::Vdd;


};

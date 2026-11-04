#pragma once


#include <cstdint>

namespace ymd::robots::moteus{

//reference:

// Apache 2.0
// https://github.com/mjbots/moteus/blob/main/lib/rust/moteus-protocol/src/mode.rs

/// The operating mode of a moteus controller.
///
/// This corresponds to the value in the `Register::Mode` register.
enum class [[nodiscard]] Mode:uint8_t {
    /// Motor is stopped and unpowered
    Stopped = 0,
    /// Controller is in a fault state
    Fault = 1,
    /// Controller is enabling (transitioning to active)
    Enabling = 2,
    /// Controller is calibrating
    Calibrating = 3,
    /// Calibration is complete
    CalibrationComplete = 4,
    /// Raw PWM mode
    Pwm = 5,
    /// Voltage mode
    Voltage = 6,
    /// Voltage FOC mode
    VoltageFoc = 7,
    /// Voltage DQ mode
    VoltageDq = 8,
    /// Current (torque) mode
    Current = 9,
    /// Position mode (primary operating mode)
    Position = 10,
    /// Position timeout (watchdog expired)
    Timeout = 11,
    /// Zero velocity mode (hold position with damping)
    ZeroVelocity = 12,
    /// Stay within bounds mode
    StayWithin = 13,
    /// Measure inductance mode (calibration)
    MeasureInd = 14,
    /// Brake mode (short motor windings)
    Brake = 15,
};

/// The homing/rezero state of the controller.
///
/// This indicates the reference frame for position values.
enum class HomeState:uint8_t {
    Relative = 0,
    /// Position is relative to rotor position
    Rotor = 1,
    /// Position is absolute (output-referenced)
    Output = 2,
};

}
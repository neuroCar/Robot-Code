#pragma once

#include "EZ-Template/api.hpp"
#include "api.h"

extern Drive chassis;

inline bool manualLift = true;

// Your motors, sensors, etc. should go here.  Below are examples

inline pros::MotorGroup lift({8, -6}, pros::v5::MotorGears::blue, pros::v5::MotorUnits::rotations);
inline pros::Motor claw(10);
inline pros::Motor toggle(13);
inline double LiftLevels[] = {
    0.00,
    1060.00,
    1800.00,
    2000.00,
    2600.00,
    2800.00,
    3600.00,
    3800.00
};

inline void set_lift(int input) {
    lift.move(input);
}

inline ez::PID liftPID{0.45, 0, 0, 0, "Lift"};

inline void lift_wait() {
	while (liftPID.exit_condition(lift, true) == ez::RUNNING) {
		pros::delay(ez::util::DELAY_TIME);
        if (manualLift) continue;
	}
}
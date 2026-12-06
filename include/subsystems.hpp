#pragma once

#include "EZ-Template/api.hpp"
#include "api.h"

extern Drive chassis;

// Your motors, sensors, etc. should go here.  Below are examples

inline pros::MotorGroup lift({8, -6});
inline ez::Piston claw('A');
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
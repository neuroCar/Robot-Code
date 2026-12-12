#pragma once

#include "EZ-Template/api.hpp"
#include "api.h"

extern Drive chassis;

// Your motors, sensors, etc. should go here.  Below are examples

inline pros::MotorGroup lift({9, -6});
inline pros::Motor claw(10);
inline pros::Motor toggle(13);
inline double LiftLevels[] = {
    0.00,
    1060.00,
    1500.00,
    3000.00,
    5080.00,
    7080.00,
    9080.00,
    11080.00
};
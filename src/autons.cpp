#include "main.h"

/////
// For installation, upgrading, documentations, and tutorials, check out our website!
// https://ez-robotics.github.io/EZ-Template/
/////

// These are out of 127
const int DRIVE_SPEED = 60;
const int TURN_SPEED = 90;
const int LIFT_SPEED = 127;
const int SWING_SPEED = 110;

///
// Constants
///
void default_constants() {
	// P, I, D, and Start I
	chassis.pid_drive_constants_set(20.9, 1.2, 100.0);         // Fwd/rev constants, used for odom and non odom motions
	chassis.pid_heading_constants_set(7.5, 0.0, 29.0);        // Holds the robot straight while going forward without odom
	chassis.pid_turn_constants_set(3.0, 0.05, 20.0, 15.0);     // Turn in place constants
	chassis.pid_swing_constants_set(6.0, 0.0, 65.0);           // Swing constants
	chassis.pid_odom_angular_constants_set(6.5, 0.0, 52.5);    // Angular control for odom motions
	chassis.pid_odom_boomerang_constants_set(5.8, 0.0, 32.5);  // Angular control for boomerang motions

	// Exit conditions
	chassis.pid_turn_exit_condition_set(90_ms, 3_deg, 250_ms, 7_deg, 500_ms, 500_ms);
	chassis.pid_swing_exit_condition_set(90_ms, 3_deg, 250_ms, 7_deg, 500_ms, 500_ms);
	chassis.pid_drive_exit_condition_set(90_ms, 1_in, 250_ms, 3_in, 500_ms, 500_ms);
	chassis.pid_odom_turn_exit_condition_set(90_ms, 3_deg, 250_ms, 7_deg, 500_ms, 750_ms);
	chassis.pid_odom_drive_exit_condition_set(90_ms, 1_in, 250_ms, 3_in, 500_ms, 750_ms);
	chassis.pid_turn_chain_constant_set(3_deg);
	chassis.pid_swing_chain_constant_set(5_deg);
	chassis.pid_drive_chain_constant_set(3_in);

	// Slew constants
	chassis.slew_turn_constants_set(3_deg, 70);
	chassis.slew_drive_constants_set(3_in, 70);
	chassis.slew_swing_constants_set(3_in, 80);

	// The amount that turns are prioritized over driving in odom motions
	// - if you have tracking wheels, you can run this higher.  1.0 is the max
	chassis.odom_turn_bias_set(0.9);

	chassis.odom_look_ahead_set(7_in);           // This is how far ahead in the path the robot looks at
	chassis.odom_boomerang_distance_set(16_in);  // This sets the maximum distance away from target that the carrot point can be
	chassis.odom_boomerang_dlead_set(0.625);     // This handles how aggressive the end of boomerang motions are

	chassis.pid_angle_behavior_set(ez::shortest);  // Changes the default behavior for turning, this defaults it to the shortest path there
}

void turn(okapi::QAngle target) {
	chassis.pid_turn_relative_set(target, TURN_SPEED);
	chassis.pid_wait_quick_chain();
}

void move(okapi::QLength target) {
	chassis.pid_drive_set(target, DRIVE_SPEED, true);
	chassis.pid_wait_until(target/2);
	chassis.pid_speed_max_set(30);
	chassis.pid_wait_quick_chain();
}

void score() {
	pros::delay(250);
	lift.move_absolute(0, TURN_SPEED);
	pros::delay(750);
	claw.set(false);
	pros::delay(1000);
}

void lifting(int target_height) {
	double lift_amount = target_height*90;
	lift.move_relative(lift_amount, TURN_SPEED);
}

///
// Skills Auto
///
void drive_example() {

	pros::delay(7000);
	return;
}

///
// Match Autos
///
void turn_example() {
	pros::delay(7000);
	return;
}

///
// Combining Turn + Drive
///
void testing2() {
	// Setup
	lift.move_absolute(0, TURN_SPEED);
	pros::delay(500);
	lift.move_relative(LiftLevels[1], TURN_SPEED);
	move(10_in);
	turn(180_deg);

	// Toggles
	move(18_in);
	move(-10_in);
	move(17_in);

	// Head to goal
	move(-14_in);
	turn(-90_deg);

	// Score preload
	move(-23_in);
	score();

	// Leave preload
	move(10_in);
	turn(46_deg);
	pros::delay(100);

	// Move towards center instead of wall
	move(-24_in);
	pros::delay(100);
	claw.set(true);
	pros::delay(100);
	move(-4_in);
	pros::delay(100);
	turn(-135_deg);

	// =====================
	// Pin + cup near center
	// =====================

	pros::delay(500);
	lift.move_relative(LiftLevels[2], TURN_SPEED);
	pros::delay(250);
	move(-18_in);

	score();

	// ===
	// End
	// ===

	// ========================
	// Pin + cup near matchload
	// ========================

	/*
	// Move and turn towards pin + cup
	move (-27_in);
	pros::delay(100);
	turn(-45_deg);

	// Grab pin and cup
	move(-10_in);
	claw.set(true);

	// Lift
	pros::delay(500);
	lift.move_relative(LiftLevels[2], TURN_SPEED);
	pros::delay(250);

	// Move towards goal
	move(-6_in);
	turn(-135_deg);
	move(-24_in);

	// Score
	score();
	*/

	// ===
	// End
	// ===
}

///
// Wait Until and Changing Max Speed
///
void wait_until_change_speed() {
	// pid_wait_until will wait until the robot gets to a desired position

	// When the robot gets to 6 inches slowly, the robot will travel the remaining distance at full speed
	chassis.pid_drive_set(24_in, 30, true);
	chassis.pid_wait_until(6_in);
	chassis.pid_speed_max_set(DRIVE_SPEED);  // After driving 6 inches at 30 speed, the robot will go the remaining distance at DRIVE_SPEED
	chassis.pid_wait();

	chassis.pid_turn_set(45_deg, TURN_SPEED);
	chassis.pid_wait();

	chassis.pid_turn_set(-45_deg, TURN_SPEED);
	chassis.pid_wait();

	chassis.pid_turn_set(0_deg, TURN_SPEED);
	chassis.pid_wait();

	// When the robot gets to -6 inches slowly, the robot will travel the remaining distance at full speed
	chassis.pid_drive_set(-24_in, 30, true);
	chassis.pid_wait_until(-6_in);
	chassis.pid_speed_max_set(DRIVE_SPEED);  // After driving 6 inches at 30 speed, the robot will go the remaining distance at DRIVE_SPEED
	chassis.pid_wait();
}

///
// Swing Example
///
void swing_example() {
	// The first parameter is ez::LEFT_SWING or ez::RIGHT_SWING
	// The second parameter is the target in degrees
	// The third parameter is the speed of the moving side of the drive
	// The fourth parameter is the speed of the still side of the drive, this allows for wider arcs

	chassis.pid_swing_set(ez::LEFT_SWING, 45_deg, SWING_SPEED, 45);
	chassis.pid_wait();

	chassis.pid_swing_set(ez::RIGHT_SWING, 0_deg, SWING_SPEED, 45);
	chassis.pid_wait();

	chassis.pid_swing_set(ez::RIGHT_SWING, 45_deg, SWING_SPEED, 45);
	chassis.pid_wait();

	chassis.pid_swing_set(ez::LEFT_SWING, 0_deg, SWING_SPEED, 45);
	chassis.pid_wait();
}

///
// Motion Chaining
///
void motion_chaining() {
	// Motion chaining is where motions all try to blend together instead of individual movements.
	// This works by exiting while the robot is still moving a little bit.
	// To use this, replace pid_wait with pid_wait_quick_chain.
	chassis.pid_drive_set(24_in, DRIVE_SPEED, true);
	chassis.pid_wait();

	chassis.pid_turn_set(45_deg, TURN_SPEED);
	chassis.pid_wait_quick_chain();

	chassis.pid_turn_set(-45_deg, TURN_SPEED);
	chassis.pid_wait_quick_chain();

	chassis.pid_turn_set(0_deg, TURN_SPEED);
	chassis.pid_wait();

	// Your final motion should still be a normal pid_wait
	chassis.pid_drive_set(-24_in, DRIVE_SPEED, true);
	chassis.pid_wait();
}

///
// Auto that tests everything
///
void combining_movements() {
	chassis.pid_drive_set(24_in, DRIVE_SPEED, true);
	chassis.pid_wait();

	chassis.pid_turn_set(45_deg, TURN_SPEED);
	chassis.pid_wait();

	chassis.pid_swing_set(ez::RIGHT_SWING, -45_deg, SWING_SPEED, 45);
	chassis.pid_wait();

	chassis.pid_turn_set(0_deg, TURN_SPEED);
	chassis.pid_wait();

	chassis.pid_drive_set(-24_in, DRIVE_SPEED, true);
	chassis.pid_wait();
}

///
// Interference example
///
void tug(int attempts) {
	for (int i = 0; i < attempts - 1; i++) {
		// Attempt to drive backward
		printf("i - %i", i);
		chassis.pid_drive_set(-12_in, 127);
		chassis.pid_wait();

		// If failsafed...
		if (chassis.interfered) {
			chassis.drive_sensor_reset();
			chassis.pid_drive_set(-2_in, 20);
			pros::delay(1000);
		}
		// If the robot successfully drove back, return
		else {
			return;
		}
	}
}

// If there is no interference, the robot will drive forward and turn 90 degrees.
// If interfered, the robot will drive forward and then attempt to drive backward.
void interfered_example() {
	chassis.pid_drive_set(24_in, DRIVE_SPEED, true);
	chassis.pid_wait();

	if (chassis.interfered) {
		tug(3);
		return;
	}

	chassis.pid_turn_set(90_deg, TURN_SPEED);
	chassis.pid_wait();
}

///
// Odom Drive PID
///
void odom_drive_example() {
	// This works the same as pid_drive_set, but it uses odom instead!
	// You can replace pid_drive_set with pid_odom_set and your robot will
	// have better error correction.

	chassis.pid_odom_set(24_in, DRIVE_SPEED, true);
	chassis.pid_wait();

	chassis.pid_odom_set(-12_in, DRIVE_SPEED);
	chassis.pid_wait();

	chassis.pid_odom_set(-12_in, DRIVE_SPEED);
	chassis.pid_wait();
}

///
// Odom Pure Pursuit
///
void odom_pure_pursuit_example() {
	// Drive to 0, 30 and pass through 6, 10 and 0, 20 on the way, with slew
	chassis.pid_odom_set({{{6_in, 10_in}, fwd, DRIVE_SPEED},
												{{0_in, 20_in}, fwd, DRIVE_SPEED},
												{{0_in, 30_in}, fwd, DRIVE_SPEED}},
											 true);
	chassis.pid_wait();

	// Drive to 0, 0 backwards
	chassis.pid_odom_set({{0_in, 0_in}, rev, DRIVE_SPEED},
											 true);
	chassis.pid_wait();
}

///
// Odom Pure Pursuit Wait Until
///
void odom_pure_pursuit_wait_until_example() {
	chassis.pid_odom_set({{{0_in, 24_in}, fwd, DRIVE_SPEED},
												{{12_in, 24_in}, fwd, DRIVE_SPEED},
												{{24_in, 24_in}, fwd, DRIVE_SPEED}},
											 true);
	chassis.pid_wait_until_index(1);  // Waits until the robot passes 12, 24
	// Intake.move(127);  // Set your intake to start moving once it passes through the second point in the index
	chassis.pid_wait();
	// Intake.move(0);  // Turn the intake off
}

///
// Odom Boomerang
///
void odom_boomerang_example() {
	chassis.pid_odom_set({{0_in, 24_in, 45_deg}, fwd, DRIVE_SPEED},
											 true);
	chassis.pid_wait();

	chassis.pid_odom_set({{0_in, 0_in, 0_deg}, rev, DRIVE_SPEED},
											 true);
	chassis.pid_wait();
}

///
// Odom Boomerang Injected Pure Pursuit
///
void odom_boomerang_injected_pure_pursuit_example() {
	chassis.pid_odom_set({{{0_in, 24_in, 45_deg}, fwd, DRIVE_SPEED},
												{{12_in, 24_in}, fwd, DRIVE_SPEED},
												{{24_in, 24_in}, fwd, DRIVE_SPEED}},
											 true);
	chassis.pid_wait();

	chassis.pid_odom_set({{0_in, 0_in, 0_deg}, rev, DRIVE_SPEED},
											 true);
	chassis.pid_wait();
}

///
// Calculate the offsets of your tracking wheels
///
void measure_offsets() {
	// Number of times to test
	int iterations = 10;

	// Our final offsets
	double l_offset = 0.0, r_offset = 0.0, b_offset = 0.0, f_offset = 0.0;

	// Reset all trackers if they exist
	if (chassis.odom_tracker_left != nullptr) chassis.odom_tracker_left->reset();
	if (chassis.odom_tracker_right != nullptr) chassis.odom_tracker_right->reset();
	if (chassis.odom_tracker_back != nullptr) chassis.odom_tracker_back->reset();
	if (chassis.odom_tracker_front != nullptr) chassis.odom_tracker_front->reset();
	
	for (int i = 0; i < iterations; i++) {
		// Reset pid targets and get ready for running an auton
		chassis.pid_targets_reset();
		chassis.drive_imu_reset();
		chassis.drive_sensor_reset();
		chassis.drive_brake_set(MOTOR_BRAKE_HOLD);
		chassis.odom_xyt_set(0_in, 0_in, 0_deg);
		double imu_start = chassis.odom_theta_get();
		double target = i % 2 == 0 ? 90 : 270;  // Switch the turn target every run from 270 to 90

		// Turn to target at half power
		chassis.pid_turn_set(target, 63, ez::raw);
		chassis.pid_wait();
		pros::delay(250);

		// Calculate delta in angle
		double t_delta = util::to_rad(fabs(util::wrap_angle(chassis.odom_theta_get() - imu_start)));

		// Calculate delta in sensor values that exist
		double l_delta = chassis.odom_tracker_left != nullptr ? chassis.odom_tracker_left->get() : 0.0;
		double r_delta = chassis.odom_tracker_right != nullptr ? chassis.odom_tracker_right->get() : 0.0;
		double b_delta = chassis.odom_tracker_back != nullptr ? chassis.odom_tracker_back->get() : 0.0;
		double f_delta = chassis.odom_tracker_front != nullptr ? chassis.odom_tracker_front->get() : 0.0;

		// Calculate the radius that the robot traveled
		l_offset += l_delta / t_delta;
		r_offset += r_delta / t_delta;
		b_offset += b_delta / t_delta;
		f_offset += f_delta / t_delta;
	}

	// Average all offsets
	l_offset /= iterations;
	r_offset /= iterations;
	b_offset /= iterations;
	f_offset /= iterations;

	// Set new offsets to trackers that exist
	if (chassis.odom_tracker_left != nullptr) chassis.odom_tracker_left->distance_to_center_set(l_offset);
	if (chassis.odom_tracker_right != nullptr) chassis.odom_tracker_right->distance_to_center_set(r_offset);
	if (chassis.odom_tracker_back != nullptr) chassis.odom_tracker_back->distance_to_center_set(b_offset);
	if (chassis.odom_tracker_front != nullptr) chassis.odom_tracker_front->distance_to_center_set(f_offset);
}

// . . .
// Make your own autonomous functions here!
// . . .
void skills() {
	lift.move_absolute(0, TURN_SPEED);
	pros::delay(500);
	lift.move_relative(LiftLevels[1], TURN_SPEED);
	toggle.move_relative(-1600, TURN_SPEED);
	pros::delay(1000);

	///
	// Preload
	///
	chassis.pid_turn_relative_set(18_deg, TURN_SPEED);
	chassis.pid_drive_set(-26_in, DRIVE_SPEED, true);
	chassis.pid_wait_until(-13_in);
	chassis.pid_speed_max_set(30);
	chassis.pid_wait();

	///
	// Pin drop off
	///
	lift.move_absolute(0, TURN_SPEED);
	pros::delay(500);
	claw.set(false);
	pros::delay(1000);

	chassis.pid_drive_set(8_in, DRIVE_SPEED, true);
	chassis.pid_wait_until(4_in);
	chassis.pid_speed_max_set(30);
	chassis.pid_wait();

	chassis.pid_turn_relative_set(-40_deg, TURN_SPEED);
	chassis.pid_wait();

	claw.set(true);
	chassis.pid_drive_set(-5_in, DRIVE_SPEED, true);
	chassis.pid_wait();

	claw.set(false);
	chassis.pid_drive_set(-49.5_in, DRIVE_SPEED, true);
	chassis.pid_wait_until(-25.75_in);
	chassis.pid_speed_max_set(30);
	chassis.pid_wait();
	
	///
	// Grab matchload
	///
	claw.set(true);
	pros::delay(1000);
	chassis.pid_drive_set(5_in, DRIVE_SPEED, true);
	chassis.pid_wait();
	pros::delay(500);
	lift.move_relative(LiftLevels[1], TURN_SPEED);
	pros::delay(500);

	chassis.pid_turn_relative_set(145_deg, TURN_SPEED);
	chassis.pid_wait();

	chassis.pid_drive_set(-5_in, DRIVE_SPEED, true);
	chassis.pid_wait();

	lift.move_relative(LiftLevels[2], TURN_SPEED);
	pros::delay(500);
	
	///
	// matchload dropoff
	///
	chassis.pid_drive_set(-16_in, DRIVE_SPEED, true);
	chassis.pid_wait_until(-8_in);
	chassis.pid_speed_max_set(30);
	chassis.pid_wait();

	chassis.pid_turn_relative_set(35_deg, TURN_SPEED);
	chassis.pid_wait();
	chassis.pid_drive_set(-10_in, DRIVE_SPEED, true);
	chassis.pid_wait_until(-5_in);
	chassis.pid_speed_max_set(30);
	chassis.pid_wait();

	lift.move_absolute(0, TURN_SPEED);
	pros::delay(500);
	claw.set(false);
	pros::delay(1000);

	for (int i=2; i<5; ++i) {
		chassis.pid_drive_set(10_in, DRIVE_SPEED, true);
		chassis.pid_wait_until(5_in);
		chassis.pid_speed_max_set(30);
		chassis.pid_wait();

		chassis.pid_turn_relative_set(-215_deg, TURN_SPEED);
		chassis.pid_wait();

		chassis.pid_drive_set(-19.5_in, DRIVE_SPEED, true);
		chassis.pid_wait_until(-9.75_in);
		chassis.pid_speed_max_set(30);
		chassis.pid_wait();

		chassis.pid_turn_relative_set(33_deg, TURN_SPEED);
		chassis.pid_wait();

		chassis.pid_drive_set(-5_in, DRIVE_SPEED, true);
		chassis.pid_wait_until(-2.5_in);
		chassis.pid_speed_max_set(30);
		chassis.pid_wait();

		claw.set(true);
		pros::delay(1000);
		chassis.pid_drive_set(5_in, DRIVE_SPEED, true);
		chassis.pid_wait();
		pros::delay(500);
		lift.move_relative(LiftLevels[1], TURN_SPEED);
		pros::delay(500);

		chassis.pid_turn_relative_set(145_deg, TURN_SPEED);
		chassis.pid_wait();

		chassis.pid_drive_set(-5_in, DRIVE_SPEED, true);
		chassis.pid_wait();

		lift.move_relative(6000, TURN_SPEED);
		pros::delay(500);
		chassis.pid_drive_set(-5_in, DRIVE_SPEED, true);
		chassis.pid_wait();
		pros::delay(500);

		chassis.pid_drive_set(-12_in, DRIVE_SPEED, true);
		chassis.pid_wait_until(-6_in);
		chassis.pid_speed_max_set(30);
		chassis.pid_wait();

		chassis.pid_turn_relative_set(35_deg, TURN_SPEED);
		chassis.pid_wait();
		chassis.pid_drive_set(-10_in, DRIVE_SPEED, true);
		chassis.pid_wait_until(-5_in);
		chassis.pid_speed_max_set(30);
		chassis.pid_wait();

		lift.move_absolute(LiftLevels[0], TURN_SPEED);
		pros::delay(1000);
		claw.set(false);
		pros::delay(1000);
	}
	chassis.pid_drive_set(10_in, DRIVE_SPEED, true);
	chassis.pid_wait_until(5_in);
	chassis.pid_speed_max_set(30);
	chassis.pid_wait();

	chassis.pid_turn_relative_set(315_deg, TURN_SPEED);
	chassis.pid_wait();

	chassis.pid_drive_set(-44_in, DRIVE_SPEED, true);
	chassis.pid_wait_until(-22_in);
	chassis.pid_speed_max_set(30);
	chassis.pid_wait();
	pros::delay(10000);
}

void match() {
	lift.move_absolute(LiftLevels[0], LIFT_SPEED);
	pros::delay(500);
	lift.move_relative(LiftLevels[1], LIFT_SPEED);
	toggle.move_relative(-2200, TURN_SPEED);
	pros::delay(1500);

	///
	// Preload
	///
	chassis.pid_turn_relative_set(20_deg, TURN_SPEED);
	chassis.pid_drive_set(-26_in, DRIVE_SPEED, true);
	chassis.pid_wait_until(-13_in);
	chassis.pid_speed_max_set(30);
	chassis.pid_wait();

	///
	// Pin drop off
	///
	lift.move_absolute(LiftLevels[0], LIFT_SPEED);
	// pros::delay(500);
	claw.set(false);
	pros::delay(250);

	chassis.pid_drive_set(8_in, DRIVE_SPEED, true);
	chassis.pid_wait_until(4_in);
	chassis.pid_speed_max_set(30);
	chassis.pid_wait();

	chassis.pid_turn_relative_set(-40_deg, TURN_SPEED);
	chassis.pid_wait();

	claw.set(true);
	chassis.pid_drive_set(-5_in, DRIVE_SPEED, true);
	chassis.pid_wait();

	claw.set(false);
	chassis.pid_drive_set(-22_in, DRIVE_SPEED, true);
	chassis.pid_wait_until(-11_in);
	chassis.pid_speed_max_set(30);
	chassis.pid_wait();

	chassis.pid_turn_relative_set(47_deg, TURN_SPEED);
	chassis.pid_wait();

	chassis.pid_drive_set(-5.5_in, DRIVE_SPEED, true);
	chassis.pid_wait_until(-2.75_in);
	chassis.pid_speed_max_set(15);
	chassis.pid_wait();

	claw.set(true);
	lift.move_absolute(LiftLevels[2], LIFT_SPEED);
	pros::delay(500);

	chassis.pid_drive_set(-10_in, DRIVE_SPEED, true);
	chassis.pid_wait_until(-5_in);
	chassis.pid_speed_max_set(30);
	chassis.pid_wait();

	chassis.pid_turn_relative_set(135_deg, TURN_SPEED);
	chassis.pid_wait();

	chassis.pid_drive_set(-17_in, DRIVE_SPEED, true);
	chassis.pid_wait_until(-8.5_in);
	chassis.pid_speed_max_set(30);
	chassis.pid_wait();

	lift.move_absolute(LiftLevels[0], LIFT_SPEED);
	claw.set(false);
	pros::delay(1000);

	chassis.pid_drive_set(14_in, DRIVE_SPEED, true);
	chassis.pid_wait_until(7_in);
	chassis.pid_speed_max_set(30);
	chassis.pid_wait();

	chassis.pid_turn_relative_set(-50_deg, TURN_SPEED);
	chassis.pid_wait();

	chassis.pid_drive_set(-11_in, DRIVE_SPEED, true);
	chassis.pid_wait_until(-5.5_in);
	chassis.pid_speed_max_set(30);
	chassis.pid_wait();

	claw.set(true);
	claw.set(false);

	chassis.pid_drive_set(-12_in, DRIVE_SPEED, true);
	chassis.pid_wait_until(-6_in);
	chassis.pid_speed_max_set(15);
	chassis.pid_wait();

	claw.set(true);
	lift.move_relative(LiftLevels[1], LIFT_SPEED);

	chassis.pid_drive_set(-7_in, DRIVE_SPEED, true);
	chassis.pid_wait_until(-3.5_in);
	chassis.pid_speed_max_set(30);
	chassis.pid_wait();

	chassis.pid_turn_relative_set(130_deg, 30);
	chassis.pid_wait();

	lift.move_absolute(LiftLevels[3], LIFT_SPEED);
	pros::delay(500);

	chassis.pid_drive_set(-24_in, DRIVE_SPEED, true);
	chassis.pid_wait_until(-12_in);
	chassis.pid_speed_max_set(30);
	chassis.pid_wait();

	lift.move_absolute(LiftLevels[0], LIFT_SPEED);
	claw.set(false);

	pros::delay(10000);
}

void testing() {
	// Setup
	lift.move_absolute(0, TURN_SPEED);
	pros::delay(500);
	lift.move_relative(LiftLevels[1], TURN_SPEED);
	move(10_in);
	turn(180_deg);

	// Toggles
	move(18_in);
	move(-10_in);
	move(16_in);

	// Head to goal
	move(-14_in);
	turn(-90_deg);

	// Score preload
	move(-23_in);
	score();

	// Leave preload
	move(10_in);
	turn(90_deg);

	// Move towards center instead of wall
	move(-9_in);
	turn(-90_deg);

	// Move and turn towards pin + cup
	move (-27_in);
	pros::delay(100);
	turn(-45_deg);
	pros::delay(500);
	lift.move_relative(820, TURN_SPEED);
	pros::delay(500);

	// Grab pin and cup
	move(-10_in);
	claw.set(true);

	// Lift
	pros::delay(500);
	lift.move_relative(LiftLevels[2], TURN_SPEED);
	pros::delay(250);

	// Move towards goal
	move(-6_in);
	turn(-135_deg);
	move(-24_in);

	// Score
	score();

	for (int i=3; i<7; ++i) {
		// Leave goal and head towards matchloader
		move(16.5_in);
		pros::delay(100);
		turn(-90_deg);
		pros::delay(100);
		move(18_in);
		pros::delay(100);
		move(-3_in);
		pros::delay(100);
		turn(-90_deg);
		pros::delay(500);
		lift.move_relative(820, TURN_SPEED);
		pros::delay(500);
		move(-7_in);
		pros::delay(100);

		// Grab matchload
		claw.set(true);
		pros::delay(1000);
		move(7_in);
		pros::delay(500);
		lift.move_relative(LiftLevels[i], TURN_SPEED);
		pros::delay(500);

		turn(90_deg);
		pros::delay(100);
		move(-4_in);
		pros::delay(100);
		turn(90_deg);
		pros::delay(100);
		move(-16.5_in);
		pros::delay(100);

		score();
	}

	// Go towards the center
	move(10_in);
	turn(-45_deg);
	move(-30_in);
	claw.set(true);
	pros::delay(10000);
}
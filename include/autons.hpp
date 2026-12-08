#pragma once

void default_constants();

void turn(okapi::QLength target);
void move(okapi::QLength target);
void score(int delay);
void lifting(int target_height);

void drive_example();
void turn_example();
void wait_until_change_speed();
void swing_example();
void motion_chaining();
void combining_movements();
void interfered_example();
void odom_drive_example();
void odom_pure_pursuit_example();
void odom_pure_pursuit_wait_until_example();
void odom_boomerang_example();
void odom_boomerang_injected_pure_pursuit_example();
void measure_offsets();
void skills();
void match_base();
void left_match();
void right_match();
void testing();
void testing2();
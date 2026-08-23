#pragma once

// Procedural wrappers with the exact signatures required by the task sheet
// (sections 2-4). They forward to the driver classes so the switching logic
// lives in exactly one place.

void L298N_init(int IN1, int IN2, int ENA);
void L298N_drive(int IN1, int IN2, int ENA, int speed_in_pwm);

void Cytron_init(int DIR, int PWM);
void Cytron_drive(int DIR, int PWM, int speed_in_pwm);

void BTS_init(int RPWM, int LPWM);
void BTS_drive(int RPWM, int LPWM, int speed_in_pwm);

#include "MotorAPI.h"

#include "BTS7960.h"
#include "CytronMD10A.h"
#include "L298N.h"

void L298N_init(int IN1, int IN2, int ENA) {
  L298N(IN1, IN2, ENA).begin();
}

void L298N_drive(int IN1, int IN2, int ENA, int speed_in_pwm) {
  L298N(IN1, IN2, ENA).drive(speed_in_pwm);
}

void Cytron_init(int DIR, int PWM) {
  CytronMD10A(DIR, PWM).begin();
}

void Cytron_drive(int DIR, int PWM, int speed_in_pwm) {
  CytronMD10A(DIR, PWM).drive(speed_in_pwm);
}

void BTS_init(int RPWM, int LPWM) {
  BTS7960(RPWM, LPWM).begin();
}

void BTS_drive(int RPWM, int LPWM, int speed_in_pwm) {
  BTS7960(RPWM, LPWM).drive(speed_in_pwm);
}

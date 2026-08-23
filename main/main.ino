#include "BTS7960.h"
#include "CytronMD10A.h"
#include "L298N.h"
#include "MotorDriver.h"
#include "Pins.h"

L298N       l298n(L298N_IN1_PIN, L298N_IN2_PIN, L298N_ENA_PIN);
CytronMD10A cytron(CYTRON_DIR_PIN, CYTRON_PWM_PIN);
BTS7960     bts(BTS_RPWM_PIN, BTS_LPWM_PIN);

// All three share MotorDriver, so the demo below is written once and runs
// against each of them in turn.
MotorDriver* const motors[] = { &l298n, &cytron, &bts };
const char* const  names[]  = { "L298N", "Cytron MD10A", "BTS7960" };
constexpr size_t   MOTOR_COUNT = sizeof(motors) / sizeof(motors[0]);

constexpr int SPEED_STEP    = 5;
constexpr int STEP_DELAY_MS = 20;
constexpr int HOLD_DELAY_MS = 500;

// Ramp up to full speed, hold, then ramp back down and stop.
void sweep(MotorDriver* motor, bool reverse) {
  for (int speed = 0; speed <= MotorDriver::MAX_SPEED; speed += SPEED_STEP) {
    reverse ? motor->backward(speed) : motor->forward(speed);
    delay(STEP_DELAY_MS);
  }

  delay(HOLD_DELAY_MS);

  for (int speed = MotorDriver::MAX_SPEED; speed >= 0; speed -= SPEED_STEP) {
    reverse ? motor->backward(speed) : motor->forward(speed);
    delay(STEP_DELAY_MS);
  }

  motor->stop();
}

void setup() {
  Serial.begin(115200);
  analogWriteFrequency(PWM_FREQUENCY_HZ);

  for (size_t i = 0; i < MOTOR_COUNT; i++) {
    motors[i]->begin();
  }
}

void loop() {
  for (size_t i = 0; i < MOTOR_COUNT; i++) {
    Serial.print(names[i]);
    Serial.println(F(": forward"));
    sweep(motors[i], false);
    delay(HOLD_DELAY_MS);

    Serial.print(names[i]);
    Serial.println(F(": backward"));
    sweep(motors[i], true);
    delay(HOLD_DELAY_MS);
  }
}

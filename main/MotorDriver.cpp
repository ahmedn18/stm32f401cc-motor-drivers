#include "MotorDriver.h"

int MotorDriver::clampSpeed(int speed) {
  if (speed >  MAX_SPEED) return  MAX_SPEED;
  if (speed < -MAX_SPEED) return -MAX_SPEED;
  return speed;
}

int MotorDriver::magnitude(int speed) {
  const int s = clampSpeed(speed);
  return s < 0 ? -s : s;
}

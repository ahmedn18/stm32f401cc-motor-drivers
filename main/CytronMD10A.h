#pragma once

#include "MotorDriver.h"

// DIR selects the direction, PWM sets the speed.
class CytronMD10A : public MotorDriver {
public:
  CytronMD10A(int dir, int pwm);

  void begin() override;
  void drive(int speed) override;

private:
  int _dir;
  int _pwm;
};

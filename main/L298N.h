#pragma once

#include "MotorDriver.h"

// IN1 and IN2 select the direction, ENA carries the PWM.
class L298N : public MotorDriver {
public:
  L298N(int in1, int in2, int ena);

  void begin() override;
  void drive(int speed) override;

private:
  int _in1;
  int _in2;
  int _ena;
};

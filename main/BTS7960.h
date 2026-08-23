#pragma once

#include "MotorDriver.h"

// One PWM pin per half bridge: RPWM drives forward, LPWM drives backward.
class BTS7960 : public MotorDriver {
public:
  BTS7960(int rpwm, int lpwm);

  void begin() override;
  void drive(int speed) override;

private:
  int _rpwm;
  int _lpwm;
};

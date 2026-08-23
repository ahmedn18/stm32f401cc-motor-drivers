#pragma once

#include <Arduino.h>

// Common interface for every motor driver in this project.
//
// Speed is always signed: +MAX_SPEED is full forward, -MAX_SPEED is full
// reverse, 0 is stop. Each driver only has to implement begin() and drive();
// forward/backward/stop are written once here and shared by all of them.
class MotorDriver {
public:
  static constexpr int MAX_SPEED = 255;  // matches the core's 8-bit PWM

  virtual ~MotorDriver() = default;

  virtual void begin() = 0;
  virtual void drive(int speed) = 0;

  void forward(int speed)  { drive(magnitude(speed)); }
  void backward(int speed) { drive(-magnitude(speed)); }
  void stop()              { drive(0); }

protected:
  static int clampSpeed(int speed);
  static int magnitude(int speed);
};

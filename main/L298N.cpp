#include "L298N.h"

L298N::L298N(int in1, int in2, int ena)
  : _in1(in1), _in2(in2), _ena(ena) {}

void L298N::begin() {
  pinMode(_in1, OUTPUT);
  pinMode(_in2, OUTPUT);
  pinMode(_ena, OUTPUT);
  drive(0);
}

// Both direction pins low means coast, which is also how stop() lands here.
void L298N::drive(int speed) {
  speed = clampSpeed(speed);
  digitalWrite(_in1, speed > 0 ? HIGH : LOW);
  digitalWrite(_in2, speed < 0 ? HIGH : LOW);
  analogWrite(_ena, magnitude(speed));
}

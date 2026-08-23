#include "CytronMD10A.h"

CytronMD10A::CytronMD10A(int dir, int pwm)
  : _dir(dir), _pwm(pwm) {}

void CytronMD10A::begin() {
  pinMode(_dir, OUTPUT);
  pinMode(_pwm, OUTPUT);
  drive(0);
}

void CytronMD10A::drive(int speed) {
  speed = clampSpeed(speed);
  digitalWrite(_dir, speed < 0 ? HIGH : LOW);
  analogWrite(_pwm, magnitude(speed));
}

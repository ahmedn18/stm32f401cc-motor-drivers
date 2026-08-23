#include "BTS7960.h"

BTS7960::BTS7960(int rpwm, int lpwm)
  : _rpwm(rpwm), _lpwm(lpwm) {}

void BTS7960::begin() {
  pinMode(_rpwm, OUTPUT);
  pinMode(_lpwm, OUTPUT);
  drive(0);
}

// Driving both half bridges at once would short the supply through the
// module, so the idle side is always held at 0.
void BTS7960::drive(int speed) {
  speed = clampSpeed(speed);
  analogWrite(_rpwm, speed > 0 ?  speed : 0);
  analogWrite(_lpwm, speed < 0 ? -speed : 0);
}

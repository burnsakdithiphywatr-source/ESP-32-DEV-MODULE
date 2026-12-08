#ifndef OPENKB_SWITCH_H
#define OPENKB_SWITCH_H

#include <Arduino.h>

#define SW1_PIN 12
#define SW2_PIN 13

inline int sw1() {
  return digitalRead(SW1_PIN);
}

inline int sw2() {
  return digitalRead(SW2_PIN);
}

inline void openkb_ok() {
  while (sw1() != 0) {
    delay(10);
  }
}

#endif

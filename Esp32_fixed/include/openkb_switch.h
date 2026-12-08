#pragma once

#include <Arduino.h>

constexpr uint8_t SW1_PIN = 12;
constexpr uint8_t SW2_PIN = 13;
constexpr uint8_t SW3_PIN = 23;

inline int sw1() { return digitalRead(SW1_PIN); }
inline int sw2() { return digitalRead(SW2_PIN); }
bool sw3();

inline void waitForStartButton() {
  while (sw1() == HIGH) {
    delay(10);
  }
  while (sw1() == LOW) {
    delay(10);
  }
}

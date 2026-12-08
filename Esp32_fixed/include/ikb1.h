#pragma once

#include <Arduino.h>
#include <Wire.h>

class Ikb1 {
 public:
  explicit Ikb1(TwoWire& bus) : bus_(bus) {}

  bool begin();
  bool motor(uint8_t channel, uint8_t direction, int speed);
  bool servo(uint8_t channel, uint8_t angle);
  int analogRead(uint8_t channel);

 private:
  bool writeCommand(uint8_t command, uint8_t value);

  TwoWire& bus_;
};

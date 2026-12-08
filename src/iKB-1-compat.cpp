#include <Arduino.h>
#include <Wire.h>

#include "iKB-1.h"

namespace {

constexpr uint8_t kAddress = 0x48;
constexpr uint8_t kReset = 0x00;
constexpr uint8_t kMotor = 0x20;
constexpr uint8_t kServo = 0x40;
constexpr uint8_t kAnalog = 0x80;

}  // namespace

iKB_1::iKB_1(TwoWire* bus) : bus_(bus) {}

bool iKB_1::begin() {
  if (bus_ == nullptr) {
    return false;
  }
  bus_->beginTransmission(kAddress);
  bus_->write(kReset);
  const bool acknowledged = bus_->endTransmission() == 0;
  delay(10);
  return acknowledged;
}

bool iKB_1::motor(uint8_t channel, uint8_t direction, int speed) {
  if (bus_ == nullptr || channel < 1 || channel > 4) {
    return false;
  }
  const int magnitude = constrain(speed, 0, 100);
  const int signedPower = direction == 1 ? magnitude : direction == 2 ? -magnitude : 0;
  const uint8_t command = static_cast<uint8_t>(kMotor | (1U << (channel - 1)));
  bus_->beginTransmission(kAddress);
  bus_->write(command);
  bus_->write(static_cast<uint8_t>(signedPower));
  return bus_->endTransmission() == 0;
}

bool iKB_1::servo(uint8_t channel, int angle) {
  if (bus_ == nullptr || channel < 1 || channel > 6) {
    return false;
  }
  const uint8_t command = static_cast<uint8_t>(kServo | (1U << (channel - 1)));
  bus_->beginTransmission(kAddress);
  bus_->write(command);
  bus_->write(static_cast<uint8_t>(constrain(angle, 0, 180)));
  return bus_->endTransmission() == 0;
}

int iKB_1::analogRead(uint8_t channel) {
  if (bus_ == nullptr || channel > 7) {
    return 0;
  }
  bus_->beginTransmission(kAddress);
  bus_->write(static_cast<uint8_t>(kAnalog | (channel << 4)));
  if (bus_->endTransmission() != 0 || bus_->requestFrom(kAddress, static_cast<uint8_t>(2)) != 2) {
    return 0;
  }
  const int highByte = bus_->read();
  const int lowByte = bus_->read();
  return ((highByte & 0x0F) << 8) | lowByte;
}

#include "ikb1.h"

namespace {

// iKB-1 I2C register protocol: https://github.com/maxpromer/iKB-1_Arduino
constexpr uint8_t kAddress = 0x48;
constexpr uint8_t kReset = 0x00;
constexpr uint8_t kMotor = 0x20;
constexpr uint8_t kServo = 0x40;
constexpr uint8_t kAnalog = 0x80;

}  // namespace

bool Ikb1::begin() {
  bus_.beginTransmission(kAddress);
  bus_.write(kReset);
  const bool acknowledged = bus_.endTransmission() == 0;
  delay(10);
  return acknowledged;
}

bool Ikb1::writeCommand(uint8_t command, uint8_t value) {
  bus_.beginTransmission(kAddress);
  bus_.write(command);
  bus_.write(value);
  return bus_.endTransmission() == 0;
}

bool Ikb1::motor(uint8_t channel, uint8_t direction, int speed) {
  if (channel < 1 || channel > 4) {
    return false;
  }

  const int magnitude = constrain(speed, 0, 100);
  const int power = direction == 1 ? magnitude : direction == 2 ? -magnitude : 0;
  return writeCommand(kMotor | (1U << (channel - 1)), static_cast<uint8_t>(power));
}

bool Ikb1::servo(uint8_t channel, uint8_t angle) {
  if (channel < 1 || channel > 6) {
    return false;
  }

  return writeCommand(kServo | (1U << (channel - 1)), angle);
}

int Ikb1::analogRead(uint8_t channel) {
  if (channel > 7) {
    return 0;
  }

  bus_.beginTransmission(kAddress);
  bus_.write(kAnalog | (channel << 4));
  if (bus_.endTransmission() != 0 || bus_.requestFrom(kAddress, static_cast<uint8_t>(2)) != 2) {
    return 0;
  }

  const int highByte = bus_.read();
  const int lowByte = bus_.read();
  return (highByte << 8) | lowByte;
}

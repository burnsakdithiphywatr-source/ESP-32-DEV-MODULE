#ifndef IKB1_COMPATIBILITY_H
#define IKB1_COMPATIBILITY_H

#include <stdint.h>

class TwoWire;

// Compatibility interface used by the existing robot source files.
// The PlatformIO registry library exposes a different IKB1 API and uses Wire;
// this adapter keeps the project's Wire1 bus and existing calls working.
class iKB_1 {
 public:
  explicit iKB_1(TwoWire* bus);

  bool begin();
  bool motor(uint8_t channel, uint8_t direction, int speed);
  bool servo(uint8_t channel, int angle);
  int analogRead(uint8_t channel);

 private:
  TwoWire* bus_;
};

#endif

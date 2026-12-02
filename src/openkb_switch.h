#ifndef OPENKB_SWITCH_H
#define OPENKB_SWITCH_H

#define SW1_PIN 12  // Adjust pin number as per your board
#define SW2_PIN 13  // Adjust pin number as per your board

int sw1() {
  return digitalRead(SW1_PIN);
}

int sw2() {
  return digitalRead(SW2_PIN);
}

void openkb_ok() {
  while (sw1() != 0) {
    delay(10);
  }
}

#endif
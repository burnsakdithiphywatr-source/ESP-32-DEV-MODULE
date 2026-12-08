#include "robot.h"

#include <cstring>

namespace {

constexpr int kScrollStart = 7;
constexpr int kCharacterWidth = 6;

void drawText(const char* text, int position) {
  matrix.setTextSize(1);
  matrix.setTextWrap(false);
  matrix.setTextColor(LED_ON);
  matrix.setRotation(1);
  matrix.clear();
  matrix.setCursor(position, 0);
  matrix.print(text);
  matrix.writeDisplay();
}

void scrollText(const char* text, uint32_t frameDelayMs) {
  const int end = -static_cast<int>(std::strlen(text)) * kCharacterWidth;
  for (int position = kScrollStart; position >= end; --position) {
    drawText(text, position);
    mpu.update();
    delay(frameDelayMs);
  }
  matrix.setRotation(0);
}

}  // namespace

void msg_count() {
  for (int seconds = 1; seconds >= 0; --seconds) {
    char text[] = {static_cast<char>('0' + seconds), '\0'};
    drawText(text, 0);
    Serial.print(F("Countdown: "));
    Serial.println(seconds);
    for (int frame = 0; frame < 109; ++frame) {
      mpu.update();
      delay(10);
    }
  }
  matrix.setRotation(0);
}

void msg1() { scrollText("Press SW1", SCROLL_DELAY); }

void msg_MENU() { scrollText("MENU", 40); }

void showMenuLabel(int menu) {
  static const char* const labels[] = {
      "MENU",        "1 Sensors", "2 Green",        "3 Left + Back", "4 Color Route", "5 Right",
      "6 Back Stop", "7 Gyro",    "8 Right + Back", "9 Left",        "10 SW3 Test",
  };
  static int currentMenu = -1;
  static int position = kScrollStart;
  static uint32_t lastFrame = 0;
  const uint32_t now = millis();

  if (menu != currentMenu) {
    currentMenu = menu;
    position = kScrollStart;
  } else if (now - lastFrame < SCROLL_DELAY) {
    return;
  }

  const char* const label = labels[menu];
  drawText(label, position);
  lastFrame = now;
  if (--position < -static_cast<int>(std::strlen(label)) * kCharacterWidth) {
    position = kScrollStart;
  }
}

void readport_matrix(bool showRearSensors) {
  readport();
  char text[28];
  if (showRearSensors) {
    snprintf(text, sizeof(text), "P3=%d P4=%d", port3, port4);
  } else {
    snprintf(text, sizeof(text), "P1=%d P2=%d", port1, port2);
  }
  Serial.println(text);
  scrollText(text, 25);
}

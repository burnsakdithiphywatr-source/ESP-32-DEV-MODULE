#pragma once

#include <Arduino.h>

constexpr uint8_t RIGHT_ENCODER_PIN = 18;
constexpr uint8_t LEFT_ENCODER_PIN = 19;
constexpr uint8_t FRONT_LEFT_SENSOR_CHANNEL = 0;
constexpr uint8_t FRONT_RIGHT_SENSOR_CHANNEL = 1;
constexpr uint8_t REAR_LEFT_SENSOR_PIN = 32;
constexpr uint8_t REAR_RIGHT_SENSOR_PIN = 33;
constexpr uint8_t MENU_DIAL_PIN = 25;
constexpr uint8_t MOTOR_BUS_SDA = 4;
constexpr uint8_t MOTOR_BUS_SCL = 5;

constexpr int FRONT_LEFT_LINE_THRESHOLD = 600;
constexpr int FRONT_RIGHT_LINE_THRESHOLD = 600;
constexpr int REAR_LEFT_LINE_THRESHOLD = 2700;
constexpr int REAR_RIGHT_LINE_THRESHOLD = 2700;

constexpr uint32_t TURN_TIMEOUT_MS = 5000;
constexpr uint32_t SCROLL_DELAY = 30;

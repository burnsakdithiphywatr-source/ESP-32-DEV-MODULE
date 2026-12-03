#ifndef ROBOT_CONFIG_H
#define ROBOT_CONFIG_H

#include <Arduino.h>

constexpr uint8_t RIGHT_ENCODER_PIN = 18;
constexpr uint8_t LEFT_ENCODER_PIN = 19;
constexpr uint8_t FRONT_LEFT_SENSOR_PIN = 0;
constexpr uint8_t FRONT_RIGHT_SENSOR_PIN = 1;
constexpr uint8_t REAR_LEFT_SENSOR_PIN = 32;
constexpr uint8_t REAR_RIGHT_SENSOR_PIN = 33;

constexpr int FRONT_LEFT_LINE_THRESHOLD = 600;
constexpr int FRONT_RIGHT_LINE_THRESHOLD = 600;
constexpr int REAR_LEFT_LINE_THRESHOLD = 2700;
constexpr int REAR_RIGHT_LINE_THRESHOLD = 2700;
constexpr uint8_t SENSOR_SAMPLE_COUNT = 5;
constexpr uint8_t LINE_CONFIRM_SAMPLES = 3;

constexpr float HEADING_KP = 2.0f;
constexpr float HEADING_KI = 0.05f;
constexpr float HEADING_KD = 0.12f;
constexpr float HEADING_DEADBAND_DEG = 0.25f;
constexpr float HEADING_INTEGRAL_LIMIT = 20.0f;
constexpr float HEADING_CORRECTION_LIMIT = 25.0f;

constexpr float TURN_KP = 2.8f;
constexpr float TURN_KD = 0.12f;
constexpr float TURN_TOLERANCE_DEG = 1.0f;
constexpr uint8_t TURN_STABLE_SAMPLES = 6;
constexpr uint32_t TURN_TIMEOUT_MS = 5000;
constexpr uint8_t TURN_MIN_SPEED = 18;
constexpr uint8_t TURN_MAX_SPEED = 55;
constexpr uint8_t CONTROL_LOOP_DELAY_MS = 10;
constexpr long SCROLL_DELAY = 30;

void readport();
void right_wheel_pulse();
void left_wheel_pulse();
void Item();
void run_encoder(int wheelCount);
void run_encoder2(int wheelCount);
void run_encoder3(int speed, int wheelCount);
void run_encoder_ranad(int speed, int wheelCount);
void run_encoder_headingPID(int baseSpeed, int wheelCount);
void runcompass(int wheelPulses);
void RR_encoder();
void LL_encoder();
void RR2_encoder();
void testtime(int durationMs);
void run_green();
void msg2();
void msg3();

#endif

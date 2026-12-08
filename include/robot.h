#ifndef ROBOT_H
#define ROBOT_H

#ifdef __cplusplus

#include <Arduino.h>

#if __has_include(<MPU6050_light.h>)
#include <MPU6050_light.h>
#else
class MPU6050;
#endif

#if __has_include(<Adafruit_LEDBackpack.h>)
#include <Adafruit_LEDBackpack.h>
#else
class Adafruit_8x16minimatrix;
#endif

#include "iKB-1.h"
#include "openkb_switch.h"

extern MPU6050 mpu;
extern Adafruit_8x16minimatrix matrix;
extern iKB_1 ikb;

extern int yawAngle1, yawAngle2, direct_degree;
extern int menunumber, currentnumber, lastnumber, shownumber, menu;
extern volatile long right_wheel_pulse_count, left_wheel_pulse_count;
extern unsigned long previousMillis;
extern const long SCROLL_DELAY;
extern int8_t xPos;
extern bool needsUpdate;
extern int port1, port2, port3, port4;
extern int ref1, ref2, ref3, ref4;

void ao();
void readport();
void linestop();
void runfd(int, int);
void LL();
void LL_bigfoot();
void RR();
void black_stop();
void black_Line(int);
void color_green();
void color_red();
void color_yellow();
void color_blue();
void turncompass_RR(float);
void turncompass_LL(float);
float calibrateYaw();
void turn_RR_compass(int);
void turn_LL_compass(int);
void wang1();
void wang2();
void comback_start();
void goback_encoder(int);
void run_encoder(int);
void run_encoder2(int);
void run_encoder3(int, int);
void run_encoder_ranad(int, int);
void run_encoder_headingPID(int, int);
void run_encoder_bridge(int);
void runblock_encoder();
void RR_encoder();
void LL_encoder();
void RR2_encoder();
void runcompass(int);
void testcompass();
void testtime(int);
void msg_count();
void msg1();
void msg2();
void msg3();
void msg_MENU();
void msg111();
void msg222();
void msg333();
void msg444();
void msg555();
void msg666();
void msg777();
void msg888();
void msg999();
void msg10();
void readport_matrix();
void Item();
void right_wheel_pulse();
void left_wheel_pulse();
void Line_L_backstop();
void Line_R_backstop();
void program4();
void program5();
void run_green();
void run_red();
void run_yellow();
void run_blue();
void comeback();
bool sw3();
void runProgramOnce();

#endif  // __cplusplus
#endif

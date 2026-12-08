#ifndef ROBOT_H
#define ROBOT_H

#include <Arduino.h>
#include "ikb1.h"
#include <Wire.h>
#include <MPU6050_light.h>
#include <Adafruit_GFX.h>
#include "Adafruit_LEDBackpack.h"
#include "openkb_switch.h"
#include "config.h"

extern MPU6050 mpu;
extern Adafruit_8x16minimatrix matrix;
extern Ikb1 ikb;

extern int yawAngle1, yawAngle2, direct_degree;

extern volatile long right_wheel_pulse_count, left_wheel_pulse_count;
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
void black_line(int action);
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
void comeback_start();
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
void msg_MENU();
void showMenuLabel(int menu);
void readport_matrix(bool showRearSensors);

void Line_L_backstop();
void Line_R_backstop();
void program4();
void program5();
void run_green();
void run_red();
void run_yellow();
void run_blue();
void comeback();
void right_wheel_pulse();
void left_wheel_pulse();

#endif

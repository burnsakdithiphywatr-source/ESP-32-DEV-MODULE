#include "robot.h"

MPU6050 mpu(Wire);
Adafruit_8x16minimatrix matrix;
Ikb1 ikb(Wire1);

int yawAngle1 = 0;
int yawAngle2 = 0;
int direct_degree = 0;
volatile long right_wheel_pulse_count = 0;
volatile long left_wheel_pulse_count = 0;
int port1 = 0;
int port2 = 0;
int port3 = 0;
int port4 = 0;
int ref1 = FRONT_LEFT_LINE_THRESHOLD;
int ref2 = FRONT_RIGHT_LINE_THRESHOLD;
int ref3 = REAR_LEFT_LINE_THRESHOLD;
int ref4 = REAR_RIGHT_LINE_THRESHOLD;

namespace {

constexpr uint32_t kDebounceMs = 30;
bool ready = false;

}  // namespace

void ao() {
  runfd(0, 0);
  delay(120);
}

void setup() {
  Serial.begin(115200);
  pinMode(SW1_PIN, INPUT_PULLUP);
  pinMode(SW2_PIN, INPUT_PULLUP);
  pinMode(SW3_PIN, INPUT_PULLUP);

  if (!Wire.begin() || !Wire1.begin(MOTOR_BUS_SDA, MOTOR_BUS_SCL)) {
    Serial.println(F("I2C bus initialization failed"));
    return;
  }
  if (!ikb.begin()) {
    Serial.println(F("iKB-1 did not respond on Wire1"));
    return;
  }
  ao();

  const byte status = mpu.begin();
  if (status != 0) {
    Serial.print(F("MPU6050 initialization failed, status "));
    Serial.println(status);
    return;
  }

  Serial.println(F("Keep the robot still while the MPU6050 calibrates"));
  delay(1000);
  mpu.calcOffsets(true, true);

  if (!matrix.begin(0x70)) {
    Serial.println(F("LED matrix did not respond at address 0x70"));
    return;
  }
  msg_count();
  msg1();

  pinMode(RIGHT_ENCODER_PIN, INPUT_PULLUP);
  pinMode(LEFT_ENCODER_PIN, INPUT_PULLUP);
  attachInterrupt(digitalPinToInterrupt(RIGHT_ENCODER_PIN), right_wheel_pulse, RISING);
  attachInterrupt(digitalPinToInterrupt(LEFT_ENCODER_PIN), left_wheel_pulse, RISING);
  waitForStartButton();
  ready = true;
}

void loop() {
  if (!ready) {
    delay(100);
    return;
  }

  mpu.update();
  const int dial = constrain(analogRead(MENU_DIAL_PIN), 0, 4095);
  const int menu = dial * 11 / 4096;
  const bool firstPressed = sw1() == LOW;
  const bool secondPressed = sw2() == LOW;
  const bool thirdPressed = sw3();
  static bool buttonsHeld = false;
  static int lastMenu = -1;

  if (menu != lastMenu) {
    lastMenu = menu;
    Serial.print(F("Menu "));
    Serial.println(menu);
  }

  const bool buttonPressed = (firstPressed || secondPressed) && !buttonsHeld;
  buttonsHeld = firstPressed || secondPressed;
  const bool start = menu == 9 ? thirdPressed || (buttonPressed && firstPressed) : buttonPressed;
  if (start) {
    matrix.setRotation(0);
    switch (menu) {
      case 0:
        if (firstPressed) {
          msg_MENU();
        }
        break;
      case 1:
        readport_matrix(secondPressed);
        break;
      case 2:
        color_green();
        break;
      case 3:
        Line_L_backstop();
        break;
      case 4:
        program4();
        break;
      case 5:
        turncompass_RR(70);
        break;
      case 6:
        black_stop();
        break;
      case 7:
        testcompass();
        break;
      case 8:
        Line_R_backstop();
        break;
      case 9:
        turncompass_LL(70);
        break;
      case 10:
        program5();
        break;
    }
  } else if (!buttonsHeld) {
    showMenuLabel(menu);
  }

  delay(20);
}

bool sw3() {
  static bool stableLevel = HIGH;
  static bool lastReading = HIGH;
  static uint32_t lastChange = 0;
  const bool reading = digitalRead(SW3_PIN);
  const uint32_t now = millis();

  if (reading != lastReading) {
    lastChange = now;
    lastReading = reading;
  }
  if (reading != stableLevel && now - lastChange >= kDebounceMs) {
    stableLevel = reading;
    return stableLevel == LOW;
  }
  return false;
}

void readport() {
  port1 = ikb.analogRead(FRONT_LEFT_SENSOR_CHANNEL);
  port2 = ikb.analogRead(FRONT_RIGHT_SENSOR_CHANNEL);
  port3 = analogRead(REAR_LEFT_SENSOR_PIN);
  port4 = analogRead(REAR_RIGHT_SENSOR_PIN);
}

void IRAM_ATTR right_wheel_pulse() { ++right_wheel_pulse_count; }

void IRAM_ATTR left_wheel_pulse() { ++left_wheel_pulse_count; }

void linestop() {  // หยุดเมิ้อเจอเส้น ดำ ด้านหน้า
  readport();      // อ่านค่าจากพอร์ต
  mpu.update();
  left_wheel_pulse_count = 0;
  right_wheel_pulse_count = 0;

  yawAngle1 = mpu.getAngleZ();
  // yawAngle = yawAngle - yawAngle;
  yawAngle2 = 0;         // yawAngle = mpu6050.getAngleZ();
  direct_degree = 1000;  // set direct_degree เป็นค่าเริ่มต้น  1000

  do {
    readport();  // อ่านค่าจากพอร์ต
    mpu.update();
    readport();
    yawAngle2 = mpu.getAngleZ();
    direct_degree = 1000 + (yawAngle2 - yawAngle1);

    // runfd(50,51); //delay(2);
    if ((direct_degree >= 999) && (direct_degree <= 1001)) {
      runfd(25, 25);
    }  //  runfd(60,61 ); runfd(40,41 );
    // else if( direct_degree <= 1002  ) {runfd(50, 51);  }
    else if (direct_degree > 1001) {
      runfd(35, 25);
    }  // runfd(65, 51);    //direct_degree มากกว่า 1000  หุ่นเบนซ้าย
    else if (direct_degree < 999) {
      runfd(25, 35);
    }  // runfd(50, 65); //direct_degree มากกว่า 1000  หุ่นเบนขวา

    // Serial.print("Pulse1:");
    // Serial.println(left_wheel_pulse_count);
  } while (port1 >= ref1 && port2 >= ref2);  //     ( port1 > ref1 && port2 > ref2 )

  ikb.motor(1, 2, 30);
  ikb.motor(2, 2, 30);  // หยุดลุย    runfd(-60,-51);
  delay(100);           // รอเวลาเพื่อรับคำสั่งถัดไป

  goback_encoder(45);  // ถอย หมุนครึ่งรอบล้อ  //45   goback_encoder(75);

  // หยุดการทำงานหลังจากออกจากลูป

  ao();

}  // end linestop

void testtime(int time_act) {
  const unsigned long last1 = millis();  // เก็บค่าเวลา millis() ล่าสุดไว้ในตัวแปร last1

  while (1) {
    unsigned long currentMillis = millis();  // เก็บค่า millis() ปัจจุบันไว้ในตัวแปร currentMillis

    if (time_act <= 0 || currentMillis - last1 >= static_cast<unsigned long>(time_act)) {
      runfd(0, 0);  // หยุดการเคลื่อนที่หุ่นยนต์

      Serial.print("Time elapsed: ");
      Serial.print(time_act);
      Serial.println(" ms");

      break;  // ออกจากลูป while
    } else {
      linestop();  // เรียกใช้ฟังก์ชัน linestop() หยุดการทำงานของหุ่นยนต์เมื่อเจอเส้นดำ
    }
  }

  ao();  // หยุดการทำงานของอุปกรณ์
}

void runfd(int leftSpeed, int rightSpeed) {
  leftSpeed = constrain(leftSpeed, -100, 100);
  rightSpeed = constrain(rightSpeed, -100, 100);
  ikb.motor(1, leftSpeed < 0 ? 2 : 1, abs(leftSpeed));
  ikb.motor(2, rightSpeed < 0 ? 2 : 1, abs(rightSpeed));
}

void LL()  // เลี้ยวซ้าย   90 องศา
{
  ao();
  ikb.motor(1, 2, 50);
  ikb.motor(2, 1, 51);
  delay(250);  //(210)
  ao();
}

void LL_bigfoot()  // เลี้ยวซ้าย   90 องศา
{
  ao();
  ikb.motor(1, 2, 100);
  ikb.motor(2, 1, 100);
  delay(500);  //(210)
  ao();
}

void RR()  // เลี้ยวซ้าย   90 องศา
{
  ao();
  ikb.motor(1, 1, 50);
  ikb.motor(2, 2, 51);
  delay(295);  // 270
  ao();
}

void black_stop() {
  ao();
  for (;;) {
    readport();
    const bool leftOnLine = port3 <= ref3;
    const bool rightOnLine = port4 <= ref4;

    if (leftOnLine && rightOnLine) {
      runfd(0, 0);
      delay(10);
      runfd(40, 41);
      delay(50);
      break;
    }
    if (leftOnLine || rightOnLine) {
      runfd(0, 0);
      runfd(40, 41);
      delay(200);
      ao();

      // ??????????????????????????????????????????
      for (;;) {
        readport();
        const bool leftAligned = port3 <= ref3;
        const bool rightAligned = port4 <= ref4;
        if (leftAligned && rightAligned) {
          break;
        }
        if (leftAligned) {
          runfd(10, -20);
        } else if (rightAligned) {
          runfd(-30, 10);
        } else {
          runfd(-20, -20);
        }
      }
      break;
    }
    runfd(-25, -30);
  }
  ao();
}

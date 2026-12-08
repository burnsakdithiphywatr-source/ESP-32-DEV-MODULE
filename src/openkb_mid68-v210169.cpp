\#include \<iKB-1.h>
\
\#include \<Wire.h>
\
\#include\<SPI.h>
\
//#include \<Servo.h> // ผนวกไลบรารี่
\
//#include \<MPU6050_tockn.h>    // ผนวกไลบรารี่เข็มทิศ
\
\#include \<MPU6050_light.h>     // ผนวกไลบรารี่เข็มทิศ
\
MPU6050 mpu(Wire);            //compass
\

\
\#include "openkb_switch.h"
\
\#include \<Adafruit_GFX.h>
\
\#include "Adafruit_LEDBackpack.h"
\
Adafruit_8x16minimatrix matrix = Adafruit_8x16minimatrix();
\

\
///////  ตัวแปร สวิตช์ sw3  /////////////////////////////////////
\
\#define \_sw3 23
\
\#define BUTTON_PIN3 23   // switch 3&#x20;
\
////////////switch sw3 =====================================
\

\
// =========================
\
// CONFIG
\
// =========================
\
const int  BUTTON_PIN23 = 23;        //buttonPin
\
const unsigned long debounceDelay = 30;  // ms
\
bool triggerFlag = false;
\
// =========================
\
// VARIABLES
\
// =========================
\
bool buttonState = HIGH;        // สถานะนิ่งของปุ่ม
\
bool lastButtonState = HIGH;    // สถานะรอบก่อน
\
unsigned long lastDebounceTime = 0;
\

\

\
////////////////////////sound buzzer///////////////////////////////
\
//#include \<Tone32.h>
\
//#define BUZZER_PIN 13  //กำหนดขาของลำโพง buzzer ที่ต่ออยู่
\
//#define BUZZER_CHANNEL 0
\

\
/////////////////////////////////////////////////////////////////////
\

\
&#x20; unsigned long last1=0;
\

\
////////////////////////compass////////////////////////
\

\
//MPU6050 mpu6050(Wire);  //compass
\
&#x20; int yawAngle1 = 0;     //float yawAngle = 0;
\
&#x20; int yawAngle2 = 0;     //float yawAngle = 0;
\
&#x20; int direct_degree = 0;
\
&#x20; int menunumber = 0;
\
&#x20; int currentnumber = 0;
\
&#x20; int lastnumber  = 0;
\
&#x20; int shownumber = 0;
\
&#x20;&#x20;
\

\
////////////Encoder//////////////
\
\#define ENC_IN_RIGHT_A 18    //34  //18
\
\#define ENC_IN_LEFT_A 19     // 35  //19
\

\
volatile long right_wheel_pulse_count = 0;    //เก็บค่าการหมุนของล้อ
\
volatile long left_wheel_pulse_count = 0;
\

\
////////////////////////////////////////////////////////////////////////////
\
&#x20;// ประกาศตัวแปรสำหรับจัดการเวลา
\
&#x20;unsigned long last_time = 0;
\
&#x20;unsigned long previousTime = millis();
\

\
int menu =1;
\
// ประกาศตัวแปรสำหรับจัดการเวลา การแสดงผลทาง dot matrix
\
unsigned long previousMillis = 0;     // เก็บค่าเวลาเริ่มต้น
\
const long SCROLL_DELAY = 30;         //ระยะเวลาที่ต้องการ (เดิมใช้ delay 30)
\
int8_t xPos = 7;                      // ตำแหน่งเริ่มต้นของข้อความ
\
bool needsUpdate = true;              //เพื่อควบคุมการอัพเดทเฉพาะเมื่อถึงเวลา
\

\
/////////////////port light sensor//////////////
\
int port1=0;
\
int port2=1;
\
int port3=2;
\
int port4=3;
\

\
//int port5=4;
\

\
////////////////ค่าอ้างอิงที่ใช้แทรกเส้นของแต่ละพอร์ต//////////////////////
\
int ref1=600;   //ref1=589;
\
int ref2=600;  //ref2=553;
\
int ref3=2700;
\
int ref4=2700;
\

\
int ref5 = 500;
\

\
///////////////////////////////เชื่อมมต่อ บอร์ด ikb1  ///////////////////////////////
\
iKB_1 ikb(&Wire1);
\

\
//////////////////////////////////////////////////////////////////////////////////////////&#x20;
\
&#x20;&#x20;
\
&#x20;/////////////stop all motor 200 ms  ////////////
\
void ao()
\
&#x20;{
\
&#x20; ikb.motor(1, 1, 0); ikb.motor(2, 1, 0);
\
&#x20; delay(120);&#x20;
\
&#x20;}
\
&#x20;&#x20;
\
/////////////switch  sw3 ////////////////////////
\
//int sw3(){    //  // switch 3
\
//  pinMode(\_sw3,INPUT_PULLUP);
\
//  return digitalRead(\_sw2);
\
//}
\

\
//////////////////==============================
\

\
void setup() {
\

\
&#x20; Serial.begin(115200);
\
&#x20;   Wire.begin();&#x20;
\
&#x20;   Wire1.begin(4, 5);   /////เชื่อมมต่อ บอร์ด ikb1   &#x20;
\
&#x20;    ikb.begin();        /////เชื่อมมต่อ บอร์ด ikb1
\
&#x20;  //pinMode(BUTTON_PIN23, INPUT_PULLUP);
\
&#x20;  pinMode(\_sw3, INPUT_PULLUP);
\
&#x20;
\
////////////////////Compass///////////////////    &#x20;
\
&#x20;      ////Old Compass //// เข็มทิศเดิม
\
&#x20;/\* mpu6050.begin();      ///compass start
\
&#x20; mpu6050.calcGyroOffsets(true);
\
&#x20; yawAngle1 = mpu6050.getAngleZ();
\
&#x20; //yawAngle1 = 0;
\

\
&#x20; \*/
\

\
/////////เข็มทิศใหม่//////////
\
&#x20;  &#x20;
\
&#x20; byte status = mpu.begin();
\
&#x20; Serial.print(F("MPU6050 status: "));
\
&#x20; Serial.println(status);
\
&#x20; while(status!=0){ } // stop everything if could not connect to MPU6050
\
&#x20;&#x20;
\
&#x20; Serial.println(F("Calculating offsets, do not move MPU6050"));
\
&#x20; delay(1000);
\
&#x20; mpu.calcOffsets(true,true); // gyro and accelero
\
&#x20; Serial.println("Done!\n");
\
&#x20; direct_degree = 1000;
\
&#x20; delay(220);
\
&#x20; calibrateYaw();
\
/////////////////////show  text massage////////////////////////////////////////////
\
&#x20;matrix.begin(0x70);  // pass in the address  &#x20;
\
&#x20;msg_count();
\
&#x20;msg1();      &#x20;
\
&#x20;ao();
\

\

\
&#x20; ////////////////////Encoder//////////////////////////////////////
\
&#x20;&#x20;
\
&#x20;   // Set pin states of the encoder
\
&#x20; pinMode(ENC_IN_RIGHT_A , INPUT_PULLUP);
\
&#x20; pinMode(ENC_IN_LEFT_A , INPUT_PULLUP);
\
&#x20; // Every time the pin goes high, this is a pulse
\
&#x20; attachInterrupt(digitalPinToInterrupt(ENC_IN_RIGHT_A), right_wheel_pulse, RISING);
\
&#x20; attachInterrupt(digitalPinToInterrupt(ENC_IN_LEFT_A), left_wheel_pulse, RISING);
\

\
//////////////////////////////////////////////////////////////////////////////////
\
&#x20;  &#x20;
\

\
&#x20;   openkb_ok();  //รอกดสวิตช์ sw1 ก่อนจึงจะเริ่มทำงาน
\
&#x20;   ao();
\
&#x20; &#x20;
\
///////////////////For Test Program/////////////////////
\
&#x20;  //linestop();
\
&#x20;  //runcompass(3500);  //delay(1200);  no work no stop
\
&#x20; &#x20;
\

\
}  //end setup
\

\
void loop() {
\
&#x20; //sw1();
\
&#x20; //sw2();
\
&#x20; //sw3();
\
&#x20; sw1();
\
&#x20; sw2();
\
&#x20; sw3();
\
&#x20;&#x20;
\
&#x20;//menu_encoder();
\
&#x20;delay(20);
\
&#x20;//int menu = map(menunumber,0,10,0,10);
\
&#x20;int nob = analogRead(25);&#x20;
\
&#x20;int menu = map(nob,0,4095,0,10);
\
&#x20; &#x20;
\
&#x20;           Item(); // แสดงผลรายละเอียดแต่ละเมนู
\
&#x20;        //   OLED.display();&#x20;
\
&#x20;         //  delay(80);
\
&#x20;&#x20;
\
&#x20;         Serial.print("menu : ");
\
&#x20;         Serial.println(menu);
\
&#x20;        &#x20;
\
&#x20;         if ((sw1() == 0)and(menu==0)) {  msg_MENU();    }
\
&#x20;         if  ((sw1() == 0 || sw2() == 0)  and (menu==1))  {for (int x=1; x>=1; x++)  {readport_matrix(); }} //ทำงานตามเมนูที่ 1  // { readlightsensor();}}
\
&#x20;         if  ((sw1() == 0 || sw2() == 0)  and (menu==2))   {for (int y=1; y<=1; y++) { color_green();   } }          //ทำงานตามเมนูที่ 2  //{track_line();}  &#x20;
\
&#x20;         if  ((sw1() == 0 || sw2() == 0) and(menu==3))     {for (int y=1; y<=1; y++) { Line_L_backstop();  }}
\
&#x20;         if  ((sw1() == 0 || sw2() == 0) and(menu==4)) {for (int x=1; x<=1; x++)     { program4();       }}  //ทำงานตามเมนูที่ 4 จำนวน 1 รอบ
\
&#x20;         if  ((sw1() == 0 || sw2() == 0) and(menu==5)) {for (int x=1; x<=1; x++)     {  turncompass_RR(70);    }}   //ถ้า x>= 1 จะทำงานไม่รู้จบ
\
&#x20;         if  ((sw1() == 0 || sw2() == 0) and(menu==6)) {for (int x=1; x<=1; x++)     {  black_stop();    }}   //ถ้า x<= 1 จะทำงานเพียง  1  รอบ
\
&#x20;         if  ((sw1() == 0 || sw2() == 0) and(menu==7)) {for (int x=1; x<=1; x++)     {   testcompass();  }}
\
&#x20;         if  ((sw1() == 0 || sw2() == 0) and(menu==8)) {for (int x=1; x<=1; x++)     { Line_R_backstop();          }}
\
&#x20;         if  ((sw1() == 0 || (sw3() == 0) ) and(menu==9))   /\*{for (int x=1; x<=1; x++)  \*/   {triggerFlag = false;  turncompass_LL(70);  }     //640 ล้อยาง,  616
\
&#x20;         if  ((sw1() == 0 || sw2() == 0) and(menu==10)) {for (int x=1; x<=1; x++)    { program5();   } }  //323  ล้อยาง   //
\
&#x20;        // OLED.clearDisplay();  testcompass();
\

\
}  //end loop
\

\
//////////////////////////////////////////////////////////////////////
\
////////////////////////////////////แสดงผลรายละเอียดแต่ละเมนู///// //////////////////////////////////////////////////////
\

\
void Item() {      //&#x20;
\

\
&#x20;     // int nob = analogRead(25);        //ตัวหมุนปรับค่า(knop) ต่อที่พอร์ต 25
\
&#x20;    //menu_encoder();
\
&#x20;                &#x20;
\
&#x20;      //int menu = map(menunumber,0,10,0,10); //แปลงค่า  0- 4095 เป็น 0-12 หรือ มีเมนู 12 เมนู
\
&#x20;      //while(menu==0){OLED.setCursor(0,15); OLED.println(" "); break;}
\
&#x20;      int nob = analogRead(25);      &#x20;
\
&#x20;      int menu = map(nob,0,4095,0,10);&#x20;
\
&#x20;      if(menu==0){ msg_MENU();   }
\
&#x20;      else if(menu==1)   {msg111();  }
\
&#x20;      else if (menu==2)  {msg222();  }
\
&#x20;      else if(menu==3)   {msg333();  }
\
&#x20;      else if(menu==4)   {msg444();  }
\
&#x20;      else if(menu==5)   {msg555();  }
\
&#x20;      else if(menu==6)   {msg666();  }
\
&#x20;      else if(menu==7)   {msg777();  }
\
&#x20;      else if(menu==8)   {msg888();  }
\
&#x20;      else if(menu==9)   {msg999();  }
\
&#x20;      else if(menu==10)  {msg10();   }
\
&#x20;    &#x20;
\
&#x20;   // delay(100);&#x20;
\
&#x20; }    ///end Item Function
\
//////////////////สิ้นสุดส่วนแสดงผลรายละเอียดแต่ละเมนู/////////////
\

\

\

\
//////////////////////////////////////////////////////////////////////////////////////////
\
void readport() {
\
&#x20;     port1 = ikb.analogRead(0);   // เดิม  1
\
&#x20;     port2 = ikb.analogRead(1);
\
&#x20;     port3 = analogRead(32);
\
&#x20;     port4 = analogRead(33);
\
&#x20; }
\

\
//////////////////////////Encoder Wheel /////////////////////////////////
\
void right_wheel_pulse() {
\
&#x20; right_wheel_pulse_count++;
\

\
&#x20;&#x20;
\
}
\

\

\
void left_wheel_pulse() {
\
&#x20; left_wheel_pulse_count++;
\

\
&#x20;&#x20;
\
}
\
////////////////////////////////////////////////
\
void linestop() {     // หยุดเมิ้อเจอเส้น ดำ ด้านหน้า
\
&#x20;      readport();  // อ่านค่าจากพอร์ต&#x20;
\
&#x20;     mpu.update();
\
&#x20; left_wheel_pulse_count = 0; &#x20;
\
&#x20; right_wheel_pulse_count = 0;&#x20;
\
&#x20; &#x20;
\
&#x20;  yawAngle1 = mpu.getAngleZ();
\
&#x20;  //yawAngle = yawAngle - yawAngle;
\
&#x20;  yawAngle2 = 0;  //yawAngle = mpu6050.getAngleZ();&#x20;
\
&#x20;  direct_degree = 1000;  //set direct_degree เป็นค่าเริ่มต้น  1000
\
&#x20;      &#x20;
\

\
&#x20;  do{
\
&#x20;      readport();  // อ่านค่าจากพอร์ต&#x20;
\
&#x20;     mpu.update();
\
&#x20;     readport();
\
&#x20;     yawAngle2 = mpu.getAngleZ();
\
&#x20;     direct_degree = 1000 + (yawAngle2 - yawAngle1);
\
&#x20;&#x20;
\
&#x20;           //runfd(50,51); //delay(2);&#x20;
\
&#x20;     if(( direct_degree >= 999  ) && ( direct_degree <= 1001  ) )  {runfd(25,25 ); }    //  runfd(60,61 ); runfd(40,41 );
\
&#x20;     //else if( direct_degree <= 1002  ) {runfd(50, 51);  }&#x20;
\
&#x20;     else if( direct_degree > 1001 ) {runfd(35, 25);  }   // runfd(65, 51);    //direct_degree มากกว่า 1000  หุ่นเบนซ้าย
\
&#x20;     else if( direct_degree < 999  ) {runfd(25, 35); }  //runfd(50, 65); //direct_degree มากกว่า 1000  หุ่นเบนขวา
\
&#x20;     &#x20;
\
&#x20;    // Serial.print("Pulse1:");
\
&#x20;    // Serial.println(left_wheel_pulse_count);
\
&#x20;    }
\
&#x20;     while(port1 >= ref1 && port2 >= ref2  );  //     ( port1 > ref1 && port2 > ref2 )&#x20;
\

\
&#x20;     ikb.motor(1, 2, 30); ikb.motor(2, 2, 30);   // หยุดลุย    runfd(-60,-51); &#x20;
\
&#x20;           delay(100);      // รอเวลาเพื่อรับคำสั่งถัดไป&#x20;
\
&#x20; &#x20;
\
&#x20;      goback_encoder(45);   // ถอย หมุนครึ่งรอบล้อ  //45   goback_encoder(75);&#x20;
\
&#x20;   &#x20;
\
&#x20;   // หยุดการทำงานหลังจากออกจากลูป
\
&#x20;  &#x20;
\

\
&#x20;    ao();
\
&#x20;&#x20;
\
&#x20;    &#x20;
\
}  //end linestop
\

\
///////////////////////////////////////////////////////////////////////////////
\

\
void testtime(int time_act)&#x20;
\
{
\
&#x20;   unsigned long last1 = millis();  // เก็บค่าเวลา millis() ล่าสุดไว้ในตัวแปร last1
\

\
&#x20;   while (1) {
\
&#x20;       unsigned long currentMillis = millis();  // เก็บค่า millis() ปัจจุบันไว้ในตัวแปร currentMillis
\

\
&#x20;       if (currentMillis - last1 >= time_act) {
\
&#x20;           last1 = currentMillis;  // ปรับค่า last1 เป็นค่า currentMillis เพื่อบันทึกเวลาล่าสุดที่ทำงาน
\

\
&#x20;           runfd(0, 0);  // หยุดการเคลื่อนที่หุ่นยนต์
\

\
&#x20;           Serial.print("Time elapsed: ");
\
&#x20;           Serial.print(time_act);
\
&#x20;           Serial.println(" ms");
\

\
&#x20;           break;  // ออกจากลูป while
\
&#x20;       }&#x20;
\
&#x20;       else {
\
&#x20;           linestop();  // เรียกใช้ฟังก์ชัน linestop() หยุดการทำงานของหุ่นยนต์เมื่อเจอเส้นดำ
\
&#x20;       }
\
&#x20;   }
\

\
&#x20;   ao();  // หยุดการทำงานของอุปกรณ์
\
}
\

\

\
void runfd(int motor1,int motor2)  ///วิ่งตามเส้น วิ่งตรง ตามกำหนดความเร็วของแต่ละมอเตอร์
\
{
\
&#x20;  int speeda  =  motor1;
\
&#x20;  int speedb  = motor2;
\
&#x20;    if(speeda < 0) {ikb.motor(1, 2, abs(speeda));     // ถ้าความเร็วมอเตอร์น้อยกว่า 0 ให้หมุนกลับหลัง                  &#x20;
\
&#x20;                    ikb.motor(2, 1, speedb);          //  มอเตอร์ซ้ายหมุนค่อนข้างช้า
\
&#x20;                &#x20;
\
&#x20;                   }&#x20;
\
&#x20;    if(speedb < 0) {ikb.motor(2, 2, abs(speedb));
\
&#x20;                    ikb.motor(1, 1, speeda);
\
&#x20;                   &#x20;
\
&#x20;                    }
\
&#x20;               &#x20;
\

\
&#x20;     else{
\
&#x20;          ikb.motor(1, 1, speeda); //delay(1);&#x20;
\
&#x20;         // ikb.motor(1, 1, speeda); //delay(1);&#x20;
\
&#x20;         //ikb.motor(1, 1, speeda); //delay(1);  &#x20;
\
&#x20;          ikb.motor(2, 1, speedb); //delay(1);  //  มอเตอร์ซ้ายหมุนค่อนข้างช้า
\
&#x20;         &#x20;
\
&#x20;         }
\
}
\

\
/////////////////////////////////
\
void LL()       //เลี้ยวซ้าย   90 องศา
\
&#x20;{
\
&#x20;
\
&#x20;     ao();&#x20;
\
&#x20; ikb.motor(1, 2, 50);
\
&#x20; ikb.motor(2, 1, 51);
\
&#x20; delay(250); //(210)
\
&#x20;   ao();&#x20;
\
&#x20;
\
&#x20;}   &#x20;
\
//////////////////////////////////
\

\
void LL_bigfoot()       //เลี้ยวซ้าย   90 องศา
\
&#x20;{
\
&#x20;
\
&#x20;     ao();&#x20;
\
&#x20; ikb.motor(1, 2, 100);
\
&#x20; ikb.motor(2, 1, 100);
\
&#x20; delay(500); //(210)
\
&#x20;   ao();&#x20;
\
&#x20;
\
&#x20;} &#x20;
\
&#x20;  &#x20;
\
void RR()       //เลี้ยวซ้าย   90 องศา
\
&#x20;{
\
&#x20;
\
&#x20;     ao();&#x20;
\
&#x20; ikb.motor(1, 1, 50);
\
&#x20; ikb.motor(2, 2, 51);
\
&#x20; delay(295);//270
\
&#x20;   ao();&#x20;
\

\
&#x20;}   &#x20;
\
//////////////////////////////////
\

\
void black_stop()      /////วิ่งถอยหลัง เจอเส้นดำจะหยุด และตั้งลำ
\
{
\
&#x20;   ao();&#x20;
\
&#x20;       while(1)   &#x20;
\
&#x20;                     { readport(); &#x20;
\
&#x20;                           if( (port3>ref3)&&(port4>ref4)) &#x20;
\
&#x20;                             { ikb.motor (1, 2, 25); ikb.motor (2, 2, 30);  }   // ถอยตรง&#x20;
\
&#x20;                            &#x20;
\
&#x20;                          else if( (port3 < ref3)  && (port4 < ref4))                  //เจอ ดำๆ  หยุด        &#x20;
\
&#x20;                          { ikb.motor (1, 1, 0); ikb.motor (2, 1, 0); delay(10);
\
&#x20;                          ikb.motor(1, 1, 40); ikb.motor(2, 1, 41 );  delay(50);
\
&#x20;                          ao(); break; }               &#x20;
\
&#x20;                                                                                         &#x20;
\
&#x20;                             else  if( (port3 < ref3)||(port4 < ref4) ) &#x20;
\
&#x20;                                    { ikb.motor (1, 1, 0); ikb.motor (2, 1, 0);
\
&#x20;                                       ikb.motor(1, 1, 40); ikb.motor(2, 1, 41 );  delay(200); &#x20;
\
&#x20;                                     ao();&#x20;
\
&#x20;                                         while(1)    //ตั้งลำ
\
&#x20;                                        &#x20;
\
&#x20;                                                 { readport();&#x20;
\
&#x20;                                                   if( (port3 > ref3)  &&  (port4 > ref4)  )     ///ถ้าหลังเจอขวาๆ  ถอยหลัง
\
&#x20;                                                       {   ikb.motor(1, 2, 20);   ikb.motor(2, 2, 20 );   }&#x20;
\
&#x20;                                                      &#x20;
\
&#x20;                                                   else if( (port3 < ref3)  &&  (port4 > ref4)  )     ///ถ้าหลังซ้ายเจอดำ  ล้อขวาถอยหลัง
\
&#x20;                                                       {   ikb.motor(1, 1, 10);   ikb.motor(2, 2, 20 );   }&#x20;
\
&#x20;                                                    &#x20;
\
&#x20;                                                    else  if( (port3 > ref3)  &&  (port4 < ref4)  )     ///ถ้าหลังขวาเจอดำก่อน  ล้อซ้ายถอยหล้ง
\
&#x20;                                                       {    ikb.motor(1, 2, 30); ikb.motor(2, 1, 10);   }&#x20;
\
&#x20;                                                 &#x20;
\
&#x20;                                                   else    if( (port3 < ref3)  && (port4 < ref4))                                                   &#x20;
\
&#x20;                                                          { ikb.motor (1, 1, 0); ikb.motor (2, 1, 0); ao();  break; }&#x20;
\
&#x20;                                                      &#x20;
\
&#x20;                                                 }  // end while //ตั้งลำ
\
&#x20;                                    &#x20;
\
&#x20;                                     } //end ในตั้งลำตั้งลำ                            &#x20;
\
&#x20;                     }  // end while  นอกสุด
\
&#x20;         //ikb.motor(1, 1, 41 );  delay(60);    //ปรับให้ตั้งฉากตรงมากขึ้น
\
&#x20;         ao();&#x20;
\

\
}  // end void black_stop
\

\
//////////////////////  ==  sw3    =//////////////
\
// ตัวอย่าง state ที่ถูกสั่งด้วยปุ่ม
\

\

\
// =========================
\
// SETUP
\
// =========================
\
/\*
\
void setup() {
\
&#x20; Serial.begin(115200);
\
&#x20; pinMode(buttonPin, INPUT_PULLUP);
\

\
&#x20; Serial.println("Short-Press Button System Ready (GPIO23)");
\
}
\
&#x20;  \*/
\
// =========================
\
// LOOP
\
// =========================
\
&#x20;   /\*
\
void loop() {
\
&#x20; handleShortPress();
\

\
&#x20; // ตัวอย่าง: ทำงานเมื่อมีการกดปุ่มสั้น
\
&#x20; if (triggerFlag) {
\
&#x20;   triggerFlag = false;   // เคลียร์แฟลกหลังใช้งาน
\

\
&#x20;   runProgramOnce();
\
&#x20; }
\
}
\
&#x20;     \*/
\
// =========================
\
// SHORT PRESS HANDLER
\
// =========================
\
bool sw3() {
\
&#x20; bool reading = digitalRead(BUTTON_PIN23);
\
&#x20; bool shortPressDetected = false;
\

\
&#x20; if (reading != lastButtonState) {
\
&#x20;   lastDebounceTime = millis();
\
&#x20; }
\

\
&#x20; if ((millis() - lastDebounceTime) > debounceDelay) {
\
&#x20;   if (reading != buttonState) {
\
&#x20;     buttonState = reading;
\

\
&#x20;     // HIGH → LOW = short press
\
&#x20;     if (buttonState == LOW) {
\
&#x20;       shortPressDetected = true;
\
&#x20;     }
\
&#x20;   }
\
&#x20; }
\

\
&#x20; lastButtonState = reading;
\
&#x20; return shortPressDetected;
\
}
\

\

\
// =========================
\
// ACTION ON SHORT PRESS
\
// =========================
\
void onShortPress() {
\
&#x20; Serial.println("Short Press Detected!");
\

\
&#x20; // ตั้งแฟลกเพื่อสั่งงานโปรแกรมอื่น
\
&#x20; triggerFlag = true;
\
}
\

\
// =========================
\
// EXAMPLE PROGRAM
\
// =========================
\
void runProgramOnce() {
\
&#x20; Serial.println("Running Program Once...");
\
&#x20; Serial.println(sw3());
\

\
&#x20; // ใส่คำสั่งจริงของคุณที่นี่
\
&#x20; // เช่น startRobot();
\
&#x20; // หรือ changeMode();
\

\
&#x20; delay(100); // กันสแปม log
\
}
\

\
//////////////////========สิ้นสุด ตัวอย่าง sw3 =============================
\

\
void switch3() {
\
&#x20;int buttonState = digitalRead(\_sw3);
\
&#x20; // แสดงผลสถานะของปุ่มบน Serial Monitor
\
&#x20; Serial.println(buttonState);
\

\
}
\

/*

#include "robot.h"

MPU6050 mpu(Wire);

Adafruit_8x16minimatrix matrix = Adafruit_8x16minimatrix();
IKB1 ikb;

int yawAngle1 = 0;
  int yawAngle2 = 0;
  int direct_degree = 0;
  int menunumber = 0;
  int currentnumber = 0;
  int lastnumber  = 0;
  int shownumber = 0;


volatile long right_wheel_pulse_count = 0;
volatile long left_wheel_pulse_count = 0;


 unsigned long last_time = 0;
 unsigned long previousTime = millis();

int menu =1;

unsigned long previousMillis = 0;
int8_t xPos = 7;
bool needsUpdate = true;


int port1=0;
int port2=0;
int port3=0;
int port4=0;


int ref1=FRONT_LEFT_LINE_THRESHOLD;
int ref2=FRONT_RIGHT_LINE_THRESHOLD;
int ref3=REAR_LEFT_LINE_THRESHOLD;
int ref4=REAR_RIGHT_LINE_THRESHOLD;


void ao()
 {
  MOTOR(1, 1, 0); MOTOR(2, 1, 0);
  delay(120);
 }


void setup() {

  Serial.begin(115200);
  pinMode(SW1_PIN, INPUT_PULLUP);
  pinMode(SW2_PIN, INPUT_PULLUP);
  Wire.begin();
  Wire1.begin(4, 5);


  byte status = mpu.begin();
  Serial.print(F("MPU6050 status: "));
  Serial.println(status);
  while(status!=0){ }

  Serial.println(F("Calculating offsets, do not move MPU6050"));
  delay(1000);
  mpu.calcOffsets(true,true);
  Serial.println("Done!\n");
  direct_degree = 1000;
  delay(220);


 matrix.begin(0x70);
 matrix.writeDisplay();
 delay(100);

 msg1();
 ao();


  pinMode(RIGHT_ENCODER_PIN, INPUT_PULLUP);
  pinMode(LEFT_ENCODER_PIN, INPUT_PULLUP);

  attachInterrupt(digitalPinToInterrupt(RIGHT_ENCODER_PIN), right_wheel_pulse, RISING);
  attachInterrupt(digitalPinToInterrupt(LEFT_ENCODER_PIN), left_wheel_pulse, RISING);


    openkb_ok();
    ao();


}

void loop() {
  sw1();
  sw2();


 int nob = analogRead(25);
 int menu = map(nob,0,4095,0,10);

            Item();


          Serial.print("menu : ");
          Serial.println(menu);

          if ((sw1() == 0)and(menu==0)) {  msg_MENU();    }
          if  ((sw1() == 0 || sw2() == 0)  and (menu==1))  {for (int x=1; x>=1; x++)  {readport_matrix(); }}
          if  ((sw1() == 0 || sw2() == 0)  and (menu==2))   {for (int y=1; y<=1; y++) { color_green();   } }
          if  ((sw1() == 0 || sw2() == 0) and(menu==3))     {for (int y=1; y<=1; y++) { Line_L_backstop();  }}
          if  ((sw1() == 0 || sw2() == 0) and(menu==4)) {for (int x=1; x<=1; x++)     { program4();       }}
          if  ((sw1() == 0 || sw2() == 0) and(menu==5)) {for (int x=1; x<=1; x++)     {  turncompass_RR(90);    }}
          if  ((sw1() == 0 || sw2() == 0) and(menu==6)) {for (int x=1; x<=1; x++)     {  black_stop();    }}
          if  ((sw1() == 0 || sw2() == 0) and(menu==7)) {for (int x=1; x<=1; x++)     {   testcompass();  }}
          if  ((sw1() == 0 || sw2() == 0) and(menu==8)) {for (int x=1; x<=1; x++)     { Line_R_backstop();          }}
          if  ((sw1() == 0 || sw2() == 0) and(menu==9)) {for (int x=1; x<=1; x++)     {  turncompass_LL(90);  } }
          if  ((sw1() == 0 || sw2() == 0) and(menu==10)) {for (int x=1; x<=1; x++)    { program5();   } }


}


void Item() {


       int nob = analogRead(25);
       int menu = map(nob,0,4095,0,10);
       if(menu==0){ msg_MENU();   }
       else if(menu==1)   {msg111();  }
       else if (menu==2)  {msg222();  }
       else if(menu==3)   {msg333();  }
       else if(menu==4)   {msg444();  }
       else if(menu==5)   {msg555();  }
       else if(menu==6)   {msg666();  }
       else if(menu==7)   {msg777();  }
       else if(menu==8)   {msg888();  }
       else if(menu==9)   {msg999();  }
       else if(menu==10)  {msg10();   }


  }


static int medianAnalogRead(uint8_t pin) {
  int samples[SENSOR_SAMPLE_COUNT];
  for (uint8_t i = 0; i < SENSOR_SAMPLE_COUNT; ++i) {
    samples[i] = analogRead(pin);
    delayMicroseconds(150);
  }
  for (uint8_t i = 1; i < SENSOR_SAMPLE_COUNT; ++i) {
    int value = samples[i];
    int j = i - 1;
    while (j >= 0 && samples[j] > value) {
      samples[j + 1] = samples[j];
      --j;
    }
    samples[j + 1] = value;
  }
  return samples[SENSOR_SAMPLE_COUNT / 2];
}

void readport() {
  port1 = medianAnalogRead(FRONT_LEFT_SENSOR_PIN);
  port2 = medianAnalogRead(FRONT_RIGHT_SENSOR_PIN);
  port3 = medianAnalogRead(REAR_LEFT_SENSOR_PIN);
  port4 = medianAnalogRead(REAR_RIGHT_SENSOR_PIN);
}


void right_wheel_pulse() {
  right_wheel_pulse_count++;


}


void left_wheel_pulse() {
  left_wheel_pulse_count++;


}

void linestop() {
       readport();
      mpu.update();
  left_wheel_pulse_count = 0;
  right_wheel_pulse_count = 0;

   yawAngle1 = mpu.getAngleZ();

   yawAngle2 = 0;
   direct_degree = 1000;


   uint8_t lineConfirm = 0;
   do{
       readport();
      mpu.update();
      readport();
      yawAngle2 = mpu.getAngleZ();
      direct_degree = 1000 + (yawAngle2 - yawAngle1);


      if(( direct_degree >= 999  ) && ( direct_degree <= 1001  ) )  {runfd(30,30 ); }

      else if( direct_degree > 1001 ) {runfd(35, 25);  }
      else if( direct_degree < 999  ) {runfd(25, 35); }


      if (port1 < ref1 && port2 < ref2) {
        if (++lineConfirm >= LINE_CONFIRM_SAMPLES) break;
      } else {
        lineConfirm = 0;
      }
      delay(CONTROL_LOOP_DELAY_MS);
     } while (true);

      MOTOR(1, 2, 30); MOTOR(2, 2, 30);
            delay(100);

       goback_encoder(50);


     ao();


}


void testtime(int time_act)
{
    unsigned long last1 = millis();

    while (1) {
        unsigned long currentMillis = millis();

        if (currentMillis - last1 >= time_act) {
            last1 = currentMillis;

            runfd(0, 0);

            Serial.print("Time elapsed: ");
            Serial.print(time_act);
            Serial.println(" ms");

            break;
        }
        else {
            linestop();
        }
    }

    ao();
}


void runfd(int motor1,int motor2)
{
  const int speedLeft = constrain(motor1, -100, 100);
  const int speedRight = constrain(motor2, -100, 100);
  MOTOR(1, speedLeft < 0 ? 2 : 1, abs(speedLeft));
  MOTOR(2, speedRight < 0 ? 2 : 1, abs(speedRight));
}


void LL()
 {

      ao();
  MOTOR(1, 2, 50);
  MOTOR(2, 1, 51);
  delay(250);
    ao();

 }


void LL_bigfoot()
 {

      ao();
  MOTOR(1, 2, 100);
  MOTOR(2, 1, 100);
  delay(500);
    ao();

 }

void RR()
 {

      ao();
  MOTOR(1, 1, 50);
  MOTOR(2, 2, 51);
  delay(295);
    ao();

 }


void black_stop()
{
    ao();
        while(1)
                      { readport();
                            if( (port3>ref3)&&(port4>ref4))
                              { MOTOR(1, 2, 25); MOTOR(2, 2, 26);  }

                           else if( (port3 < ref3)  && (port4 < ref4))
                           { MOTOR(1, 1, 0); MOTOR(2, 1, 0); delay(10);
                           MOTOR(1, 1, 40); MOTOR(2, 1, 41 );  delay(50);
                           ao(); break; }

                              else  if( (port3 < ref3)||(port4 < ref4) )
                                     { MOTOR(1, 1, 0); MOTOR(2, 1, 0);
                                        MOTOR(1, 1, 40); MOTOR(2, 1, 41 );  delay(200);
                                      ao();
                                          while(1)

                                                  { readport();
                                                    if( (port3 > ref3)  &&  (port4 > ref4)  )
                                                        {   MOTOR(1, 2, 20);   MOTOR(2, 2, 20 );   }

                                                    else if( (port3 < ref3)  &&  (port4 > ref4)  )
                                                        {   MOTOR(1, 1, 10);   MOTOR(2, 2, 20 );   }

                                                     else  if( (port3 > ref3)  &&  (port4 < ref4)  )
                                                        {    MOTOR(1, 2, 30); MOTOR(2, 1, 10);   }

                                                    else    if( (port3 < ref3)  && (port4 < ref4))
                                                           { MOTOR(1, 1, 0); MOTOR(2, 1, 0); ao();  break; }

                                                  }

                                      }
                      }

          ao();

}

*/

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

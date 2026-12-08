#include "robot.h"

void runblock_encoder()
{
  left_wheel_pulse_count = 0;
  right_wheel_pulse_count = 0;

   do{
       runfd(54,51);
      Serial.print("Pulse1:");
      Serial.println(left_wheel_pulse_count);
     }
      while(left_wheel_pulse_count < 120);

    ao();


}

void goback_encoder( int goback)
{

    mpu.update();
  left_wheel_pulse_count = 0;
  right_wheel_pulse_count = 0;

   yawAngle1 = mpu.getAngleZ();

   yawAngle2 = 0;
   direct_degree = 1000;

  ao();

   do{
        mpu.update();
      readport();
      yawAngle2 = mpu.getAngleZ();
      direct_degree = 1000 + (yawAngle2 - yawAngle1);


         if(( direct_degree >= 999  ) && ( direct_degree <= 1001  ) )
                  {MOTOR(1, 2, 40);  MOTOR(2, 2, 40);     }

      else if( direct_degree > 1001 )
                 {MOTOR(1, 2, 30);  MOTOR(2, 2, 40);  }
      else if( direct_degree < 999  )
                {  MOTOR(1, 2, 40);  MOTOR(2, 2, 30);  }


      Serial.print("Pulse1:");
      Serial.println(left_wheel_pulse_count);
     }
      while(right_wheel_pulse_count < goback);

    ao();


}

void run_encoder(int wheel_count)
 {
    mpu.update();
    left_wheel_pulse_count = 0;
    right_wheel_pulse_count = 0;

   yawAngle1 = mpu.getAngleZ();

   yawAngle2 = 0;
   direct_degree = 1000;

   do{
      mpu.update();
      readport();
      yawAngle2 = mpu.getAngleZ();
      direct_degree = 1000 + (yawAngle2 - yawAngle1);

            runfd(50,51);
      if(( direct_degree >= 999  ) && ( direct_degree <= 1001  ) )  {runfd(50,50 ); }

      else if( direct_degree > 1001 ) {runfd(65, 55);  }
      else if( direct_degree < 999  ) {runfd(50, 65); }

          matrix.setTextSize(1);
          matrix.setTextWrap(false);
          matrix.setTextColor(LED_ON);
          matrix.setRotation(1);

      Serial.print("Pulse1:");
      Serial.println(left_wheel_pulse_count);
       matrix.clear();
      matrix.setCursor(0,0);
      matrix.print( right_wheel_pulse_count );
      matrix.writeDisplay();

     }
      while( right_wheel_pulse_count <  wheel_count  );


   ao();
   matrix.setRotation(0);


}


void run_encoder2(int wheel_count) {
  run_encoder_headingPID(53, wheel_count);
}

void run_encoder3(int speed_3, int wheel_count) {
  run_encoder_headingPID(speed_3, wheel_count);
  linestop();

  mpu.update();
  const float targetYaw = mpu.getAngleZ();
  const uint32_t startTime = millis();
  while (millis() - startTime < 1000) {
    mpu.update();
    const float error = targetYaw - mpu.getAngleZ();
    if (fabsf(error) <= 1.0f) break;
    const int correctionSpeed = constrain((int)(fabsf(error) * 2.0f), 12, 30);
    if (error > 0.0f) {
      MOTOR(2, 2, correctionSpeed);
    } else {
      MOTOR(2, 1, correctionSpeed);
    }
    delay(CONTROL_LOOP_DELAY_MS);
  }
  ao();
}

void run_encoder_headingPID(int baseSpeed, int wheel_count) {
  if (wheel_count <= 0) {
    ao();
    return;
  }

  left_wheel_pulse_count = 0;
  right_wheel_pulse_count = 0;
  mpu.update();
  const float targetYaw = calibrateYaw();
  float integral = 0.0f;
  float previousError = 0.0f;
  uint32_t previousTime = millis();

  while ((left_wheel_pulse_count + right_wheel_pulse_count) / 2 < wheel_count) {
    mpu.update();
    const uint32_t now = millis();
    const float dt = max(0.001f, (now - previousTime) / 1000.0f);
    previousTime = now;

    float error = targetYaw - mpu.getAngleZ();
    if (fabsf(error) < HEADING_DEADBAND_DEG) error = 0.0f;
    integral = constrain(integral + error * dt,
                         -HEADING_INTEGRAL_LIMIT, HEADING_INTEGRAL_LIMIT);
    const float derivative = (error - previousError) / dt;
    previousError = error;

    const float correction = constrain(HEADING_KP * error +
                                       HEADING_KI * integral +
                                       HEADING_KD * derivative,
                                       -HEADING_CORRECTION_LIMIT,
                                       HEADING_CORRECTION_LIMIT);
    const int leftSpeed = constrain((int)(baseSpeed + correction), 0, 100);
    const int rightSpeed = constrain((int)(baseSpeed - correction), 0, 100);
    runfd(leftSpeed, rightSpeed);
    delay(CONTROL_LOOP_DELAY_MS);
  }

  ao();
}

void run_encoder_bridge(int wheel_count)
{
     mpu.update();
  left_wheel_pulse_count = 0;
  right_wheel_pulse_count = 0;

   yawAngle1 = mpu.getAngleZ();

   yawAngle2 = 0;
   direct_degree = 1000;


   do{
      mpu.update();
      readport();
      yawAngle2 = mpu.getAngleZ();
      direct_degree = 1000 + (yawAngle2 - yawAngle1);


      if(( direct_degree >= 999  ) && ( direct_degree <= 1001  ) )  {runfd(70,71 ); }

      else if( direct_degree > 1001 ) {runfd(75, 30);  }
      else if( direct_degree < 999  ) {runfd(30, 71); }

      Serial.print("Pulse1:");
      Serial.println(left_wheel_pulse_count);
     }
      while((left_wheel_pulse_count <  wheel_count )  &&  ( port1 > ref1 && port2 > ref2 )  );

    ao();


}


void run_encoder_ranad(int speed_con,int wheel_count)
{
  mpu.update();
  left_wheel_pulse_count = 0;
  right_wheel_pulse_count = 0;

   yawAngle1 = mpu.getAngleZ();

   yawAngle2 = 0;
   direct_degree = 1000;

   do{
      mpu.update();
      readport();
      yawAngle2 = mpu.getAngleZ();
      direct_degree = 1000 + (yawAngle2 - yawAngle1);


      if(( direct_degree >= 999  ) && ( direct_degree <= 1001  ) )  {runfd(speed_con,speed_con+1); }

      else if( direct_degree > 1001 ) {runfd(speed_con+20, speed_con);  }
      else if( direct_degree < 999  ) {runfd(speed_con, speed_con+20); }
      Serial.print("Pulse1:");
      Serial.println(left_wheel_pulse_count);
     }
      while((right_wheel_pulse_count <  wheel_count )  );


    MOTOR(1, 1, 0); MOTOR(2, 1, 0);
    delay(30);


}


void RR_encoder()
 {
     ao();

   left_wheel_pulse_count = 0;
   right_wheel_pulse_count = 0;


      do {
            MOTOR(1, 1, 70);
            MOTOR(2, 2, 71);

      }
      while( right_wheel_pulse_count < 70);

    ao();

 }


  void LL_encoder()
 {
     ao();

   left_wheel_pulse_count = 0;
   right_wheel_pulse_count = 0;


      do {
            MOTOR(1, 2, 70);
            MOTOR(2, 1, 71);

      }
      while(left_wheel_pulse_count < 70);

    ao();

 }

 void RR2_encoder()
 {

    mpu.update();
   left_wheel_pulse_count = 0;
   right_wheel_pulse_count = 0;


   yawAngle1 = mpu.getAngleZ();

   yawAngle2 = 0;
   direct_degree = 1000;

      ao();

      do {
          mpu.update();
          readport();
          yawAngle2 = mpu.getAngleZ();
          direct_degree = 1000 - yawAngle2 ;

            MOTOR(1, 1, 50);
            MOTOR(2, 2, 51);

      }
      while(direct_degree < 1070 ); ao();


    ao();

 }


void menu_encoder(){
currentnumber = right_wheel_pulse_count;
      if(currentnumber - lastnumber >=30 )
          {  lastnumber = currentnumber;

                    Serial.print("shownumber : ");
                   menunumber++;
                   Serial.println(menunumber);

            }
          if (menunumber > 10) { menunumber = 0;  }

}


void testStraightNoPID(int speed, int wheel_count)
{
  left_wheel_pulse_count = 0;
  right_wheel_pulse_count = 0;

  while((left_wheel_pulse_count + right_wheel_pulse_count)/2 < wheel_count)
  {
    runfd(speed, speed);
  }
  ao();
}

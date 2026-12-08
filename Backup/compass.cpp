#include "robot.h"


float calibrateYaw()
{
  float sum = 0;
  for(int i=0;i<50;i++)
  {
    mpu.update();
    sum += mpu.getAngleZ();
    delay(5);
  }
  return sum / 50.0;
}


void runcompass( int wheel_pulse)
{

   mpu.update();
   left_wheel_pulse_count = 0;
   right_wheel_pulse_count = 0;


   yawAngle1 = mpu.getAngleZ();

   yawAngle2 = 0;
   direct_degree = 1000;


  while(1)
    {

      mpu.update();
      readport();
      yawAngle2 = mpu.getAngleZ();
      direct_degree = 1000 + (yawAngle2 - yawAngle1);

       Serial.println("Z Angle: " +String(yawAngle1) +"  " + "Direct Angle: " +String(direct_degree)+" " +"pulse = "+String(left_wheel_pulse_count) );

      if(( direct_degree >= 999  ) && ( direct_degree <= 1001  ) )  {runfd(50, 51); }

      else if( direct_degree > 1001 ) {runfd(65, 0);  }
      else if( direct_degree < 999  ) {runfd(0, 65); }

      else if(left_wheel_pulse_count || right_wheel_pulse_count > wheel_pulse)  { ao(); ao();  break;}


    }

    ao();

}


void testcompass()
{
    mpu.update();
    ao();
   left_wheel_pulse_count = 0;
   right_wheel_pulse_count = 0;


   yawAngle1 = mpu.getAngleZ();

   yawAngle2 = 0;
   direct_degree = 500;


     while(0.5)
     {
       mpu.update();
      readport();
      yawAngle2 = mpu.getAngleZ();
      direct_degree = 500 + (yawAngle2 - yawAngle1);


          Serial.println("Z Angle: " +String(yawAngle1) +"  " + "Direct Angle: " +String(direct_degree)+" " +"pulse = "+String(left_wheel_pulse_count) );
          matrix.setTextSize(1);
          matrix.setTextWrap(false);
          matrix.setTextColor(LED_ON);
          matrix.setRotation(1);

           if (sw1() == 0 || sw2() == 0)

             { break;           }


    matrix.clear();
    matrix.setCursor(0,0);
    matrix.print(direct_degree);
    matrix.writeDisplay();

     }
       matrix.setRotation(0);

  }


static void driveTurn(bool rightTurn, float command) {
  const bool commandRight = (command >= 0.0f) == rightTurn;
  const int speed = abs((int)command);
  if (commandRight) {
    MOTOR(1, 1, speed);
    MOTOR(2, 2, speed);
  } else {
    MOTOR(1, 2, speed);
    MOTOR(2, 1, speed);
  }
}

static void stopTurnMotors() {
  MOTOR(1, 1, 0);
  MOTOR(2, 1, 0);
}

static void turnToHeading(float degrees, bool rightTurn) {
  if (degrees <= 0.0f) {
    ao();
    return;
  }

  ao();
  delay(80);
  mpu.update();
  const float startYaw = mpu.getAngleZ();
  float previousProgress = 0.0f;
  float filteredRate = 0.0f;
  uint8_t stableSamples = 0;
  const uint32_t startTime = millis();
  uint32_t previousTime = startTime;

  while (millis() - startTime < TURN_TIMEOUT_MS) {
    mpu.update();
    const uint32_t now = millis();
    const float dt = max(0.001f, (now - previousTime) / 1000.0f);
    previousTime = now;
    const float yaw = mpu.getAngleZ();
    const float progress = rightTurn ? startYaw - yaw : yaw - startYaw;
    const float error = degrees - progress;
    const float rate = (progress - previousProgress) / dt;
    previousProgress = progress;
    filteredRate = 0.7f * filteredRate + 0.3f * rate;

    if (fabsf(error) <= TURN_TOLERANCE_DEG && fabsf(filteredRate) <= 8.0f) {
      stopTurnMotors();
      if (++stableSamples >= TURN_STABLE_SAMPLES) break;
    } else {
      stableSamples = 0;
      const float command = TURN_KP * error - TURN_KD * filteredRate;
      const int magnitude = constrain((int)fabsf(command), TURN_MIN_SPEED, TURN_MAX_SPEED);
      driveTurn(rightTurn, command >= 0.0f ? magnitude : -magnitude);
    }
    delay(CONTROL_LOOP_DELAY_MS);
  }
  ao();
  matrix.setRotation(0);
}

void turncompass_RR(float targetAngle) {
  turnToHeading(fabsf(targetAngle), true);
}

void turncompass_LL(float targetAngle) {
  turnToHeading(fabsf(targetAngle), false);
}

void turn_RR_compass(int turn_degree)
{
    const int INITIAL_SPEED = 50;
    const int FINE_TUNE_SPEED = 35;
    const float COARSE_TOLERANCE = 4.0;
    const float FINE_TOLERANCE = 1.0;
    const int BASE_ANGLE = 500;

    ao();
    delay(100);

    mpu.update();
    float yawAngle1 = mpu.getAngleZ();
    float targetAngle = turn_degree;


    auto getDeltaAngle = [&]() {
        mpu.update();
        float currentAngle = mpu.getAngleZ();
        return BASE_ANGLE + (currentAngle - yawAngle1);
    };


    while(true) {
        float currentDelta = getDeltaAngle();

        matrix.clear();
        matrix.setRotation(1);
        matrix.setTextSize(1);
        matrix.setTextWrap(false);
        matrix.setTextColor(LED_ON);
        matrix.setCursor(0,0);
        matrix.print(currentDelta);
        matrix.writeDisplay();

        if(currentDelta > (targetAngle + COARSE_TOLERANCE)) {
            MOTOR(1, 1, INITIAL_SPEED);
            MOTOR(2, 2, INITIAL_SPEED);
        } else {
            ao();
            break;
        }

        readport();
    }

    delay(100);


    int stabilityCounter = 0;
    const int STABILITY_THRESHOLD = 10;

    matrix.setRotation(0);
    while(stabilityCounter < STABILITY_THRESHOLD) {
        float currentDelta = getDeltaAngle();

        if(currentDelta > (targetAngle + FINE_TOLERANCE)) {
            MOTOR(1, 1, FINE_TUNE_SPEED);
            MOTOR(2, 2, FINE_TUNE_SPEED);
            stabilityCounter = 0;
        }
        else if(currentDelta < (targetAngle - FINE_TOLERANCE)) {
            MOTOR(1, 2, FINE_TUNE_SPEED);
            MOTOR(2, 1, FINE_TUNE_SPEED);
            stabilityCounter = 0;
        }
        else {
            stabilityCounter++;
            ao();
        }

        readport();
    }

    ao();


  }


void turn_LL_compass(int turn_degree)
{
  ao();

    const int INITIAL_SPEED = 50;
    const int FINE_TUNE_SPEED = 35;
    const float COARSE_TOLERANCE = 4.0;
    const float FINE_TOLERANCE = 1.0;
    const int BASE_ANGLE = 500;

    ao();
    delay(100);

    mpu.update();
    float yawAngle1 = mpu.getAngleZ();
    float targetAngle = turn_degree;


    auto getDeltaAngle = [&]() {
        mpu.update();
        float currentAngle = mpu.getAngleZ();
        return BASE_ANGLE + (currentAngle - yawAngle1);
    };


    while(true) {
        float currentDelta = getDeltaAngle();

        matrix.clear();
        matrix.setRotation(1);
        matrix.setTextSize(1);
        matrix.setTextWrap(false);
        matrix.setTextColor(LED_ON);
        matrix.setCursor(0,0);
        matrix.print(currentDelta);
        matrix.writeDisplay();

        if(currentDelta < (targetAngle - COARSE_TOLERANCE)) {
            MOTOR(1, 2, 50);
            MOTOR(2, 1, 50);
        } else {
            ao();
            break;
        }

        readport();
    }

    delay(100);


    ao();

  }

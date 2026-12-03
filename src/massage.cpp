#include "robot.h"


void  msg1()
{
  matrix.clear();
  matrix.setTextSize(1);
  matrix.setTextWrap(false);
  matrix.setTextColor(LED_ON);
  matrix.setRotation(1);
  for (int8_t x=7; x>=-60; x--) {
    matrix.clear();
    matrix.setCursor(x,0);
    matrix.print("READY");
    matrix.writeDisplay();
    delay(30);
  }
  matrix.clear();
  matrix.setRotation(0);
  matrix.writeDisplay();

}


void  msg2()
{
  static unsigned long msg2_prev = 0;
  static int8_t msg2_xPos = 7;

  unsigned long curr_time = millis();
  if (curr_time - msg2_prev >= 25) {
    msg2_prev = curr_time;

    matrix.setTextSize(1);
    matrix.setTextWrap(false);
    matrix.setTextColor(LED_ON);
    matrix.setRotation(1);

    matrix.clear();
    matrix.setCursor(msg2_xPos, 0);
    matrix.print("P1=" + String(port1)+" "+"P2=" + String(port2));
    matrix.writeDisplay();

    msg2_xPos--;
    if (msg2_xPos <= -100) {
      msg2_xPos = 7;
      matrix.setRotation(0);
    }
  }
}

void  msg3()
{
  static unsigned long msg3_prev = 0;
  static int8_t msg3_xPos = 7;

  unsigned long curr_time = millis();
  if (curr_time - msg3_prev >= 25) {
    msg3_prev = curr_time;

    matrix.setTextSize(1);
    matrix.setTextWrap(false);
    matrix.setTextColor(LED_ON);
    matrix.setRotation(1);

    matrix.clear();
    matrix.setCursor(msg3_xPos, 0);
    matrix.print("P3=" + String(port3)+" "+"P4=" + String(port4));
    matrix.writeDisplay();

    msg3_xPos--;
    if (msg3_xPos <= -100) {
      msg3_xPos = 7;
      matrix.setRotation(0);
    }
  }
}


void  msg_count()
{

            for (int y = 1; y >=0  ; y--) {
        Serial.print("Y = ");
        Serial.println(y);
                matrix.setTextSize(1);
                matrix.setTextWrap(false);
                matrix.setTextColor(LED_ON);
                matrix.setRotation(1);
                for (int8_t x=7; x>=-20; x--) {
                  matrix.clear();
                  matrix.setCursor(0,0);

                   matrix.print(y);
                  matrix.writeDisplay();
                  delay(30);
                  }
                   matrix.setRotation(0);

        delay(250);
        }


}


void  msg111()
{
  static unsigned long msg111_prev = 0;
  static int8_t msg111_xPos = 7;

  unsigned long curr_time = millis();
  if (curr_time - msg111_prev >= SCROLL_DELAY) {
    msg111_prev = curr_time;


    if (sw1() == 0 || sw2() == 0) {
      matrix.setRotation(0);
      return;
    }


    matrix.setTextSize(1);
    matrix.setTextWrap(false);
    matrix.setTextColor(LED_ON);
    matrix.setRotation(1);


    matrix.clear();
    matrix.setCursor(msg111_xPos, 0);
    matrix.print("1readport");
    matrix.writeDisplay();


    msg111_xPos--;
    if (msg111_xPos <= -55) {
      msg111_xPos = 7;
      matrix.setRotation(0);
    }
  }
}


void  msg222()
{
  static unsigned long msg222_prev = 0;
  static int8_t msg222_xPos = 7;

  unsigned long curr_time = millis();
  if (curr_time - msg222_prev >= SCROLL_DELAY) {
    msg222_prev = curr_time;


    if (sw1() == 0 || sw2() == 0) {
      matrix.setRotation(0);
      return;
    }


    matrix.setTextSize(1);
    matrix.setTextWrap(false);
    matrix.setTextColor(LED_ON);
    matrix.setRotation(1);


    matrix.clear();
    matrix.setCursor(msg222_xPos, 0);
    matrix.print("2wang1");
    matrix.writeDisplay();


    msg222_xPos--;
    if (msg222_xPos <= -55) {
      msg222_xPos = 7;
      matrix.setRotation(0);
    }
  }
}


void  msg333()
{
  static unsigned long msg333_prev = 0;
  static int8_t msg333_xPos = 7;

  unsigned long curr_time = millis();
  if (curr_time - msg333_prev >= SCROLL_DELAY) {
    msg333_prev = curr_time;


    if (sw1() == 0 || sw2() == 0) {
      matrix.setRotation(0);
      return;
    }


    matrix.setTextSize(1);
    matrix.setTextWrap(false);
    matrix.setTextColor(LED_ON);
    matrix.setRotation(1);


    matrix.clear();
    matrix.setCursor(msg333_xPos, 0);
    matrix.print("3LLB");
    matrix.writeDisplay();


    msg333_xPos--;
    if (msg333_xPos <= -55) {
      msg333_xPos = 7;
      matrix.setRotation(0);
    }
  }
}


void  msg444()
{
  static unsigned long msg444_prev = 0;
  static int8_t msg444_xPos = 7;

  unsigned long curr_time = millis();
  if (curr_time - msg444_prev >= SCROLL_DELAY) {
    msg444_prev = curr_time;


    if (sw1() == 0 || sw2() == 0) {
      matrix.setRotation(0);
      return;
    }


    matrix.setTextSize(1);
    matrix.setTextWrap(false);
    matrix.setTextColor(LED_ON);
    matrix.setRotation(1);


    matrix.clear();
    matrix.setCursor(msg444_xPos, 0);
    matrix.print("4Pro4");
    matrix.writeDisplay();


    msg444_xPos--;
    if (msg444_xPos <= -55) {
      msg444_xPos = 7;
      matrix.setRotation(0);
    }
  }
}


void  msg555()
{
  static unsigned long msg555_prev = 0;
  static int8_t msg555_xPos = 7;

  unsigned long curr_time = millis();
  if (curr_time - msg555_prev >= SCROLL_DELAY) {
    msg555_prev = curr_time;


    if (sw1() == 0 || sw2() == 0) {
      matrix.setRotation(0);
      return;
    }


    matrix.setTextSize(1);
    matrix.setTextWrap(false);
    matrix.setTextColor(LED_ON);
    matrix.setRotation(1);


    matrix.clear();
    matrix.setCursor(msg555_xPos, 0);
    matrix.print("5TR_com");
    matrix.writeDisplay();


    msg555_xPos--;
    if (msg555_xPos <= -55) {
      msg555_xPos = 7;
      matrix.setRotation(0);
    }
  }
}


void  msg666()
{
  static unsigned long msg666_prev = 0;
  static int8_t msg666_xPos = 7;

  unsigned long curr_time = millis();
  if (curr_time - msg666_prev >= SCROLL_DELAY) {
    msg666_prev = curr_time;


    if (sw1() == 0 || sw2() == 0) {
      matrix.setRotation(0);
      return;
    }


    matrix.setTextSize(1);
    matrix.setTextWrap(false);
    matrix.setTextColor(LED_ON);
    matrix.setRotation(1);


    matrix.clear();
    matrix.setCursor(msg666_xPos, 0);
    matrix.print("6BST");
    matrix.writeDisplay();


    msg666_xPos--;
    if (msg666_xPos <= -55) {
      msg666_xPos = 7;
      matrix.setRotation(0);
    }
  }
}


void  msg777()
{
  static unsigned long msg777_prev = 0;
  static int8_t msg777_xPos = 7;

  unsigned long curr_time = millis();
  if (curr_time - msg777_prev >= SCROLL_DELAY) {
    msg777_prev = curr_time;


    if (sw1() == 0 || sw2() == 0) {
      matrix.setRotation(0);
      return;
    }


    matrix.setTextSize(1);
    matrix.setTextWrap(false);
    matrix.setTextColor(LED_ON);
    matrix.setRotation(1);


    matrix.clear();
    matrix.setCursor(msg777_xPos, 0);
    matrix.print("7Testcom");
    matrix.writeDisplay();


    msg777_xPos--;
    if (msg777_xPos <= -55) {
      msg777_xPos = 7;
      matrix.setRotation(0);
    }
  }
}


void  msg888()
{
  static unsigned long msg888_prev = 0;
  static int8_t msg888_xPos = 7;

  unsigned long curr_time = millis();
  if (curr_time - msg888_prev >= SCROLL_DELAY) {
    msg888_prev = curr_time;


    if (sw1() == 0 || sw2() == 0) {
      matrix.setRotation(0);
      return;
    }


    matrix.setTextSize(1);
    matrix.setTextWrap(false);
    matrix.setTextColor(LED_ON);
    matrix.setRotation(1);


    matrix.clear();
    matrix.setCursor(msg888_xPos, 0);
    matrix.print("8run en");
    matrix.writeDisplay();


    msg888_xPos--;
    if (msg888_xPos <= -55) {
      msg888_xPos = 7;
      matrix.setRotation(0);
    }
  }
}


void  msg999()
{
  static unsigned long msg999_prev = 0;
  static int8_t msg999_xPos = 7;

  unsigned long curr_time = millis();
  if (curr_time - msg999_prev >= SCROLL_DELAY) {
    msg999_prev = curr_time;


    if (sw1() == 0 || sw2() == 0) {
      matrix.setRotation(0);
      return;
    }


    matrix.setTextSize(1);
    matrix.setTextWrap(false);
    matrix.setTextColor(LED_ON);
    matrix.setRotation(1);


    matrix.clear();
    matrix.setCursor(msg999_xPos, 0);
    matrix.print("9TL_");
    matrix.writeDisplay();


    msg999_xPos--;
    if (msg999_xPos <= -55) {
      msg999_xPos = 7;
      matrix.setRotation(0);
    }
  }
}


void  msg10()
{
  static unsigned long msg10_prev = 0;
  static int8_t msg10_xPos = 7;

  unsigned long curr_time = millis();
  if (curr_time - msg10_prev >= SCROLL_DELAY) {
    msg10_prev = curr_time;


    if (sw1() == 0 || sw2() == 0) {
      matrix.setRotation(0);
      return;
    }


    matrix.setTextSize(1);
    matrix.setTextWrap(false);
    matrix.setTextColor(LED_ON);
    matrix.setRotation(1);


    matrix.clear();
    matrix.setCursor(msg10_xPos, 0);
    matrix.print("10Pro5");
    matrix.writeDisplay();


    msg10_xPos--;
    if (msg10_xPos <= -55) {
      msg10_xPos = 7;
      matrix.setRotation(0);
    }
  }
}


void  msg_MENU()
{
  static unsigned long msg_menu_prev = 0;
  static int8_t msg_menu_xPos = 7;

  unsigned long curr_time = millis();
  if (curr_time - msg_menu_prev >= 40) {
    msg_menu_prev = curr_time;

    matrix.setTextSize(1);
    matrix.setTextWrap(false);
    matrix.setTextColor(LED_ON);
    matrix.setRotation(1);

    matrix.clear();
    matrix.setCursor(msg_menu_xPos, 0);
    matrix.print("MENU");
    matrix.writeDisplay();

    msg_menu_xPos--;
    if (msg_menu_xPos <= -55) {
      msg_menu_xPos = 7;
      matrix.setRotation(0);
    }
  }
}


void  readport_matrix()
{
    while(1){
        readport();

       while ( sw1() == 0) { for (int x=1; x<=3; x++){
       Serial.println("P1= " + String(port1)+"  "+"P2= " + String(port2)+"  "+"P3= " + String(port3)+"  " );
       msg2();
       delay(50);
                }
          }

     while ( sw2() == 0) { for (int x=1; x <=3; x++){
          Serial.println("P3= " + String(port3)+"  "+"P4= " + String(port4) );
       msg3();
       delay(50);
             }
           }


    }
}

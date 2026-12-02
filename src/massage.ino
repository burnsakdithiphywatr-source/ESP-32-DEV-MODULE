////////////////////////////////////////////////////////////////////
void  msg1()
{
  matrix.clear();
  matrix.setTextSize(1);
  matrix.setTextWrap(false);  // we dont want text to wrap so it scrolls nicely
  matrix.setTextColor(LED_ON);
  matrix.setRotation(1);
  for (int8_t x=7; x>=-60; x--) {   // ทำให้ข้อความวิ่ง   (int8_t x=7; x>=-36; x--)
    matrix.clear();
    matrix.setCursor(x,0);        // matrix.setCursor(0,0); ==> ไม่วิ่ง
    matrix.print("READY");           // ข้อความที่ต้องการให้วิ่ง
    matrix.writeDisplay();
    delay(30);
  }
  matrix.clear();
  matrix.setRotation(0);
  matrix.writeDisplay();

}

////////////////////////////////////////////////////////////////////////////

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
     
            for (int y = 1; y >=0  ; y--) { //ให้วนรอบโดยกำหนดให้ X = 0 ถึง 9
        Serial.print("Y = "); // พิมพ์ข้อมความส่งเข้าคอมพิวเตอร์ "X = "
        Serial.println(y); // พิมพ์ค่าชองตัวแปร x
                matrix.setTextSize(1);
                matrix.setTextWrap(false);  // we dont want text to wrap so it scrolls nicely
                matrix.setTextColor(LED_ON);
                matrix.setRotation(1);
                for (int8_t x=7; x>=-20; x--) {   // ทำให้ข้อความวิ่ง   (int8_t x=7; x>=-36; x--)
                  matrix.clear();
                  matrix.setCursor(0,0);   // matrix.setCursor(0,0); ==> ไม่วิ่ง  matrix.setCursor(x,0); ==> วิ่ง 
                //  matrix.print("sw1 press");           // ข้อความที่ต้องการให้วิ่ง
                   matrix.print(y);           // ข้อความที่ต้องการให้วิ่ง
                  matrix.writeDisplay();
                  delay(30);
                  }
                   matrix.setRotation(0);
        
        delay(250); //หน่วงเวลา 990mS
        }
     

}

//////////////////////////////////////////////////////////////////////////

/*void  msg_sound_count_()  //
{
     
                for (int y = 8; y >=0  ; y--) { //ให้วนรอบโดยกำหนดให้ X = 0 ถึง 9
        Serial.print("Y = "); // พิมพ์ข้อมความส่งเข้าคอมพิวเตอร์ "X = "
        Serial.println(y); // พิมพ์ค่าชองตัวแปร x
                matrix.setTextSize(1);
                matrix.setTextWrap(false);  // we dont want text to wrap so it scrolls nicely
                matrix.setTextColor(LED_ON);
                matrix.setRotation(1);
                for (int8_t x=7; x>=-20; x--) {   // ทำให้ข้อความวิ่ง   (int8_t x=7; x>=-36; x--)
                  matrix.clear();
                  matrix.setCursor(0,0);   // matrix.setCursor(0,0); ==> ไม่วิ่ง  matrix.setCursor(x,0); ==> วิ่ง 
                //  matrix.print("sw1 press");           // ข้อความที่ต้องการให้วิ่ง
                   matrix.print(y);           // ข้อความที่ต้องการให้วิ่ง
                  matrix.writeDisplay();
                  delay(30);
                  }
                   matrix.setRotation(0);
        
           delay(200);   
          if    (y==5) { sound_buzzer();  }
          else  if (y==3) {sound_buzzer();  }
          else  if (y==2) {sound_buzzer();  }
          else  if (y==1) {sound_buzzer();  }
                           
          else  if (y==0) {  sound_buzzer(); }
   
                           
                           
        }  //end for
    
}

//////////////////////////////////////////////////////////////////////////////
 void  sound_buzzer()
 {
  //tone(BUZZER_PIN, NOTE_E4, 500, BUZZER_CHANNEL);
 // delay(10);
  //noTone(BUZZER_PIN, BUZZER_CHANNEL);
 // delay(5);
   tone(BUZZER_PIN, NOTE_C7 , 500, BUZZER_CHANNEL);
  delay(5);
  noTone(BUZZER_PIN, BUZZER_CHANNEL);
  delay(400);

 }*/


 //////////////////////////////////////////////////////////////////////////////

 ////////////ข้อความเมนู//////////////////////////
void  msg111()
{
  static unsigned long msg111_prev = 0;
  static int8_t msg111_xPos = 7;
  
  unsigned long curr_time = millis();
  if (curr_time - msg111_prev >= SCROLL_DELAY) {
    msg111_prev = curr_time;
    
    // Check switches first
    if (sw1() == 0 || sw2() == 0) {
      matrix.setRotation(0);
      return;
    }
    
    // Setup matrix
    matrix.setTextSize(1);
    matrix.setTextWrap(false);
    matrix.setTextColor(LED_ON);
    matrix.setRotation(1);
    
    // Clear and draw
    matrix.clear();
    matrix.setCursor(msg111_xPos, 0);
    matrix.print("1readport");
    matrix.writeDisplay();
    
    // Move position for next update
    msg111_xPos--;
    if (msg111_xPos <= -55) {
      msg111_xPos = 7;
      matrix.setRotation(0);
    }
  }
}

////////////////////////////////////////////////////////////////////////////

void  msg222()
{
  static unsigned long msg222_prev = 0;
  static int8_t msg222_xPos = 7;
  
  unsigned long curr_time = millis();
  if (curr_time - msg222_prev >= SCROLL_DELAY) {
    msg222_prev = curr_time;
    
    // Check switches first
    if (sw1() == 0 || sw2() == 0) {
      matrix.setRotation(0);
      return;
    }
    
    // Setup matrix
    matrix.setTextSize(1);
    matrix.setTextWrap(false);
    matrix.setTextColor(LED_ON);
    matrix.setRotation(1);
    
    // Clear and draw
    matrix.clear();
    matrix.setCursor(msg222_xPos, 0);
    matrix.print("2wang1");
    matrix.writeDisplay();
    
    // Move position for next update
    msg222_xPos--;
    if (msg222_xPos <= -55) {
      msg222_xPos = 7;
      matrix.setRotation(0);
    }
  }
}

////////////////////////////////////////////////////////////////

void  msg333()
{
  static unsigned long msg333_prev = 0;
  static int8_t msg333_xPos = 7;
  
  unsigned long curr_time = millis();
  if (curr_time - msg333_prev >= SCROLL_DELAY) {
    msg333_prev = curr_time;
    
    // Check switches first
    if (sw1() == 0 || sw2() == 0) {
      matrix.setRotation(0);
      return;
    }
    
    // Setup matrix
    matrix.setTextSize(1);
    matrix.setTextWrap(false);
    matrix.setTextColor(LED_ON);
    matrix.setRotation(1);
    
    // Clear and draw
    matrix.clear();
    matrix.setCursor(msg333_xPos, 0);
    matrix.print("3LLB");
    matrix.writeDisplay();
    
    // Move position for next update
    msg333_xPos--;
    if (msg333_xPos <= -55) {
      msg333_xPos = 7;
      matrix.setRotation(0);
    }
  }
}

////////////////////////////////////////////////////////////////

void  msg444()
{
  static unsigned long msg444_prev = 0;
  static int8_t msg444_xPos = 7;
  
  unsigned long curr_time = millis();
  if (curr_time - msg444_prev >= SCROLL_DELAY) {
    msg444_prev = curr_time;
    
    // Check switches first
    if (sw1() == 0 || sw2() == 0) {
      matrix.setRotation(0);
      return;
    }
    
    // Setup matrix
    matrix.setTextSize(1);
    matrix.setTextWrap(false);
    matrix.setTextColor(LED_ON);
    matrix.setRotation(1);
    
    // Clear and draw
    matrix.clear();
    matrix.setCursor(msg444_xPos, 0);
    matrix.print("4Pro4");
    matrix.writeDisplay();
    
    // Move position for next update
    msg444_xPos--;
    if (msg444_xPos <= -55) {
      msg444_xPos = 7;
      matrix.setRotation(0);
    }
  }
}
        
////////////////////////////////////////////////////////////////

void  msg555()
{
  static unsigned long msg555_prev = 0;
  static int8_t msg555_xPos = 7;
  
  unsigned long curr_time = millis();
  if (curr_time - msg555_prev >= SCROLL_DELAY) {
    msg555_prev = curr_time;
    
    // Check switches first
    if (sw1() == 0 || sw2() == 0) {
      matrix.setRotation(0);
      return;
    }
    
    // Setup matrix
    matrix.setTextSize(1);
    matrix.setTextWrap(false);
    matrix.setTextColor(LED_ON);
    matrix.setRotation(1);
    
    // Clear and draw
    matrix.clear();
    matrix.setCursor(msg555_xPos, 0);
    matrix.print("5TR_com");
    matrix.writeDisplay();
    
    // Move position for next update
    msg555_xPos--;
    if (msg555_xPos <= -55) {
      msg555_xPos = 7;
      matrix.setRotation(0);
    }
  }
}
              
////////////////////////////////////////////////////////////////

void  msg666()
{
  static unsigned long msg666_prev = 0;
  static int8_t msg666_xPos = 7;
  
  unsigned long curr_time = millis();
  if (curr_time - msg666_prev >= SCROLL_DELAY) {
    msg666_prev = curr_time;
    
    // Check switches first
    if (sw1() == 0 || sw2() == 0) {
      matrix.setRotation(0);
      return;
    }
    
    // Setup matrix
    matrix.setTextSize(1);
    matrix.setTextWrap(false);
    matrix.setTextColor(LED_ON);
    matrix.setRotation(1);
    
    // Clear and draw
    matrix.clear();
    matrix.setCursor(msg666_xPos, 0);
    matrix.print("6BST");
    matrix.writeDisplay();
    
    // Move position for next update
    msg666_xPos--;
    if (msg666_xPos <= -55) {
      msg666_xPos = 7;
      matrix.setRotation(0);
    }
  }
}
            
////////////////////////////////////////////////////////////////

void  msg777()
{
  static unsigned long msg777_prev = 0;
  static int8_t msg777_xPos = 7;
  
  unsigned long curr_time = millis();
  if (curr_time - msg777_prev >= SCROLL_DELAY) {
    msg777_prev = curr_time;
    
    // Check switches first
    if (sw1() == 0 || sw2() == 0) {
      matrix.setRotation(0);
      return;
    }
    
    // Setup matrix
    matrix.setTextSize(1);
    matrix.setTextWrap(false);
    matrix.setTextColor(LED_ON);
    matrix.setRotation(1);
    
    // Clear and draw
    matrix.clear();
    matrix.setCursor(msg777_xPos, 0);
    matrix.print("7Testcom");
    matrix.writeDisplay();
    
    // Move position for next update
    msg777_xPos--;
    if (msg777_xPos <= -55) {
      msg777_xPos = 7;
      matrix.setRotation(0);
    }
  }
}
            
////////////////////////////////////////////////////////////////

void  msg888()
{
  static unsigned long msg888_prev = 0;
  static int8_t msg888_xPos = 7;
  
  unsigned long curr_time = millis();
  if (curr_time - msg888_prev >= SCROLL_DELAY) {
    msg888_prev = curr_time;
    
    // Check switches first
    if (sw1() == 0 || sw2() == 0) {
      matrix.setRotation(0);
      return;
    }
    
    // Setup matrix
    matrix.setTextSize(1);
    matrix.setTextWrap(false);
    matrix.setTextColor(LED_ON);
    matrix.setRotation(1);
    
    // Clear and draw
    matrix.clear();
    matrix.setCursor(msg888_xPos, 0);
    matrix.print("8run en");
    matrix.writeDisplay();
    
    // Move position for next update
    msg888_xPos--;
    if (msg888_xPos <= -55) {
      msg888_xPos = 7;
      matrix.setRotation(0);
    }
  }
}

////////////////////////////////////////////////////////////////

void  msg999()
{
  static unsigned long msg999_prev = 0;
  static int8_t msg999_xPos = 7;
  
  unsigned long curr_time = millis();
  if (curr_time - msg999_prev >= SCROLL_DELAY) {
    msg999_prev = curr_time;
    
    // Check switches first
    if (sw1() == 0 || sw2() == 0) {
      matrix.setRotation(0);
      return;
    }
    
    // Setup matrix
    matrix.setTextSize(1);
    matrix.setTextWrap(false);
    matrix.setTextColor(LED_ON);
    matrix.setRotation(1);
    
    // Clear and draw
    matrix.clear();
    matrix.setCursor(msg999_xPos, 0);
    matrix.print("9TL_");
    matrix.writeDisplay();
    
    // Move position for next update
    msg999_xPos--;
    if (msg999_xPos <= -55) {
      msg999_xPos = 7;
      matrix.setRotation(0);
    }
  }
}
        
////////////////////////////////////////////////////////////////

void  msg10()
{
  static unsigned long msg10_prev = 0;
  static int8_t msg10_xPos = 7;
  
  unsigned long curr_time = millis();
  if (curr_time - msg10_prev >= SCROLL_DELAY) {
    msg10_prev = curr_time;
    
    // Check switches first
    if (sw1() == 0 || sw2() == 0) {
      matrix.setRotation(0);
      return;
    }
    
    // Setup matrix
    matrix.setTextSize(1);
    matrix.setTextWrap(false);
    matrix.setTextColor(LED_ON);
    matrix.setRotation(1);
    
    // Clear and draw
    matrix.clear();
    matrix.setCursor(msg10_xPos, 0);
    matrix.print("10Pro5");
    matrix.writeDisplay();
    
    // Move position for next update
    msg10_xPos--;
    if (msg10_xPos <= -55) {
      msg10_xPos = 7;
      matrix.setRotation(0);
    }
  }
}
        
////////////////////////////////////////////////////////////////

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

////////////////////////////////////////////////////////////////

void  readport_matrix()
{
    while(1){
        readport();
            
       while ( sw1() == 0) { for (int x=1; x<=3; x++){    
       Serial.println("P1= " + String(port1)+"  "+"P2= " + String(port2)+"  "+"P3= " + String(port3)+"  " );
       msg2();
       delay(50);
                } //end for
          }//end while
          
     while ( sw2() == 0) { for (int x=1; x <=3; x++){   //(int x=1; x >=1; x++)
          Serial.println("P3= " + String(port3)+"  "+"P4= " + String(port4) );
       msg3();
       delay(50);
             } //end for
           }//end while

          
    } //end while1
}

//////////////////////////////////////////////////////////////         matrix.setTextSize(1);   matrix.setTextWrap(false);  // we dont want text to wrap so it scrolls nicely   matrix.setTextColor(LED_ON);   matrix.setRotation(1);   for (int8_t x=7; x>=-55; x--) {   // ทำให้ข้อความวิ่ง   (int8_t x=7; x>=-36; x--)     matrix.clear();     matrix.setCursor(x,0);        // matrix.setCursor(0,0); ==> ไม่วิ่ง     matrix.print("sw1 press");           // ข้อความที่ต้องการให้วิ่ง     matrix.writeDisplay();     delay(30);   }   matrix.setRotation(0);  }  ////////////////////////////////////////////////////////////////////////////  void  msg2() {         matrix.setTextSize(1);   matrix.setTextWrap(false);  // we dont want text to wrap so it scrolls nicely   matrix.setTextColor(LED_ON);   matrix.setRotation(1);   for (int8_t x=7; x>=-100; x--) {   // ทำให้ข้อความวิ่ง   (int8_t x=7; x>=-36; x--)     matrix.clear();     matrix.setCursor(x,0);  //matrix.setCursor(x,0);  //ถ้ามี x ตัวหนังสือจะวิ่ง  // matrix.setCursor(0,0); ==> ไม่วิ่ง    // matrix.print("Tee World");           // ข้อความที่ต้องการให้วิ่ง     matrix.print("P1=" + String(port1)+" "+"P2=" + String(port2));           // ข้อความที่ต้องการให้วิ่ง    //matrix.print(port1);     matrix.writeDisplay();     delay(25);   }   //matrix.setRotation(0);  }    void  msg3() {         matrix.setTextSize(1);   matrix.setTextWrap(false);  // we dont want text to wrap so it scrolls nicely   matrix.setTextColor(LED_ON);   matrix.setRotation(1);   for (int8_t x=7; x>=-100; x--) {   // ทำให้ข้อความวิ่ง   (int8_t x=7; x>=-36; x--)     matrix.clear();     matrix.setCursor(x,0);  //matrix.setCursor(x,0);  //ถ้ามี x ตัวหนังสือจะวิ่ง  // matrix.setCursor(0,0); ==> ไม่วิ่ง    // matrix.print("Tee World");           // ข้อความที่ต้องการให้วิ่ง     matrix.print("P3=" + String(port3)+" "+"P4=" + String(port4));           // ข้อความที่ต้องการให้วิ่ง    //matrix.print(port1);     matrix.writeDisplay();     delay(25);   }   //matrix.setRotation(0);  }     void  msg_count() {                   for (int y = 1; y >=0  ; y--) { //ให้วนรอบโดยกำหนดให้ X = 0 ถึง 9         Serial.print("Y = "); // พิมพ์ข้อมความส่งเข้าคอมพิวเตอร์ "X = "         Serial.println(y); // พิมพ์ค่าชองตัวแปร x                 matrix.setTextSize(1);                 matrix.setTextWrap(false);  // we dont want text to wrap so it scrolls nicely                 matrix.setTextColor(LED_ON);                 matrix.setRotation(1);                 for (int8_t x=7; x>=-20; x--) {   // ทำให้ข้อความวิ่ง   (int8_t x=7; x>=-36; x--)                   matrix.clear();                   matrix.setCursor(0,0);   // matrix.setCursor(0,0); ==> ไม่วิ่ง  matrix.setCursor(x,0); ==> วิ่ง                  //  matrix.print("sw1 press");           // ข้อความที่ต้องการให้วิ่ง                    matrix.print(y);           // ข้อความที่ต้องการให้วิ่ง                   matrix.writeDisplay();                   delay(30);                   }                    matrix.setRotation(0);                  delay(250); //หน่วงเวลา 990mS         }        }  //////////////////////////////////////////////////////////////////////////  /*void  msg_sound_count_()  // {                       for (int y = 8; y >=0  ; y--) { //ให้วนรอบโดยกำหนดให้ X = 0 ถึง 9         Serial.print("Y = "); // พิมพ์ข้อมความส่งเข้าคอมพิวเตอร์ "X = "         Serial.println(y); // พิมพ์ค่าชองตัวแปร x                 matrix.setTextSize(1);                 matrix.setTextWrap(false);  // we dont want text to wrap so it scrolls nicely                 matrix.setTextColor(LED_ON);                 matrix.setRotation(1);                 for (int8_t x=7; x>=-20; x--) {   // ทำให้ข้อความวิ่ง   (int8_t x=7; x>=-36; x--)                   matrix.clear();                   matrix.setCursor(0,0);   // matrix.setCursor(0,0); ==> ไม่วิ่ง  matrix.setCursor(x,0); ==> วิ่ง                  //  matrix.print("sw1 press");           // ข้อความที่ต้องการให้วิ่ง                    matrix.print(y);           // ข้อความที่ต้องการให้วิ่ง                   matrix.writeDisplay();                   delay(30);                   }                    matrix.setRotation(0);                     delay(200);              if    (y==5) { sound_buzzer();  }           else  if (y==3) {sound_buzzer();  }           else  if (y==2) {sound_buzzer();  }           else  if (y==1) {sound_buzzer();  }                                       else  if (y==0) {  sound_buzzer(); }                                                                     }  //end for      }  //////////////////////////////////////////////////////////////////////////////  void  sound_buzzer()  {   //tone(BUZZER_PIN, NOTE_E4, 500, BUZZER_CHANNEL);  // delay(10);   //noTone(BUZZER_PIN, BUZZER_CHANNEL);  // delay(5);    tone(BUZZER_PIN, NOTE_C7 , 500, BUZZER_CHANNEL);   delay(5);   noTone(BUZZER_PIN, BUZZER_CHANNEL);   delay(400);   }*/    //////////////////////////////////////////////////////////////////////////////   ////////////ข้อความเมนู////////////////////////// void  msg111() {   unsigned long currentMillis = millis();        if (currentMillis - previousMillis >= SCROLL_DELAY)           {               previousMillis = currentMillis;               needsUpdate = true;         //เพื่อควบคุมการอัพเดทเฉพาะเมื่อถึงเวลา                     }          // Only update when needed   //เพื่อควบคุมการอัพเดทเฉพาะเมื่อถึงเวลา        if (needsUpdate)          {         // Check switches first         if (sw1() == 0 || sw2() == 0)              {                 matrix.setRotation(0);                 return;             }                  // Setup matrix         matrix.setTextSize(1);         matrix.setTextWrap(false);         matrix.setTextColor(LED_ON);         matrix.setRotation(1);                  // Clear and draw         matrix.clear();         matrix.setCursor(xPos, 0);        // matrix.setCursor(0,0); ==> ไม่วิ่ง         matrix.print("1readport");    // ข้อความที่ต้องการให้วิ่ง         matrix.writeDisplay();                  // Move position for next update         xPos--;         if (xPos <= -55) {  xPos = 7;   }   // Reset position            needsUpdate = false;                 } // end if                                      //////////////////////////////OLD COMMAND//////////////////////////////                    /*                    matrix.setTextSize(1);                   matrix.setTextWrap(false);  // we dont want text to wrap so it scrolls nicely                   matrix.setTextColor(LED_ON);                   matrix.setRotation(1);                   for (int8_t x=7; x>=-55; x--) {   // ทำให้ข้อความวิ่ง   (int8_t x=7; x>=-36; x--)                       // ตรวจสอบสวิตช์ในแต่ละรอบของ loop                         if (sw1() == 0 || sw2() == 0) {                             break;  // ออกจาก loop ถ้ามีการกดสวิตช์                         }                                                               matrix.clear();                     matrix.setCursor(x,0);        // matrix.setCursor(0,0); ==> ไม่วิ่ง                     matrix.print("1readport");           // ข้อความที่ต้องการให้วิ่ง                     matrix.writeDisplay();                     delay(30);                   }                   matrix.setRotation(0);     */      }   // end void  ////////////////////////////////////////////////////////////////////////////  void  msg222() {       ///คำสั่งโปรแกรมเดิม       /*          matrix.setTextSize(1);           matrix.setTextWrap(false);  // we dont want text to wrap so it scrolls nicely           matrix.setTextColor(LED_ON);           matrix.setRotation(1);           for (int8_t x=7; x>=-55; x--) {   // ทำให้ข้อความวิ่ง   (int8_t x=7; x>=-36; x--)               // ตรวจสอบสวิตช์ในแต่ละรอบของ loop                 if (sw1() == 0 || sw2() == 0) {                     break;  // ออกจาก loop ถ้ามีการกดสวิตช์                 }                                       matrix.clear();             matrix.setCursor(x,0);        // matrix.setCursor(0,0); ==> ไม่วิ่ง             matrix.print("2L-R-backstop");           // ข้อความที่ต้องการให้วิ่ง             matrix.writeDisplay();             delay(30);           }           matrix.setRotation(0);     */      ///คำสั่งโปรแกรมเดิม  //////////////ทดสอบคำสั่งใหม่////////////////   // ประกาศตัวแปรสำหรับจัดการเวลา /// unsigned long previousMillis = 0;  // เวลาที่ผ่านมาครั้งล่าสุด //  const long interval = 30;          // ระยะเวลาที่ต้องการ (เดิมใช้ delay 30) //  int8_t scrollPosition = 7;         // ตำแหน่งเริ่มต้นของข้อความ // bool isScrolling = true;  // เพิ่มตัวแปรควบคุมสถานะการเลื่อน      unsigned long currentMillis = millis();        if (currentMillis - previousMillis >= SCROLL_DELAY)           {               previousMillis = currentMillis;               needsUpdate = true;         //เพื่อควบคุมการอัพเดทเฉพาะเมื่อถึงเวลา                     }          // Only update when needed   //เพื่อควบคุมการอัพเดทเฉพาะเมื่อถึงเวลา        if (needsUpdate)          {         // Check switches first         if (sw1() == 0 || sw2() == 0) {             matrix.setRotation(0);             return;         }                  // Setup matrix         matrix.setTextSize(1);         matrix.setTextWrap(false);         matrix.setTextColor(LED_ON);         matrix.setRotation(1);                  // Clear and draw         matrix.clear();         matrix.setCursor(xPos, 0);        // matrix.setCursor(0,0); ==> ไม่วิ่ง         matrix.print("2wang1");    // ข้อความที่ต้องการให้วิ่ง         matrix.writeDisplay();                  // Move position for next update         xPos--;         if (xPos <= -55) {             xPos = 7;  // Reset position         }                  needsUpdate = false;     } // end if         } // end void  ////////////////////////////////////////////////////////////////  void  msg333() {       unsigned long currentMillis = millis();        if (currentMillis - previousMillis >= SCROLL_DELAY)           {               previousMillis = currentMillis;               needsUpdate = true;         //เพื่อควบคุมการอัพเดทเฉพาะเมื่อถึงเวลา                     }          // Only update when needed   //เพื่อควบคุมการอัพเดทเฉพาะเมื่อถึงเวลา        if (needsUpdate)          {         // Check switches first         if (sw1() == 0 || sw2() == 0)    // ตรวจสอบสวิตช์ในแต่ละรอบของ loop             {                                             matrix.setRotation(0);                 return;                  // ออกจาก loop ถ้ามีการกดสวิตช์               }                  // Setup matrix         matrix.setTextSize(1);         matrix.setTextWrap(false);         matrix.setTextColor(LED_ON);         matrix.setRotation(1);                  // Clear and draw         matrix.clear();         matrix.setCursor(xPos, 0);        // matrix.setCursor(0,0); ==> ไม่วิ่ง         matrix.print("3LLB");    // ข้อความที่ต้องการให้วิ่ง         matrix.writeDisplay();                  // Move position for next update         xPos--;         if (xPos <= -55) {  xPos = 7;   }   // Reset position            needsUpdate = false;                 } // end if                }     // end void  ////////////////////////////////////////////////////////////////  void  msg444() {         unsigned long currentMillis = millis();        if (currentMillis - previousMillis >= SCROLL_DELAY)           {               previousMillis = currentMillis;               needsUpdate = true;         //เพื่อควบคุมการอัพเดทเฉพาะเมื่อถึงเวลา                     }          // Only update when needed   //เพื่อควบคุมการอัพเดทเฉพาะเมื่อถึงเวลา        if (needsUpdate)          {         // Check switches first         if (sw1() == 0 || sw2() == 0)    // ตรวจสอบสวิตช์ในแต่ละรอบของ loop             {                                             matrix.setRotation(0);                 return;                  // ออกจาก loop ถ้ามีการกดสวิตช์               }                  // Setup matrix         matrix.setTextSize(1);         matrix.setTextWrap(false);         matrix.setTextColor(LED_ON);         matrix.setRotation(1);                  // Clear and draw         matrix.clear();         matrix.setCursor(xPos, 0);        // matrix.setCursor(0,0); ==> ไม่วิ่ง         matrix.print("4Pro4");    // ข้อความที่ต้องการให้วิ่ง         matrix.writeDisplay();                  // Move position for next update         xPos--;         if (xPos <= -55) {  xPos = 7;   }   // Reset position            needsUpdate = false;                 } // end if                }     // end void          ////////////////////////////////////////////////////////////////  void  msg555() {        unsigned long currentMillis = millis();        if (currentMillis - previousMillis >= SCROLL_DELAY)           {               previousMillis = currentMillis;               needsUpdate = true;         //เพื่อควบคุมการอัพเดทเฉพาะเมื่อถึงเวลา                     }          // Only update when needed   //เพื่อควบคุมการอัพเดทเฉพาะเมื่อถึงเวลา        if (needsUpdate)          {         // Check switches first         if (sw1() == 0 || sw2() == 0)    // ตรวจสอบสวิตช์ในแต่ละรอบของ loop             {                                             matrix.setRotation(0);                 return;                  // ออกจาก loop ถ้ามีการกดสวิตช์               }                  // Setup matrix         matrix.setTextSize(1);         matrix.setTextWrap(false);         matrix.setTextColor(LED_ON);         matrix.setRotation(1);                  // Clear and draw         matrix.clear();         matrix.setCursor(xPos, 0);        // matrix.setCursor(0,0); ==> ไม่วิ่ง         matrix.print("5TR_com");           // ข้อความที่ต้องการให้วิ่ง         matrix.writeDisplay();                  // Move position for next update         xPos--;         if (xPos <= -55) {  xPos = 7;   }   // Reset position            needsUpdate = false;                 } // end if                }     // end void                ////////////////////////////////////////////////////////////////  void  msg666() {         unsigned long currentMillis = millis();        if (currentMillis - previousMillis >= SCROLL_DELAY)           {               previousMillis = currentMillis;               needsUpdate = true;         //เพื่อควบคุมการอัพเดทเฉพาะเมื่อถึงเวลา                     }          // Only update when needed   //เพื่อควบคุมการอัพเดทเฉพาะเมื่อถึงเวลา        if (needsUpdate)          {         // Check switches first         if (sw1() == 0 || sw2() == 0)    // ตรวจสอบสวิตช์ในแต่ละรอบของ loop             {                                             matrix.setRotation(0);                 return;                  // ออกจาก loop ถ้ามีการกดสวิตช์               }                  // Setup matrix         matrix.setTextSize(1);         matrix.setTextWrap(false);         matrix.setTextColor(LED_ON);         matrix.setRotation(1);                  // Clear and draw         matrix.clear();         matrix.setCursor(xPos, 0);        // matrix.setCursor(0,0); ==> ไม่วิ่ง         matrix.print("6BST");           // ข้อความที่ต้องการให้วิ่ง         matrix.writeDisplay();                  // Move position for next update         xPos--;         if (xPos <= -55) {  xPos = 7;   }   // Reset position            needsUpdate = false;                 } // end if                }     // end void              ////////////////////////////////////////////////////////////////  void  msg777() {           unsigned long currentMillis = millis();        if (currentMillis - previousMillis >= SCROLL_DELAY)           {               previousMillis = currentMillis;               needsUpdate = true;         //เพื่อควบคุมการอัพเดทเฉพาะเมื่อถึงเวลา                     }          // Only update when needed   //เพื่อควบคุมการอัพเดทเฉพาะเมื่อถึงเวลา        if (needsUpdate)          {         // Check switches first         if (sw1() == 0 || sw2() == 0)    // ตรวจสอบสวิตช์ในแต่ละรอบของ loop             {                                             matrix.setRotation(0);                 return;                  // ออกจาก loop ถ้ามีการกดสวิตช์               }                  // Setup matrix         matrix.setTextSize(1);         matrix.setTextWrap(false);         matrix.setTextColor(LED_ON);         matrix.setRotation(1);                  // Clear and draw         matrix.clear();         matrix.setCursor(xPos, 0);        // matrix.setCursor(0,0); ==> ไม่วิ่ง         matrix.print("7Testcom");           // ข้อความที่ต้องการให้วิ่ง         matrix.writeDisplay();                  // Move position for next update         xPos--;         if (xPos <= -55) {  xPos = 7;   }   // Reset position            needsUpdate = false;                 } // end if                }     // end void              ////////////////////////////////////////////////////////////////  void  msg888() {    unsigned long currentMillis = millis();        if (currentMillis - previousMillis >= SCROLL_DELAY)           {               previousMillis = currentMillis;               needsUpdate = true;         //เพื่อควบคุมการอัพเดทเฉพาะเมื่อถึงเวลา                     }          // Only update when needed   //เพื่อควบคุมการอัพเดทเฉพาะเมื่อถึงเวลา        if (needsUpdate)          {         // Check switches first         if (sw1() == 0 || sw2() == 0)    // ตรวจสอบสวิตช์ในแต่ละรอบของ loop             {                                             matrix.setRotation(0);                 return;                  // ออกจาก loop ถ้ามีการกดสวิตช์               }                  // Setup matrix         matrix.setTextSize(1);         matrix.setTextWrap(false);         matrix.setTextColor(LED_ON);         matrix.setRotation(1);                  // Clear and draw         matrix.clear();         matrix.setCursor(xPos, 0);        // matrix.setCursor(0,0); ==> ไม่วิ่ง         matrix.print("8run en");           // ข้อความที่ต้องการให้วิ่ง         matrix.writeDisplay();                  // Move position for next update         xPos--;         if (xPos <= -55) {  xPos = 7;   }   // Reset position            needsUpdate = false;                 } // end if                }     // end void          ////////////////////////////////////////////////////////////////  void  msg999() {    unsigned long currentMillis = millis();        if (currentMillis - previousMillis >= SCROLL_DELAY)           {               previousMillis = currentMillis;               needsUpdate = true;         //เพื่อควบคุมการอัพเดทเฉพาะเมื่อถึงเวลา                     }          // Only update when needed   //เพื่อควบคุมการอัพเดทเฉพาะเมื่อถึงเวลา        if (needsUpdate)          {         // Check switches first         if (sw1() == 0 || sw2() == 0)    // ตรวจสอบสวิตช์ในแต่ละรอบของ loop             {                                             matrix.setRotation(0);                 return;                  // ออกจาก loop ถ้ามีการกดสวิตช์               }                  // Setup matrix         matrix.setTextSize(1);         matrix.setTextWrap(false);         matrix.setTextColor(LED_ON);         matrix.setRotation(1);                  // Clear and draw         matrix.clear();         matrix.setCursor(xPos, 0);        // matrix.setCursor(0,0); ==> ไม่วิ่ง         matrix.print("9TL_");           // ข้อความที่ต้องการให้วิ่ง         matrix.writeDisplay();                  // Move position for next update         xPos--;         if (xPos <= -55) {  xPos = 7;   }   // Reset position            needsUpdate = false;                 } // end if                }     // end void          ////////////////////////////////////////////////////////////////  void  msg10() {    unsigned long currentMillis = millis();        if (currentMillis - previousMillis >= SCROLL_DELAY)           {               previousMillis = currentMillis;               needsUpdate = true;         //เพื่อควบคุมการอัพเดทเฉพาะเมื่อถึงเวลา                     }          // Only update when needed   //เพื่อควบคุมการอัพเดทเฉพาะเมื่อถึงเวลา        if (needsUpdate)          {         // Check switches first         if (sw1() == 0 || sw2() == 0)    // ตรวจสอบสวิตช์ในแต่ละรอบของ loop             {                                             matrix.setRotation(0);                 return;                  // ออกจาก loop ถ้ามีการกดสวิตช์               }                  // Setup matrix         matrix.setTextSize(1);         matrix.setTextWrap(false);         matrix.setTextColor(LED_ON);         matrix.setRotation(1);                  // Clear and draw         matrix.clear();         matrix.setCursor(xPos, 0);        // matrix.setCursor(0,0); ==> ไม่วิ่ง         matrix.print("10Pro5");           // ข้อความที่ต้องการให้วิ่ง         matrix.writeDisplay();                  // Move position for next update         xPos--;         if (xPos <= -55) {  xPos = 7;   }   // Reset position            needsUpdate = false;                 } // end if                }     // end void          ////////////////////////////////////////////////////////////////  void  msg_MENU() {         matrix.setTextSize(1);   matrix.setTextWrap(false);  // we dont want text to wrap so it scrolls nicely   matrix.setTextColor(LED_ON);   matrix.setRotation(1);   for (int8_t x=7; x>=-55; x--) {   // ทำให้ข้อความวิ่ง   (int8_t x=7; x>=-36; x--)     matrix.clear();     matrix.setCursor(x,0);        // matrix.setCursor(0,0); ==> ไม่วิ่ง     matrix.print("MENU");           // ข้อความที่ต้องการให้วิ่ง     matrix.writeDisplay();     delay(40);   }   matrix.setRotation(0);  }  ////////////////////////////////////////////////////////////////  void  readport_matrix() {     while(1){         readport();                     while ( sw1() == 0) { for (int x=1; x<=3; x++){            Serial.println("P1= " + String(port1)+"  "+"P2= " + String(port2)+"  "+"P3= " + String(port3)+"  " );        msg2();        delay(50);                 } //end for           }//end while                 while ( sw2() == 0) { for (int x=1; x <=3; x++){   //(int x=1; x >=1; x++)           Serial.println("P3= " + String(port3)+"  "+"P4= " + String(port4) );        msg3();        delay(50);              } //end for            }//end while                 } //end while1 }  //////////////////////////////////////////////////////////////

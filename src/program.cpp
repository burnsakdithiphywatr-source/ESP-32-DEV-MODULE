void Line_R_backstop()       //เลี้ยขวา  90 องศา ใช้เอนโค้ดเดอร์และเข็มทิศ   
 {
  linestop();
  //RR_encoder(); 
  turncompass_RR(67);   //65
  black_stop();
  ao();
  
 }


void Line_L_backstop()       //เลี้ยขวา  90 องศา ใช้เอนโค้ดเดอร์และเข็มทิศ 
 {
  linestop();
  //LL_encoder();
  turncompass_LL(70); //เลี้ยวซ้ายโดยใช้เข็มทิศ
  black_stop();
  ao();
  
 }

///////////////////////////////////////////////////////
void program4()       //เลี้ยขวา  90 องศา ใช้เอนโค้ดเดอร์และเข็มทิศ   ***No Work
 {
  ao(); ao();
/*run_encoder(650);  //2 หมา 550  ,650 พอดี
 linestop();
 turn_RR_compass(330); // เลี้ยวขวา 
 black_stop();
 run_encoder(630); //ตรง
 //linestop();
   //ao();
    */

    

   /// sensor สี

   ///////////////

   // TEST ////
/*

 black_stop();  ao();

 run_encoder_ranad(45,770);   //ข้ามลูกระนาด run_encoder_ranad(speed,encoder);  //ข้ามลูกระนาด
 ao();

*/

/*
 runfd(50,51); 

 delay(2000);

*/

//////////////////// ระยะของ encoder /////////////////////////////

// run_encoder2(200); = 1เเผ่นครึ่ง

// run_encoder2(250); = 2เเผ่น

// run_encoder2(500); = 2ครึ่งเเผ่น

// run_encoder2(550); = 3เเผ่น

// run_encoder2(800); = 3ครึ่งเเผ่น

// run_encoder2(850); = 4เเผ่น

////// program ///////





 run_blue();

 run_green();

 run_red();

 run_yellow();

 comeback();
 
 
 
}

////////////////////////////////////////////////////////////
void program5()  
{ 
  ao(); 
 // run_encoder_ranad(60,800);
  //linestop();
  //color_blue();
  //run_encoder3(60,400);  //่ถอยหลังตั้งตรงดี
  //run_green();
  //run_encoder_headingPID(60,500);
   // testStraightNoPID(60,500);    // For test motor
  for(int x=1; x>=1; x++)
  { //sw3();
    //handleShortPress();
    
    if (sw3()) {
    runProgramOnce();   // สั่งงานทันที
  }
   // handleShortPress();  // for test switch sw3
   //Serial.println(sw3());
   //Serial.print(sw3());
   delay(20);
  }
  ao(); 
  //turncompass_RR(70);   //good  ok
     //linestop();
}
///////////////////////////////////////////////////////////


void run_green()        //วิ่งไปสีเขียว
{
  ao();
 goback_encoder(150);
 turncompass_RR(65);
 black_stop();  ao();
 linestop();
 delay(1000);
 black_stop();  ao();
 run_encoder2(20);
 ao();
 turncompass_RR(65);
 run_encoder2(200);
 turncompass_LL(65);
 black_stop();  ao();
 run_encoder3(60,200);
 turncompass_LL(65);
 run_encoder2(170);
 turncompass_RR(65);
 black_stop();  ao();
 run_encoder_ranad(40,770);
 run_encoder3(60,100);
 turncompass_RR(65);
 run_encoder2(250);
 turncompass_RR(65);
 black_stop();  ao();
 run_encoder3(60,100);
 turncompass_LL(65);
 black_stop();  ao();
 color_green();
 


}
////////////////////////////////////////////////////////////

void run_red()        //วิ่งไปสีแดง
{

 black_stop();
 run_encoder2(20);
 turncompass_LL(65);
 black_stop();
 run_encoder3(50,200);
 turncompass_RR(65);
 run_encoder3(50,200);
 turncompass_LL(65);
 black_stop();
 run_encoder3(50,100);
 turncompass_LL(65);
 black_stop();
 black_stop();
 ao();
 linestop();
 delay(1000);
 black_stop(); 
 run_encoder2(20);          
 turncompass_LL(65);
 black_stop();
 run_encoder3(50,150);
 turncompass_RR(65);
 black_stop();
 run_encoder2(550);
 turncompass_LL(65);
 black_stop();
 run_encoder2(500);
 run_encoder_ranad(40,770);
 run_encoder3(60,50);
 turncompass_RR(65);
 color_red();

 
}

//============================================================

void run_yellow()        //วิ่งไปสีเหลือง
{
/*
 run_encoder2(600);
 ao();
 RR_encoder();
 ao();
*/

  black_stop();
 run_encoder2(20); 
 turncompass_RR(65);
 black_stop();
 linestop();
 delay(1000);
 black_stop();
 run_encoder2(20);
 turncompass_LL(65);
 black_stop();
 run_encoder2(260);
 turncompass_LL(65);
 black_stop();
 run_encoder3(60,150);
 turncompass_LL(65);
 run_encoder3(60,100);
 turncompass_LL(65);
 black_stop();
 color_yellow();



}

//============================================================

void run_blue()        //วิ่งไปสีน้ำเงิน
{
/*
 run_encoder2(600);
 ao();
 RR_encoder();
 ao();
*/
 run_encoder3(50,400);
 turncompass_RR(65);
 black_stop(); ao();
 run_encoder2(250);
 delay(1000);
 run_encoder3(50,100);
 turncompass_RR(65);
 black_stop(); ao();
 run_encoder2(250);
 turncompass_RR(65);
 black_stop(); ao();
 run_encoder2(500);
 run_encoder_ranad(40,770);
 run_encoder3(50,80);
 turncompass_LL(65);
 run_encoder2(170);
 turncompass_RR(65);
 black_stop(); ao();
 run_encoder3(50,200);
 turncompass_RR(65);
 black_stop(); ao();
 color_blue();

}
///===========================================================

void sybau() {
  readport();

  if (port1 >= ref1 && port2 >= ref1) {
    Serial.println("No nigga found");
    } else if (port1 < ref1 && port2 < ref1) {
      Serial.println("nigga found"); 
      }
  delay(100);  // Small delay to make output readable
  }

////////////////////////////////////////////////////////////////
void comeback() // after color_yellow
{
 black_stop();
 run_encoder2(20);
 turncompass_LL(65);
 black_stop();
 run_encoder2(250);
 turncompass_RR(65);
 black_stop();
 run_encoder3(60,200);
 turncompass_LL(65);
 run_encoder2(250);
 turncompass_RR(65);
 black_stop();
 run_encoder_ranad(40,760);
 turncompass_RR(65);
 linestop();

}
 

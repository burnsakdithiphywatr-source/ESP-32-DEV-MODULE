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
  turncompass_LL(70);  //เลี้ยวซ้ายโดยใช้เข็มทิศ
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


 run_encoder2(800);  //2 block
 //ao();
 
 Line_R_backstop();
 //ao();
 
 run_encoder2(500);
 //ao(); 
 
 Line_R_backstop();
 ///ao();

 run_encoder2(200); 
 //ao();
 
 Line_R_backstop();
 
 run_encoder2(200); 
 
 Line_L_backstop();
 
 linestop();

 goback_encoder(50);
 
 wang1();// สีเขียว
 
 goback_encoder(150);
 
 turncompass_LL(70);
 
 black_stop();  ao();
 
 //run_encoder2(850); 
 
 run_encoder_ranad(40,770);   //ข้ามลูกระนาด run_encoder_ranad(speed,encoder);  //ข้ามลูกระนาด
 ao();

 
}

////////////////////////////////////////////////////////////
void program5()  
{ 
  ao(); 
  run_green();
  ao(); 
}
///////////////////////////////////////////////////////////

void run_green()        //วิ่งไปสีเขียว
{
  ao();
 run_encoder3(60,600);
 turncompass_RR(70);
 black_stop();
 run_encoder3(60,400);
 turncompass_RR(70);
 black_stop();
   run_encoder3(60,200);
   turncompass_RR(70);
   black_stop();
      run_encoder3(60,250);
      turncompass_LL(70);
      black_stop();
      run_encoder2(280);   //run_encoder2 ใส่ได้เฉพาะระยะ
      ao();
      turncompass_LL(70);
      black_stop();
      run_encoder_ranad(40,770);  //ข้ามลูกระนาด run_encoder_ranad(speed,encoder);  //ข้ามลูกระนาด
      ao();
}

////////////////////////////////////////////////////////////

void run_red()        //วิ่งไปสีแดง
{
 run_encoder2(600);
 ao();
 RR_encoder();
 ao();
}

//============================================================

void run_yellow()        //วิ่งไปสีเหลือง
{
 run_encoder2(600);
 ao();
 RR_encoder();
 ao();
}

//============================================================

void run_blue()        //วิ่งไปสีน้ำเงิน
{
 run_encoder2(600);
 ao();
 RR_encoder();
 ao();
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
       //เลี้ยขวา  90 องศา ใช้เอนโค้ดเดอร์และเข็มทิศ     {   linestop();   //RR_encoder();    turncompass_RR(67);   //65   black_stop();   ao();     }   void Line_L_backstop()       //เลี้ยขวา  90 องศา ใช้เอนโค้ดเดอร์และเข็มทิศ   {   linestop();   //LL_encoder();   turncompass_LL(70);  //เลี้ยวซ้ายโดยใช้เข็มทิศ   black_stop();   ao();     }  /////////////////////////////////////////////////////// void program4()       //เลี้ยขวา  90 องศา ใช้เอนโค้ดเดอร์และเข็มทิศ   ***No Work  {   ao(); ao(); /*run_encoder(650);  //2 หมา 550  ,650 พอดี  linestop();  turn_RR_compass(330); // เลี้ยวขวา   black_stop();  run_encoder(630); //ตรง  //linestop();    //ao();     */           /// sensor สี     ///////////////     // TEST //// /*   black_stop();  ao();   run_encoder_ranad(45,770);   //ข้ามลูกระนาด run_encoder_ranad(speed,encoder);  //ข้ามลูกระนาด  ao();  */  /*  runfd(50,51);    delay(2000);  */    run_encoder2(800);  //2 block  //ao();    Line_R_backstop();  //ao();    run_encoder2(500);  //ao();     Line_R_backstop();  ///ao();   run_encoder2(200);   //ao();    Line_R_backstop();    run_encoder2(200);     Line_L_backstop();    linestop();   goback_encoder(50);    wang1();// สีเขียว    goback_encoder(150);    turncompass_LL(70);    black_stop();  ao();    //run_encoder2(850);     run_encoder_ranad(40,770);   //ข้ามลูกระนาด run_encoder_ranad(speed,encoder);  //ข้ามลูกระนาด  ao();               /*  turncompass_RR(69);    linestop();    turncompass_RR(69);  ao();    color_blue();          // สีฟ้า    goback_encoder(150);    turncompass_RR(67);    black_stop();  ao();    Line_R_backstop();    Line_R_backstop();    run_encoder2(300);    turncompass_LL(70);   black_stop();  ao();   Line_R_backstop();   color_red();            // สีเเดง   black_stop();  ao();   turncompass_RR(67);   black_stop();  ao();   color_yellow();          // สีเหลือง   black_stop();  ao();   turncompass_LL(70);   black_stop();  ao();   run_encoder2(300);   turncompass_RR(67);   black_stop();  ao();   linestop();   turncompass_RR(67);   Line_L_backstop();   Line_L_backstop();   run_encoder2(600);   turncompass_RR(67);   run_encoder_ranad(40,600);   //ข้ามลูกระนาด run_encoder_ranad(speed,encoder);  //ข้ามลูกระนาด   linestop();   turncompass_RR(67);    Line_R_backstop();   Line_L_backstop();   Line_L_backstop();   Line_L_backstop();   linestop();  */  }  //////////////////////////////////////////////////////////// void program5()   {    ao();   // run_encoder_ranad(60,800);   //linestop();   //color_blue();   //run_encoder3(60,400);  //่ถอยหลังตั้งตรงดี   run_green();   //run_encoder_headingPID(60,500);    // testStraightNoPID(60,500);    // For test motor   ao();    //turncompass_RR(70);   //good  ok      //linestop(); } ///////////////////////////////////////////////////////////   void run_green()        //วิ่งไปสีเขียว {   ao();  run_encoder3(60,600);  turncompass_RR(70);  black_stop();  run_encoder3(60,400);  turncompass_RR(70);  black_stop();    run_encoder3(60,200);    turncompass_RR(70);    black_stop();       run_encoder3(60,250);       turncompass_LL(70);       black_stop();       run_encoder2(280);   //run_encoder2 ใส่ได้เฉพาะระยะ       ao();       turncompass_LL(70);       black_stop();       run_encoder_ranad(40,770);  //ข้ามลูกระนาด run_encoder_ranad(speed,encoder);  //ข้ามลูกระนาด       ao(); }  ////////////////////////////////////////////////////////////  void run_red()        //วิ่งไปสีแดง {   run_encoder2(600);  ao();  RR_encoder();  ao();   }  //============================================================  void run_yellow()        //วิ่งไปสีเหลือง {   run_encoder2(600);  ao();  RR_encoder();  ao();   }  //============================================================  void run_blue()        //วิ่งไปสีน้ำเงิน {   run_encoder2(600);  ao();  RR_encoder();  ao();   } ///===========================================================  void sybau() {   readport();    if (port1 >= ref1 && port2 >= ref1) {     Serial.println("No nigga found");     } else if (port1 < ref1 && port2 < ref1) {       Serial.println("nigga found");        }   delay(100);  // Small delay to make output readable   }       

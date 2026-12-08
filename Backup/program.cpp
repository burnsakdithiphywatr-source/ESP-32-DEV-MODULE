#include "robot.h"

void Line_R_backstop()
 {
  linestop();

  turncompass_RR(90);
  black_stop();
  ao();

 }


void Line_L_backstop()
 {
  linestop();

  turncompass_LL(90);
  black_stop();
  ao();

 }


void program4()
 {
  ao(); ao();


 run_encoder2(800);


 Line_R_backstop();


 run_encoder2(500);


 Line_R_backstop();


 run_encoder2(200);


 Line_R_backstop();

 run_encoder2(200);

 Line_L_backstop();

 linestop();

 goback_encoder(50);

 wang1();

 goback_encoder(150);

 turncompass_LL(90);

 black_stop();  ao();


 run_encoder_ranad(40,770);
 ao();


}


void program5()
{
  ao();
  run_green();
  ao();
}


void run_green()
{
  ao();
 run_encoder3(60,600);
 turncompass_RR(90);
 black_stop();
 run_encoder3(60,400);
 turncompass_RR(90);
 black_stop();
   run_encoder3(60,200);
   turncompass_RR(90);
   black_stop();
      run_encoder3(60,250);
      turncompass_LL(90);
      black_stop();
      run_encoder2(280);
      ao();
      turncompass_LL(90);
      black_stop();
      run_encoder_ranad(40,770);
      ao();
}


void run_red()
{
 run_encoder2(600);
 ao();
 RR_encoder();
 ao();
}


void run_yellow()
{
 run_encoder2(600);
 ao();
 RR_encoder();
 ao();
}


void run_blue()
{
 run_encoder2(600);
 ao();
 RR_encoder();
 ao();
}

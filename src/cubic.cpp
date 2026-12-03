#include "robot.h"

void  wang1()
 {
    ikb.servo(1,10);  delay(100);
    ikb.servo(1,75);  delay(1500);
    ikb.servo(1,10);  delay(80);


 }


void  wang2()
 {
    ikb.servo(1,15);  delay(100);
    ikb.servo(1,5);  delay(300);
    ikb.servo(1,15);  delay(100);


 }


void  comback_start()
 {

      while (1)
      {
        readport();


              if ( (port1 >= 800) && (port2 >=800) ) {
                  runfd(45, 46);


              } else if (  (port1 < 800) && (port2 < 800)  )
                  {

                  MOTOR(1, 2, 0); MOTOR(2, 2, 0);
                  MOTOR(1, 2, 50); MOTOR(2, 2, 50);
                  delay(50);
                  break;
                   }
      }

    run_encoder(150);

    goback_encoder( 180);
    LL_encoder();
    black_stop();  run_encoder(50);

    LL_encoder();


 }

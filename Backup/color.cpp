#include "robot.h"

void black_Line(int action) {
   ao();

    while (1) {
        readport();


        if (port1 > ref1 && port2 > ref2) {
            runfd(45, 47);


        } else if (port1 < ref1 && port2 < ref2)  {

            MOTOR(1, 1, 0); MOTOR(2, 1, 0);
            MOTOR(1, 2, 60); MOTOR(2, 2, 51);
            delay(50);
            break;
        }

    }

      ao();
      if (action ==1) {

        run_encoder2(100);
       } else if (action ==2) {

         goback_encoder(100);
         } else if (action == 3) {

          RR_encoder();
          } else if (action == 4) {

            LL_encoder();
            }


    delay(100);
      wang1();
      ao();

}


void color_green() {
   ao();

    while (1) {
        readport();


        if (port1 >= ref1 && port2 >= ref2) {
            runfd(30, 30);


        } else if (port1 < ref1 && port2 < ref2)  {

            MOTOR(1, 1, 0); MOTOR(2, 1, 0);
            MOTOR(1, 2, 50); MOTOR(2, 2, 40);
            delay(50);
            break;
        }

    }

      ao();
      goback_encoder(130);


    delay(100);
      wang1();
      ao();

}


void color_red() {
   ao();
    while (1) {
        readport();


        if (port1 >= ref1 && port2 >= ref2) {
            runfd(30, 30);


        } else if (port1 < ref1 && port2 < ref2)  {

            MOTOR(1, 1, 0); MOTOR(2, 1, 0);
            MOTOR(1, 2, 50); MOTOR(2, 2, 40);
            delay(50);
            break;
        }

    }

      ao();
      goback_encoder( 130);


    delay(100);
     wang1();
      ao();


}

void color_yellow() {

   ao();
    while (1) {
        readport();


        if (port1 >= ref1 && port2 >= ref2) {
            runfd(30, 30);


        } else if (port1 < ref1 && port2 < ref2)  {

            MOTOR(1, 1, 0); MOTOR(2, 1, 0);
            MOTOR(1, 2, 50); MOTOR(2, 2, 40);
            delay(50);
            break;
        }

    }

      ao();
      goback_encoder( 130);


    delay(100);
     wang1();
      ao();


}


void color_blue() {
   ao();

    while (1) {
        readport();


        if (port1 >= ref1 && port2 >= ref2) {
            runfd(30, 30);


        } else if (port1 < ref1 && port2 < ref2)  {

            ao();
            MOTOR(1, 1, 0); MOTOR(2, 1, 0);
            MOTOR(1, 2, 50); MOTOR(2, 2, 40);
            delay(30);
            break;
        }

    }

      ao();


      goback_encoder( 20);


     wang1();
      ao();


}

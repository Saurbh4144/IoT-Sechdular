#include "Declare.h"

int KeyHit(void) {
     int keyval = KEY_NONE;
//    int lncnt;
    #define _dly   20
	 static uint8_t prev_1 = 0;
    static uint8_t prev_2 = 0;
    static uint8_t prev_3 = 0;
    static uint8_t prev_4 = 0;

	
    if (KEY_1 == 1 && prev_1 == 0) {
			  delay_ms(_dly);
            if (KEY_1 == 1) {
							 
                keyval = KEY_UP;
							  printf("key pressed %d\n",keyval);
							
            }
        }
		  prev_1 = KEY_1;

    if (KEY_2 == 1 && prev_2 == 0) {
			  delay_ms(_dly);
             if (KEY_2 == 1) {
							   
                 keyval = KEY_DOWN;
							  printf("key pressed %d\n", keyval);
               
            }
        }
		  prev_2 = KEY_2;

   if (KEY_3 == 1&& prev_3 == 0) {
			  delay_ms(_dly);
            if (KEY_3 == 1) {                              //ESC
						
                keyval = KEY_ESC;
							printf("key pressed %d\n", keyval);
             
            }
        }
	   prev_3 = KEY_3;

   if (KEY_4 == 1&& prev_4 == 0) {
			  delay_ms(_dly);
            if (KEY_4 == 1) {                              //ENTER
							                         
							  keyval = KEY_ENTER;
							printf("key pressed %d\n", keyval);
            }
        }
	   prev_4 = KEY_4;
    return keyval;
}









//int KeyHit(void) {
//    int keyval = KEY_NONE;
//    //int lncnt;
//    #define _dly   20
//    if (KEY_1 == 1) {
//			  delay_ms(_dly);
//            if (KEY_1 == 1) {
//							  while (KEY_1 == 1);
//                keyval = KEY_UP;
//							  printf("key =%d\n",keyval);
//            }
//        }

//    if (KEY_2 == 1) {
//			  delay_ms(_dly);
//            if (KEY_2 == 1) {
//							while (KEY_2 == 1);
//                keyval = KEY_DOWN;
//							printf("key = %d\n", keyval);
//               
//            }
//        }

//   if (KEY_3 == 1) {
//			  delay_ms(_dly);
//            if (KEY_3 == 1) {                              //ESC
//							while (KEY_3 == 1);
//                keyval = KEY_ESC;
//							printf("key = %d\n", keyval);
//               
//            }
//        }

//   if (KEY_4 == 1) {
//			  delay_ms(_dly);
//            if (KEY_4 == 1) {
//							while (KEY_4 == 1);                          //ENTER
//                keyval = KEY_ENTER;
//							printf("key = %d\n", keyval);
//               
//            }
//        }
//    return keyval;
//}

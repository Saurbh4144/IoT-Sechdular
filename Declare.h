/****************************************************************************************
PROJECT			:	GLMS
FILE				:	Declare.h
DESCRIPTION	: Contains declaration of the variables used in the program
****************************************************************************************/

#ifdef DECLARE
	#define EXTERN
#else // else #ifdef DECLARE
	#define EXTERN extern
#endif // end #ifdef DECLARE	
	
#define  bit   unsigned char
/****************************************************************************************
Header Files Used In This Project
****************************************************************************************/	
#include "stdio.h"
#include "NuMicro.h"
//#include "usbh_lib.h"
//#include "usbh_hid.h"
//#include "usbh_hid_kbd.h"
//#include "ff.h"
//#include "diskio.h"
#include <string.h>
#include <stdlib.h>
#include <stdint.h>
#include <time.h>	
#include <math.h>				// definitions and declarations for math library
#include <ctype.h>			// defines macros for character classification/conversion.

#include "Function.h"
#include "spi_lcd.h"
#include "I2C.h"
#include "fonts.h"

/******************************************************************************
 Port line assignment 
******************************************************************************/
// UART_0
#define UART0_RX       PB12   // Rxd    44
#define UART0_TX       PB13   // Txd    43

#define UART1_RX       PB2   // Rxd     4
#define UART1_TX       PB3   // Txd     3

#define UART2_RX       PB0   // Rxd     6
#define UART2_TX       PB1   // Txd     5

// PWR_KEY QUECTEL  ON / OFF
#define PWR_VBAT_MOD   PB4  //          2
#define PWR_MODEM      PA11 //          7        
// RST_KEY QUECTEL
#define RST_MODEM      PA10 //          8

// I2C_0
#define SDA       PC0 //PB4        32
#define SCL       PC1 //PB5        31

//// SPI_FLASH
#define SPI0_MOSI      PA0 //PA10   //PA8    // 22
#define SPI0_MISO      PA1 //PA9    // 16       21
#define SPI0_SCKL      PA2 //PA11   //PA10   // 20
#define SPI0_CS        PA3 //PA8    //PA11   // 19

// SPI_GLCD         
#define GLCD_SDA       PA4    // 18
#define GLCD_SCL       PA5    // 17
#define GLCD_AO        PA6    // 16
#define GLCD_CS        PA7    // 15
#define GLCD_BKL       PF5    // 11

//  KEYPAD
#define KEY_1          PA12    // 33 //UP
#define KEY_2          PA13    // 34 //DOWN 
#define KEY_3          PA14    // 35 //ESC
#define KEY_4          PA15    // 36 //ENTER

// Buzzer
#define Buzz           PF4 //PE3   // 12

// Adc Pin For Battery Voltage Reading
#define SENSE_ADC_1    PB5 //PB7//PB4 //PE3   // 1

// Adc Pin For Pressure Sensor Liquid 
#define SENSE_ADC_2    PB6                  // 48

// Adc Pin For Any ADC Sensor 
#define SENSE_ADC_3    PB7                  // 47

// Solnoid Valve
#define SOL_INLET      PC4//PA14            // 28
#define SOL_OUTLET     PC5//PA15            // 27

#define SPI_CLK_FREQ    2000000 //10000000
#define SPI_FLASH_PORT  SPI0
/*****************************END Port line assignment ************************************************/

/****************************************************************************************
Global Variables 
****************************************************************************************/ 

//EXTERN char uchHardSetMobNo[10+1];
//EXTERN unsigned char uchInstSimMobNo[10+1];
	 
/*****************************END Global Variables ************************************************/

/****************************************************************************************
CONSTANTS - General Definitions
****************************************************************************************/

#define  RV_NONE           0
#define  RV_ESC            3
#define  RV_ENT            4
#define  RV_MENU           5

#define  RET_SUCCESS       0

#define  RV_SUCCESS        1
#define  RV_EXIT           2
#define  NORMAL            0
#define  REVERSE           1
#define  CLEAR             1
#define  CLEAR_RM          2
#define  REV_12x8          4

#define  KEY_NONE          0
#define  KEY_UP            1
#define  KEY_DOWN          2
#define  KEY_ENTER         3
#define  KEY_ESC           4
/*****************************END CONSTANTS - General Definitions ************************************************/

 
/****************************************************************************************
  FLASH , EEPROM LOC and Definations
****************************************************************************************/
#define  _Loc_Shift_Start    8000 //0x4000
#define  _Loc_Shift_End      8004 //0x4004
#define  _Loc_On_Time        8008 //0x4008
#define  _Loc_Off_Time       8012 //0x4016
#define  _Loc_Sechd_Day      8016 //0x4020


/*************************************************************************************
globals for entire function
************************************************************************************/
EXTERN volatile uint8_t sec ;
EXTERN volatile uint8_t min ;
EXTERN volatile uint8_t hour ;
EXTERN volatile uint8_t day, date, month, year;
static uint8_t luchPrevsec=0;
static uint8_t isOn = 1;
EXTERN volatile uint8_t i;///////////////////////ALL THE FOR LOOPS///////////////////////
EXTERN volatile uint8_t key;//////////////////////////////READ THE VALUE OF KEYHIT/////////////////////////////
EXTERN volatile uint8_t selected;  
EXTERN volatile uint8_t start , end ; //////////////////to read and SAVE THE VALUE OF SHIFT START AND END TIME//////////////////////// 
EXTERN volatile uint8_t dayvalu; //////////////////to read and SAVE THE VALUE OF SECHDULE DAYS ////////////////////////
EXTERN volatile uint32_t onTime;//////////////////to read and SAVE THE VALUE OF ON TIME////////////////////////
EXTERN volatile uint32_t offTime;//////////////////to read and SAVE THE VALUE OF OFF TIME ////////////////////////
EXTERN volatile uint32_t downCounter ; 
EXTERN volatile uint32_t downCounterReset; 


/*****************************END FLASH , EEPROM LOC and Definations ************************************************/

/****************************************************************************************
                        Structure
****************************************************************************************/
/*----------------------------------------------------------------------*/
/* DEFINE THE SHIFTS                                                    */
/*----------------------------------------------------------------------*/
 struct Shift{
    uint16_t starttime; 
    uint16_t endtime; 
	  char Shifts[20];
 };
  EXTERN struct Shift S1;
	EXTERN struct Shift S2;
	EXTERN struct Shift S3;
 
 ////////////////////////////////////////////
  struct Sechdule{
	  char Days[20];
		uint16_t dayval;
 };
  EXTERN struct Sechdule D1;
	EXTERN struct Sechdule D2;
	EXTERN struct Sechdule D3;
  EXTERN struct Sechdule D4;
  EXTERN struct Sechdule D5;
  EXTERN struct Sechdule D6;
/*****************************END STRUCTURES ************************************************/
                            


/****************************************************************************************
                        Duplicate Structure
****************************************************************************************/

/*****************************END Duplicate STRUCTURES ************************************************/












/****************************************************************************************
FILE				:	Hardware.c
DESCRIPTION	: This file contains all the hardware routines 
****************************************************************************************/
#include "Declare.h"

/****************************************************************************************
	FUNCTION		:	void delay_us(unsigned long us_count)
	DESCRIPTION	:	This function Provide delay in us
****************************************************************************************/
void delay_usec(unsigned long us_count)
{  
	CLK_SysTickDelay(us_count);
} 

/****************************************************************************************
	FUNCTION		:	void delay_ms(unsigned int ms_count)
	DESCRIPTION	:	This function Provide delay in ms
****************************************************************************************/
void delay_ms(unsigned int ms_count)
{
	unsigned int count;
	for(count = 0; count <=ms_count; count++)
		CLK_SysTickDelay(1000);

}

/****************************************************************************************
	FUNCTION		:	void delay_ms(unsigned int ms_count)
	DESCRIPTION	:	This function Provide delay in us
****************************************************************************************/
void delay_sec(unsigned char sec_count)
 {
	unsigned int count;
	unsigned int Sec; 
	Sec = sec_count * 1000; 
	for(count = 0; count <=Sec; count++)
		CLK_SysTickDelay(1000);

} // end void delay_sec(unsigned char sec_count)

/****************************************************************************************
	FUNCTION		:	void BeepOnKeyPress( )
	DESCRIPTION	:	
****************************************************************************************/
void BeepInMsec(unsigned int pBeepTime)
{
	unsigned long long  lluBeepMsec = 0;
	   lluBeepMsec = 1000 * pBeepTime;
	   //BUZZER_ON
	   delay_usec(lluBeepMsec);
     //delay_ms(MsSecs);
	   //BUZZER_OFF
} // end void delay_sec(unsigned char sec_count)



/********************************************************************************************
	FUNCTION		:	void InitPorts(void)  //  GPIO_MODE_OUTPUT GPIO_MODE_QUASI  GPIO_MODE_INPUT
	DESCRIPTION	:	This function define port functionality Either input, output or bidirectional
*********************************************************************************************/
void InitPorts(void)
{  
	  GPIO_SetMode(PB, BIT12, GPIO_MODE_INPUT);  // UART0_RX
    GPIO_SetMode(PB, BIT13, GPIO_MODE_OUTPUT); // UART0_TX
    GPIO_SetMode(PB, BIT2, GPIO_MODE_QUASI);  // UART1_RX
	
/********************** SPI DISPLAY *************************/
	  GPIO_SetMode(PA, BIT4, GPIO_MODE_QUASI);   // GLCD_SCL
    GPIO_SetMode(PA, BIT5, GPIO_MODE_OUTPUT);  // GLCD_AO  
	  GPIO_SetMode(PA, BIT6, GPIO_MODE_OUTPUT);  // GLCD_SDA   
    GPIO_SetMode(PA, BIT7, GPIO_MODE_OUTPUT);  // GLCD_CS  
    GPIO_SetMode(PF, BIT5, GPIO_MODE_OUTPUT);  // GLCD_BKL  	
/********************** KEYPAD *************************/
   GPIO_SetMode(PA, (BIT12 |BIT13 | BIT14 | BIT15), GPIO_MODE_INPUT);//up down enter esc

/********************** BUZZER *************************/
	GPIO_SetMode(PF, BIT4, GPIO_MODE_OUTPUT);// buzzer
	Buzz=0;
 
	KEY_1 = 0;
	KEY_2 = 0;
	KEY_3 = 0;
	KEY_4 = 0;
} //end void InitPorts(void)	

/****************************************************************************************
	FUNCTION		:	void float_to_ascii(float n,char* str,int digit)  
	DESCRIPTION	:	
****************************************************************************************/  
void float_to_ascii(float n,char* str,int digit)
{
	int i;
	unsigned long int ipart;
	float fpart;
	ipart = (unsigned long int)n;
	fpart = n-(float)ipart;
	i=digit-1;
	while (ipart) 
		{
        str[i--] = (ipart % 10) + '0';
        ipart = ipart / 10;
    }
	while(i>=0){str[i--]='0';}	
	fpart = fpart*100;
	str[digit]='.';
	str[digit+1]=(int)fpart/10+'0';
	str[digit+2]=(int)fpart%10+'0';
}

/****************************************************************************************
	FUNCTION		:	void float_to_ascii(float n,char* str,int digit)  
	DESCRIPTION	:	
****************************************************************************************/  
void float_to_asciiDecimalExtented(double n,char* str,int digit,int DecmialDigit)
{
	int i;
	unsigned long long ipart;
	double fpart;
	ipart = (unsigned long long)n;
	fpart = n-(double)ipart;
	i=digit-1;
	while (ipart) 
		{
        str[i--] = (ipart % 10) + '0';
        ipart = ipart / 10;
    }
	while(i>=0){str[i--]='0';}	
	
	str[digit]='.';
	
	if(DecmialDigit == 2)
	{ fpart = fpart*100;
		str[digit+1]=(int)fpart/10+'0';
		str[digit+2]=(int)fpart%10+'0';		
	}
	else if(DecmialDigit == 3)
	{ fpart = fpart*1000;
		str[digit+1]=((int)fpart/100) % 10+'0';
		str[digit+2]=((int)fpart /10) % 10+'0';	
    str[digit+3]=(int)fpart%10+'0';			
	}
		else if(DecmialDigit == 4)
	{ fpart = fpart*10000;
		str[digit+1]=((int)fpart/1000) % 10+'0';
		str[digit+2]=((int)fpart /100) % 10+'0';
    str[digit+3]=((int)fpart /10) % 10+'0';			
    str[digit+4]=(int)fpart%10+'0';			
	}
	else if(DecmialDigit == 5)
	{ fpart = fpart*100000;
		str[digit+1]=((int)fpart/10000) % 10+'0';
		str[digit+2]=((int)fpart /1000) % 10+'0';
    str[digit+3]=((int)fpart /100) % 10+'0';
    str[digit+4]=((int)fpart /10) % 10+'0';			
    str[digit+5]=(int)fpart%10+'0';			
	}
		else if(DecmialDigit == 6)
	{ fpart = fpart*1000000;
		str[digit+1]=((int)fpart/100000) % 10+'0';
		str[digit+2]=((int)fpart /10000) % 10+'0';
    str[digit+3]=((int)fpart /1000) % 10+'0';
    str[digit+4]=((int)fpart /100) % 10+'0';	
    str[digit+5]=((int)fpart /10) % 10+'0';		
    str[digit+6]=(int)fpart%10+'0';				
	}
} // void float_to_asciiDecimalExtented(double n,char* str,int digit,int DecmialDigit)

/****************************************************************************************
	FUNCTION		:	void intToAscii(int number)  
	DESCRIPTION	:	
****************************************************************************************/ 
void intToAscii(unsigned long long number,char* str, unsigned char pLen) 
{	
	int i;
  unsigned long long llnNo;
  llnNo = number;	
	i=pLen-1;
	while (llnNo) 
		{
        str[i--] = (llnNo % 10) + '0';
        llnNo = llnNo / 10;
    }
	while(i>=0){str[i--]='0';}   
	
}	// end void intToAscii(int number)

/****************************************************************************************
	FUNCTION		:	void SoftwareReset(void)
	DESCRIPTION	:	This function Reset all connected Peripherals and CPU Core
****************************************************************************************/
void SoftwareReset(void)
{
	  //SYS->RSTSTS = SYS_RSTSTS_PINRF_Pos;
    //SYS->RSTSTS = SYS_RSTSTS_SYSRF_Msk;  
    //SYS->IPRST0 = SYS_IPRST0_CPURST_Pos; //SYS_IPRST0_CPURST_Msk;    /* Let CPU reset. Will boot from APROM.       */
    /* This reset can bring up user application   */
    /* in APROM address 0x0.                      */
    /* Please make sure user application has been */
    /* programmed to APROM 0x0 at this time.      */
	  //SYS_IPRST0[1]
	  NVIC_SystemReset();
}
 


//void UART1_Init(void)
//{
//    /* Reset UART0 */
//    SYS_ResetModule(UART1_RST);

//    /* Configure UART0 and set UART1 baud rate */
//    //UART_Open(UART1, 115200);
//	  UART_Open(UART1, 9600);
//}

void UART2_Init(void)
{
    /* Reset UART2 */
    SYS_ResetModule(UART2_RST);

    /* Configure UART2 and set UART2 baud rate */
    UART_Open(UART2, 115200);
}

/****************************************************************************************
FUNCTION		:	unsigned char BcdToDec (unsigned char bcdByte)
DESCRIPTION	: 
****************************************************************************************/
unsigned char BcdToDec (unsigned char bcdByte)
{
	  return (((bcdByte & 0xF0) >> 4) * 10) + (bcdByte & 0x0F);
}	//unsigned char BcdToDec (unsigned char bcdByte)
		
	
/****************************************************************************************
FUNCTION		:	unsigned char DecimalToBCD (unsigned char decimalByte)
DESCRIPTION	: 
****************************************************************************************/
unsigned char DecimalToBCD (unsigned char decimalByte)
{
	  return (((decimalByte / 10) << 4) | (decimalByte % 10));
}//unsigned char DecimalToBCD (unsigned char decimalByte)


///****************************************************************************************
//	FUNCTION		:	void BeepOnKeyPress( )
//	DESCRIPTION	:	
//****************************************************************************************/
//void InitTimer2()
//{
//    //* Open Timer1 in periodic mode, enable interrupt and 1 interrupt ticks per second */
//    TIMER_Open(TIMER2, TIMER_PERIODIC_MODE, 1);
//    TIMER_EnableInt(TIMER2);

//    NVIC_EnableIRQ(TMR2_IRQn);

//    /* Start Timer0 ~ Timer3 counting */
//    TIMER_Start(TIMER2);
//}// end void initTimer0()

//void TMR2_IRQHandler(void)
//{    
//	  if(TIMER_GetIntFlag(TIMER2) == 1)
//    {
//			  vDispRTC_Time();                        // Must be on Timer/Interrupt
//        /* Clear Timer0 time-out interrupt flag */
//        TIMER_ClearIntFlag(TIMER2);

//		} // end if(TIMER_GetIntFlag(TIMER0) == 1)
//} // end void TMR0_IRQHandler(void)

void Timer0_Init(void) {
    
    TIMER_Open(TIMER0, TIMER_PERIODIC_MODE, 1);  // 1Hz = 1 second
    TIMER_EnableInt(TIMER0);
    NVIC_EnableIRQ(TMR0_IRQn);
	
    TIMER_Start(TIMER0);
}

void TMR0_IRQHandler(void) {
	  UpdateTime();
	  CountdownTimer();
    TIMER_ClearIntFlag(TIMER0);

}


/****************************************************************************************
	FUNCTION		:	void vIntEEPROM_Chk(void)
	DESCRIPTION	:	This function Test Internal EEPROM Working
****************************************************************************************/
//void vIntEEPROM_Chk(void)
//{ 
//	
//	downCounter = 321;
//	
//	FMC_Write(_Loc_Down_Time, downCounter);  
//	printf("downCounter_W %d\n",downCounter);
//	
//	downCounter = 765;
//	printf("downCounter_C %d\n",downCounter);
//	
//  downCounter = FMC_Read(_Loc_Down_Time);
//	printf("downCounter_R %d\n",downCounter);
//	
//} // End vIntEEPROM_Chk(void)
/****************************************************************************************
	FUNCTION		:	void vIntEEPROM_Chk(void)
	DESCRIPTION	:	This function Test Internal EEPROM Working
****************************************************************************************/
void Default_Set(void){
  
   hour=15;
	 min=45;
	 sec=0;
   day=4;
	 date=10;
	 month=7;
	 year=25;
    
	 onTime  = 300;   
   offTime = 600;   
   start   = 7;    
   end     = 15;  
   dayvalu = 6;

}
/****************************************************************************************
	FUNCTION		:	void InitDevices(void)
	DESCRIPTION	:	This function initialize all connected Devices
****************************************************************************************/
void InitDevices(void)
{ 
	  InitPorts();/* Initialize All Req Pins and Make Them I/O ans Quassi */	  
    /* Init UART0 for printf */
    UART0_Init();
	  printf("System Clock %d\n\n",SystemCoreClock);
	  I2C_init();
	  Timer0_Init();
	  lcd_initial();
	  Default_Set();
	  clear();
	  
//	  onTime = 347;
//	  offTime = 235;
//	  
//	  FMC_Write(_Loc_On_Time, onTime);
//    delay_ms(500);
//	
//	  FMC_Write(_Loc_Off_Time, offTime); 
//	
//	
//	  delay_ms(500);
//	  onTime = 556;
//	  offTime = 432;
//	  onTime  = FMC_Read(_Loc_On_Time);
//		printf("onTime = %d\n",onTime);
//		offTime = FMC_Read(_Loc_Off_Time);
//		printf("offTime = %d\n",offTime);
	 // vIntEEPROM_Chk();
} //end void InitDevices(void)	




#define DECLARE	
#include "Declare.h"

//////////////////////////////////////////////////////////////////////////////////////////
/*----------------------------------------------------------------------*/
/* check leap year                                                      */
/*----------------------------------------------------------------------*/

  bool isLeapYear(uint8_t y) {
    return (y % 4 == 0);
  }
//////////////////////////////////////////////////////////////////////////
	const uint8_t daysInMonth[] = {
    31, 28, 31, 30, 31, 30,
    31, 31, 30, 31, 30, 31
    };
		
const char* dayNames[] = {"", "Mon", "Tue", "Wed", "Thu", "Fri", "Sat", "Sun"};
/////////////////////////////////////////////////////////////////////////////////////////////
/*----------------------------------------------------------------------*/
/* UPDATE RTC CODE                                                      */
/*----------------------------------------------------------------------*/

	void UpdateTime(void) {
    sec++;
    if (sec >= 60) {
        sec = 0;
        min++;
        if (min >= 60) {
            min = 0;
            hour++;
            if (hour >= 24) {
                hour = 0;
							day++;
                if (day > 7)
                    day = 1;

                uint8_t dim = daysInMonth[month - 1];
                if (month == 2 && isLeapYear(year))
                    dim = 29;

                date++;
                if (date > dim) {
                    date = 1;
                    month++;
                    if (month > 12) {
                        month = 1;
                        year++; 
                    }
                }
            }
        }
    }
		
  }
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////	
	
	

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/*----------------------------------------------------------------------*/
/* display time and rtc                                                 */
/*----------------------------------------------------------------------*/
	void DisplayTimeAndCountdown(void)
{  
    // RTC display
    char Time[25];
    sprintf(Time, "%02d-%02d-%02d,%02d:%02d:%02d,%s",date, month, year, hour, min, sec,dayNames[day]);
    ReverseRow(7);
    Display5x7_S(Time, 7, 1, 1);
   
    // Countdown display
  
    int hundreds = (downCounter / 100) % 10;
    int tens     = (downCounter/ 10) % 10;
    int ones     = downCounter % 10;
    
    
    Display14x24(hundreds, 3, 42);  
    Display14x24(tens,     3, 57); 
    Display14x24(ones,     3, 72); 
}	
	
	
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////	
/*----------------------------------------------------------------------*/
/* COWNDOWN-TIMER CODE                                                  */
/*----------------------------------------------------------------------*/
	void CountdownTimer(void)
{
	if (day<=dayvalu && (hour>=start && hour<end))
  {
    if (sec!=luchPrevsec)
    {
       luchPrevsec = sec;
        if (downCounter > 0)
        {
            downCounter--;
				}
       else if(downCounter==0)
        {
					if (isOn)
					 {
					    task();
					    downCounter = offTime;
						  isOn=0;
					 }
					else
            {
                downCounter = onTime;
                isOn = 1;
            }
        }
    }
  }
}

//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

void task(void)
{      
     Buzz = 1;
     delay_ms(10); 
     Buzz = 0;  
}
///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/*----------------------------------------------------------------------*/
/* SAVING--CODE                                                  */
/*----------------------------------------------------------------------*/
void savingscreen(void){

    Display5x7_S("Saving Settings", 3, 24, 0);
    Display5x7_S("Please Wait....",4, 24, 0);
    delay_ms(300);

}
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/*----------------------------------------------------------------------*/
/* SECONDARY MENU ON ENTER                                              */
/*----------------------------------------------------------------------*/
void ShowSecondMenu(void)
{
    const char* menuItems[] = {
        "Set On Time",
        "Set Off Time",
        "Set Shift",
        "Schedule Days",
        "Device settings"
    };
    const uint8_t Count = sizeof(menuItems) / sizeof(menuItems[0]);
		selected=0;
		clear();
    while (1)
    {   

         Display5x7_S("MAIN MENU", 0, 24, 0);
         Display5x7_S("------------------------------------------------------------------------------", 1, 0, 0);


        for (i = 0; i < Count; i++)
        {
            Display5x7_S((char*)menuItems[i], i + 2, 12,(i == selected) ? 1 : 0);
        }

     
        int key = KeyHit();

        if (key == KEY_UP && selected > 0)
            selected--;
        else if (key == KEY_DOWN && selected < Count - 1)
            selected++;
        else if (key == KEY_ENTER)
        {
					  clear();
            switch (selected)
            {
                case 0: SetOnTime(); 
							  break;
                case 1: SetOffTime(); 
							  break;
                case 2: SetShift(); 
							  break;
                case 3: ScheduleDays(); 
							  break;
                case 4: Devicesettings(); 
							  break;
            }

						clear();
            continue;
        }
        else if (key == KEY_ESC)
        {
					  clear();
            return; 
        }
				
    }
}

///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////






//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/*----------------------------------------------------------------------*/
/* FUNCTIONS FROM SECONDARY MENU                                        */
/*----------------------------------------------------------------------*/

/*******************SET THE ON TIME FOR DISPENSER************************/

//////////////////////////////////////////////////////////////////////////////////
  void SetOnTime(void)
{

    clear();
    Display5x7("SET ON TIME ", 0, 18);
    Display5x7("----------------------------------------------", 1, 0);

    while (1)
    {
       
        int hundreds = ( onTime/ 100) % 10;
        int tens     = ( onTime/ 10) % 10;
        int ones     =   onTime% 10;

        // Display the digits
        Display14x24(hundreds, 3, 42);
        Display14x24(tens, 3, 57);
        Display14x24(ones, 3, 72);
        Display5x7("{SECONDS}", 6, 37);  

        int key = KeyHit();
			
        if (key == KEY_UP && onTime < 995)
            onTime += 5;
        else if (key == KEY_DOWN && onTime >= 5)
            onTime -= 5;
        else if (key == KEY_ENTER)
        {
            FMC_Write(_Loc_On_Time, onTime);
            printf("Saved ON TIME = %d sec\n", onTime);
            clear();
            savingscreen();
            clear();
            return;
        }
        else if (key == KEY_ESC)
        {
            clear();
            return;
        }
    }
}
///////////////////////////////////////////////////////////////////////////////////	
/*******************SET THE OFF TIME FOR DISPENSER************************/
void SetOffTime(void)
{ 

    clear();
    Display5x7("SET OFF TIME ", 0, 18);
    Display5x7("----------------------------------------------", 1, 0);

    while (1)
    {
       
        int hundreds = ( offTime / 100) % 10;
        int tens     = ( offTime / 10) % 10;
        int ones     =   offTime % 10;

        Display14x24(hundreds, 3, 42);
        Display14x24(tens, 3, 57);
        Display14x24(ones, 3, 72);
        Display5x7("{SECONDS}", 6, 37);  

        int key = KeyHit();
			
        if (key == KEY_UP && offTime < 995)
            offTime += 5;
        else if (key == KEY_DOWN && offTime >= 5)
            offTime -= 5;
        else if (key == KEY_ENTER)
        {
            FMC_Write(_Loc_Off_Time, offTime);
            printf("Saved off TIME = %d sec\n",offTime);
            clear();
            savingscreen();
            clear();
            return;
        }
        else if (key == KEY_ESC)
        {
            clear();
            return;
        }
    }
}
/*******************SET THE SHIFT FOR DISPENSER************************/
void SetShift(void)
{  
  	//////////////*shift details*/////////
	 S1.starttime=7;
	 S1.endtime=15;
	 strcpy(S1.Shifts, "General Shift"); 
	
   S2.starttime=15;
	 S2.endtime=23;
	 strcpy(S2.Shifts,"A-Shift");
	
	 S3.starttime=23;
	 S3.endtime=7; 
	 strcpy(S3.Shifts, "B-Shift"); 
	//////////////////////////////////////////

    clear();
    Display5x7("SET SHIFT", 1, 30);
	  Display5x7("------------------------------------------------------------------", 2, 0);
	  selected=0;

    while (1)
    {
        char s1[30], s2[30], s3[30];

        sprintf(s1, "%s(%02d-%02d)", S1.Shifts, S1.starttime, S1.endtime);
        sprintf(s2, "%s(%02d-%02d)", S2.Shifts, S2.starttime, S2.endtime);
        sprintf(s3, "%s(%02d-%02d)", S3.Shifts, S3.starttime, S3.endtime);
			
        Display5x7_S(s1, 3, 6,(selected==0));
        Display5x7_S(s2, 4, 6,(selected==1));
        Display5x7_S(s3, 5, 6,(selected==2));  
        
        int key = KeyHit();

        if (key == KEY_UP && selected > 0)
            selected--;
        else if (key == KEY_DOWN && selected < 2)
            selected++;
        else if (key == KEY_ENTER)
        {
            
            if (selected == 0) { start = S1.starttime; end = S1.endtime; }
            else if (selected == 1) { start = S2.starttime; end = S2.endtime; }
            else if (selected == 2) { start = S3.starttime; end = S3.endtime; }

            FMC_Write(_Loc_Shift_Start,start);
            FMC_Write(_Loc_Shift_End,end);
            clear();
            savingscreen();
            clear();
            return;
        }
        else if (key == KEY_ESC)
        {
            clear();
            return;
        }
    }
}

/*******************SET THE HARDWARE DIAGNOSE FOR DISPENSER************************/
void ScheduleDays(void)
{
	  /*****************SECHDULE DETAILS***********************/
	   D1.dayval=7;
	   strcpy(D1.Days, "MON<->SUN");
	   
	   D2.dayval=6;
	   strcpy(D2.Days, "MON<->SAT");
	
	   D3.dayval=5;
	   strcpy(D3.Days, "MON<->FRI");
	
	   D4.dayval=4;
	   strcpy(D4.Days, "MON<->THU");
	   
	   D5.dayval=3;
	   strcpy(D5.Days, "MON<->WED");
	
	   D6.dayval=2;
	   strcpy(D6.Days, "MON<->TUE");
	//////////////////////////////////////////////////////////////////////
	  selected=0;
	  clear();
    Display5x7("SECHDULED-DAYS", 0, 24);
	  Display5x7("------------------------------------------------------------------", 1, 0);
    struct Sechdule* options[] = { &D1, &D2, &D3, &D4, &D5, &D6 };
    const uint8_t count = sizeof(options) / sizeof(options[0]);

    while (1)
    {     
			  char buff[30];
		    sprintf(buff, "%s", options[selected]->Days);
        Display5x7_S(buff, 4, 30, 0); 
			  
        int key = KeyHit();

        if (key == KEY_UP && selected > 0)
            selected--;
        else if (key == KEY_DOWN && selected < count-1)
            selected++;
        else if (key == KEY_ENTER)
        {
            dayvalu = options[selected]->dayval;
            FMC_Write(_Loc_Sechd_Day, dayvalu);
            printf("DAY=%d\n",dayvalu);
            clear();
            savingscreen();
            clear();
            return;
        }
        else if (key == KEY_ESC)
        {
            clear();
            return;
        }
    }
}


/*******************SET THE FACTORY RESET COMMAND FOR DISPENSER************************/
void Devicesettings(void)
{
	  clear();
    Display5x7("DEVICE SETTINGS", 1, 24);
	  Display5x7("------------------------------------------------------------------", 2, 0);
	  
	     
    // Format and display ON time
    char l1[25];
    sprintf(l1, "ON  TIME  : %03d sec", onTime);
    Display5x7_S(l1, 3, 12, 0);

    // Format and display OFF time
    char l2[25];
    sprintf(l2, "OFF TIME  : %03d sec", offTime);
    Display5x7_S(l2, 4, 12, 0);

    // Format and display shift timings
    char l3[25];
    sprintf(l3, "SHIFT     : %02d-%02d", start, end);
    Display5x7_S(l3, 5, 12, 0);

    // Format and display scheduled days
    char l4[25];
    sprintf(l4, "WORK DAYS : %d days", dayvalu);
    Display5x7_S(l4, 6, 12, 0);
	     
    while (1)
    {  
        if (KeyHit() == KEY_ESC)
				{
					clear();
          return;
				}
    }
}
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////	

void SYS_Init(void)
{
    /* Unlock protected registers */
    SYS_UnlockReg();

    /* Enable HIRC */
    CLK_EnableXtalRC(CLK_PWRCTL_HIRCEN_Msk);

    /* Waiting for HIRC clock ready */
    CLK_WaitClockReady(CLK_STATUS_HIRCSTB_Msk);

    /* Switch HCLK clock source to HIRC */
    CLK_SetHCLK(CLK_CLKSEL0_HCLKSEL_HIRC, CLK_CLKDIV0_HCLK(1));

    /* Set both PCLK0 and PCLK1 as HCLK/2 */
    CLK->PCLKDIV = (CLK_PCLKDIV_APB0DIV_DIV2 | CLK_PCLKDIV_APB1DIV_DIV2);

    /* Switch UART0 clock source to HIRC */
    CLK_SetModuleClock(UART0_MODULE, CLK_CLKSEL1_UART0SEL_HIRC, CLK_CLKDIV0_UART0(1));
    CLK_SetModuleClock(TMR0_MODULE, CLK_CLKSEL1_TMR0SEL_HIRC, 0);
    /* Enable UART peripheral clock */
    CLK_EnableModuleClock(UART0_MODULE);
	  CLK_EnableModuleClock(TMR0_MODULE);

    /* Update System Core Clock */
    /* User can use SystemCoreClockUpdate() to calculate PllClock, SystemCoreClock and CycylesPerUs automatically. */
    SystemCoreClockUpdate();

    /*----------------------------------------------------------------------*/
    /* Init I/O Multi-function                                              */
    /*----------------------------------------------------------------------*/
    /* Set GPB multi-function pins for UART0 RXD and TXD */
    SYS->GPB_MFPH = (SYS->GPB_MFPH & ~(SYS_GPB_MFPH_PB12MFP_Msk | SYS_GPB_MFPH_PB13MFP_Msk)) |
                    (SYS_GPB_MFPH_PB12MFP_UART0_RXD | SYS_GPB_MFPH_PB13MFP_UART0_TXD);

    /* Lock protected registers */
    SYS_LockReg();
}

/*----------------------------------------------------------------------*/
/* Init UART0                                                           */
/*----------------------------------------------------------------------*/
void UART0_Init(void)
{
    /* Reset UART0 */
    SYS_ResetModule(UART0_RST);

    /* Configure UART0 and set UART0 baud rate */
    UART_Open(UART0, 9600);
}

int32_t main(void)
{
    /* Init System, IP clock and multi-function I/O. */
    SYS_Init();
    
	  InitDevices();
	
	  //==========Initial MENU======
	  clear();
	  Display5x7_S("PERFUME DISPENSER", 0, 12,0);
	  Display5x7_S("------------------------------------------------------------------------------", 1, 0,0);
	  //Display5x7_S("STATUS : ON / OFF", 6, 18,0);
		
		
		 while (1)
    {
			   DisplayTimeAndCountdown();
			   
			   if(isOn)
					{
	         Display5x7_S("STATUS : ON ", 6, 18,0);
					}
          else
					 {
            Display5x7_S("STATUS : OFF", 6, 18,0);
           }	
			
          //=== ENTER to open menu ===
          key = KeyHit();
			   // printf("key =  %d\n",key);
          if (key == KEY_ENTER){
					    printf("Key Pressed: %d\n", key);
                 
          ShowSecondMenu();  // Show the 2nd menu
					
					Display5x7_S("PERFUME DISPENSER", 0, 12,0);
	        Display5x7_S("------------------------------------------------------------------------------", 1, 0,0);
									
				}
     }

}


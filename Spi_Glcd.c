
#include "Declare.h"


/////********************** SPI DISPLAY *************************/
////	  GPIO_SetMode(PA, BIT4, GPIO_MODE_QUASI);   // GLCD_SCL
////    GPIO_SetMode(PA, BIT5, GPIO_MODE_OUTPUT);  // GLCD_AO  
////	  GPIO_SetMode(PA, BIT6, GPIO_MODE_OUTPUT);  // GLCD_SDA   
////    GPIO_SetMode(PA, BIT7, GPIO_MODE_OUTPUT);  // GLCD_CS   
////    GPIO_SetMode(PF, BIT5, GPIO_MODE_OUTPUT);  // GLCD_BKL





void lcd_data(unsigned char dat)
{
	int i;
	GLCD_AO=1;
	GLCD_SCL=0;
	GLCD_CS=0;
	 for(i=7;i>=0;i--)
	{
		GLCD_SCL=0;
    delay_usec(2);
		GLCD_SDA = (0x01)&(dat>>i);
		delay_usec(2);
		GLCD_SCL=1;
		delay_usec(2);
	}
	GLCD_CS=1;
}
void lcd_cmd(unsigned char cmd)
{
	int i;
	GLCD_AO=0;
	GLCD_SCL=0;
	GLCD_CS=0;
	 for(i=7;i>=0;i--)
	{
		GLCD_SCL=0;
		delay_usec(2);
		GLCD_SDA = (0x01)&(cmd>>i);
		delay_usec(2);
		GLCD_SCL=1;
		delay_usec(2);
	}
	GLCD_CS=1;
}

void Power_Control(unsigned char vol)
{
    lcd_cmd((0x28|vol));
}
void Regulor_Resistor_Select(unsigned char r)
{
    lcd_cmd((0x20|r));
}
void Set_Contrast_Control_Register(unsigned char mod)
{
  lcd_cmd(0x81);
	lcd_cmd(mod);
}

void lcd_initial()
{
	GLCD_CS=0;
	lcd_cmd(0xE2);                             //reset
	delay_ms(50);    // 10 mS Delay
	GLCD_CS=0;
	lcd_cmd(0xA0);                          //CLEAR_ADC
	lcd_cmd(0xA6);                   //REVERSE_DISPLAY_OFF
	lcd_cmd(0xC8);                   //SET_SHL
	lcd_cmd(0xA2);                   //CLEAR_BIAS
	Power_Control(0x07);                 //  do not change!!!!!!!  0x07
	Regulor_Resistor_Select(0x05);       //  do not change!!!!!!!  0x05
////	if(sttGenral.nSetDispContrast >=10 && sttGenral.nSetDispContrast <=30)
////   Set_Contrast_Control_Register(sttGenral.nSetDispContrast);   //  CONTRAST CONTROL   18
////  else
   Set_Contrast_Control_Register(19);   //  CONTRAST CONTROL   18
		
	lcd_cmd(0x40);                      //display line
	lcd_cmd(0xAF);                      //display on
  delay_ms(10);   // 1 mS  delay
	lcd_cmd(0xA6);                //REVERSE_DISPLAY_OFF
	lcd_cmd(0xA4);                 //entire display off
	//lcd_cmd(0xA7);                  //REVERSE_DISPLAY_ON
	lcd_cmd(0x40);   
	lcd_cmd(0xB0);                  //page address
	lcd_cmd(0x10);                   //colom address
	lcd_cmd(0x00);
}

/////****************************************************************************************
////	FUNCTION		:	void SetDisplayContrast(void)  
////	DESCRIPTION	:	
////****************************************************************************************/
////void SetDisplayContrast(void)
////{  
////	uint8_t luchDone, luchMenuDispFlag;
////	uint8_t luchContVal, luchCnt;
////	luchDone = luchMenuDispFlag = TRUE;
////	//luchShftSepVal = 12; // temp
////	clear();	
////	
////	Display5x7("  BRIGHTNESS CONTROL ",0,0);
////	Display5x7("---------------------",1,0);  // arr , row, col 
//// 
////	HLiine(4,0,14,101,0); // row col colsht xpsend  1st
////	HLiine(5,0,14,102,0); // row col colsht xpsend  3rd
////        
////	VLiine(4,1,0,14);   // rowsrt rowend col colsht
////	VLiine(4,1,7,3);   // last
////	
////	ReadNBytesFromEEPROM(GET_DATA_GENERAL);
////	luchContVal = sttGenral.nSetDispContrast;
////	while(luchDone)
////	{    
////		    keyValue(); 
////		
////				 if(uchRetrnVal == RV_UP) // New Value
////				 { 	
////					 luchContVal++;													 
////					 uchRetrnVal = 0;	
////					 uchKeyRetrnVal = 70;
////					 if(luchContVal > 30)
////						luchContVal = 30;	
////           Set_Contrast_Control_Register(luchContVal);
//////           for(luchCnt = 15; luchCnt < (5*(luchContVal - 10)) + 15; luchCnt++)					 
//////            DispCursor8x1(4,luchCnt,CLEAR);					 
////				 }
////				 else if(uchRetrnVal == RV_DOWN) // New Value
////				 { 
////					 for(luchCnt = 15; luchCnt < (5*(luchContVal - 10)) + 15; luchCnt++)					 
////            DispCursor8x1(4,luchCnt,CLEAR);
////					 luchContVal--;										 
////					 uchRetrnVal = 0;									 
////					 uchKeyRetrnVal = 70;	
////					 if(luchContVal < 10)
////						luchContVal = 10;	
////           Set_Contrast_Control_Register(luchContVal);
////           					 
////				 }
////				 else if(uchRetrnVal == RV_EXIT)
////				 {
////					 luchDone = FALSE;
////					 uchRetrnVal = 0;
////					 uchKeyRetrnVal = 70;
////				 }
////				 else if(uchRetrnVal == RV_ENT)
////				 {
////					 uchRetrnVal = 0;
////					 uchKeyRetrnVal = 70;	
////           clearBody();					 
////           Display5x7("     SAVING DATA     ",3,0);  // arr , row, col 
////		       Display5x7("     PLEASE WAIT..   ",4,0);  // arr , row, col
////					 sttGenral.nSetDispContrast = luchContVal;
////	         WriteNBytesEEPROM(SAVE_DATA_GENERAL);
////		       delay_ms(100);
////					 luchDone = FALSE;
////					 uchRetrnVal = 0;
////					 uchKeyRetrnVal = 70;
////				 }
////				 
////						for(luchCnt = 15; luchCnt < (5*(luchContVal - 10)) + 15; luchCnt++)
////							DispCursor8x1(4,luchCnt,BAR_CUR);
////						
////							
////					
//////				 if(Count_On < 800)	
//////				 {
//////					 //Display5x7_AsciiChar(((luchContVal / 100) + 48),4,3,4,0); // ARR ROW COL PXSHT
//////					 Display5x7_AsciiChar(((luchContVal / 10) + 48) ,4,3,11,0); // ARR ROW COL PXSHT
//////	         Display5x7_AsciiChar(((luchContVal % 10) + 48),4,4,2,0); // ARR ROW COL PXSHT	 
//////				 }					 							
//////				 else{
//////					DispCursor5x7(4,4,2,0);  // Cusror Blink // row col colsht clrcur
//////					if(Count_On >= 1600)
//////					 Count_On = 0;
//////				 }
//////								 

//////		     Count_On++;
////	 } // end while(luchDone)
////	 

////} //end void SetDisplayContrast(void)	


void clear()
{
	unsigned int loop,j;
	for(j=176;j<184;j++)
	{
		lcd_cmd(j);
		lcd_cmd(0x10);                   
    lcd_cmd(0x00);
	for(loop=0;loop<=127;loop++)
	{
	lcd_data(0x00);
	}
}
}

void clearBody()
{
	unsigned int loop,j;
	for(j=178;j<184;j++)
	{
		lcd_cmd(j);
		lcd_cmd(0x10);                   
    lcd_cmd(0x00);
	for(loop=0;loop<=127;loop++)
	{
	lcd_data(0x00);
	}
}
}

void ClearRow(unsigned char row)
{
	int loop;
	lcd_cmd(0x40);  
	lcd_cmd(row+0xb0);
	lcd_cmd(0x10);
	lcd_cmd(0x00);
	
//	for(k=0;arr[k]!=0;k++)
//	{
//		word = arr[k];
	for(loop=0;loop<=127;loop++) // 63
	{
    lcd_data(0x00);
	}
	//lcd_data(0x00);
}
void ReverseRow(unsigned char row)
{
	int loop;
	lcd_cmd(0x40);  
	lcd_cmd(row+0xb0);
	lcd_cmd(0x10);
	lcd_cmd(0x00);
	
//	for(k=0;arr[k]!=0;k++)
//	{
//		word = arr[k];
	for(loop=0;loop<127;loop++) // 63
	{
    lcd_data(0xff);
	}
	//lcd_data(0xff);
}

void Display6x7(char arr[],unsigned char row, unsigned char column)
{
	int k,j;unsigned char word;
	lcd_cmd(0x40);  
	lcd_cmd(row+0xb0);
	lcd_cmd((column>>4)+0x10);
	lcd_cmd(column&0x0f);
	for(k=0;arr[k]!=0;k++)
	{
		word = arr[k];
for(j=(word-65)*6;j<((word-65)*6)+6;j++) 
	{
lcd_data(font6x7[j]);
	}
}
}

void Display6x7_Char(unsigned int arr,unsigned char row, unsigned char column,unsigned char PixelShift)
{
	int k,j;unsigned char word;
	lcd_cmd(0x40);  
	lcd_cmd(row+0xb0);
	lcd_cmd(column+0x10); // col                  
  lcd_cmd(PixelShift+0x00); // col

		for(k=0;k<3;k++)
		{ if(k == 0) 
				word = ((arr / 100) + 0x30);
			else if (k == 1)
				word = (((arr / 10)%10) + 0x30);
			else
				word = ((arr%10) + 0x30);
		 for(j=(word-65)*6;j<((word-65)*6)+6;j++) 
		 {
			 lcd_data(font6x7[j]);
		 }
		lcd_data(0x00);
	}	

}

void Display5x7(char arr[],unsigned char row, unsigned char column)
{
	int k,j;unsigned char word;
	lcd_cmd(0x40);  
	lcd_cmd(row+0xb0);
	
	lcd_cmd((column>>4)+0x10);
	lcd_cmd(column&0x0f);
	
    for(k=0;arr[k]!=0;k++)
		{
			word = arr[k];
	  for(j=(word-32)*5;j<((word-32)*5)+5;j++) 
		{
	    lcd_data(font5x7[j]);
		}
		lcd_data(0x00);
	}		
}
/*with reverse screen 5x7 */
void Display5x7_S(char arr[],unsigned char row, unsigned char column,unsigned char ReverseScr)
{
	int k,j;unsigned char word;
	lcd_cmd(0x40);  
	lcd_cmd(row+0xb0);
	
	lcd_cmd((column>>4)+0x10);
	lcd_cmd(column&0x0f);
	
   for(k=0;arr[k]!=0;k++)
		{
			word = arr[k];
	  if(ReverseScr == REVERSE)
	 {
   for(j=(word-32)*5;j<((word-32)*5)+5;j++) 
		{
	    lcd_data(font5x7[j]^ 0xff);
		}
   }
	 else
	 {
   for(j=(word-32)*5;j<((word-32)*5)+5;j++) 
		{
	    lcd_data(font5x7[j]);
		} 
	 
	 }
	 if (ReverseScr == REVERSE)
            lcd_data(0xFF);   // Inverted (white column)
        else
            lcd_data(0x00); 
		//lcd_data(0x00);
	}		
}


/*prints only three integer*/
void Display5x7_Char(unsigned int arr,unsigned char row, unsigned char column,unsigned char PixelShift)
{
	int k,j;unsigned char word;
	lcd_cmd(0x40);  
	lcd_cmd(row+0xb0);
	lcd_cmd(column+0x10); // col                  
  lcd_cmd(PixelShift+0x00); // row

		for(k=0;k<3;k++)
		{ if(k == 0) 
				word = ((arr / 100) + 0x30);
			else if (k == 1)
				word = (((arr / 10)%10) + 0x30);
			else
				word = ((arr%10) + 0x30);
		 for(j=(word-32)*5;j<((word-32)*5)+5;j++) 
		 {
			 lcd_data(font5x7[j]);
		 }
		lcd_data(0x00);
	}	

}

/*prints only three integer withn reverse*/
void Display5x7_Char_S(unsigned int arr,unsigned char row, unsigned char column,unsigned char PixelShift,unsigned char ReverseScr)
{
	int k,j;unsigned char word;
	lcd_cmd(0x40);  
	lcd_cmd(row+0xb0);
	lcd_cmd(column+0x10); // col                  
  lcd_cmd(PixelShift+0x00); // row

		for(k=0;k<3;k++)
		{ if(k == 0) 
				word = ((arr / 100) + 0x30);
			else if (k == 1)
				word = (((arr / 10)%10) + 0x30);
			else
				word = ((arr%10) + 0x30);
			if(ReverseScr == REVERSE)
	 {
   
	 for(j=(word-32)*5;j<((word-32)*5)+5;j++) 
		 {
			 lcd_data(font5x7[j]^ 0xff);
		 }
   }
	 else
	 {
		 for(j=(word-32)*5;j<((word-32)*5)+5;j++) 
		 {
			 lcd_data(font5x7[j]);
		 }
	 }
		lcd_data(0x00);
	}	

}


void Display5x7_AsciiChar(unsigned char arr,unsigned char row, unsigned char column,unsigned char PixelShift,unsigned char ReverseScr)
{
	int j;unsigned char word;
	lcd_cmd(0x40);  
	lcd_cmd(row+0xb0);
	lcd_cmd(column+0x10); // col                  
  lcd_cmd(PixelShift+0x00); // row
	
	 word = arr;
	 if(ReverseScr == REVERSE)
	 {
   for(j=(word-32)*5;j<((word-32)*5)+5;j++) 
	 {
     lcd_data(font5x7[j] ^ 0xff);
	 }
   }
	 else
	 {
   for(j=(word-32)*5;j<((word-32)*5)+5;j++) 
	 {
     lcd_data(font5x7[j]);
	 }	 
	 
	 }
	 lcd_data(0x00);
}


void DisplayTohma5x7_AsciiChar(unsigned char arr,unsigned char row, unsigned char column,unsigned char PixelShift,unsigned char ReverseScr)
{
	int j;unsigned char word;
	lcd_cmd(0x40);  
	lcd_cmd(row+0xb0);
	lcd_cmd(column+0x10); // col                  
  lcd_cmd(PixelShift+0x00); // row
	
	 word = arr;
	 if(ReverseScr == REVERSE)
	 {
   for(j=(word-32)*8;j<((word-32)*8)+8;j++) 
	 {
     lcd_data(Tahoma6x8[j] ^ 0xff);
	 }
   }
	 else
	 {
   for(j=(word-32)*8;j<((word-32)*8)+8;j++) 
	 {
     lcd_data(Tahoma6x8[j]);
	 }	 
	 
	 }
	// lcd_data(0x00);
}

void DisplayTahoma7x8_AsciiChar(unsigned char arr,unsigned char row, unsigned char column,unsigned char PixelShift,unsigned char ReverseScr)
{
	int j;unsigned char word;
	lcd_cmd(0x40);  
	lcd_cmd(row+0xb0);
	lcd_cmd(column+0x10); // col                  
  lcd_cmd(PixelShift+0x00); // row
	
	 word = arr;
	 if(ReverseScr == REVERSE)
	 {
   for(j=(word-32)*7;j<((word-32)*7)+7;j++) 
	 {
     lcd_data(Tahoma7x8[j] ^ 0xff);
	 }
   }
	 else
	 {
   for(j=(word-32)*7;j<((word-32)*7)+7;j++) 
	 {
     lcd_data(Tahoma7x8[j]);
	 }	 
	 
	 }
	// lcd_data(0x00);
}

void DisplayTimes_New_Roman4x8(unsigned char arr,unsigned char row, unsigned char column,unsigned char PixelShift,unsigned char ReverseScr)
{
	int j;unsigned char word;
	lcd_cmd(0x40);  
	lcd_cmd(row+0xb0);
	lcd_cmd(column+0x10); // col                  
  lcd_cmd(PixelShift+0x00); // row
	
	 word = arr;
	 if(ReverseScr == REVERSE)
	 {
   for(j=(word-32)*4;j<((word-32)*4)+4;j++) 
	 {
     lcd_data(Times_New_Roman4x8[j] ^ 0xff);
	 }
   }
	 else if(ReverseScr == CLEAR_RM)
	 {
   for(j=(word-32)*4;j<((word-32)*4)+4;j++) 
	 {
     lcd_data(0x00);
	 }	 	 
	 }
	 else 
	 {
   for(j=(word-32)*4;j<((word-32)*4)+4;j++) 
	 {
     lcd_data(Times_New_Roman4x8[j]);
	 }	 
	 
	 }
	// lcd_data(0x00);
}


void Display5x7_ArrChar(char arr[],unsigned char row, unsigned char column,unsigned char PixelShift,unsigned char ndigit)
{
	int i,j;unsigned char word;
	lcd_cmd(0x40);  
	lcd_cmd(row+0xb0);
	lcd_cmd(column+0x10); // col                  
  lcd_cmd(PixelShift+0x00); // row

for(i =0;i<ndigit;i++)
{	
	 word = arr[i];

   for(j=(word-32)*5;j<((word-32)*5)+5;j++) 
	 {
     lcd_data(font5x7[j]);
		// DispCursor5x7(1,0,1,0);
	 }
   lcd_data(0x00);	 
 }	 
	 lcd_data(0x00);
}


void Display14x24(int n,unsigned char row, unsigned char column)
{
	unsigned int k,j;unsigned int pos;
	lcd_cmd(0x40);  
	lcd_cmd(row+0xb0);
	lcd_cmd((column>>4)+0x10);
	lcd_cmd(column&0x0f);
	pos=n*42;
		for(j=0;j<3;j++)
		{
	lcd_cmd(row+0xb0+j);
	lcd_cmd((column>>4)+0x10);
	lcd_cmd(column&0x0f);
		for(k=pos+(j*14);k<pos+14+(j*14);k++)
		{
			lcd_data(font14x24[k]);
		}
	}
		column = column + 14;

}


//void Display_Picture(unsigned char pic[])
//{
//	unsigned int loop,j;
//	for(j=176;j<184;j++)
//	{
//		lcd_cmd(j);
//		lcd_cmd(0x10);                   
//    lcd_cmd(0x00);
//	for(loop=0;loop<=127;loop++)
//	{
//	lcd_data(pic[((j-176)*128)+loop]);
//	}
// }
//}

void DisplayButtons(unsigned char ButtonArr[], unsigned char column,unsigned char ColPosShift,unsigned char ReverseScr)
{
	
	unsigned int loop,j;
	for(j=0xb0;j<0xb6;j++) // 2nd page // b0- b4 1st page  // row
	{
		lcd_cmd(0x40); // start line 
		//lcd_cmd(0xA1);
		lcd_cmd(j);
		lcd_cmd(0x10+column); // col                  
    lcd_cmd(0x00+ColPosShift); // col
		if(ReverseScr == REVERSE)
		{
			for(loop=0;loop<48;loop++)
			{
			 lcd_data(ButtonArr[loop + (48*(j-0xb0))] ^ 0xff);
			}
		}
		else
		{
		  for(loop=0;loop<48;loop++)
			{
			 lcd_data(ButtonArr[loop + (48*(j-0xb0))]);
			}
		}
			
	
}
}

void DisplayCustomIcon(unsigned char ButtonArr[], unsigned char RowStr,unsigned char Rowend, unsigned char column,unsigned char ColPosShift,unsigned char ReverseScr)
{
	
	unsigned int loop,j;
	for(j=RowStr;j<Rowend;j++) // 2nd page // b0- b4 1st page  // row
	{
		lcd_cmd(0x40); // start line 
		//lcd_cmd(0xA1);
		lcd_cmd(j);
		lcd_cmd(0x10+column); // col                  
    lcd_cmd(0x00+ColPosShift); // col
		if(ReverseScr == REVERSE)
		{
			for(loop=0;loop<11;loop++)
			{
			 //lcd_data(ButtonArr[loop + (11*(j-RowStr))] ^ 0xff);
			 lcd_data(0x00);	
			}
		}
		else
		{
		  for(loop=0;loop<11;loop++)
			{
			 lcd_data(ButtonArr[loop + (11*(j-RowStr))]);
			}
		}
			
	
}
}


//void DisplayButtons(unsigned char ButtonArr[], unsigned char column,unsigned char ColPosShift,unsigned char ReverseScr)
//{
//	
//	unsigned int loop,j;
//	for(j=0xb5;j<0xb8;j++) // 2nd page // b0- b4 1st page  // row
//	{
//		lcd_cmd(0x40); // start line 
//		//lcd_cmd(0xA1);
//		lcd_cmd(j);
//		lcd_cmd(0x10+column); // col                  
//    lcd_cmd(0x00+ColPosShift); // col
//		if(ReverseScr == REVERSE)
//		{
//			for(loop=0;loop<24;loop++)
//			{
//			 lcd_data(ButtonArr[loop + (24*(j-0xb5))] ^ 0xff);
//			}
//		}
//		else
//		{
//		  for(loop=0;loop<24;loop++)
//			{
//			 lcd_data(ButtonArr[loop + (24*(j-0xb5))]);
//			}
//		}	
//}
//}


void ClearCursor(unsigned char row, unsigned char column)
{
	int loop;
	lcd_cmd(0x40);  
	lcd_cmd(row+0xb0);
	lcd_cmd((column>>4)+0x10);
	lcd_cmd(column&0x0f);
	
//	for(k=0;arr[k]!=0;k++)
//	{
//		word = arr[k];
	for(loop=0;loop<3;loop++)
	{
    lcd_data(0x00);
	}
	//lcd_data(0x00);
}

//void DispCursor(unsigned char row, unsigned char column)
//{
//	int loop;
//	lcd_cmd(0x40);  
//	lcd_cmd(row+0xb0);
//	lcd_cmd((column>>4)+0x10);
//	lcd_cmd(column&0x0f);
//	
////	for(k=0;arr[k]!=0;k++)
////	{
////		word = arr[k];
//	for(loop=0;loop<3;loop++)
//	{
//    lcd_data(cur3x5[0]);
//	}
//	//lcd_data(0x00);
//}

void DispCursor10x7(unsigned char row, unsigned char column,unsigned char ColPosShift,unsigned char Clearcur)
{
	int loop;
	lcd_cmd(0x40);  
	lcd_cmd(row+0xb0);
	lcd_cmd(0x10+column); // col                  
  lcd_cmd(0x00+ColPosShift); // col
	
//	for(k=0;arr[k]!=0;k++)
//	{
//		word = arr[k];
	if(Clearcur == CLEAR)
	{
	for(loop=0;loop<12;loop++)
	{
    lcd_data(0x00);
	}
  }
	else
	{
	for(loop=0;loop<12;loop++)
	{
    lcd_data(cur5x7[0]);
	}	
	}
	//lcd_data(0x00);
}


void DispCursor8x1(unsigned char row, unsigned char column,unsigned char Clearcur)
{
	int loop;
	
//	lcd_cmd(row+0xb0);
	lcd_cmd(0x40);  
	lcd_cmd(row+0xb0);
	lcd_cmd((column>>4)+0x10);
	lcd_cmd(column&0x0f);
	
//	for(k=0;arr[k]!=0;k++)
//	{
//		word = arr[k];
	if(Clearcur == CLEAR)
	{
	for(loop=1;loop<2;loop++)
	{
    lcd_data(line5x0[loop] ^ 0xff);
	}
  }
	else
	{
	for(loop=1;loop<2;loop++)
	{
    lcd_data(line5x1[loop]);
	}
  }
	//lcd_data(0x00);
}

void DispCursor5x7(unsigned char row, unsigned char column,unsigned char ColPosShift,unsigned char Clearcur)
{
	int loop;
	lcd_cmd(0x40);  
	lcd_cmd(row+0xb0);
	lcd_cmd(0x10+column); // col                  
  lcd_cmd(0x00+ColPosShift); // col
	
//	for(k=0;arr[k]!=0;k++)
//	{
//		word = arr[k];
	if(Clearcur == CLEAR)
	{
	for(loop=0;loop<5;loop++)
	{
    lcd_data(0x00);
	}
  } 
	else
	{
	for(loop=0;loop<5;loop++)
	{
    lcd_data(cur5x7[1]);
	}	
	}
	//lcd_data(0x00);
}
//}

//void ClearRow(unsigned char row)
//{
//	int loop;
//	lcd_cmd(0x40);  
//	lcd_cmd(row+0xb0);
//	lcd_cmd(0x10);
//	lcd_cmd(0x00);
//	
////	for(k=0;arr[k]!=0;k++)
////	{
////		word = arr[k];
//	for(loop=0;loop<127;loop++)
//	{
//    lcd_data(0x00);
//	}
//	//lcd_data(0x00);
//}

//void clear()
//{
//	unsigned int loop,j;
//	for(j=176;j<184;j++)
//	{
//		lcd_cmd(j);
//		lcd_cmd(0x10);                   
//    lcd_cmd(0x00);
//	for(loop=0;loop<=127;loop++)
//	{
//	lcd_data(0x00);
//	}
//}
//}


void HLiine(unsigned char row, unsigned char column, unsigned char ColPosShift, unsigned char xPosEnd,unsigned char Reversepx )
{

	int loop;
	lcd_cmd(0x40);  
	lcd_cmd(row+0xb0);
	lcd_cmd(0x10+column); // col                  
  lcd_cmd(0x00+ColPosShift); // col
	
//	for(k=0;arr[k]!=0;k++)
//	{
//		word = arr[k];
	if(Reversepx == REVERSE)
	{
	for(loop=0;loop<xPosEnd;loop++)
	{
    lcd_data(0x01 ^ 0xff);
	}
  }
	else
	{
	for(loop=0;loop<xPosEnd;loop++)
	{
		if(Reversepx == 3)
		 lcd_data(cur5x7[4]);
		else	
     lcd_data(0x01);
		
	}	
	
	}
	//lcd_data(0x00);
}

void VLiine(unsigned char RowStart,unsigned char RowEnd, unsigned char column, unsigned char ColPosShift)
{

	int loop,j,i,k;
	
//	lcd_cmd(row+0xb0);
	i = 176 + RowStart;
	k = i + RowEnd;
	for(j=i;j<k;j++)
	{
	lcd_cmd(0x40);  	
	lcd_cmd(j);	
	lcd_cmd(0x10+column); // col                  
  lcd_cmd(0x00+ColPosShift); // col
	
//	for(k=0;arr[k]!=0;k++)
//	{
//		word = arr[k];
	for(loop=1;loop<2;loop++)
	{
    lcd_data(line5x1[loop]);
	}
  }
	//lcd_data(0x00);
}


void lcd_DisplayRtcDay(char wday)
{   
    wday = BcdToDec(wday);
	  switch(wday)
		{
			case 1 :         Display5x7("         ",2,42);
				               Display5x7("MONDAY",2,45);
				               break;
			case 2 :         Display5x7("         ",2,42);
				               Display5x7("TUESDAY",2,45);
				               break;
			case 3 :         Display5x7("         ",2,42);
				               Display5x7("WEDNESDAY",2,42);
				               break;
			case 4 :         Display5x7("         ",2,42);
				               Display5x7("THURSDAY",2,45);
				               break;
			case 5 :         Display5x7("         ",2,42);
				               Display5x7("FRIDAY",2,45);
				               break;
			case 6 :         Display5x7("         ",2,42);
				               Display5x7("SATURDAY",2,45);
				               break;		
			case 7 :         Display5x7("         ",2,42);
				               Display5x7("SUNDAY",2,45);
				               break;		
		}
 
 }

void Glcd_DispRtcDayOnMainScr(char wday)
{   
    wday = BcdToDec(wday);
//	  wday = 6;  // For Testing Purpose
	  switch(wday)
		{
			case 1 :         
				               //Display5x7("-MON",7,105);
			                 DisplayTohma5x7_AsciiChar('m',7,6,12,0);
			                 DisplayTohma5x7_AsciiChar(48,7,7,2,0);
			                 DisplayTohma5x7_AsciiChar('n',7,7,9,0);
				               break;
			case 2 :       
				               //Display5x7("-TUE",7,105);
			                 DisplayTohma5x7_AsciiChar('T',7,6,13,0);
			                 DisplayTohma5x7_AsciiChar('U',7,7,3,0);
			                 DisplayTohma5x7_AsciiChar('e',7,7,9,0);
				               break;
			case 3 :         
				               //Display5x7("-WED",7,105);
			                 DisplayTohma5x7_AsciiChar('W',7,6,13,0);
			                 DisplayTohma5x7_AsciiChar('e',7,7,3,0);
			                 DisplayTohma5x7_AsciiChar('d',7,7,9,0);
				               break;
			case 4 :         
				               //Display5x7("-THU",7,105);
			                 DisplayTohma5x7_AsciiChar('T',7,6,13,0);
			                 DisplayTohma5x7_AsciiChar('h',7,7,3,0);
			                 DisplayTohma5x7_AsciiChar('U',7,7,9,0);
				               break;
			case 5 :        
				               //Display5x7("-FRI",7,105);
			                 DisplayTohma5x7_AsciiChar('f',7,6,13,0);
			                 DisplayTohma5x7_AsciiChar('R',7,7,3,0);
			                 DisplayTohma5x7_AsciiChar('I',7,7,9,0);
				               break;
			case 6 :         
				               //Display5x7("-SAT",7,105);
			                 DisplayTohma5x7_AsciiChar('S',7,6,13,0);
			                 DisplayTohma5x7_AsciiChar('A',7,7,3,0);
			                 DisplayTohma5x7_AsciiChar('T',7,7,9,0);
				               break;		
			case 7 :        
				               //Display5x7("-SUN",7,105);
			                 DisplayTohma5x7_AsciiChar('S',7,6,12,0);
			                 DisplayTohma5x7_AsciiChar('U',7,7,2,0);
			                 DisplayTohma5x7_AsciiChar('n',7,7,9,0);
				               break;			
		}
 
 }




#include "Declare.h"

 ////////////////////////////////////////////////////////////////
 /********************************************************
 FUNCTION:  void My_delay(uint32_t ms)
 DEFINE:    Genral Delay
 *********************************************************/
 void My_delay(uint32_t ms){
	   CLK_SysTickDelay( ms*1000);     /*delay function in ms*/
 }
 ////////////////////////////////////////////////////////////////
 
 ////////////////////////////////////////////////////////////////
 /********************************************************
 FUNCTION:  void I2C_init()
 DEFINE:    initialise i2c
 *********************************************************/
 void I2C_init(){
      SDA_HIGH();
      SCL_HIGH();
      delay_usec(5);
 }

 /********************************************************
 FUNCTION:  void I2C_start(void)
 DEFINE:    start
 *********************************************************/
 void I2C_start(void) {
    SDA_HIGH(); 
	  SCL_HIGH(); 
	  delay_usec(5);
    SDA_LOW();  
	  delay_usec(5);
    SCL_LOW();
}

 /********************************************************
 FUNCTION:  void I2C_stop(void)
 DEFINE:    stop
 *********************************************************/
 void I2C_stop(void) {
    SDA_LOW(); 
	  delay_usec(5);
    SCL_HIGH(); 
	  delay_usec(5);
    SDA_HIGH(); 
	  delay_usec(5);
} 

 /********************************************************
 FUNCTION:  void I2C_Ack(void) 
 DEFINE:    acknolegment
 *********************************************************/
void I2C_Ack(void) {
    SDA_LOW(); 
	  delay_usec(5);
    SCL_HIGH(); 
	  delay_usec(5);
    SCL_LOW(); 
	  SDA_HIGH();
}

 /********************************************************
 FUNCTION:  void I2C_Nack(void)
 DEFINE:    no acknolegment
 *********************************************************/
void I2C_Nack(void) {
    SDA_HIGH(); 
	  delay_usec(5);
    SCL_HIGH(); 
	  delay_usec(5);
    SCL_LOW();
}

 /********************************************************
 FUNCTION:  bool I2C_wAck(void)
 DEFINE:    wait for acknolegment from slave
 *********************************************************/
bool I2C_wAck(void) {
    SDA_HIGH(); 
	  delay_usec(5);
    SCL_HIGH(); 
	  delay_usec(5);
    bool ack = (PC0 == 0);
    SCL_LOW();
  	return ack;
}

/********************************************************
 FUNCTION:  bool I2C_write(uint8_t data)
 DEFINE:    write data
 *********************************************************/

bool I2C_write(uint8_t data) {
    for (i = 0; i < 8; i++) {
        if (data & 0x80) SDA_HIGH(); else SDA_LOW();
        data <<= 1;
        delay_usec(5);
        SCL_HIGH(); 
			  delay_usec(5);
        SCL_LOW();
    }
    return I2C_wAck();
}

/********************************************************
 FUNCTION:  uint8_t I2C_read(bool ack)
 DEFINE:    read data 
 *********************************************************/
uint8_t I2C_read(bool ack) {
    uint8_t data = 0;
    SDA_HIGH();
    for (i = 0; i < 8; i++) {
        data <<= 1;
        SCL_HIGH(); delay_usec(5);;
        if (PC0) data |= 1;
        SCL_LOW();delay_usec(5);;
    }
    if (ack) I2C_Ack(); else I2C_Nack();
    return data;
}
////////////////////////////////////////////////////////////////



/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/////****************************************************************************************
////FUNCTION		:	unsigned char BcdToDec (unsigned char bcdByte)
////DESCRIPTION	: 
////****************************************************************************************/
////unsigned char BcdToDec (unsigned char bcdByte)
////{
////	  return (((bcdByte & 0xF0) >> 4) * 10) + (bcdByte & 0x0F);
////}	//unsigned char BcdToDec (unsigned char bcdByte)
////			
/////****************************************************************************************
////FUNCTION		:	unsigned char DecimalToBCD (unsigned char decimalByte)
////DESCRIPTION	: 
////****************************************************************************************/
////unsigned char DecimalToBCD (unsigned char decimalByte)
////{
////	  return (((decimalByte / 10) << 4) | (decimalByte % 10));
////}//unsigned char DecimalToBCD (unsigned char decimalByte)

/////////////////////////////////////////////////////////////////////////////////////////////////////////////////


////////////////////////////////////////////////////////////////////////////////////////////////////////////
/**************************************************************************************************
FUNCTION		:	void writeTime(uint8_t hh, uint8_t mm, uint8_t ss)
DESCRIPTION	: write time in rtc
**************************************************************************************************/
void writeTime(uint8_t hh, uint8_t mm, uint8_t ss,uint8_t dd,uint8_t dat,uint8_t mon,uint8_t yy) {
    I2C_start();
    I2C_write(0xD0); 
    I2C_write(0x00);   
    I2C_write(ss);
    I2C_write(mm);
    I2C_write(hh);
	  I2C_write(dd);
	  I2C_write(dat);
	  I2C_write(mon);
	  I2C_write(yy);
    I2C_stop();
}
/////////////////////////////////////////////////////////////////////////////////////////////////////////////


/////////////////////////////////////////////////////////////////////////////////////////////////////////////
/**************************************************************************************************
FUNCTION		:	void readTime(uint8_t* hh, uint8_t* mm, uint8_t* ss)
DESCRIPTION	: read time in rtc
**************************************************************************************************/
void readTime(uint8_t* hh, uint8_t* mm, uint8_t* ss,uint8_t* dd,uint8_t* dat,uint8_t* mon,uint8_t* yy) {
    I2C_start();
    I2C_write(0xD0);   
    I2C_write(0x00);   
    I2C_start();       
    I2C_write(0xD1);   
    *ss = I2C_read(1); 
    *mm = I2C_read(1); 
    *hh = I2C_read(1); 
	  *dd = I2C_read(1);
	  *dat = I2C_read(1);
	  *mon = I2C_read(1);
	  *yy = I2C_read(0);
    I2C_stop();
}
/////////////////////////////////////////////////////////////////////////////////////////////////////////////
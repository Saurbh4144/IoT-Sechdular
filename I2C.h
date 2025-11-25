 #ifndef I2C_H
 #define I2C_H
 
 #define bool  unsigned char
	 
 ////////////////////////////////////////////////////////////////////////////////////////////////
 /**************************************************************************************
    SET THE GPIO HIGH AND LOW
 ***************************************************************************************/		
 #define SDA_HIGH()     (GPIO_SetMode(PC, BIT0, GPIO_MODE_INPUT))
 #define SDA_LOW()      { GPIO_SetMode(PC, BIT0, GPIO_MODE_OUTPUT); PC0 = 0; } 
 #define SCL_HIGH()     (GPIO_SetMode(PC, BIT1, GPIO_MODE_INPUT))
 #define SCL_LOW()      { GPIO_SetMode(PC, BIT1, GPIO_MODE_OUTPUT); PC1 = 0; } 
 /////////////////////////////////////////////////////////////////////////////////////////////////
 
 /////////////////////////////////////////////////////////////////////////////////////////////////
 /******************************************************************************************
  INITIALIZE THE FUNCTION
 *******************************************************************************************/
 void My_delay(uint32_t ms);
 void I2C_delay(void);
 
 void I2C_init();
 void I2C_start(void);
 void I2C_stop(void);
 void I2C_Ack(void);
 void I2C_Nack(void);
 bool I2C_wAck(void);
 bool I2C_write(uint8_t data) ;
 uint8_t I2C_read(bool ack);
 
//// unsigned char DecimalToBCD (unsigned char decimalByte);
//// unsigned char DecimalToBCD (unsigned char decimalByte);
 void writeTime(uint8_t hh, uint8_t mm, uint8_t ss,uint8_t dd,uint8_t dat,uint8_t mon,uint8_t yy) ;
 void readTime(uint8_t* hh, uint8_t* mm, uint8_t* ss,uint8_t* dd,uint8_t* dat,uint8_t* mon,uint8_t* yy);
 //////////////////////////////////////////////////////////////////////////////////////////////////
#endif
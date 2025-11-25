void lcd_initial();
void clear();
void clearBody();
void Display6x7(char arr[],unsigned char row, unsigned char column);
//void Display5x7(unsigned char arr[],unsigned char row, unsigned char column,unsigned char ReverseScr);
void Display5x7(char arr[],unsigned char row, unsigned char column);
void Display14x24(int n,unsigned char row, unsigned char column);
void lcd_data(unsigned char dat);
void lcd_cmd(unsigned char cmd);

void Display_Picture(unsigned char pic[]);



void DispCursor(unsigned char row, unsigned char column);
void DispCursor10x7(unsigned char row, unsigned char column,unsigned char ColPosShift,unsigned char Clearcur);
void ClearCursor(unsigned char row, unsigned char column);
void DispCursor8x1(unsigned char row, unsigned char column,unsigned char Clearcur);
void Display5x7_Char(unsigned int arr,unsigned char row, unsigned char column,unsigned char PixelShift);
//void Display5x7_AsciiChar(unsigned char arr,unsigned char row, unsigned char column,unsigned char PixelShift);
void Display5x7_AsciiChar(unsigned char arr,unsigned char row, unsigned char column,unsigned char PixelShift,unsigned char ReverseScr);
void DisplayButtons(unsigned char ButtonArr[], unsigned char column,unsigned char ColPosShift,unsigned char ReverseScr); // Comman Function
void ClearRow(unsigned char row);
void HLiine(unsigned char row, unsigned char column, unsigned char ColPosShift, unsigned char xPosEnd,unsigned char Reversepx );
//void HLiine(unsigned char row, unsigned char column, unsigned char ColPosShift, unsigned char xPosEnd);
void VLiine(unsigned char RowStart,unsigned char RowEnd, unsigned char column, unsigned char ColPosShift);
void Display6x7_Char(unsigned int arr,unsigned char row, unsigned char column,unsigned char PixelShift);
void DispCursor5x7(unsigned char row, unsigned char column,unsigned char ColPosShift,unsigned char Clearcur);
void Glcd_DispRtcDayOnMainScr(char wday);
void Display5x7_ArrChar(char arr[],unsigned char row, unsigned char column,unsigned char PixelShift,unsigned char ndigit);
void DisplayCustomIcon(unsigned char ButtonArr[], unsigned char RowStr,unsigned char Rowend, unsigned char column,unsigned char ColPosShift,unsigned char ReverseScr);





// My Func

void Display5x7_Char_S(unsigned int arr,unsigned char row, unsigned char column,unsigned char PixelShift,unsigned char ReverseScr);

void Display5x7_S(char arr[],unsigned char row, unsigned char column,unsigned char ReverseScr);









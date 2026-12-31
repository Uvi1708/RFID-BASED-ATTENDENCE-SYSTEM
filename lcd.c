#include<lpc21xx.h>

	

void INIT_4(void)
{
	IODIR0|=LCD|RS|E;
	
	delay(50);
	
	IOCLR0=LCD;
	IOSET0=0X30;
	IOSET0=E;
	delay(5);
	IOCLR0=E;
	
	IOCLR0=LCD;
	IOSET0=0X30;
	IOSET0=E;
	delay(3);
	IOCLR0=E;

	IOCLR0=LCD;
	IOSET0=0X30;
	IOSET0=E;
	delay(3);
	IOCLR0=E;
	
	IOCLR0=LCD;
	IOSET0=0X20;
	IOSET0=E;
	delay(3);
	IOCLR0=E;
	
	LCD_COMMAND(0x28);
    LCD_COMMAND(0x0C);
    LCD_COMMAND(0x01);
    LCD_COMMAND(0x06);
}


void LCD_COMMAND(unsigned char cmd)
{
	IOCLR0=LCD;// TO CLEAR THE DATA PINS
	IOSET0=(cmd&0xf0);// ASSIGN COMMAND BYTE TO DATA PIN
	IOCLR0=RS;// TO SELECT THE COMMAND REGISTER
	IOSET0=E;// TO ENABLE 
	delay(2);// TO PROCESS THE COMMAND GIVEN MAX 2 MILLI SECOND
	IOCLR0=E;
	
	IOCLR0=LCD;
	IOSET0=((cmd<<4)&0xf0);
	IOCLR0=RS;// TO SELECT THE COMMAND REGISTER
	IOSET0=E;// TO ENABLE 
	delay(2);// TO PROCESS THE COMMAND GIVEN MAX 2 MILLI SECOND
	IOCLR0=E;// TO DISABLE 
	
}


void LCD_DATA(unsigned char data)
{
	IOSET0=RS;
	
	IOCLR0=LCD;// TO CLEAR THE DATA PINS
	IOSET0=(data&0xf0);// ASSIGN COMMAND BYTE TO DATA PIN
	IOSET0=E;// TO ENABLE 
	delay(2);// TO PROCESS THE COMMAND GIVEN MAX 2 MILLI SECOND
	IOCLR0=E;
	
	IOCLR0=LCD;
	IOSET0=((data<<4)&0xf0);
	//IOSET0=RS;// TO SELECT THE DATA REGISTER
	IOSET0=E;// TO ENABLE 
	delay(2);// TO PROCESS THE COMMAND GIVEN MAX 2 MILLI SECOND
	IOCLR0=E;// TO DISABLE 
}

void string(unsigned char *s)
{
	while(*s)
		LCD_DATA(*s++);
}

void rolling(unsigned char *s)
{
	int i,j=0;
	for(i=0;i<21;i++)
	{
		if(i<=15)
		{
			LCD_COMMAND(0X95-i);
		}
		else
		{
			LCD_COMMAND(0X80);
		}
		if(i>15)
		{
			j++;
			s=s+j;
			string(s);
			delay(75);
		}
		else
		{
			string(s);
			delay(75);
		}
			
		}
	
}

void delay(int ms)
{
	T0PR=15000-1;
	T0TCR=1;
	while(T0TC<ms);
	T0TCR=3;
	T0TCR=0;
}

void attendence_mark(void)
{
	LCD_COMMAND(0X80);
					string((unsigned char *)"  ATTENDENCE ");
					LCD_COMMAND(0XC0);
					string((unsigned char *)"    MARKED ");
					delay(200);
					LCD_COMMAND(0X01);
					delay(100);
}


void unp(void)
{
	LCD_COMMAND(0X80);
					string((unsigned char *)"  UNAUTHORISED ");
					LCD_COMMAND(0XC0);
					string((unsigned char *)"    PERSON ");
					delay(200);
					LCD_COMMAND(0X01);
					delay(100);
}

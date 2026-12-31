#include"header.h"
#include"uart0.c"
#include"lcd.c"
#include"eint.c"

#define ADM 1<<21
#define AM 1<<22
#define UAP 1<<23
#define BZ 1<<18;

unsigned char str[13];

unsigned char id[][13]={"0600680EE989","05005351C6C1","060067E061E0","123456789abc","123123123123"};
unsigned char present[3]={0,0,0};
int mp=0;
volatile int i=0,b=0,idc=0,c_flag=0;  //c flag=checking for tag number match

volatile char temp=0;

volatile int report_flag=0;
volatile int reset_flag=0,ab=0;


int r_flag=0;

int main()
{
	//unsigned int v = IOPIN0;
	l:
	mp=0;
	INIT_4();
	UART0_CONFIG();
	UART0_INT_CONFIG();
	EINT_CONFIG();
	LCD_COMMAND(0X83);
	string((unsigned char *)"RFID BASED  ");
	LCD_COMMAND(0XC0);
	string((unsigned char *)"ATTENDENCE SYSTEM ");
	delay(1000);
	LCD_COMMAND(0X01);
	//delay(50);
	i=0;
	IODIR0|=AM|ADM|UAP|BZ;
	IOSET0|=AM|ADM|UAP|BZ;
	
	while(1)
	{
		if(i==12)
		{
			str[i]='\0';
			U0STR(str);
			U0STR((unsigned char *)"\r\n");
			i=0;
			r_flag=1;
			delay(5);
		}

		if(reset_flag==1)
		{
			LCD_COMMAND(0X01);
			LCD_COMMAND(0X82);
			string((unsigned char *)"NEW SESSION ");
			LCD_COMMAND(0XC5);
			string((unsigned char *)"STARTED ");
			delay(1000);
			reset_flag=0;
			for(b=0;b<3;b++)
			{
				present[b]=0;
			}
			goto l;
		}
		
		if(r_flag==1)
		{
			idc=0;
			while(idc<3)
			{
				if((strcmp((const char*)str,(const char*)id[idc]))==0)
				{
					if(present[idc]==0)
					{
						present[idc]=1;
						for(b=0;b<2;b++)
						{
							IOCLR0|=ADM|BZ;
							attendence_mark();
							IOSET0|=ADM|BZ;
						}	
						mp++;
						break;
					}
				
				else
					{
						IOCLR0|=AM|BZ;
						for(b=0;b<2;b++)
						{
							LCD_COMMAND(0X01);
						 	LCD_COMMAND(0X80);
							string((unsigned char *)"ALREADY MARKED....! ");
							delay(250);
						}
						IOSET0|=AM|BZ;
						break;
					}
				}
				idc++;
			}
			if(idc>=3)
			{
				for(b=0;b<2;b++)
				{
					IOCLR0|=UAP|BZ;
					unp();
					IOSET0|=UAP|BZ;
				}
			}
			r_flag=0;
		}
		if(report_flag==1)
		{
			ab=3-mp;
			LCD_COMMAND(0X01);
			LCD_DATA(mp+'0');
			string((unsigned char *)"  PRESENT");
			LCD_COMMAND(0Xc0);
			LCD_DATA(ab+'0');
			string((unsigned char *)"  ABSENT");
			delay(1000);
			LCD_COMMAND(0X01);
			report_flag=0;
			
		}
		LCD_COMMAND(0X80);
		string((unsigned char *)"TAP YOUT TAG !!");                   		
	}
}

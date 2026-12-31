#include<lpc21xx.h>


void EINT1_ISR(void) __irq
{

	EXTINT=(1<<0);
	report_flag=1;
	VICVectAddr=0;

}

void EINT2_ISR(void) __irq
{
	EXTINT=(1<<3);
	reset_flag=1;
	VICVectAddr=0;
}

void EINT_CONFIG(void)
{
	//PINSEL1&=~(1<<1);
	PINSEL1|=(1<<0);
	PINSEL1|=(3<<8);
//	PINSEL1|=(1<<9);
	
	//PINSEL0 |= (3u<<28);                    // P0.14 = EINT1 on LPC2101
	//PINSEL0 = (PINSEL0 & ~(3u<<30)) | (2u<<30); 
	
	VICIntSelect=0;
	
	VICVectCntl3=(1<<5)|14;
	VICVectAddr3=(unsigned long) EINT1_ISR;
	
	VICVectCntl4=(1<<5)|17;
	VICVectAddr4=(unsigned long) EINT2_ISR;
	
	EXTMODE|=(1<<0)|(1<<3);
	EXTPOLAR=0;
	
	VICIntEnable|=(1<<14)|(1<<17);
}

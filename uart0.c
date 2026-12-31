#include"header.h"

void UART0_ISR(void) __irq
{
	temp=U0IIR;
	if(temp==0x04)
	{
		str[i++]=U0RBR;
	}
	VICVectAddr=0;
}

void U0TX(unsigned char tx)
{
	while(((U0LSR>>5)&1)==0);
	U0THR=tx;
}

void U0STR(unsigned char *s)
{
	while(*s)
		U0TX(*s++);
}


void UART0_INT_CONFIG(void)
{
	VICIntSelect|=0; //IRQ

	VICVectCntl0=(1<<5)|6;
	VICVectAddr0=(unsigned long)UART0_ISR;
	
	VICIntEnable=(1<<6);
	
	U0IER=0X03;
}

void UART0_CONFIG(void)
{
	PINSEL0=1<<0;
	PINSEL0&=~(1<<1);
	PINSEL0|=(1<<2);
	PINSEL0&=~(1<<3);
	U0LCR=0X83;
	U0DLL=97;
	U0DLM=0;
	U0LCR=0X03;
}
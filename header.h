#include<lpc21xx.h>
#include<string.h>
#define LCD 0xf0
#define RS 1<<8
#define E 1<<9


extern volatile char temp;
extern unsigned char str[13]; extern volatile int i;

extern volatile int report_flag;

extern volatile int reset_flag;

void UART0_CONFIG(void);
void UART0_INT_CONFIG(void);
void U0STR(unsigned char *s);
void UART0_ISR(void) __irq;

void U0TX(unsigned char );



void INIT_4(void);
void LCD_COMMAND(unsigned char);
void LCD_DATA(unsigned char);
void delay(int ms);
void string(unsigned char *s);
void rolling(unsigned char *s);

void EINT1_ISR(void) __irq;
void EINT2_ISR(void) __irq;
void EINT_CONFIG(void);

void attendece_mark(void);

void unp(void);

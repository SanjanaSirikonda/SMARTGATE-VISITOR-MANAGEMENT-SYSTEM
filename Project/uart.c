//uart.c
#include <lpc214x.h>// Includes LPC214x microcontroller register definitions
#include "uart.h"// Includes UART function declarations

//system clock defines
#define FOSC 12000000            //12 MHz crystal on the board
#define CCLK (FOSC*5)            //60 MHz
#define PCLK (CCLK/4)            //15 MHz
#define UART_BAUD 9600
#define UART_DIVISOR (PCLK/(16 * UART_BAUD))   //97 -> about 9664 baud

//UxLCR sfr defines
#define _8BITS         3
#define WORD_LEN_BITS _8BITS
#define DLAB_BIT       7

//UxLSR sfr defines
#define DR_BIT         0
#define TEMT_BIT       6

//define for PINSEL0 sfr
#define TXD0_PIN_FUNC  (1<<0)
#define RXD0_PIN_FUNC  (1<<2)

void Init_UART0(void)// Initializes UART0 communication
{
  //cfg p0.0,p0.1 as TXD0,RXD0 pin functions
  PINSEL0&=~((3<<(0*2))|(3<<(1*2)));
  PINSEL0|=TXD0_PIN_FUNC|RXD0_PIN_FUNC;

  //cfg UxLCR:8N1,enable DLAB to cfg baudrate
  U0LCR=(1<<DLAB_BIT)|WORD_LEN_BITS;

  //cfg Baudrate
  U0DLL=UART_DIVISOR;
  U0DLM=UART_DIVISOR>>8;

  //lock cfgd baudrate
  U0LCR&=~(1<<DLAB_BIT);
}
void UART0_TxByte(unsigned char sByte)// Transmits a single byte through UART0
{
  //writing to tx-buff,
  //initiates serialization out
  U0THR=sByte;
  //wait until transmission completion status
  while(((U0LSR>>TEMT_BIT)&1)==0);
}

unsigned char UART0_RxByte(void)
{
  //wait until reception completion status
  //i.e serialization in & buffering
  while(((U0LSR>>DR_BIT)&1)==0);
  //return received byte
  return U0RBR;
}

//send a whole string, e.g. UART0_TxStr("SMARTGATE READY\r\n");
void UART0_TxStr(char *s)
{
  while(*s)
    UART0_TxByte(*s++);
}

//send a number with a fixed number of digits (leading zeros)
//e.g. UART0_TxNum(9,2) sends "09", UART0_TxNum(1001,4) sends "1001"
void UART0_TxNum(unsigned int num, int digits)
{
        // Declares a buffer to store number digits
  char buf[10];
  // Declares a loop counter
  int i;

  if(digits>10)// Limits the maximum number of digits to 10
    digits=10;

  for(i=digits-1;i>=0;i--) // Extracts digits and stores them in reverse order
  {
    buf[i]='0'+(num%10); // Converts each digit into its ASCII character
    num/=10;// Removes the last digit
  }
  for(i=0;i<digits;i++)// Transmits the digits through UART0
    UART0_TxByte(buf[i]);
}

//send time as HH:MM:SS
void UART0_TxTime(unsigned int h, unsigned int m, unsigned int s)
{
  UART0_TxNum(h,2); UART0_TxByte(':');// Sends hours followed by a colon
  UART0_TxNum(m,2); UART0_TxByte(':');// Sends minutes followed by a colon
  UART0_TxNum(s,2);// Sends seconds
}

//send date as DD/MM/YYYY
void UART0_TxDate(unsigned int d, unsigned int m, unsigned int y)
{
  UART0_TxNum(d,2); UART0_TxByte('/'); // Sends month followed by a slash
  UART0_TxNum(m,2); UART0_TxByte('/'); // Sends month followed by a slash
  UART0_TxNum(y,4);// Sends year using four digits
}

//uart.h
#ifndef UART_H// Header file for UART0 serial communication functions.
#define UART_H

void Init_UART0(void);// Initializes UART0 with the required baud rate and communication settings.
void UART0_TxByte(unsigned char);// Transmits (sends) a single byte of data through UART0.
unsigned char UART0_RxByte(void);// Receives a single byte of data through UART0.
void UART0_TxStr(char *);// Transmits (sends) a string of characters through UART0.Used to send messages from the microcontroller to a serial terminal.
void UART0_TxNum(unsigned int, int);// Converts an unsigned integer into characters and transmits it through UART0.second argument specifies the number of digits to transmit
void UART0_TxTime(unsigned int, unsigned int, unsigned int);   //HH:MM:SS
void UART0_TxDate(unsigned int, unsigned int, unsigned int);   //DD/MM/YYYY

#endif// End of header guard.
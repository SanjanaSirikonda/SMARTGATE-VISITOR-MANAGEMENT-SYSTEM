/*LCD Data lines connected---P0.8-P0.15
rs-P0.16
en-P0.17
rw--gnd*/

#include<LPC21xx.h>// Includes LPC21xx register definitions
#include"delay.h"// Includes delay function declarations
#include"defines.h"// Includes bit manipulation macros
#include"types.h"// Includes user-defined data types
#include"lcd.h"// Includes LCD function declarations
void InitLCD(void)// Initializes the LCD
{

/*      WRITEBYTE(IODIR0,8,0xff);//P0.8-P0.15 are output pins
        SETBIT(IODIR0,16);//Make P0.16 pin as output
        SETBIT(IODIR0,17);//Make P0.17 pin as output
        */
        IODIR0|=(0x3ff<<8);//P0.8-P0.17 are set asoutput direction
        delay_ms(15);//min. delay after power supply is given to the LCD
        CmdLCD(0x30); // Sends the initial LCD initialization command
        delay_ms(5);
        CmdLCD(0x30);// Repeats the initialization command
        delay_us(160);
        CmdLCD(0x30);// Sends the initialization command again
        delay_us(160);
        CmdLCD(0x38);//8-bit interface with 5*7 font
        CmdLCD(0x01);//Clear the screen
        CmdLCD(0x06);//Inc the cursor after every byte written to the disp
        CmdLCD(0x0F);//Display on cursor on with blinking option
}
// Writes a command or data byte to the LCD
void WriteLCD(u8 val)
{
         //RW as 0
        WRITEBYTE(IOPIN0,8,val);//write the cmd
        SETBIT(IOSET0,17);//en is high
        delay_us(1);//min 450 nsec
        SETBIT(IOCLR0,17);//en high to low
        // Waits for LCD operation to complete
        delay_ms(2);
}
// Sends a command to the LCD
void CmdLCD(u8 cmd)
{
        SETBIT(IOCLR0,16);//RS as 0
          // Sends the command to the LCD
        WriteLCD(cmd);
}
// Sends a character to the LCD
void CharLCD(u8 dat)
{
        SETBIT(IOSET0,16);//RS as 1
        // Sends the character to the LCD
        WriteLCD(dat);
}
// Displays a string on the LCD
void StrLCD(u8 *ptr)
{
         // Sends characters until the null terminator is reached
        while(*ptr!='\0')
                 // Displays the current character and moves to the next
                CharLCD(*ptr++);

}
// Displays an unsigned 32-bit integer on the LCD
void U32LCD(u32 num)
{
         // Declares a signed variable for array indexing
        s8 i=0;
        // Array to store individual digits
        u8 a[10];
         // Checks whether the number is zero
        if(num==0)
        {
                // Displays zero
                CharLCD('0');
        }
        else
        {
                 // Extracts digits one by one in reverse order
                while(num)
                {
                        // Stores the remainder as an ASCII digit
                        a[i++]=num%10+48;
                         // Removes the last digit
                        num/=10;
						 }
                // Displays the digits in correct order
                for(--i;i>=0;i--)
                {
                        CharLCD(a[i]);
                }
        }
}

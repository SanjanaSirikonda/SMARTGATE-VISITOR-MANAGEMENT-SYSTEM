#include<LPC21xx.h>
#include"delay.h"
#include "keypad.h"
// Defines maximum time to wait for key release (1 second)
#define MAX_RELEASE_MS 1000
// Initializes the keypad GPIO pins
void Init_Keypad(void)
{

        //P1.16-P1.19 pins(rows) configure as output pins
        PINSEL2&=~(1<<3);
          // Configures keypad row pins as outputs
        IODIR1|=0xf<<16;

}
// Clears all keypad row pins
void Init_rows(void)
{
                IOCLR1=0xf<<16;//P1.16 - P1.19 port pins are cleared

}
// Checks whether any keypad column is pressed
int colstatus(void)
{
         // Returns 1 if all columns are HIGH (no key pressed)
        if(((IOPIN1>>20)&0xf)==0xf)
                return 1;
        // Returns 0 if any column is LOW (key pressed)
        else
                return 0;
}
// Identifies which keypad row contains the pressed key
int row_val(void)
{
        // Declares a variable to scan the rows
        int i;
        // Scans keypad rows from P1.16 to P1.19
        for(i=16;i<20;i++)
        {
                 // Makes one row LOW at a time
                IOPIN1=((IOPIN1&~(0xf<<16))|(~(1<<i)));
                // Checks whether any column becomes LOW
                if(((IOPIN1>>20)&0xf)<0xf)
                         // Returns the detected row number (0 to 3)
                        return (i-16);
        }
		// Returns -1 if no row is detected
        return -1;
}
// Identifies which keypad column contains the pressed key
int col_val(void)
{
        // Checks whether column 0 is LOW
          if(((IOPIN1>>20)&1)==0)
                                return 0;
           // Checks whether column 1 is LOW
                else if(((IOPIN1>>21)&1)==0)
                                return 1;
                // Checks whether column 2 is LOW
                else if(((IOPIN1>>22)&1)==0)
                                return 2;
                // Otherwise, returns column 3
                else
                        return 3;
}
// Waits until the pressed key is released or timeout occurs
static void WaitRelease(void){
// Declares a variable for counting milliseconds
int t;
  // Waits for key release up to 1000 milliseconds
for(t=0;t<MAX_RELEASE_MS&&!colstatus();t++)
 // Adds a delay of 1 millisecond
delay_ms(1);
}
// Stores the characters corresponding to keypad positions
static const char keys[4][4]={
                {'1','2','3','A'},
                {'4','5','6','B'},
                {'7','8','9','C'},
                {'*','0','#','D'}
        };
// Reads a key from the keypad and returns its character
char keypad(void)
{
         // Variables to store detected row and column
        int r,c;
        // Initializes keypad GPIO pins
        Init_Keypad();

         // Makes all keypad rows LOW
        Init_rows();
        // Waits until a key is pressed
		 while(colstatus());
         // Adds debounce delay
        delay_ms(20);
         // Detects the pressed key's row
        r=row_val();
        // Detects the pressed key's column
        c=col_val();
          // Clears all keypad rows
        Init_rows();
        // Waits until the key is released
        WaitRelease();
         // Adds debounce delay after release
        delay_ms(20);
        // Checks whether a valid row was detected
        if(r<0)
                return 0;
        // Returns the corresponding keypad character
        return keys[r][c];
}
char GetKey(void)
{
        int r,c;
        // Variables to store detected row and column
        Init_Keypad();
        // Initializes keypad GPIO pins
        Init_rows();
         // Returns 0 if no key is pressed
        if(colstatus())
             return 0;
        // Adds debounce delay
        delay_ms(20);
         // Checks again to confirm the key press
        if(colstatus())
                return 0;
        // Detects the pressed key's row
        r= row_val();
        // Detects the pressed key's column
        c= col_val();
        // Clears all keypad rows
        Init_rows();
        // Waits until the key is released
        WaitRelease();
        // Adds debounce delay after release
        delay_ms(20);
		 // Returns 0 if no valid row is detected
        if(r<0)
                return 0;
        // Returns the corresponding keypad character
        return keys[r][c];
}
                       

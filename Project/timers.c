#include <LPC21xx.h>  
#include "types.h"
#include "timers.h"
#define PCLK          15000000          // Defines the peripheral clock frequency as 15 MHz
#define TICKS_PER_MS  (PCLK/1000)   // Defines timer ticks required for 1 millisecond

//Timer0 runs freely and counts milliseconds in T0TC.
//No interrupt is needed: the code just reads T0TC.
void Init_Timer0(void)
{
  T0TCR=0x02;               //reset the counter
  T0PR =TICKS_PER_MS-1;     //T0TC goes up by 1 every 1 ms
  T0MCR=0;                  //no match actions, free running
  T0TCR=0x01;               //start
}

u32 Millis(void)// Returns the current Timer0 counter value in milliseconds
{
  return T0TC;
}
// Calculates elapsed milliseconds from the given start time
// Also handles Timer0 counter overflo
u32 ElapsedMs(u32 start)
{
  return T0TC-start;
}


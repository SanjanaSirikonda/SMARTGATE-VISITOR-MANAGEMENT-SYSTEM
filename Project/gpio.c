//gpio.c  -  entry (SW1) and exit (SW2) switches
// Includes LPC214x register definitions
#include <lpc214x.h>
#include "types.h"
#include "delay.h"
#include "gpio.h"

#define DEBOUNCE_MS  20

//select GPIO function for one port 0 pin (PINSEL bits = 00)
static void SetPinGPIO(u32 pin)
{
  // Selects GPIO function for Port 0 pins 0 to 15
  if(pin<16)
    PINSEL0&=~(3<<(pin*2));
  else
        // Selects GPIO function for Port 0 pins 16 to 31
    PINSEL1&=~(3<<((pin-16)*2));
}
// Initializes the entry and exit switches

void Init_GPIO(void)
{
  // Configures entry switch pin as GPIO
  SetPinGPIO(SW_ENTRY_PIN);
   // Configures exit switch pin as GPIO
  SetPinGPIO(SW_EXIT_PIN);

  //both switch pins as inputs
  IODIR0&=~((1<<SW_ENTRY_PIN)|(1<<SW_EXIT_PIN));
}
// Checks whether the specified switch is pressed
u32 SwitchPressed(u32 pin)
{
  if((IOPIN0&(1<<pin))==0)              //pressed (active low)
  {
// Adds delay to eliminate switch bouncing
    delay_ms(DEBOUNCE_MS);
    if((IOPIN0&(1<<pin))==0)            //still pressed -> real press
    {
      while((IOPIN0&(1<<pin))==0);      //wait for release
// Adds debounce delay after release
      delay_ms(DEBOUNCE_MS);
      // Returns 1 when a valid press is detected
      return 1;
    }
	 }
  // Returns 0 if the switch is not pressed
  return 0;
}
// Checks whether the entry switch is pressed
u32 EntrySwitch(void)
{
  // Calls SwitchPressed() with the entry switch pin
  return SwitchPressed(SW_ENTRY_PIN);
}
// Checks whether the exit switch is pressed
u32 ExitSwitch(void)
{
  // Calls SwitchPressed() with the exit switch pin
  return SwitchPressed(SW_EXIT_PIN);
}

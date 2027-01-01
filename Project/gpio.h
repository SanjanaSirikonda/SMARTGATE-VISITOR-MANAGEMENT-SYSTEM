//gpio.h
// Prevents multiple inclusion of this header file
#ifndef GPIO_H
#define GPIO_H

#include "types.h"

//switch pins on port 0 (active low: reads 0 when pressed)
//CHANGE THESE to match your board / project spec
#define SW_ENTRY_PIN  18     //SW1 -> P0.18
#define SW_EXIT_PIN   19     //SW2 -> P0.19
// Function declaration to initialize GPIO pins
void Init_GPIO(void);
u32  SwitchPressed(u32 pin);   //1 once per press (debounced)
u32  EntrySwitch(void);   //Function declaration to check entry switch (SW1)
u32  ExitSwitch(void);  // Function declaration to check exit switch (SW2)
// Ends the header guard
#endif

//timers.h
#ifndef TIMERS_H// Prevents multiple inclusion of this header file
#define TIMERS_H

#include "types.h"// Includes user-defined data types like u32

void Init_Timer0(void);// Function declaration to initialize Timer0
u32  Millis(void);              //milliseconds since Init_Timer0()
u32  ElapsedMs(u32 start);      //milliseconds since 'start'

#endif

//menu.h
// Prevents multiple inclusion of this header file
#ifndef MENU_H
#define MENU_H
// Includes user-defined data types like u32
#include "types.h"

void AdminMenu(void);              //call when SW3 is pressed
u32  CalcDOW(u32 d,u32 m,u32 y);   //0=SUN .. 6=SAT

#endif // Ends the header guard


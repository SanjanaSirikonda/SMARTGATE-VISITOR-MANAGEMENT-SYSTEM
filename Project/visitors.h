//visitors.h
#ifndef VISITORS_H// Prevents multiple inclusion of this header file
#define VISITORS_H

#include "types.h"// Includes user-defined data types

#define MODE_ENTRY  1           //SW1 pressed
#define MODE_EXIT   2           //SW2 pressed

void Visitors_Init(void);// Initializes the visitor management system
u32  Visitor_Validate(u32 id);// Initializes the visitor management system
void Visitor_Process(u32 id,u32 mode);   //mode = MODE_ENTRY (SW1) or MODE_EXIT (SW2)
u32  GetOccupancy(void);                 //number of visitors inside now

#endif// Ends the header file inclusion guard

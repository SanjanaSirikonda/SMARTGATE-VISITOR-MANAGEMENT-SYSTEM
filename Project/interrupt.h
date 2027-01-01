//interrupt.h
#ifndef INTERRUPT_H
#define INTERRUPT_H

#include "types.h"
  //set to 1 by the SW3 interrupt
extern volatile u32 admin_request;
// Function declaration to initialize External Interrupt 1
void Init_EINT1(void);
// Ends the header guard
#endif

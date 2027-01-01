//interrupt.c
#include <LPC21xx.h>
#include "types.h"
#include "interrupt.h"

#define EINT1_VIC_CHNO  15     //EINT1 is VIC channel 15
// Stores the admin request flag
// volatile ensures the variable is accessed whenever required
volatile u32 admin_request=0;
// Interrupt Service Routine for External Interrupt 1
// __irq specifies that this function is an IRQ handler
void EINT1_ISR(void) __irq
{
  // Sets the admin request flag when SW3 is pressed
  admin_request=1;
  EXTINT=(1<<1);        //clear EINT1 flag
  VICVectAddr=0;        //tell the VIC the interrupt is finished
}
// Initializes External Interrupt 1
void Init_EINT1(void)
{
  //P0.3 as EINT1 (PINSEL0 bits 7:6 = 11)
  PINSEL0|=(3<<6);

  //falling edge (switch is active low)
  EXTMODE |= (1<<1);    //edge triggered
  EXTPOLAR&=~(1<<1);    //falling edge
  EXTINT=(1<<1);        //clear any old flag

  // Configures EINT1 as an IRQ interrupt
  VICIntSelect&=~(1<<EINT1_VIC_CHNO);
    // Assigns the EINT1 ISR to VIC vector slot 0
  VICVectAddr0=(u32)EINT1_ISR;
  // Enables slot 0 and assigns EINT1 interrupt channel
  VICVectCntl0=(1<<5)|EINT1_VIC_CHNO;
  // Enables EINT1 interrupt in the VIC
  VICIntEnable=(1<<EINT1_VIC_CHNO);
}

// Includes user-defined data types like u32
#include"types.h"
// Generates delay in microseconds
void delay_us(u32 tdly )
{
         // Converts microseconds into loop iterations
        tdly*=12;
        // Executes the delay loop
        while(tdly--);
}
// Generates delay in milliseconds
void delay_ms(u32 tdly)
{
         // Converts milliseconds into loop iterations
        tdly*=12000;
        // Executes the delay loop
        while(tdly--);

}
// Generates delay in seconds
void delay_s(u32 tdly)
{
        // Converts seconds into loop iterations
        tdly*=12000000;
         // Executes the delay loop
        while(tdly--);
}

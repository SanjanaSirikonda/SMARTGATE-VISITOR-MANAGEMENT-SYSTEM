#ifndef RTC_H// Prevents multiple inclusion of this header file
#define RTC_H
#include"types.h"// Includes user-defined data types like u32 and s32
enum days{SUN,MON,TUE,WED,THU,FRI,SAT};// Defines the days of the week with values from 0 to 6
void RTC_Init(void);// Function declaration to initialize the RTC
void GetRTCTimeInfo(s32 *,s32 *,s32 *);// Function declaration to get hours, minutes and seconds
void DisplayRTCTime(u32,u32,u32);// Function declaration to display time in hours, minutes and seconds
void GetRTCDateInfo(s32 *,s32 *,s32 *);
// Function declaration to display date, month and year
void DisplayRTCDate(u32,u32,u32);
// Function declaration to set hours, minutes and seconds
void SetRTCTimeInfo(u32,u32,u32);
void SetRTCDateInfo(u32,u32,u32);// Function declaration to set day, month and year

void GetRTCDay(s32 *);// Function declaration to get the current day of the week
void DisplayRTCDay(u32);// Function declaration to display the day of the week
void SetRTCDay(u32);// Function declaration to set the day of the week
#endif// Ends the header guard

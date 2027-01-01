 //visitors.c-Handles visitor entry, exit, occupancy and duration tracking
#include "types.h" // User-defined data types
#include "lcd.h"// LCD display functions
#include "uart.h" // UART communication functions
#include "rtc.h"// RTC date and time functions
#include "database.h" // Visitor ID database functions
#include "visitors.h" // Visitor function declarations and macros

//one record per valid ID (same position as in valid_ids[])
typedef struct
{
  u32 inside;                        //1 = inside, 0 = outside
  u32 in_date, in_month, in_year;    //entry date
  u32 in_hour, in_min, in_sec;       //entry time
} VISITOR;

static VISITOR visitors[MAX_IDS];    //kept in RAM, lost on reset
static u32 occupancy; // Tracks current occupancy

//print a 2-digit number on the LCD, e.g. 5 -> "05"
static void LCD2(u32 n)
{  CharLCD('0'+(n/10)%10);  // Display tens digit
 CharLCD('0'+n%10); // Display units digit


}
// Displays messages on both LCD rows
static void ShowMsg(char *line1,char *line2)
{
  CmdLCD(0x01);// Clear LCD
  CmdLCD(0x80); // Move cursor to first row
  StrLCD((u8 *)line1); // Display first message
  CmdLCD(0xC0);// Move cursor to second row
  StrLCD((u8 *)line2); // Display second message
}
static void LogID(u32 id)// Logs visitor ID along with current RTC time through UART
{
  s32 h,m,s; // Variables for current time

  GetRTCTimeInfo(&h,&m,&s);// Read current RTC time
  UART0_TxTime(h,m,s);// Transmit time through UART
  UART0_TxStr(" ID="); // Transmit ID label
  UART0_TxNum(id,4); // Transmit four-digit visitor ID
}

  //seconds since 01/01/2000 00:00:00 (valid for years 2000..2099)
//using the date as well makes visits across midnight work
static u32 ToSeconds(u32 d,u32 mo,u32 y,u32 h,u32 mi,u32 s)
{
  static const u32 days_before[12]={0,31,59,90,120,151,181,212,243,273,304,334};
  u32 days;

  days  = (y-2000)*365 + (y-2000+3)/4;   //+1 day for each earlier leap year
  days += days_before[mo-1] + (d-1);// Total elapsed days
  if(mo>2 && (y%4)==0)                   //29 Feb of this year already passed
    days++; // Add extra leap-year day

  return days*86400 + h*3600 + mi*60 + s;// Convert days and time into total seconds
}
void Visitors_Init(void)// Initializes all visitor statuses as outside
{
  u32 i;// Loop counter

  for(i=0;i<MAX_IDS;i++)
    visitors[i].inside=0;  // Set visitor status to outside
}

u32 GetOccupancy(void)// Returns the current number of visitors inside
{
  return occupancy;// Return occupancy count
}

//check the ID against the Flash list (after 4 digits + #)
//unknown ID -> LCD "INVALID ID / ACCESS DENIED" and UART log
u32 Visitor_Validate(u32 id)
{
  if(FindID(id)>=0) // Check whether ID exists
    return 1; // Return 1 if ID is valid

  ShowMsg("INVALID ID","ACCESS DENIED");// Display rejection message
  LogID(id);// Log invalid visitor ID
  UART0_TxStr("INVALID ID ACCESS DENIED\r\n");// Send rejection log
  return 0; // Return 0 if ID is invalid
}
// Processes visitor entry (SW1) and exit (SW2)
void Visitor_Process(u32 id,u32 mode)
{
  s32 idx; // Stores visitor database index
  s32 h,m,s,d,mo,y;// Stores current RTC date and time
  u32 dur,dh,dm,ds,t_in,t_out;// Stores current RTC date and time
  VISITOR *v;// Pointer to visitor record

  idx=FindID(id);// Find visitor ID in database

  if(idx<0)                  //safety: should already be validated
  {
    Visitor_Validate(id);// Display invalid ID message
    return;// Stop processing
  }
  v=&visitors[idx]; // Point to corresponding visitor record

  GetRTCTimeInfo(&h,&m,&s);// Read current RTC time
  GetRTCDateInfo(&d,&mo,&y);// Read current RTC date

  //---- ENTRY (SW1) ----
  if(mode==MODE_ENTRY) // Check for entry request
  {
    if(v->inside)                            //duplicate entry
    {
      ShowMsg("ENTRY REJECTED","ALREADY INSIDE");// Display error
      LogID(id); // Log visitor ID and time
      UART0_TxStr(" ENTRY REJECTED | ALREADY INSIDE\r\n");
      return;
    }

    v->inside=1;// Mark visitor as inside
    v->in_date=d;  v->in_month=mo; v->in_year=y; // Store entry date,month,year
    v->in_hour=h;  v->in_min=m;    v->in_sec=s; // Store entry hour,minute,second
    occupancy++;  // Increment occupancy count
        //LCD: ENTRY SUCCESS / ID:1001 IN:01
    CmdLCD(0x01); // Clear LCD
    CmdLCD(0x80); // Move cursor to first row
    StrLCD((u8 *)"ENTRY SUCCESS"); // Move cursor to first row
    CmdLCD(0xC0); // Move cursor to second row
    StrLCD((u8 *)"ID:");  // Display ID label
    U32LCD(id);// Display visitor ID
    StrLCD((u8 *)" IN:");// Display occupancy label
    LCD2(occupancy); // Display occupancy in two digits

    LogID(id); // Log visitor ID and entry time
	 UART0_TxStr(" ENTRY | INSIDE=");// Transmit entry status
    UART0_TxNum(occupancy,2); // Transmit occupancy count
    UART0_TxStr("\r\n"); // Move to next UART line
  }
  //---- EXIT (SW2) ----
  else
  {
    if(v->inside==0)                         //exit without entry
    {
      ShowMsg("EXIT REJECTED","NOT INSIDE"); // Display error
          LogID(id); // Log visitor ID and time
          UART0_TxStr("EXIT REJECTED|NOT INSIDE\r\n");
      return; // Stop invalid exit
    }

    t_in =ToSeconds(v->in_date,v->in_month,v->in_year,v->in_hour,v->in_min,v->in_sec); // Convert stored entry date and time into seconds
    t_out=ToSeconds(d,mo,y,h,m,s);// Convert current exit date and time into seconds
    dur=(t_out>=t_in)?(t_out-t_in):0; // Calculate total stay duration
    dh=dur/3600;  // Calculate duration hours
    dm=(dur%3600)/60; // Calculate remaining minutes
    ds=dur%60; // Calculate remaining seconds

    v->inside=0;  // Mark visitor as outside
    occupancy--;  // Decrement occupancy count
    // Display exit success and total stay duration
    CmdLCD(0x01); // Clear LCD
    CmdLCD(0x80); // Move cursor to first row
    StrLCD((u8 *)"EXIT SUCCESS");// Display exit success message
    CmdLCD(0xC0);// Move cursor to second row
    StrLCD((u8 *)"DUR:");  // Display duration label
    LCD2(dh); CharLCD(':');  // Display duration hours;separator
    LCD2(dm); CharLCD(':'); // Display duration minutes;separator
    LCD2(ds);// Display duration seconds

    LogID(id); // Log visitor ID and exit time
    UART0_TxStr(" EXIT | DURATION="); // Transmit exit status
    UART0_TxTime(dh,dm,ds); // Transmit total stay duration
    UART0_TxStr(" | INSIDE=");// Transmit occupancy label
    UART0_TxNum(occupancy,2);// Transmit occupancy label
    UART0_TxStr("\r\n"); // Move to next UART line
  }
}

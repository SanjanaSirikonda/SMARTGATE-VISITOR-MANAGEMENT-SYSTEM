//menu.c  -  admin session: SW3 (EINT1) -> password -> edit RTC
#include "types.h"
#include "lcd.h"
#include "delay.h"
#include "keypad.h"
#include "uart.h"
#include "rtc.h"
#include "timers.h"
#include "database.h"
#include "visitors.h"
#include "menu.h"

#define MENU_TIMEOUT_MS  60000   //60 s with no key press -> close session
#define MAX_ATTEMPTS     3       //wrong passwords allowed before lockout
#define LOCKOUT_MS       30000   //admin locked for 30 s

#define READ_OK        1         //# pressed with all digits
#define READ_CANCEL    0         //* (cancel) or D (exit) pressed
#define READ_TIMEOUT  (-1)       //no key for 60 s

static u32 fail_count=0;// Stores the number of consecutive failed admin login attempts.
static u32 locked=0;// Indicates whether the admin account is locked. 0 = Unlocked, 1 = Locked.
static u32 lock_start=0;// Stores the time (in milliseconds) when the admin lock was started.
// Array containing the abbreviated names of the seven days.Each string contains 3 characters and one null terminator.
static char day_names[7][4]={"sun","mon","tue","wed","thu","fri","sat"};

//---------------- small helpers ----------------

static void ShowMsg(char *line1,char *line2)// Function to display two messages on the LCD.line1 = Message displayed on the first LCD row.line2 = Message displayed on the second LCD row.
{
  CmdLCD(0x01);// Clear the LCD display.
  CmdLCD(0x80); // Move the cursor to the first row, first column.
  StrLCD((u8 *)line1);// Display the first message on LCD line 1.
  CmdLCD(0xC0);// Move the cursor to the second row, first column.
  StrLCD((u8 *)line2);// Display the second message on LCD line 2.
}

static void LCD2(u32 n)// Display the second message on LCD line 2.
{
  CharLCD('0'+(n/10)%10);// Extract the tens digit and convert it into an ASCII character.
  CharLCD('0'+n%10);// Extract the units digit and convert it into an ASCII character.
}
// Function to transmit the current RTC time through UART.
//"HH:MM:SS " at the start of a log line
static void LogTime(void)
{
  s32 h,m,s;// Variables to store hours, minutes and seconds.

  GetRTCTimeInfo(&h,&m,&s);  // Read the current time from the RTC.
  UART0_TxTime(h,m,s); // Transmit the formatted time through UART.
  UART0_TxStr(" "); // Transmit the formatted time through UART.
}
// Function to transmit the current RTC date and time along with the weekday through UART.
//"DD/MM/YYYY HH:MM:SS" (old/new RTC values)
static void LogDateTime(void)
{
  s32 h,m,s,d,mo,y,dow;// Variables to store RTC date, time and weekday.

  GetRTCDateInfo(&d,&mo,&y);// Read the current date from RTC.
  GetRTCTimeInfo(&h,&m,&s);// Read the current time from RTC.
  GetRTCDay(&dow); // Read the current day of the week.

  UART0_TxDate(d,mo,y); // Transmit the date in DD/MM/YYYY format.
  UART0_TxStr(" ");// Transmit a space separator.
  UART0_TxTime(h,m,s);// Transmit the current time in HH:MM:SS format.
  UART0_TxStr(" "); // Transmit a space separator.
  UART0_TxStr(day_names[dow%7]);// Transmit the weekday name.dow % 7 ensures the array index is between 0 and 6.
}
static void LogOld(void){// Function to log the old RTC date and time.Called before updating the RTC values.
UART0_TxStr("RTC OLD:"); // Transmit the OLD RTC label.
LogDateTime(); // Transmit the current RTC date, time and weekday.
UART0_TxStr("\r\n");// Move to the next line in the UART terminal.
}
static void LogNew(void){// Function to log the new RTC date and time.Called after updating the RTC values.
UART0_TxStr("RTC NEW:"); // Transmit the NEW RTC label.
LogDateTime();// Transmit the updated RTC date, time and weekday.
UART0_TxStr("\r\n");// Move to the next line in the UART terminal.
}
//---------------- ADMIN SESSION STATUS ----------------

static void SessionClosed(void)// Function to indicate that the administrator session has ended.
{
  UART0_TxStr("ADMIN SESSION CLOSED\r\n");// Display the session-closed message through UART.
}

static void SessionTimeout(void)// Function to handle administrator session timeout.
{
  ShowMsg("SESSION TIMEOUT",""); // Display the session timeout message on the LCD.
  LogTime();// Transmit the current time through UART.
  UART0_TxStr("ADMIN TIMEOUT\r\n");  // Log the administrator timeout event.

  delay_ms(2000);// Keep the timeout message visible for 2 seconds.
}

//Line 1: prompt.  Line 2: digits typed, then " #=OK".
//Reads exactly n digits, then #.
//hide=1 shows '*' for each digit (password).
//* cancels, D exits, 60 s without a key -> timeout.
static s32 ReadDigits(char *prompt,u8 *buf,u32 n,u32 hide)
{
  u32 len=0; // Stores the number of digits entered by the user.
  u32 last_key=Millis();// Record the current system time when input begins.Used to calculate keypad input timeout.
  char key; // Stores the key received from the keypad.

  ShowMsg(prompt,"");// Display the input prompt on the LCD.
  CmdLCD(0xC0+n+1);// Move the cursor to the position after the required input area.
  StrLCD((u8 *)"#=OK");// Display the confirmation instruction.
  CmdLCD(0xC0);// Move the cursor to the beginning of the second LCD row.This is where the entered digits will appear.
   while(1)// Continue reading keypad input until the user confirms,cancels or the session times out.
  {
    if(ElapsedMs(last_key)>=MENU_TIMEOUT_MS)// Check whether the time elapsed since the last key press has reached the configured menu timeout.
      return READ_TIMEOUT;// Return the timeout status.

    key=GetKey();// Read a key from the keypad.
    if(key==0)// If no key is pressed, continue the loop.
      continue;
    last_key=Millis(); // Update the last key press time.This restarts the timeout period.

    if(key>='0' && key<='9' && len<n) // Check whether the pressed key is a digit and the maximum required number of digits is not reached.
    {
      buf[len]=key-'0'; // Convert the ASCII digit into its numerical value and store it in the input buffer.
      CmdLCD(0xC0+len);// Move the LCD cursor to the current digit position.
      CharLCD(hide?'*':key); // Display '*' if hide is enabled.Otherwise, display the actual pressed digit.
      len++;// Increment the digit counter.
    }
    else if(key=='*')// '*' key is used to delete the last entered digit.
    {
    if(len==0) // If no digit has been entered, cancel the input.
    return READ_CANCEL;
    len--;// Decrease the digit counter to point to the last digit.
    CmdLCD(0xC0+len);// Move the cursor to the last entered digit position.
    CharLCD(' ');// Clear the last entered digit from the LCD.
        CmdLCD(0xC0+len);// Move the cursor back to the erased digit position.
    }
    else if(key=='D')// 'D' key is used to cancel the current input operation.
      return READ_CANCEL;// Return the cancellation status.
    else if(key=='#' && len==n) // '#' key confirms the input only when the required number of digits has been entered.
      return READ_OK; // Return the successful input status.
  }
}

//---------------- date helpers ----------------

static u32 IsLeap(u32 y)// Function to check whether a given year is a leap year.Returns 1 if it is a leap year, otherwise returns 0.
{
  return ((y%4==0) && ((y%100!=0) || (y%400==0))); // A year is a leap year if:
    // 1. It is divisible by 4.
    // 2. It is not divisible by 100, OR it is divisible by 400.
}

static u32 DaysInMonth(u32 m,u32 y)// Function to calculate the number of days in a given month.m = Month number (1 to 12).y = Year.
{
  static const u8 dim[12]={31,28,31,30,31,30,31,31,30,31,30,31}; // Array containing the normal number of days in each month.February is initially considered to have 28 days.

  if(m==2 && IsLeap(y))// Check whether the month is February and the given year is a leap year.
    return 29;
  return dim[m-1];// Return the number of days in the specified month.m-1 is used because array indexing starts from zero.
}

//day of week from the date: 0=SUN .. 6=SAT
u32 CalcDOW(u32 d,u32 m,u32 y)
{
  static const u8 t[12]={0,3,2,5,0,3,5,1,4,6,2,4};// Lookup table used in the weekday calculation algorithm.

  if(m<3)// For January and February, consider the previous year.while calculating the day of the week.
    y--;
  return (y+y/4-y/100+y/400+t[m-1]+d)%7; // Calculate the weekday using the Gregorian calendar formula.The final modulo 7 gives a result between 0 and 6.
}

// Function to check whether the RTC can be modified.
// RTC editing is allowed only when nobody is inside the premises.
//
// Returns:
// 1 = No visitors inside; RTC editing is allowed.
// 0 = Visitors are inside; RTC editing is denied.
static u32 OccupancyZero(void)
{
  u32 n=GetOccupancy();// Get the current number of visitors inside the premises.

  if(n==0) // Check whether occupancy is zero.
    return 1; // Allow RTC editing when nobody is inside.

  CmdLCD(0x01);// Clear the LCD display.
  CmdLCD(0x80);// Move cursor to the first row.
  StrLCD((u8 *)"RTC EDIT DENIED"); // Display the RTC editing restriction message.
  CmdLCD(0xC0);// Move cursor to the second row.
  StrLCD((u8 *)"VISITORS IN: ");// Display the visitor occupancy label.
  LCD2(n);// Display the current visitor count.

  LogTime(); // Transmit the current RTC time.
  UART0_TxStr("RTC EDIT REJECTED | INSIDE="); // Transmit the RTC editing rejection message.
  UART0_TxNum(n,2); // Transmit the number of visitors inside.Width parameter 2 specifies a minimum of two digits.
  UART0_TxStr("\r\n");// Move to the next line in the UART terminal.
  delay_ms(3000);    // Keep the rejection message displayed for 3 seconds.

  return 0;// Return 0 to indicate that RTC editing is not allowed.
}

// Function to read and validate time entered by the administrator.
// h = Pointer to store hours.
// m = Pointer to store minutes.
// s = Pointer to store seconds.
// Expected format: HHMMSS
// Returns READ_OK, READ_CANCEL or READ_TIMEOUT.
static s32 AskTime(u32 *h,u32 *m,u32 *s)
{
u8 b[6];// Buffer to store six entered time digits.
s32 r;// Stores the return value from ReadDigits().
while(1) // Repeat until a valid time is entered or input is cancelled/times out.
{
r=ReadDigits("set time hhmmss",b,6,0);// Read six digits from the keypad.hide=0 means the entered digits are displayed normally.
if(r!=READ_OK)// If input is cancelled or times out, return that status.
return r;
*h=b[0]*10+b[1];// Convert the first two digits into hours.
*m=b[2]*10+b[3];// Convert the next two digits into minutes.
*s=b[4]*10+b[5];// Convert the last two digits into seconds.

if(*h<=23 && *m<=59 && *s<=59){// Valid time must satisfy-Hours: 0 to 23,Minutes : 0 to 59, Seconds : 0 to 59.
return READ_OK;// Return success when all three values are valid.
}
// Check whether hours, minutes and seconds are all invalid.
if(*h>23 && *m>59 && *s>59){
ShowMsg("invalid hhmmss",""); // Display an error message on the LCD.
LogTime(); // Log the current RTC time.
UART0_TxStr("invalid hhmmss-time not changed\r\n");// Record the invalid time entry through UART.
delay_ms(2000);// Display the error for 2 seconds. // Check whether both hours and minutes are invalid.
}
else if(*h>23 && *m>59){ // Check whether both hours and minutes are invalid.
ShowMsg("invalid hour min","");// Display the error on LCD.
LogTime();// Log the current RTC time.
UART0_TxStr("invalid hour+min-time not changed\r\n");// Log the invalid hour and minute condition.
delay_ms(2000);  // Wait for 2 seconds.
}
else if(*h>23 && *s>59){ // Check whether both hours and seconds are invalid.
ShowMsg("invalid hour sec","");// Display the error on LCD.
LogTime(); // Log the current RTC time.
UART0_TxStr("invalid hour+sec-time not changed\r\n");  // Log the invalid hour and second condition.
delay_ms(2000); // Wait for 2 seconds.

}
else if(*m>59 && *s>59){// Check whether both minutes and seconds are invalid.
ShowMsg("invalid min sec","");// Display the error on LCD.
LogTime();// Log the current RTC time.
UART0_TxStr("invalid min+sec-time not changed\r\n"); // Log the invalid minute and second condition.
delay_ms(2000);// Wait for 2 seconds.
}


else if(*h>23){// Check whether only hours are invalid.
ShowMsg("invalid hour",""); // Display the invalid hour message.
LogTime();// Log the current RTC time.
UART0_TxStr("invalid hour-time not changed\r\n");// Log the invalid hour condition.
delay_ms(2000); // Wait for 2 seconds.
}
else if(*m>59){        // Check whether only minutes are invalid.

ShowMsg("invalid minute",""); // Display the invalid minute message.
LogTime();// Log the current RTC time.
UART0_TxStr("invalid min-time not changed\r\n");// Log the invalid minute condition.
delay_ms(2000);  // Wait for 2 seconds.
}
else if(*s>59){// Check whether only seconds are invalid.
ShowMsg("invalid second","");// Display the invalid second message.
LogTime();// Log the current RTC time.
UART0_TxStr("invalid sec-time not changed\r\n");// Log the invalid second condition
delay_ms(2000);  // Wait for 2 seconds.
}

}
}
// Function to read and validate the date entered by the administrator.
// d = Pointer to store day.
// m = Pointer to store month.
// y = Pointer to store year.
// Expected format: DDMMYYYY
// Returns READ_OK, READ_CANCEL or READ_TIMEOUT.
static s32 AskDate(u32 *d,u32 *m,u32 *y)
{
int year,month,day;  // Temporary variables used to identify invalid date fields.
u8 b[8];// Buffer to store eight date digits.
s32 r;// Stores the return status of ReadDigits().
while(1)// Repeat until a valid date is entered or input is cancelled/times out.
{
r=ReadDigits("date:ddmmyyyy",b,8,0);// Read eight digits in DDMMYYYY format.
if(r!=READ_OK) // Return immediately if input is cancelled or times out.
return r;
*d=b[0]*10+b[1];// Convert the first two digits into the day.
*m=b[2]*10+b[3]; // Convert the next two digits into the month.
*y=b[4]*1000+b[5]*100+b[6]*10+b[7];// Convert the last four digits into the year.
if(*y>=2000 && *y<=2099 && *m>=1 &&  *m<=12 && *d>=1 && *d<=DaysInMonth(*m,*y)){// Check the following conditions:
        // Year must be between 2000 and 2099.
        // Month must be between 1 and 12.
        // Day must be valid for the selected month and year.
return READ_OK;// Return success if the complete date is valid.
}
 year=(*y<2000||*y>2099); // Set year to 1 if the year is outside the allowed range.
 month=(*m>12||*m<1);// Set month to 1 if the month is outside the range 1 to 12.
 day=(*d<1||*d>31||(!month && *d>DaysInMonth(*m,*y)));// Set day to 1 if: Day is less than 1, Day is greater than 31,Day exceeds the maximum days in the selected valid month.
if(year && month && day){ // Check whether year, month and day are all invalid.
ShowMsg("invalid yymmdd","");// Display the invalid date message.
LogTime(); // Log the current RTC time.
UART0_TxStr("invalid yymmdd-date not changed\r\n");// Transmit the invalid date information through UART.
delay_ms(2000);// Wait for 2 seconds.
}
else if(year && month){ // Check whether both year and month are invalid.
ShowMsg("invalid year&mon",""); // Display invalid year and month message.
LogTime();// Log the current RTC time.
UART0_TxStr("invalid year&month-date not changed\r\n");// Log the invalid year and month condition.
delay_ms(2000);// Wait for 2 seconds.
}
else if(year && day){// Check whether both year and day are invalid.

ShowMsg("invalid year&day","");// Display invalid year and day message.
LogTime();// Log the current RTC time.
UART0_TxStr("invalid year+day-date not changed\r\n");// Log the invalid year and day condition.
delay_ms(2000);  // Wait for 2 seconds.                                      
}
else if(day && month){// Check whether both month and day are invalid
ShowMsg("invalid mon&days","");// Display invalid month and day message.
LogTime();// Log the current RTC time.
UART0_TxStr("invalid month+days-date not changed\r\n");// Log the invalid month and day condition.
delay_ms(2000); // Wait for 2 seconds.
}
else if(year){// Check whether only the year is invalid.
ShowMsg("invalid year","");// Display invalid year message.
LogTime(); // Log the current RTC time.
UART0_TxStr("invalid year-date not changed\r\n");// Log the invalid year condition.
delay_ms(2000);  // Wait for 2 seconds.
}
else if(month){// Check whether only the month is invalid.
ShowMsg("invalid month",""); // Display invalid month message.
LogTime();// Log the current RTC time.
UART0_TxStr("invalid month-date not changed\r\n");// Log the invalid month condition.
delay_ms(2000); // Wait for 2 seconds.
}
else{// Remaining invalid condition is an incorrect day.
ShowMsg("invalid days","");// Display invalid day message.
LogTime();  // Log the current RTC time.
UART0_TxStr("invalid days-date not changed\r\n");// Log the invalid day condition.
delay_ms(2000); // Wait for 2 seconds.
}
}
}
static s32 EditRTC(void)// Function to update both RTC time and date.
{
u32 h,m,s,d,mo,y; // Variables to store the new time and date.
s32 r; // Stores the return status of input functions.
r=AskTime(&h,&m,&s); // Ask the administrator to enter a valid time.
if(r!=READ_OK)// Stop if time input was cancelled or timed out.
return r;
r=AskDate(&d,&mo,&y);// Ask the administrator to enter a valid date.
if(r!=READ_OK) // Stop if date input was cancelled or timed out.
return r;
if(!OccupancyZero()) // Check whether any visitors are currently inside. RTC editing is permitted only when occupancy is zero
return READ_OK;
LogOld();// Log the previous RTC date and time through UART.
SetRTCTimeInfo(h,m,s);// Update RTC hours, minutes and seconds.
SetRTCDateInfo(d,mo,y); // Update RTC day, month and year.
SetRTCDay(CalcDOW(d,mo,y));// Calculate and update the weekday for the new date.
LogNew();  // Log the updated RTC date and time through UART.
ShowMsg("RTC UPDATED","");// Display the RTC update confirmation message.
delay_ms(3000);// Keep the success message visible for 3 seconds
return READ_OK;// Return successful operation status.
}
static s32 EditDay(void)// Function to modify the RTC weekday separately.
{
u8 b[1];// Buffer to store one weekday digit.
s32 r;// Stores the return status of ReadDigits()
while(1)// Repeat until a valid weekday is entered or input is cancelled/times out
{
r=ReadDigits("day 0=sun..6=sat",b,1,0); // Ask the administrator to enter the weekday.0 = Sunday, 1 = Monday, ..., 6 = Saturday.
if(r!=READ_OK) // Return if input is cancelled or timed out.
return r;
if(b[0]<=6) // Check whether the entered weekday is between 0 and 6.
break;// Exit the loop when a valid weekday is entered.
ShowMsg("INVALID DAY","RTC NOT CHANGED"); // Display the invalid weekday message.
LogTime();// Log the current RTC time.
UART0_TxStr("INVALID DAY-RTC NOT CHANGED\r\n"); // Transmit the invalid weekday event through UART.
delay_ms(3000);// Keep the error message visible for 3 seconds.
}
if(!OccupancyZero()) // Allow time editing only when no visitors are inside.
return READ_OK;
LogOld();// Log the previous RTC date and time.
SetRTCDay(b[0]);// Update the RTC weekday with the entered value.
LogNew();// Log the updated RTC information.
ShowMsg("DAY UPDATED",day_names[b[0]]);// Display the weekday updated message.day_names[b[0]] gives the corresponding weekday name.
delay_ms(3000); // Keep the success message visible for 3 seconds.
return READ_OK; // Return successful operation status.
}
static s32 EditDate(void)// Function to modify the RTC date without changing the time.
{
  s32 r;// Stores the return status of AskDate().
  u32 d,m,y;// Variables to store the new date.
   r=AskDate(&d,&m,&y); // Ask the administrator to enter a valid date.
    if(r!=READ_OK) // Return if the input was cancelled or timed out
      return r;


    if(!OccupancyZero())// Allow date editing only when no visitors are inside.
    return READ_OK;
    LogOld();// Log the old RTC date and time.
    SetRTCDateInfo(d,m,y);// Update the RTC date, month and year.
    SetRTCDay(CalcDOW(d,m,y));// Recalculate and update the weekday for the new date.
    LogNew();// Log the new RTC date and time.
    ShowMsg("DATE UPDATED","");// Display date update confirmation.
    delay_ms(3000);// Keep the success message visible for 3 seconds.
    return READ_OK;// Return successful operation status.
  }
  static s32 EditTime(void)// Function to modify the RTC time without changing the date.
{
  s32 r; // Stores the return status of AskTime().
  u32 h,m,s; // Variables to store the new time.
    r=AskTime(&h,&m,&s);// Ask the administrator to enter a valid time.
    if(r!=READ_OK)// Return if the input was cancelled or timed out.
      return r;


    if(!OccupancyZero()) // Allow time editing only when no visitors are inside.
    return READ_OK;
    LogOld(); // Log the old RTC date and time.
    SetRTCTimeInfo(h,m,s); // Update the RTC hours, minutes and seconds.
    LogNew(); // Log the updated RTC date and time.
    ShowMsg("TIME UPDATED","");  // Display time update confirmation.
    delay_ms(3000);// Keep the success message visible for 3 seconds.
    return READ_OK;// Return successful operation status.
  }
  //---------------- admin session ----------------

void AdminMenu(void)// Function to handle the complete administrator session.It performs authentication and provides access to RTC settings.
{
  u8 pw[4];// Buffer to store the four-digit administrator password.Password digits are stored as numerical values.
  s32 r;// Stores the return status from input and RTC editing functions.
  u32 last_key;// Stores the time of the last menu activity.Used to detect administrator menu timeout.
  char key;// Stores the character received from the keypad.

  LogTime(); // Transmit the current RTC time through UART
  UART0_TxStr("EINT1 ADMIN REQUEST\r\n");// Log that an administrator request was received through EINT1.

  if(locked)// Check whether the administrator account is currently locked.
  {
    if(ElapsedMs(lock_start)<LOCKOUT_MS)// Calculate the elapsed time since the lock started.If it is less than LOCKOUT_MS, the account remains locked.
    {
      ShowMsg("ADMIN LOCKED","TRY AFTER 30 S");// Display the account locked message on the LCD.
      LogTime();// Log the current RTC time.
      UART0_TxStr("ADMIN LOCKED - REQUEST REJECTED\r\n");// Record the rejected administrator request through UART.
      delay_ms(3000); // Keep the lock message visible for 3 seconds.              
			return;// Exit the admin function without allowing login.
    }
    locked=0;// Lockout period has expired.Unlock the administrator account.
    fail_count=0;// Reset the failed login attempt counter.
  }
   // Continue requesting the password until:
    // 1. Correct password is entered.
    // 2. User cancels the operation.
    // 3. Input timeout occurs.
    // 4. Maximum failed attempts are reached.
  while(1)
  {
  r=ReadDigits("ENTER PASSWORD",pw,4,1);// Request a four-digit password from the keypad.hide=1 displays '*' instead of the actual password digits.
  if(r==READ_TIMEOUT)// Check whether the administrator did not enter the password within the allowed time.
  {
    SessionTimeout(); // Display and log the session timeout.
    SessionClosed();// Log that the administrator session has ended.
    return;// Exit the admin function.
  }
  if(r==READ_CANCEL) // Check whether the administrator cancelled password entry.
  {
    SessionClosed();// Log that the administrator session has ended.
    return;// Exit the admin function.
  }
 // Convert the four individual password digits into
        // one four-digit numerical password.
        // Check whether the entered password matches
        // the administrator password stored in the database.
  if(CheckPassword(pw[0]*1000+pw[1]*100+pw[2]*10+pw[3]))
  break;// Exit the authentication loop when the password is correct.

    fail_count++; // Increment the failed password attempt counter.
    LogTime();// Log the current RTC time.
    UART0_TxStr("AUTHENTICATION FAILED (");// Transmit the authentication failure message.
    UART0_TxNum(fail_count,1); // Transmit the current number of failed attempts.
    UART0_TxStr("/");// Transmit the separator.
    UART0_TxNum(MAX_ATTEMPTS,1); // Transmit the maximum number of allowed attempts.
    UART0_TxStr(")\r\n");// Move to the next line in the UART terminal.      
    if(fail_count>=MAX_ATTEMPTS)// Check whether the maximum number of failed attempts is reached.
	 {
      locked=1; // Activate the administrator account lock.
      lock_start=Millis();// Store the current system time as the lock starting time.This is used to calculate the lockout duration.
      ShowMsg("ADMIN LOCKED","WAIT 30 SECONDS");// Display the administrator locked message.
      LogTime(); // Log the current RTC time.
      UART0_TxStr("ADMIN LOCKED FOR 30 S\r\n");// Record the 30-second administrator lock through UART.
          delay_ms(3000);  // Keep the locked message visible for 3 seconds.
              return; // Exit the admin function.
	 }
         SessionClosed(); // Log that the current administrator session is closed.
    ShowMsg("WRONG PASSWORD"," TRIES LEFT:");// Display the incorrect password message.
		CharLCD('0'+(MAX_ATTEMPTS-fail_count)); // Display the remaining number of login attempts.MAX_ATTEMPTS - fail_count gives the remaining attempts.Adding '0' converts the single digit into an ASCII character.
        delay_ms(3000);// Keep the error message visible for 3 seconds.              
	 }

         fail_count=0; // Reset the failed attempt counter after successful authentication.
  LogTime();// Log the current RTC time.
  UART0_TxStr("AUTHENTICATION SUCCESS\r\n"); // Record successful administrator authentication through UART.
             // Enter the administrator menu after successful authentication.
    // The menu remains active until the administrator exits,
    // an input operation times out, or an RTC editing function returns a timeout.
  while(1)
  {
    ShowMsg("1RTC 2DAY 3EXIT","4TIME 5DATE");// Display the available RTC administration options.LCD Line 1: 1RTC 2DAY 3EXIT ;LCD Line 2: 4TIME 5DATE
    last_key=Millis(); // Store the current system time before waiting for a key.
    do // Continue checking the keypad while:// 1. No key is pressed. // 2. The menu timeout has not expired.
    {  
			key=GetKey(); // Read a key from the keypad.
    } while(key==0 && ElapsedMs(last_key)<MENU_TIMEOUT_MS);

    if(key==0) // Check whether the menu input timed out.
    {
      SessionTimeout();// Display and log the administrator timeout.
      break; // Exit the RTC administration menu loop.

    }
    if(key=='D' || key=='*' ||key=='3') // Check whether the administrator pressed: D = Exit,* = Exit, 3 = Exit.
      break;  // Exit the RTC administration menu.                           
    if(key=='1')// Option 1: Edit complete RTC date and time.                     
			r=EditRTC();
    else if(key=='2')  // Option 2: Edit only the weekday.
      r=EditDay();                               
		else if (key=='4')// Option 4: Edit only the RTC time.
      r=EditTime();
      else if(key=='5')// Option 5: Edit only the RTC date.
      r=EditDate();
    else        
		 continue;                 //other keys ignored

    if(r==READ_TIMEOUT){// Check whether the selected RTC editing operation.returned a timeout status.
      SessionTimeout();// Display and log the administrator timeout.

    break;// Exit the RTC administration menu.
           }
    // After a successful update or cancellation,
        // the menu loop repeats and displays the options again.
          }
  SessionClosed();  // Log the administrator session closure through UART.
}





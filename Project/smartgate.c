//smartgate.c  (main)
#include <lpc214x.h>
#include "types.h"
#include "lcd.h"
#include "delay.h"
#include "rtc.h"
#include "keypad.h"
#include "uart.h"
#include "timers.h"
#include "interrupt.h"
#include "gpio.h"
#include "database.h"
#include "visitors.h"
#include "menu.h"

#define ID_TIMEOUT_MS  60000    //no key for 60 s while typing an ID -> cancel

    //how long result messages stay on the LCD

//states of the visitor screen
#define ST_IDLE   0             //clock screen: time, day, date
#define ST_ID     1             //SW1/SW2 pressed, typing the 4-digit ID
// Array containing the first three characters of all seven days of the week.
// Each string occupies 4 bytes: 3 characters + '\0'.
static char week_days[7][4]={"SUN","MON","TUE","WED","THU","FRI","SAT"};

//---------------- LCD helpers functions----------------

static void LCD2(u32 n)// Function to display a two-digit number on the LCD.
{
  CharLCD('0'+(n/10)%10); // Extract the tens digit and convert it into its ASCII character.
  CharLCD('0'+n%10);// Extract the units digit and convert it into its ASCII character.
}

static void ShowMsg(char *line1,char *line2)// Function to display two messages on the two LCD lines.
{
  CmdLCD(0x01);// Clear the entire LCD display.
  CmdLCD(0x80);// Move LCD cursor to the first row, first column.
  StrLCD((u8 *)line1); // Display the first message on LCD line 1.
  CmdLCD(0xC0); // Move LCD cursor to the second row, first column.
  StrLCD((u8 *)line2); // Display the second message on LCD line 2.
}
//---------------- RTC Clock Display ----------------

// Function to display the current RTC time, date, day of the week and the number of visitors inside.
//
// LCD Line 1: 23:50:00     SUN
// LCD Line 2: 06/12/2026 IN:00
static void ShowClock(void)
{
  s32 h,m,s,d,mo,y,dow;// Variables to store RTC time, date and day information.

  GetRTCTimeInfo(&h,&m,&s);// Read current hours, minutes and seconds from RTC.
  GetRTCDateInfo(&d,&mo,&y);    // Read current date, month and year from RTC.

  GetRTCDay(&dow);// Read the current day of the week.

  CmdLCD(0x80);// Move cursor to the first row, first column.
  LCD2(h); CharLCD(':');// Display hours in two-digit format.Display colon separator.
  LCD2(m); CharLCD(':');// Display minutes in two-digit format.Display colon separator.
  LCD2(s);// Display seconds in two-digit format.
  CmdLCD(0x8D);                       //day at column 13
  StrLCD((u8 *)week_days[dow%7]); // Display the weekday using the week_days array.dow % 7 ensures the array index remains between 0 and 6.

  CmdLCD(0xC0);// Move cursor to the second LCD row, first column.
  LCD2(d); CharLCD('/');// Display date. Display date separator.
  LCD2(mo); CharLCD('/');    // Display month. Display month separator.

  U32LCD(y);   // Display the complete year.
  CmdLCD(0xCB);                       //visitors inside at column 11
  StrLCD((u8 *)"IN:");// Display the visitor occupancy label.
  LCD2(GetOccupancy()); // Display the number of visitors currently inside.
}
//---------------- Visitor ID Input Screen ----------------

// Function to display the visitor entry/exit ID screen.
//
// mode       : Specifies ENTRY or EXIT operation.
// buf        : Stores the ID digits entered by the user.
// len        : Number of digits entered so far.
static void ShowIDScreen(u32 mode,u8 *buf,u32 len)
{
  u32 i;

  if(mode==MODE_ENTRY)// Check whether the user selected visitor entry mode.
    ShowMsg("ENTRY: ENTER ID",""); // Display entry message on LCD.
  else
    ShowMsg("EXIT: ENTER ID",""); // Display exit message on LCD.
  CmdLCD(0xC0);  // Move cursor to the second LCD row.
  for(i=0;i<len;i++)// Display the ID digits entered by the user.
    CharLCD(buf[i]);
  CmdLCD(0xC5);// Move cursor to the position where instructions are displayed.
  StrLCD((u8 *)"#=OK *=BS");//Display keypad instructions. # = Confirm ID * = Backspace
  CmdLCD(0xC0);// Move cursor back to the ID input position.
  CmdLCD(0xC0+len);  // Position the cursor immediately after the entered digits.
}


//---------------- MAIN FUNCTION ----------------
int main()
{
  char key;  // Stores the character received from the keypad.
  u8  id_buf[4];        //ID digits typed so far
  u32 id_len=0; // Stores the number of digits entered by the user.
  u32 id=0; // Stores the final numerical visitor ID.
  u32 state=ST_IDLE; // Initially, the system remains in IDLE state.
  u32 mode=0;           //MODE_ENTRY (SW1) or MODE_EXIT (SW2)
  u32 typing;           //1 if an ID or password was being typed
  u32 last_key=0; // Stores the time at which the last keypad key was pressed.
  s32 h,m,s,d,mo,y;// Variables used to store RTC time and date.
  s32 last_sec=-1; // Stores the previously displayed second.-1 forces the clock to be displayed initially.

   //---------------- Peripheral Initialization ----------------

  InitLCD();// Initialize the LCD.
  Init_GPIO();          //SW1, SW2 (keypad pins are set inside GetKey)
  RTC_Init();// Initialize the Real Time Clock.
  Init_Timer0();// Initialize Timer0.
  Init_EINT1();// Initialize External Interrupt 1 for the admin switch SW3.
  Init_UART0();  // Initialize UART0 for serial communication.
  Visitors_Init();  // Initialize visitor database and visitor-related information.

 //---------------- System Startup Message ----------------

  ShowMsg("SMARTGATE READY",""); // Display the system ready message on the LCD.

  GetRTCDateInfo(&d,&mo,&y);// Read the current RTC date.
  GetRTCTimeInfo(&h,&m,&s); // Read the current RTC time.
  UART0_TxStr("SMARTGATE READY | ");// Send startup message through UART.
  UART0_TxDate(d,mo,y);// Transmit the current date through UART.
  UART0_TxStr(" "); // Transmit a space separator.
  UART0_TxTime(h,m,s);// Transmit the current time through UART.
  UART0_TxStr("\r\n"); // Transmit carriage return and newline.

  delay_ms(2000); // Keep the startup message displayed for 2 seconds.
  CmdLCD(0x01);  // Clear the LCD after the startup message.

    //---------------- Main Infinite Loop ----------------

    // Continuously monitor switches, keypad and RTC.
	 while(1)
  {
    //---- SW3 (EINT1): cancel visitor input, open admin session ----
    if(admin_request)
    {
      admin_request=0;// Clear the admin request flag.
      state=ST_IDLE;// Return the system to IDLE state.
      id_len=0;// Clear any partially entered visitor ID.
      AdminMenu();// Enter the administrator menu.
      admin_request=0;// Clear the request flag again after returning from the administrator menu.This helps ignore pending requests.
      CmdLCD(0x01);  // Clear the LCD display.
      last_sec=-1;          //redraw the clock
    }

    //---- SW1 = entry, SW2 = exit -> ask for the ID ----
    if(state==ST_IDLE) // Check switch inputs only when the system is IDLE.
    {
      mode=0; // Reset the operation mode.
      if(EntrySwitch()) // Check whether SW1 (ENTRY) is pressed.
        mode=MODE_ENTRY; // Select visitor ENTRY operation.
      else if(ExitSwitch())// If SW1 is not pressed, check SW2 (EXIT).
        mode=MODE_EXIT; // Select visitor EXIT operation.

      if(mode){  // If either entry or exit switch is pressed.
        state=ST_ID;// Change the system state to ID input mode.
        id_len=0; // Reset the ID digit counter.
        last_key=Millis(); // Record the current time for timeout calculation.
        ShowIDScreen(mode,id_buf,0);  // Display the appropriate ID input screen.
      }
    }
	 //---- keypad ----
    key=GetKey();  // Read a key from the keypad. Returns the pressed key or zero if no key is pressed.
    if(key)// Process the input only if a valid key is received.
    {
      last_key=Millis(); // Update the last key press time.This is used to calculate the ID input timeout.
      typing=(state!=ST_IDLE);// Remember whether the system was in an active  input state before processing this key.

      //---------------- KEYPAD IN IDLE STATE ----------------

      if(state==ST_IDLE)
      {
        if(key>='0' && key<='9')//If a digit is pressed without selecting,ENTRY or EXIT mode, display a hint.
        {
          ShowMsg("SW1: ENTRY","SW2: EXIT");// Display switch instructions.
          delay_ms(1500);// Keep the hint on the LCD for 1.5 seconds.
          CmdLCD(0x01);// Clear the LCD.
          last_sec=-1; // Force the clock to be displayed again.
        }
      }
      else if(state==ST_ID)                  //---- typing the ID ----
      {
        if(key>='0' && key<='9' && id_len<4)// Accept only numeric digits.Maximum allowed ID length is four digits.
        {
          id_buf[id_len]=key; // Store the entered digit in the ID buffer.
          CmdLCD(0xC0+id_len);// Move the LCD cursor to the current ID position.
          CharLCD(key); // Display the entered digit on the LCD.
          id_len++;// Increment the digit counter.
        }
        else if(key=='*')                    //* = delete the last digit
        {
          if(id_len>0)// Check whether at least one digit is present.
          {
            id_len--; // Decrease the digit counter.This points to the last entered digit.
            CmdLCD(0xC0+id_len);// Move the cursor to the last digit position.
            CharLCD(' ');  // Replace the last digit with a blank space.
                         CmdLCD(0xC0+id_len);                   //erase it on the LCD
          }
          else
            state=ST_IDLE;                   //nothing left -> back to clock
        }
		 else if(key=='#')                    //confirm ID
        {
          if(id_len==4)// A valid ID must contain exactly four digits.
          {
            id=(id_buf[0]-'0')*1000+(id_buf[1]-'0')*100
              +(id_buf[2]-'0')*10  +(id_buf[3]-'0');// Convert the four ASCII digits into  a single numerical ID.

            if(Visitor_Validate(id))         //correct ID -> ask the password
            {

                   Visitor_Process(id,mode);// Process visitor entry or exit.The operation depends on the selected mode.
              delay_ms(1000); // Allow the result message to remain visible for one second.
              state=ST_IDLE; // Return the system to IDLE state.
            }
                        else{
                        id_len=0;// Invalid ID: reset the digit counter.The user can enter the ID again.
                        }
          }
          else                               //less than 4 digits
          {
            ShowMsg("ENTER 4 DIGITS",""); // Display an error if fewer than four  digits have been entered.
            delay_ms(2000);
            ShowIDScreen(mode,id_buf,id_len);  //back to the ID screen, digits kept
            last_key=Millis(); // Restart the timeout period.
          }
        }
      }
	   if(typing && state==ST_IDLE)           //done or cancelled: clear ID and password
      {
        id_len=0;  // Clear the previous visitor ID.
        CmdLCD(0x01); // Clear the LCD.
        last_sec=-1;// Force the clock screen to be displayed again.
      }
    }

    //---- nobody finished typing in 60 s -> back to clock ----
    if(state!=ST_IDLE && ElapsedMs(last_key)>=ID_TIMEOUT_MS)
    {
          ShowMsg("session timeout",""); // Display the session timeout message.
          delay_ms(2000);// Display the message for two seconds.
      state=ST_IDLE;  // Return the system to IDLE state.
      id_len=0;// Clear the entered ID.
      CmdLCD(0x01);// Clear the LCD.
      last_sec=-1;// Force the clock screen to be displayed again.
    }

    //---- clock screen: redraw only when the second changes ----
    if(state==ST_IDLE) // Update the clock only when the system is in IDLE state.
    {
      GetRTCTimeInfo(&h,&m,&s);// Read the current RTC time.
      if(s!=last_sec) // Check whether the seconds value has changed. This avoids continuously refreshing the LCD.
      {
        last_sec=s; // Store the newly displayed second.
        ShowClock(); // Update the LCD clock screen.
      }
    }
  }
}

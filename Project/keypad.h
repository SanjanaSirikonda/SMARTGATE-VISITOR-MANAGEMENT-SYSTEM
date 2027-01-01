#ifndef KEYPAD_H// Prevents multiple inclusion of this header file
#define KEYPAD_H
void Init_Keypad(void);// Function declaration to initialize keypad GPIO pins
void Init_rows(void);// Function declaration to clear all keypad rows
int colstatus(void);// Function declaration to check keypad column status
int row_val(void);// Function declaration to detect the pressed row
int col_val(void);// Function declaration to detect the pressed column
char keypad(void);// Function declaration to read a key by waiting for a press
char GetKey(void);// Function declaration to check and read a key press
#endif// Ends the header guard

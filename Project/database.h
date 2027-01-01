//database.h
// Prevents this header file from being included multiple times
#ifndef DATABASE_H
// Defines DATABASE_H if it has not already been defined
#define DATABASE_H
// Includes the header file containing user-defined data types like u32 and s32
#include "types.h"
// Defines the maximum number of valid visitor IDs as 10
#define MAX_IDS 10
// Declares the valid_ids array, which is defined in database.c
// extern allows this array to be accessed from other source files
extern const u32 valid_ids[MAX_IDS];
// Function declaration to search for a visitor ID in the database
// Accepts a visitor ID as an argument
// Returns the array index if found, otherwise returns -1
s32 FindID(u32 id);
// Function declaration to verify the administrator password
// Accepts the entered password as an argument
// Returns 1 if the password matches, otherwise returns 0
u32 CheckPassword(u32 pw);
// Ends the conditional inclusion block
#endif

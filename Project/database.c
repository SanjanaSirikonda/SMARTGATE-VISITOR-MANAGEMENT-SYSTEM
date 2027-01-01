//database.c                                                                // Includes the header file containing user-defined data types like u32 and s32                                                                         #include "types.h"                                                          // Includes the header file containing database-related declarations and MAX_IDS
#include "database.h"

// Declares an array of valid visitor IDs
// const means the values cannot be modified during program execution
const u32 valid_ids[MAX_IDS] =
{
  // Stores the valid visitor ID numbers
  1001,1002,1003,1004,1005,
  1006,1007,1008,1009,1010
};
// static restricts access to this variable within database.c
// const prevents modification of the password
// Stores the administrator password as 2580
static const u32 admin_password   = 2580;
// Function to search for a visitor ID in the valid_ids array
// Accepts the visitor ID as an argument
// Returns the array position (0 to 9) if the ID is found
// Returns -1 if the ID is not found
s32 FindID(u32 id)
{
   // Declares a signed integer variable to access array elements
  s32 i;
    // Iterates through the array from index 0 to MAX_IDS - 1
  for(i=0;i<MAX_IDS;i++)
  {
        // Compares the current array element with the entered visitor ID
    if(valid_ids[i]==id)
            // Returns the index position if the visitor ID matches
            // The function terminates immediately after returning
      return i;
          }
  // Returns -1 if the entered visitor ID is not present in the array
  return -1;
}
// Function to check the administrator password
// Accepts the entered password as an argument
// Returns 1 if the password is correct and 0 if it is incorrect
u32 CheckPassword(u32 pw)
{
 // Compares the entered password with the stored admin password
    // Returns 1 (TRUE) if both passwords match
    // Returns 0 (FALSE) if both passwords do not match
  return (pw==admin_password);
}

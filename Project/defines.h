//defines.h

// Writes an 8-bit value at the specified bit position
// Clears the existing 8 bits before writing the new value
#define WRITEBYTE(WORD,STARTBIT,BYTE) \
        WORD=((WORD&~(0xFF<<STARTBIT))| \
                                      (BYTE<<STARTBIT))
// Sets the specified bit to 1 in a register
#define SETBIT(WORD,BIT) WORD|=1<<BIT

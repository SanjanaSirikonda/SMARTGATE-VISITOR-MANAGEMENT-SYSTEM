// types.h
// Header file containing user-defined data type aliases.
#ifndef TYPES_H
#define TYPES_H
typedef unsigned char u8;// Defines u8 as an unsigned 8-bit character type.Range: 0 to 255.
typedef signed char s8;// Defines s8 as a signed 8-bit character type.Range: -128 to 127.
typedef unsigned short int u16;// Defines u16 as an unsigned short integer type.Typically 16 bits; range: 0 to 65535.
typedef signed short int s16;// Defines s16 as a signed short integer type.Typically 16 bits; range: -32768 to 32767.
typedef unsigned int u32;// Defines u32 as an unsigned long integer type.Typically 32 bits on the LPC21xx ARM toolchain.
typedef signed int s32;// Defines s32 as a signed long integer type.Typically 32 bits on the LPC21xx ARM toolchain.
typedef float f32;// Defines f32 as a floating-point typeTypically 32-bit precision.
typedef double f64;// Defines f64 as a double-precision floating-point type.Typically 64-bit precision.
#endif

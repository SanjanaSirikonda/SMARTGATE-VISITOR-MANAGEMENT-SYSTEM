# Pin Connections

Connections between the LPC2148 (64-pin package) and each part of the SmartGate system.

## 16x2 LCD (8-bit mode)

| LCD pin | LPC2148 port | Chip pin |
|---|---|---|
| VSS | GND | - |
| VDD | LCD supply (+5 V for most modules) | - |
| VEE | Contrast control (10k potentiometer) | - |
| RS | P0.16 | 46 |
| RW | GND (write only) | - |
| EN | P0.17 | 47 |
| D0 | P0.8 | 33 |
| D1 | P0.9 | 34 |
| D2 | P0.10 | 35 |
| D3 | P0.11 | 37 |
| D4 | P0.12 | 38 |
| D5 | P0.13 | 39 |
| D6 | P0.14 | 41 |
| D7 | P0.15 | 45 |

## 4x4 keypad

| Keypad line | Keys | LPC2148 port | Chip pin |
|---|---|---|---|
| Row 1 | 1 2 3 A | P1.16 | 16 |
| Row 2 | 4 5 6 B | P1.17 | 12 |
| Row 3 | 7 8 9 C | P1.18 | 8 |
| Row 4 | * 0 # D | P1.19 | 4 |
| Column 1 | 1 4 7 * | P1.20 | 48 |
| Column 2 | 2 5 8 0 | P1.21 | 44 |
| Column 3 | 3 6 9 # | P1.22 | 40 |
| Column 4 | A B C D | P1.23 | 36 |

Rows are outputs and columns are inputs.

**Proteus calculator keypad:** its top row is 7 8 9, so connect P1.16 to row C and P1.18 to row A. Use ON/C as `*`, `=` as `#` and `+` as `D`.

## Switches

| Switch | Purpose | LPC2148 port | Chip pin | Pull-up |
|---|---|---|---|---|
| SW1 | Visitor entry | P0.18 | 53 | R2, 10k to +3.3 V |
| SW2 | Visitor exit | P0.19 | 54 | R3, 10k to +3.3 V |
| SW3 | Administrator request (EINT1) | P0.3 | 26 | R1, 10k to +3.3 V |

The other side of each switch goes to GND. A pressed switch reads 0.

## UART0

| Signal | LPC2148 port | Chip pin | Connect to |
|---|---|---|---|
| TXD0 | P0.0 | 19 | Receive (RXD) side of the PC terminal |
| RXD0 | P0.1 | 21 | Transmit (TXD) side of the PC terminal (not used by this program) |

Settings: 9600 baud, 8 data bits, no parity, 1 stop bit. On real hardware, connect through a MAX232 or USB-to-serial converter.

## Power and clock

| Connection | Value |
|---|---|
| LPC2148 supply pins | +3.3 V |
| LPC2148 ground pins | GND |
| Main crystal (XTAL1, XTAL2) | 12 MHz |
| RTC crystal (RTCX1, RTCX2) | 32.768 kHz |

## Note

P0.3, P0.11 and P0.14 are open-drain pins, so they need external pull-up resistors on real hardware.

# Components List

## Hardware

| No. | Component | Value / type | Quantity | Purpose |
|---|---|---|---|---|
| 1 | Microcontroller board | LPC2148 (ARM7TDMI-S) | 1 | Main controller |
| 2 | LCD | 16x2 character | 1 | Shows time, messages and occupancy |
| 3 | Keypad | 4x4 matrix | 1 | ID, password and RTC input |
| 4 | Push switch | SW1, SW2, SW3 | 3 | Entry, exit and administrator request |
| 5 | Resistor | R1, R2, R3: 10k | 3 | Switch pull-ups |
| 6 | Resistor | 10k | 2 | Pull-ups for P0.11 and P0.14, if not on the board |
| 7 | Potentiometer | 10k | 1 | LCD contrast, if not on the board |
| 8 | Crystal | 12 MHz | 1 | Main clock, usually on the board |
| 9 | Crystal | 32.768 kHz | 1 | RTC clock, usually on the board |
| 10 | Serial converter | MAX232 or USB-to-serial | 1 | Connects UART0 to the PC |
| 11 | Power supply | Regulated 3.3 V, and 5 V for the LCD if needed | 1 | System power |
| 12 | Connecting wires | - | As needed | Connections |

## Software

| Software | Purpose |
|---|---|
| Keil uVision | Writing and building the code |
| Proteus ISIS | Circuit simulation |
| Flash Magic | Loading the HEX file onto the board |
| Serial terminal | Viewing the UART logs |

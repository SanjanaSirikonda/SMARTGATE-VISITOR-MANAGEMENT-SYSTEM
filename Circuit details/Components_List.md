# Components List

## Hardware

| No. | Component | Value / type | Quantity | Purpose |
|---|---|---|---|---|
| 1 | Microcontroller board | LPC2148 (ARM7TDMI-S) | 1 | Main controller |
| 2 | LCD | 16x2 character | 1 | Shows time, messages and occupancy |
| 3 | Keypad | 4x4 matrix | 1 | ID, password and RTC input |
| 4 | Push switch | SW1, SW2, SW3 | 3 | Entry, exit and administrator request |
| 5| Crystal | 12 MHz | 1 | Main clock, usually on the board |
| 6 | Crystal | 32.768 kHz | 1 | RTC clock, usually on the board |
| 7 | Serial converter | MAX232 or USB-to-serial | 1 | Connects UART0 to the PC |
| 8 | Power supply | Regulated 3.3 V, and 5 V for the LCD if needed | 1 | System power |
| 9 | Connecting wires | - | As needed | Connections |

## Software

| Software | Purpose |
|---|---|
| Keil uVision | Writing and building the code |
| Proteus ISIS | Circuit simulation |
| Flash Magic | Loading the HEX file onto the board |
| Serial terminal | Viewing the UART logs |

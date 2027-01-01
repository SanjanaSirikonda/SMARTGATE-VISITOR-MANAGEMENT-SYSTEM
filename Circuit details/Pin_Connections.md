# Pin Connections

Connections between the LPC2148 (64-pin package) and each part of the SmartGate system.

## 16x2 LCD (8-bit mode)

| LCD pin | LPC2148 port|
|---|---|---|
| RS | P0.16 | 
| RW | GND (write only) |
| EN | P0.17 | 
| D0 | P0.8 | 
| D1 | P0.9 | 
| D2 | P0.10 | 
| D3 | P0.11 | 
| D4 | P0.12 | 
| D5 | P0.13 | 
| D6 | P0.14 | 
| D7 | P0.15 | 

## 4x4 keypad

| Keypad line | Keys | LPC2148 port | 
|---|---|---|
| Row 1 | 1 2 3 A | P1.16 | 
| Row 2 | 4 5 6 B | P1.17 | 
| Row 3 | 7 8 9 C | P1.18 | 
| Row 4 | * 0 # D | P1.19 |
| Column 1 | 1 4 7 * | P1.20 | 
| Column 2 | 2 5 8 0 | P1.21 | 
| Column 3 | 3 6 9 # | P1.22 | 
| Column 4 | A B C D | P1.23 | 

Rows are outputs and columns are inputs.


## Switches

| Switch | Purpose | LPC2148 port | Pull-up |
|---|---|---|---|
| SW1 | Visitor entry | P0.18 | R2, 10k to +3.3 V |
| SW2 | Visitor exit | P0.19 | R3, 10k to +3.3 V |
| SW3 | Administrator request (EINT1) | P0.3 | R1, 10k to +3.3 V |

## UART0

| Signal | LPC2148 port |  Connect to |
|---|---|---|
| TXD0 | P0.0 | Receive (RXD) side of the PC terminal |
| RXD0 | P0.1 | Transmit (TXD) side of the PC terminal |

Settings: 9600 baud, 8 data bits, no parity, 1 stop bit. On real hardware, connect through a  USB-to-serial converter.

## Power and clock

| Connection | Value |
|---|---|
| LPC2148 supply pins | +3.3 V |
| LPC2148 ground pins | GND |
| Main crystal (XTAL1, XTAL2) | 12 MHz |
| RTC crystal (RTCX1, RTCX2) | 32.768 kHz |

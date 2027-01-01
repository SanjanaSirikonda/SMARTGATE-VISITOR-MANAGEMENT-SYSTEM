# SMARTGATE-VISITOR-MANAGEMENT-SYSTEM
LPC2148 (ARM7) visitor management system in Embedded C. Validates visitor IDs from a keypad, logs entry and exit with RTC timestamps, tracks occupancy and visit duration, and protects clock settings with an admin password. Uses LCD, UART and EINT1
<div align="center">

# SmartGate

### Visitor management system on the ARM7 LPC2148, written in register-level Embedded C

![MCU](https://img.shields.io/badge/MCU-LPC2148_ARM7TDMI--S-0b7285)
![Language](https://img.shields.io/badge/Language-Embedded_C-1864ab)
![IDE](https://img.shields.io/badge/IDE-Keil_%C2%B5Vision-5f3dc4)
![Simulation](https://img.shields.io/badge/Simulation-Proteus-2b8a3e)
![Status](https://img.shields.io/badge/Status-Working_on_hardware-2f9e44)

<img src="Images/hardware_setup.jpg" alt="SmartGate running on the ARM7 development board" width="720"/>

[Demo](#demo) · [How it works](#how-it-works) · [Design decisions](#design-decisions) · [Hardware](#hardware-and-pin-connections) · [Firmware](#firmware-structure) · [Build](#build-and-run)

</div>

---

## Overview

SmartGate controls and records who enters and leaves a building. A visitor types a four-digit ID on a keypad, the system checks it against a list stored in Flash, and the entry or exit is recorded with the time from the on-chip RTC.

It runs without a PC. The LCD shows the clock, messages and number of visitors inside, and every event is also sent to a PC over UART. An administrator can correct the clock through a password-protected menu opened by a hardware interrupt.

## Highlights

| Feature | What it does |
|---|---|
| **ID validation** | Accepts only the IDs stored in Flash |
| **Entry and exit checks** | Rejects duplicate entries and exits without an entry |
| **Visit duration** | Calculates time spent inside, including visits that pass midnight |
| **Live occupancy** | Shows the number of visitors inside on the LCD |
| **Administrator access** | Opens through external interrupt EINT1, with a masked password |
| **Lockout** | Blocks administrator login for 30 seconds after three wrong passwords |
| **Safe clock editing** | Checks dates, leap years and times, and blocks changes while anyone is inside |
| **Event log** | Sends timestamped events to a PC at 9600 baud |

## Demo

<table>
  <tr>
    <td align="center"><img src="Images/system_ready.jpg" width="260" alt="LCD showing the ready message"/><br/><b>System ready</b></td>
    <td align="center"><img src="Images/entry_success.jpg" width="260" alt="LCD showing a successful entry"/><br/><b>Entry recorded</b></td>
    <td align="center"><img src="Images/exit_success.jpg" width="260" alt="LCD showing a successful exit with its duration"/><br/><b>Exit with visit duration</b></td>
  </tr>
  <tr>
    <td align="center"><img src="Images/invalid_id.jpg" width="260" alt="LCD showing INVALID ID and ACCESS DENIED"/><br/><b>Unknown ID rejected</b></td>
    <td align="center"><img src="Images/admin_menu.jpg" width="260" alt="LCD showing the administrator menu"/><br/><b>Administrator menu</b></td>
    <td align="center"><img src="Images/rtc_edit_denied.jpg" width="260" alt="LCD showing RTC EDIT DENIED"/><br/><b>Clock edit blocked while occupied</b></td>
  </tr>
</table>

## How it works

<p align="center">
  <img src="CircuitDetails/Block_Diagram.png" alt="SmartGate block diagram" width="760"/>
</p>

**Visitor:** press SW1 (entry) or SW2 (exit), type the ID, then press `#`.

**Administrator:** press SW3, enter the password, then choose what to change:

| Key | Action |
|---|---|
| `1` | Set time and date |
| `2` | Set weekday |
| `4` | Set time |
| `5` | Set date |
| `3`, `*` or `D` | Exit |

In the input screens, `*` deletes the last digit. An unfinished entry closes after 60 seconds.

**UART log format**:

SMARTGATE READY | 12/12/2026 10:09:12
10:09:23 EINT1 ADMIN REQUEST
10:09:34 AUTHENTICATION SUCCESS
ADMIN SESSION CLOSED
10:09:39 EINT1 ADMIN REQUEST
10:09:46 AUTHENTICATION SUCCESS
ADMIN SESSION CLOSED
10:09:56 ID=2001INVALID ID ACCESS DENIED
10:10:25 ID=1001 ENTRY | INSIDE=01
10:10:33 ID=1001 ENTRY REJECTED | ALREADY INSIDE
10:10:40 ID=1002 ENTRY | INSIDE=02
10:11:07 ID=1001 EXIT | DURATION=00:00:43 | INSIDE=01
10:11:20 ID=1002 EXIT | DURATION=00:00:40 | INSIDE=00
10:11:29 EINT1 ADMIN REQUEST
10:11:31 AUTHENTICATION FAILED (1/3)
ADMIN SESSION CLOSED
10:11:43 AUTHENTICATION FAILED (2/3)
ADMIN SESSION CLOSED
10:11:52 AUTHENTICATION FAILED (3/3)
10:11:53 ADMIN LOCKED FOR 30 S

## Design decisions

| Decision | Reason |
|---|---|
| **The interrupt routine only sets a flag** | LCD, keypad and UART work is slow, so the main loop does it and the interrupt stays short |
| **Timer0 runs freely as a millisecond counter** | One timer handles the lockout and every timeout. Unsigned subtraction keeps the result correct when the counter overflows |
| **Duration uses the full date, not only the time** | A visit from 23:50 to 00:10 gives 20 minutes instead of a wrong or negative value |
| **The clock cannot be changed while visitors are inside** | Changing it during a visit would corrupt the duration |
| **Input is checked before the RTC is written** | A wrong date or time never reaches the RTC registers |
| **The password is masked and never logged** | It does not appear on the LCD or in the UART log |
| **Each peripheral has its own driver file** | Every module can be tested alone and reused |

## Hardware and pin connections

| Part | LPC2148 pin | Notes |
|---|---|---|
| UART0 TXD / RXD | P0.0 / P0.1 | 9600 baud, 8N1 |
| SW3: Administrator | P0.3 (EINT1) | Falling edge |
| LCD D0 to D7 | P0.8 to P0.15 | 8-bit mode |
| LCD RS / EN | P0.16 / P0.17 | RW connected to GND |
| SW1: Entry | P0.18 | Active low |
| SW2: Exit | P0.19 | Active low |
| Keypad rows | P1.16 to P1.19 | Outputs |
| Keypad columns | P1.20 to P1.23 | Inputs |

**Parts used:** LPC2148 development board, 16x2 LCD, 4x4 keypad, three push switches, RS-232 serial interface and a PC terminal. Full details are in [Pin Connections](CircuitDetails/Pin_Connections.md) and [Components List](CircuitDetails/Components_List.md).

<p align="center">
  <img src="CircuitDetails/Circuit_Diagram.png" alt="SmartGate circuit diagram in Proteus" width="760"/>
</p>

## Firmware structure

| File | Responsibility |
|---|---|
| `smartgate.c` | Main loop and screen states |
| `visitors.c` | Entry, exit, occupancy and duration |
| `menu.c` | Administrator login, lockout and clock editing |
| `database.c` | Authorized IDs and password |
| `interrupt.c` | EINT1 and VIC setup |
| `timers.c` | Millisecond counter |
| `rtc.c` | Real-time clock |
| `uart.c` | UART0 logging |
| `keypad.c`, `lcd.c`, `gpio.c` | Keypad, LCD and switch drivers |
| `delay.c` | Software delays |

```text
smartgate-lpc2148/
├── project/      Source code
├── Circuit details/   Circuit, block diagram, pins and components
├── Proteus/          Simulation file
├── Images/           Hardware photos
└── README.md
```

## Build and run

1. Clone the repository:
   ```bash
   git clone https://github.com/YOUR-USERNAME/smartgate-lpc2148.git
   ```
2. In Keil µVision, create a project for the **LPC2148** and accept the default `Startup.s`.
3. Add all the `.c` files from `Keilproject`.
4. Set the clock to CCLK 60 MHz and PCLK 15 MHz (12 MHz crystal).
5. Build the project, create the HEX file and load it onto the board.
6. Open a serial terminal at 9600 baud, 8N1.

Demo login: IDs `1001` to `1010`, administrator password `2580`. Both are set in `database.c`.

## Skills demonstrated

- **Embedded C:** register-level programming, bit manipulation, modular drivers
- **ARM7 peripherals:** GPIO, RTC, Timer0, UART0, external interrupt and VIC
- **Interfacing:** 16x2 LCD in 8-bit mode, 4x4 keypad scanning, switch debouncing
- **Firmware design:** state-based main loop, timeouts, input validation, event logging
- **Tools:** Keil µVision, Proteus, serial terminal, hardware testing

## Limitations and next steps

| Current limitation | Planned improvement |
|---|---|
| Visitor records are lost on reset | Store them in external EEPROM |
| IDs and password are fixed in the firmware | Let the administrator add, remove and change them |
| An ID alone does not prove who the visitor is | Add RFID cards |
| Logs need a connected PC | Send them to a dashboard over Wi-Fi (ESP8266) |

The fixed password is for demonstration only and is not suitable for real security.

## Author

**Sirikonda Sanjana** · Embedded Systems project · 
*Project:* SmartGate – Authorized Visitor Management System with Password-Protected RTC Configuration

*Microcontroller:* ARM7 LPC2148

*Programming Language:* Embedded C

*Development Tools:* Keil µVision and Proteus

*GitHub Profile:*[@Sanjana Sirikonda](https://github.com/SanjanaSirikonda)

*Project Repository:* [SmartGate-Visitor-Management-System]
(https://github.com/SanjanaSirikonda/SMARTGATE-VISITOR-MANAGEMENT-SYSTEM)

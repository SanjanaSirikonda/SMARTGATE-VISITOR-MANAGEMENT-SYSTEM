# SMARTGATE-VISITOR-MANAGEMENT-SYSTEM
LPC2148 (ARM7) visitor management system in Embedded C. Validates visitor IDs from a keypad, logs entry and exit with RTC timestamps, tracks occupancy and visit duration, and protects clock settings with an admin password. Uses LCD, UART and EINT1

# SmartGate
<div align="center">
<p align="center">
<img width="1600" height="520" alt="banner" src="https://github.com/user-attachments/assets/82608284-1563-443c-b352-0fc92bb4973e" />

</p>

<p align="center">
  <img src="https://img.shields.io/badge/MCU-LPC2148_ARM7TDMI--S-0b7285?style=for-the-badge" alt="MCU"/>
  <img src="https://img.shields.io/badge/Language-Embedded_C-1864ab?style=for-the-badge" alt="Language"/>
  <img src="https://img.shields.io/badge/IDE-Keil_%C2%B5Vision-5f3dc4?style=for-the-badge" alt="IDE"/>
  <img src="https://img.shields.io/badge/Simulation-Proteus-2b8a3e?style=for-the-badge" alt="Simulation"/>
</p>

<p align="center">
  <b>Checks every visitor ID, records every entry and exit, and always knows how many people are inside.</b>
</p>

<p align="center">
  <a href="#-highlights">Highlights</a> •
  <a href="#-demo">Demo</a> •
  <a href="#-how-it-works">How it works</a> •
  <a href="#-uart-log">UART log</a> •
  <a href="#-design-decisions">Design decisions</a> •
  <a href="#-proteus-simulation">Simulation</a> •
  <a href="#-build-and-run">Build</a>
</p>

---


# 📌 Overview

SmartGate is a standalone visitor management system built on the **ARM7 LPC2148** in register-level **Embedded C**. A visitor types a four-digit ID on a keypad, the system checks it against a list stored in Flash, and the entry or exit is recorded with the time from the on-chip RTC.

The LCD shows the clock, messages and number of visitors inside. Every event is also sent to a PC over UART. An administrator can correct the clock through a password-protected menu opened by a hardware interrupt.

| At a glance | |
|---|---|
| **Controller** | LPC2148 (ARM7TDMI-S), 60 MHz |
| **Input** | 4x4 keypad and three push switches |
| **Output** | 16x2 LCD and PC serial terminal |
| **Timekeeping** | On-chip RTC with 32.768 kHz crystal |
| **Storage** | IDs in Flash, visitor records in RAM |
| **Communication** | UART0, 9600 baud, 8N1 |
| **Code** | 12 C modules, no external libraries |

---

## ✨ Highlights

| | Feature | What it does |
|:-:|---|---|
| 🪪 | **ID validation** | Accepts only the IDs stored in Flash |
| 🚪 | **Entry and exit checks** | Rejects duplicate entries and exits without an entry |
| ⏳ | **Visit duration** | Calculates time spent inside, even when the visit passes midnight |
| 👥 | **Live occupancy** | Shows the number of visitors inside on the LCD |
| 🔐 | **Administrator access** | Opens through external interrupt EINT1, with a masked password |
| 🚫 | **Lockout** | Blocks administrator login for 30 seconds after three wrong passwords |
| 📅 | **Safe clock editing** | Checks dates, leap years and times, and blocks changes while anyone is inside |
| 📟 | **Event log** | Sends timestamped events to a PC |

---

## 📸 Demo

<div align="center">

<img src="Images/hardware_setup.jpg" alt="SmartGate running on the ARM7 development board" width="720"/>

<br/><br/>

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

</div>

---

## 🧠 How it works

<div align="center">
<img src="https://github.com/user-attachments/assets/5fa55e9d-0a30-4f35-8027-526d36724c1e width="750" />

</div>

### Visitor entry and exit

```mermaid
flowchart LR
    A["Press SW1 (entry)<br/>or SW2 (exit)"] --> B["Type 4-digit ID<br/>and press #"]
    B --> C{"ID in Flash<br/>list?"}
    C -- No --> D["ACCESS DENIED"]
    C -- Yes --> E{"Valid entry<br/>or exit?"}
    E -- No --> F["Rejected"]
    E -- Yes --> G["Save time, update<br/>occupancy, send log"]

    classDef ok fill:#d3f9d8,stroke:#2b8a3e,color:#1b4332
    classDef bad fill:#ffe3e3,stroke:#c92a2a,color:#5c1010
    class G ok
    class D,F bad
```

### Administrator login

```mermaid
flowchart LR
    A["Press SW3<br/>(EINT1)"] --> B["Enter password"]
    B --> C{"Correct?"}
    C -- Yes --> D["Clock menu"]
    C -- No --> E{"Third wrong<br/>attempt?"}
    E -- No --> B
    E -- Yes --> F["Locked for<br/>30 seconds"]

    classDef ok fill:#d3f9d8,stroke:#2b8a3e,color:#1b4332
    classDef bad fill:#ffe3e3,stroke:#c92a2a,color:#5c1010
    class D ok
    class F bad
```

| Menu key | Action |
|:-:|---|
| `1` | Set time and date |
| `2` | Set weekday |
| `4` | Set time |
| `5` | Set date |
| `3` `*` `D` | Exit |

---

  
### 👤 Author

**Sirikonda Sanjana** · Embedded Systems project · 
*Project:* SmartGate – Authorized Visitor Management System with Password-Protected RTC Configuration

*Microcontroller:* ARM7 LPC2148

*Programming Language:* Embedded C

*Development Tools:* Keil µVision and Proteus

*GitHub Profile:*[@Sanjana Sirikonda](https://github.com/SanjanaSirikonda)

*Project Repository:* [SmartGate-Visitor-Management-System]
(https://github.com/SanjanaSirikonda/SMARTGATE-VISITOR-MANAGEMENT-SYSTEM)
<p align="center">
  <img src="Images/banner.png" alt="SmartGate: visitor management system on the ARM7 LPC2148" width="100%"/>
</p>

<p align="center">
  <img src="https://img.shields.io/badge/MCU-LPC2148_ARM7TDMI--S-0b7285?style=for-the-badge" alt="MCU"/>
  <img src="https://img.shields.io/badge/Language-Embedded_C-1864ab?style=for-the-badge" alt="Language"/>
  <img src="https://img.shields.io/badge/IDE-Keil_%C2%B5Vision-5f3dc4?style=for-the-badge" alt="IDE"/>
  <img src="https://img.shields.io/badge/Simulation-Proteus-2b8a3e?style=for-the-badge" alt="Simulation"/>
</p>

<p align="center">
  <b>Checks every visitor ID, records every entry and exit, and always knows how many people are inside.</b>
</p>

<p align="center">
  <a href="#-highlights">Highlights</a> •
  <a href="#-demo">Demo</a> •
  <a href="#-how-it-works">How it works</a> •
  <a href="#-uart-log">UART log</a> •
  <a href="#-design-decisions">Design decisions</a> •
  <a href="#-proteus-simulation">Simulation</a> •
  <a href="#-build-and-run">Build</a>
</p>

---

## 📌 Overview

SmartGate is a standalone visitor management system built on the **ARM7 LPC2148** in register-level **Embedded C**. A visitor types a four-digit ID on a keypad, the system checks it against a list stored in Flash, and the entry or exit is recorded with the time from the on-chip RTC.

The LCD shows the clock, messages and number of visitors inside. Every event is also sent to a PC over UART. An administrator can correct the clock through a password-protected menu opened by a hardware interrupt.

| At a glance | |
|:---|:---|
| **Controller** | LPC2148 (ARM7TDMI-S), 60 MHz |
| **Input** | 4x4 keypad and three push switches |
| **Output** | 16x2 LCD and PC serial terminal |
| **Timekeeping** | On-chip RTC with 32.768 kHz crystal |
| **Storage** | IDs in Flash, visitor records in RAM |
| **Communication** | UART0, 9600 baud, 8N1 |
| **Code** | 12 C modules, no external libraries |

---

## ✨ Highlights

| | Feature | What it does |
|:---|:---|:---|
| 🪪 | **ID validation** | Accepts only the IDs stored in Flash |
| 🚪 | **Entry and exit checks** | Rejects duplicate entries and exits without an entry |
| ⏳ | **Visit duration** | Calculates time spent inside, even when the visit passes midnight |
| 👥 | **Live occupancy** | Shows the number of visitors inside on the LCD |
| 🔐 | **Administrator access** | Opens through external interrupt EINT1, with a masked password |
| 🚫 | **Lockout** | Blocks administrator login for 30 seconds after three wrong passwords |
| 📅 | **Safe clock editing** | Checks dates, leap years and times, and blocks changes while anyone is inside |
| 📟 | **Event log** | Sends timestamped events to a PC |

---

## 📸 Demo

<p align="center">
  <img src="Images/hardware_setup.jpg" alt="SmartGate running on the ARM7 development board" width="720"/>
</p>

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

---

## 🧠 How it works

<p align="center">
  <img src="CircuitDetails/Block_Diagram.png" alt="SmartGate block diagram" width="760"/>
</p>

### Visitor entry and exit

```mermaid
flowchart LR
    A["Press SW1 (entry)<br/>or SW2 (exit)"] --> B["Type 4-digit ID<br/>and press #"]
    B --> C{"ID in Flash<br/>list?"}
    C -- No --> D["ACCESS DENIED"]
    C -- Yes --> E{"Valid entry<br/>or exit?"}
    E -- No --> F["Rejected"]
    E -- Yes --> G["Save time, update<br/>occupancy, send log"]

    classDef ok fill:#d3f9d8,stroke:#2b8a3e,color:#1b4332
    classDef bad fill:#ffe3e3,stroke:#c92a2a,color:#5c1010
    class G ok
    class D,F bad
```

### Administrator login

```mermaid
flowchart LR
    A["Press SW3<br/>(EINT1)"] --> B["Enter password"]
    B --> C{"Correct?"}
    C -- Yes --> D["Clock menu"]
    C -- No --> E{"Third wrong<br/>attempt?"}
    E -- No --> B
    E -- Yes --> F["Locked for<br/>30 seconds"]

    classDef ok fill:#d3f9d8,stroke:#2b8a3e,color:#1b4332
    classDef bad fill:#ffe3e3,stroke:#c92a2a,color:#5c1010
    class D ok
    class F bad
```

| Menu key | Action |
|:---|:---|
| `1` | Set time and date |
| `2` | Set weekday |
| `4` | Set time |
| `5` | Set date |
| `3` `*` `D` | Exit |

---

## 📟 UART log

Every event reaches the PC with its time. Example session:

```text
SMARTGATE READY | 24/11/2026 09:00:00
09:15:20 ID=1001 ENTRY | INSIDE=01
09:16:05 ID=1001 ENTRY REJECTED | ALREADY INSIDE
09:20:15 ID=2001 UNAUTHORIZED
10:30:30 ID=1001 EXIT | DURATION=01:15:10 | INSIDE=00
10:31:10 ID=1001 EXIT REJECTED | NOT INSIDE
10:40:00 EINT1 ADMIN REQUEST
10:40:12 AUTHENTICATION FAILED (1/3)
10:40:25 AUTHENTICATION SUCCESS
RTC OLD:24/11/2026 10:40:50 tue
RTC NEW:24/11/2026 10:45:00 tue
ADMIN SESSION CLOSED
```

---

## 💡 Design decisions

| Decision | Reason |
|:---|:---|
| **The interrupt routine only sets a flag** | LCD, keypad and UART work is slow, so the main loop does it and the interrupt stays short |
| **Timer0 runs freely as a millisecond counter** | One timer handles the lockout and every timeout. Unsigned subtraction stays correct when the counter overflows |
| **Duration uses the full date, not only the time** | A visit from 23:50 to 00:10 gives 20 minutes instead of a wrong value |
| **The clock cannot be changed while visitors are inside** | Changing it during a visit would corrupt the duration |
| **Input is checked before the RTC is written** | A wrong date or time never reaches the RTC registers |
| **The password is masked and never logged** | It does not appear on the LCD or in the UART log |
| **Each peripheral has its own driver file** | Every module can be tested alone and reused |

---

## 🔌 Hardware and pin connections

| Part | LPC2148 pin | Notes |
|:---|:---|:---|
| UART0 TXD / RXD | P0.0 / P0.1 | 9600 baud, 8N1 |
| SW3: Administrator | P0.3 (EINT1) | Falling edge |
| LCD D0 to D7 | P0.8 to P0.15 | 8-bit mode |
| LCD RS / EN | P0.16 / P0.17 | RW connected to GND |
| SW1: Entry | P0.18 | Active low |
| SW2: Exit | P0.19 | Active low |
| Keypad rows | P1.16 to P1.19 | Outputs |
| Keypad columns | P1.20 to P1.23 | Inputs |

More details: [Circuit Diagram](CircuitDetails/Circuit_Diagram.png) • [Pin Connections](CircuitDetails/Pin_Connections.md) • [Components List](CircuitDetails/Components_List.md)

---

## 🧪 Proteus simulation

<p align="center">
  <img src="Proteus/Simulation.png" alt="SmartGate running in Proteus" width="760"/>
</p>

1. Open `SmartGate.DSN` from the [`Proteus`](Proteus) folder.
2. Double-click the microcontroller and select `SmartGate.hex` as the program file.
3. Press Play.

On the simulated keypad, `ON/C` is `*`, `=` is `#` and `+` is `D`.

---

## 💻 Firmware structure

```text
smartgate-lpc2148/
├── Keilproject/
│   ├── smartgate.c      Main loop and screen states
│   ├── visitors.c/h     Entry, exit, occupancy and duration
│   ├── menu.c/h         Administrator login, lockout, clock editing
│   ├── database.c/h     Authorized IDs and password
│   ├── interrupt.c/h    EINT1 and VIC
│   ├── timers.c/h       Millisecond counter
│   ├── rtc.c/h          Real-time clock
│   ├── uart.c/h         UART0 logging
│   ├── lcd.c/h          16x2 LCD driver
│   ├── keypad.c/h       4x4 keypad driver
│   ├── gpio.c/h         Entry and exit switches
│   ├── delay.c/h        Software delays
│   └── types.h, defines.h
├── CircuitDetails/      Circuit, block diagram, pins, components
├── Proteus/             Simulation files
├── Images/              Photos
└── README.md
```

---

## 🚀 Build and run

1. Clone the repository:
   ```bash
   git clone https://github.com/YOUR-USERNAME/smartgate-lpc2148.git
   ```
2. In Keil µVision, create a project for the **LPC2148** and accept the default `Startup.s`.
3. Add all the `.c` files from `Keilproject`.
4. Set the clock to CCLK 60 MHz and PCLK 15 MHz (12 MHz crystal).
5. Build the project, create the HEX file and load it onto the board.
6. Open a serial terminal at 9600 baud, 8N1.

> **Demo login:** IDs `1001` to `1010`, administrator password `2580`. Both are set in `database.c` and are for demonstration only.

<details>
<summary><b>Test cases to try</b></summary>
<br/>

| Test | Expected result |
|:---|:---|
| Entry with ID 1001 | Entry recorded, occupancy goes up |
| Entry again with 1001 | Rejected, already inside |
| Entry with ID 2001 | Invalid ID, access denied |
| Exit with ID 1001 | Exit recorded with duration |
| Exit again with 1001 | Rejected, not inside |
| Three wrong passwords | Administrator login locked for 30 seconds |
| Set the date to 31/02/2026 | Rejected, date not changed |
| Change the clock with a visitor inside | Rejected |

</details>

---

## 🎯 Skills demonstrated

- **Embedded C:** register-level programming, bit manipulation, modular drivers
- **ARM7 peripherals:** GPIO, RTC, Timer0, UART0, external interrupt and VIC
- **Interfacing:** 16x2 LCD in 8-bit mode, 4x4 keypad scanning, switch debouncing
- **Firmware design:** state-based main loop, timeouts, input validation, event logging
- **Tools:** Keil µVision, Proteus, serial terminal, hardware testing

---

## 🔭 Limitations and next steps

| Current limitation | Planned improvement |
|:---|:---|
| Visitor records are lost on reset | Store them in external EEPROM |
| IDs and password are fixed in the firmware | Let the administrator add, remove and change them |
| An ID alone does not prove who the visitor is | Add RFID cards |
| Logs need a connected PC | Send them to a dashboard over Wi-Fi (ESP8266) |

---

## 👤 Author

**YOUR NAME** • Embedded Systems • [GitHub](https://github.com/YOUR-USERNAME)

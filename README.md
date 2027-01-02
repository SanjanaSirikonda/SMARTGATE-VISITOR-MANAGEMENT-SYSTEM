# SMARTGATE-VISITOR-MANAGEMENT-SYSTEM
LPC2148 (ARM7) visitor management system in Embedded C. Validates visitor IDs from a keypad, logs entry and exit with RTC timestamps, tracks occupancy and visit duration, and protects clock settings with an admin password. Uses LCD, UART and EINT1

<div align="center">

<img width="1600" height="520" alt="banner" src="https://github.com/user-attachments/assets/82608284-1563-443c-b352-0fc92bb4973e" />

<img src="https://img.shields.io/badge/MCU-LPC2148_ARM7TDMI--S-0b7285?style=for-the-badge" alt="MCU"/>
<img src="https://img.shields.io/badge/Language-Embedded_C-1864ab?style=for-the-badge" alt="Language"/>
<img src="https://img.shields.io/badge/IDE-Keil_%C2%B5Vision-5f3dc4?style=for-the-badge" alt="IDE"/>
<img src="https://img.shields.io/badge/Simulation-Proteus-2b8a3e?style=for-the-badge" alt="Simulation"/>
<img src="https://img.shields.io/badge/Hardware-ARM7_Development_Board-d9480f?style=for-the-badge" alt="Hardware"/>

**Checks every visitor ID, records every entry and exit, and always knows how many people are inside.**

<a href="#-highlights">Highlights</a> •
<a href="#-hardware-results">Hardware results</a> •
<a href="#-system-architecture">System architecture</a> •
<a href="#-how-it-works">How it works</a> •
<a href="#-uart-log">UART log</a> •
<a href="#-proteus-simulation">Simulation</a> •
<a href="#-build-and-run">Build</a> •
<a href="#-project-outcomes">Outcomes</a>

</div>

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

## 📸 Hardware results

### Hardware setup

<img width="1296" height="728" alt="Hardware setup" src="https://github.com/user-attachments/assets/0fa30d2d-40b1-4101-bdea-c6bc1d4713f4" />

### Key results

These photos show the main checks working on the board: a valid entry, an exit with its duration, a rejected ID, the administrator menu, the login lockout and the clock protection.

<table>
  <tr>
    <td><img src="https://github.com/user-attachments/assets/09c89832-3877-4d03-9fed-c1f155aedf25" width="260" alt="Entry success"/><br/><b>Entry success</b></td>
    <td><img src="https://github.com/user-attachments/assets/03b71236-83d6-4cd3-8168-5926b80db54b" width="260" alt="Exit success with duration"/><br/><b>Exit success with duration</b></td>
    <td><img src="https://github.com/user-attachments/assets/4320d329-95a8-4821-939a-17535413f8bb" width="260" alt="Invalid ID, access denied"/><br/><b>Invalid ID, access denied</b></td>
  </tr>
  <tr>
    <td><img src="https://github.com/user-attachments/assets/ca100942-1b42-4c25-8854-f7d174385979" width="260" alt="Administrator menu"/><br/><b>Administrator menu</b></td>
    <td><img src="https://github.com/user-attachments/assets/ee7d76e6-ad3f-4c17-9073-3dd5e5b3ef5a" width="260" alt="Login locked after three attempts"/><br/><b>Login locked after three attempts</b></td>
    <td><img src="https://github.com/user-attachments/assets/7d93c91e-539b-4c74-a546-bb3014e18118" width="260" alt="Clock edit blocked while occupied"/><br/><b>Clock edit blocked while occupied</b></td>
  </tr>
</table>

<details>
<summary><b>More visitor screens </b></summary>
<br/>
  
<table>
  <tr>
    <td><img src="https://github.com/user-attachments/assets/d07bcd00-45de-495a-b2d5-16a850e15faa" width="260" alt="System ready"/><br/><b>System ready</b></td>
    <td><img src="https://github.com/user-attachments/assets/379120f1-e08b-43f7-8a25-ba96df92ac54" width="260" alt="Home screen"/><br/><b>Home screen</b></td>
    <td><img src="https://github.com/user-attachments/assets/b8248aaf-9160-4cde-b1a5-cf9168d54d2a" width="260" alt="Entering the visitor ID"/><br/><b>Entering the visitor ID</b></td>
  </tr>
  <tr>
    <td><img src="https://github.com/user-attachments/assets/09c89832-3877-4d03-9fed-c1f155aedf25" width="260" alt="Entry success"/><br/><b>Entry success</b></td>
    <td><img src="https://github.com/user-attachments/assets/e7881c74-2b1e-4356-8b20-8e04872985ca" width="260" alt="Entering the ID to exit"/><br/><b>Entering the ID to exit</b></td>
    <td><img src="https://github.com/user-attachments/assets/03b71236-83d6-4cd3-8168-5926b80db54b" width="260" alt="Exit success with duration"/><br/><b>Exit success with duration</b></td>
  </tr>
  <tr>
    <td><img src="https://github.com/user-attachments/assets/417c39ca-4f8a-4d85-a067-61ade0021e4f" width="260" alt="Session timeout after 60 seconds"/><br/><b>Session timeout after 60 seconds</b></td>
    <td><img src="https://github.com/user-attachments/assets/c25042b0-b5a7-484a-952e-04f895f6b8ca" width="260" alt="Entry rejected, already inside"/><br/><b>Entry rejected, already inside</b></td>
    <td><img src="https://github.com/user-attachments/assets/4320d329-95a8-4821-939a-17535413f8bb" width="260" alt="Invalid ID, access denied"/><br/><b>Invalid ID, access denied</b></td>
  </tr>
</table>

</details>

<details>
<summary><b>More administrator screens </b></summary>
<br/>

<table>
  <tr>
    <td><img src="https://github.com/user-attachments/assets/0d375d94-7093-4b88-bf36-a4c7d92b1dcc" width="260" /><br/><b>Masked admin password</b></td>
    <td><img src="https://github.com/user-attachments/assets/163dbb05-370f-40cd-9dbe-ac4e42d32511" width="260" /><br/><b>Wrong password, tries left</b></td>
    <td><img src="https://github.com/user-attachments/assets/ee7d76e6-ad3f-4c17-9073-3dd5e5b3ef5a" width="260" /><br/><b>Login locked after three attempts</b></td>
  </tr>
  <tr>
    <td><img src="https://github.com/user-attachments/assets/ca100942-1b42-4c25-8854-f7d174385979" width="260" />
<br/><b>Administrator menu</b></td>
    <td><br/><img src="https://github.com/user-attachments/assets/3879fbef-2a7f-43ae-b39c-d0343a824c4e" width="260" />
<b>Time configuration</b></td>
    <td><img src="https://github.com/user-attachments/assets/e1b7eed2-950f-41e1-b11f-e56b504e1fc8" width="260" />
<br/><b>RTC updated</b></td>
  </tr>
    <tr>
    <td><img src="https://github.com/user-attachments/assets/1f3327f3-2ca7-40d4-810f-d8d7ee0a7a37" width="260" /><br/><b>Occupancy in Home Screen</b></td> 
    <td><img src="https://github.com/user-attachments/assets/7d93c91e-539b-4c74-a546-bb3014e18118" width="260" /><br/><b>Clock edit blocked while occupied</b></td>
  </tr>
</table>
</details>

---

## 🧩 System architecture
<img  src="https://github.com/user-attachments/assets/62510267-e8a7-4f41-98d1-b5040cea9674" width="760" />

The LPC2148 reads the keypad and switches, checks each request, and sends the result to the LCD and PC.


### Software layers

The firmware has three layers. The application uses the drivers, and only the drivers and startup code work with the hardware registers.

```mermaid
flowchart TB
    subgraph APP["Application"]
        direction LR
        A1["Main loop"] ~~~ A2["Visitor records"] ~~~ A3["Admin menu"] ~~~ A4["ID database"]
    end
    subgraph DRV["Drivers"]
        direction LR
        D1["LCD"] ~~~ D2["Keypad"] ~~~ D3["Switches"] ~~~ D4["UART0"] ~~~ D5["RTC"] ~~~ D6["Timer0"] ~~~ D7["EINT1"]
    end
    subgraph HW["Hardware"]
        direction LR
        H1["LPC2148 registers and pins"]
    end
    APP --> DRV --> HW
```

| Part | Role in the system |
|:---|:---|
| **Flash** | Stores the program, authorized IDs and password |
| **RAM** | Keeps visitor status, entry times and occupancy |
| **RTC** | Gives the date and time for every record |
| **Timer0** | Measures the session timeout and login lockout |
| **EINT1 and VIC** | Signal an administrator request |
| **UART0** | Sends the event log to the PC |

---

## 🧠 How it works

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

Log captured from the PC terminal ([full file](Project/TerminalLog.txt)):

```text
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
```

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

More details: [Pin Connections](Circuit%20details/Pin_Connections.md) • [Components List](Circuit%20details/Components_List.md)

---

## 🧪 Proteus simulation

<img src="https://github.com/user-attachments/assets/3cb73c11-0e39-45d7-899f-68d1acc5fbe2" width="760" />

1. Open `smartgate.DSN` from the [`Proteus`](Proteus) folder.
2. Double-click the microcontroller and select `smartgate.hex` as the program file.
3. Press Play.

**Keypad in Proteus:** press `7` `8` `9` for 1, 2, 3 and `1` `2` `3` for 7, 8, 9. `ON/C` is `*`, `=` is `#` and `+` is `D`.

---

## 💻 Firmware structure

```text
SMARTGATE-VISITOR-MANAGEMENT-SYSTEM/
├── Project/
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
│   ├── types.h, defines.h
│   └── TerminalLog.txt  UART log from a real session
├── Circuit details/     Block diagram, pins, components
├── Proteus/             Simulation files
├── Images/              Photos
└── README.md
```

---

## 🚀 Build and run

1. Clone the repository:
   ```bash
   git clone https://github.com/SanjanaSirikonda/SMARTGATE-VISITOR-MANAGEMENT-SYSTEM.git
   ```
2. In Keil µVision, create a project for the **LPC2148** and accept the default `Startup.s`.
3. Add all the `.c` files from `Project`.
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

## 🏆 Project outcomes

- Built a standalone visitor management system and ran it in Proteus and on an ARM7 board
- Replaced manual entry and exit records with automatic, timestamped ones
- Stopped unknown IDs, duplicate entries and invalid exits from being recorded as visits
- Calculated visit duration correctly, including visits that pass midnight
- Protected the clock settings with a password, lockout and input checks
- Kept a live visitor count on the LCD and an event log on the PC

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

**Sirikonda Sanjana** • Embedded Systems project

- **Project:** SmartGate – Authorized Visitor Management System with Password-Protected RTC Configuration
- **Microcontroller:** ARM7 LPC2148
- **Programming language:** Embedded C
- **Development tools:** Keil µVision and Proteus
- **GitHub profile:** [@SanjanaSirikonda](https://github.com/SanjanaSirikonda)
- **Project repository:** [SMARTGATE-VISITOR-MANAGEMENT-SYSTEM](https://github.com/SanjanaSirikonda/SMARTGATE-VISITOR-MANAGEMENT-SYSTEM)

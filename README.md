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


## 📌 Overview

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

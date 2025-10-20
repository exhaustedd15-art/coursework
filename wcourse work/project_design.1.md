# Detailed Design Document

| **Author**              | `Amr Khaled Mohamed` |
|:------------------------|:---------------------|
| **Status**              | `Approved`           |
| **Version**             | `1.0`                |
| **Date**                | `19/10/2025`         |

---

## Introduction

This document presents the detailed software design of the **UART Data Acquisition & Control System** implemented with the **Arduino Platform (Arduino IDE)** on **Arduino Uno hardware**.  
The sketch is written in **C (Arduino core)** and enables bidirectional communication between the board and a host PC through **Serial (UART @ 9600 baud)**. Two push‑buttons are acquired with debouncing; state changes are reported over Serial. Commands received over Serial control **two LEDs** and a **buzzer**.

### Purpose

- Transmit button events (`button1_pressed`, `button2_released`, etc.) to the PC over Serial.
- Receive text commands (`led1_on`, `led2_off`, etc.) to control outputs.
- Provide a clean, modular Arduino design using multiple tabs (`.ino` + `.h`).

### Scope

| **Included** | **Excluded** |
|--------------|--------------|
| Serial @ 9600 (Arduino `Serial`) | Hardware Serial interrupts |
| Digital I/O with `pinMode/digitalRead/Write` | RTOS / Threads |
| Software debouncing with `millis()` | LCD/Keypad/ADC modules |
| Modular tabs: `main.ino`, `uart.ino/.h`, `dio.ino/.h` | Non‑Arduino AVR toolchains |

---

## System Architecture

```plantuml
@startuml
title System Architecture - UART, DIO, Button, LED Prototype

skinparam componentStyle rectangle
skinparam shadowing false
skinparam defaultFontName Consolas

' ========= APPLICATION LAYER =========
rectangle "Arduino Sketch (Application)" #orange {
  component "main.ino\n- Debounce Logic\n- Command Parser\n- Control Flow" as APP
}

' ========= HARDWARE / MCU =========
rectangle "Arduino Uno (ATmega328P)" #lightgreen {
  component "Outputs:\n• LED (D8)" as LED
  component "Inputs:\n• Button (D2/PB3)" as BTN
}

' ========= MODULE LAYER =========
rectangle "Modules" #skyblue {
  component "UART Module\n(uart.ino / uart.h)" as UART
  component "DIO Module\n(dio.ino / dio.h)" as DIO
}

' ========= EXTERNAL SYSTEM =========
cloud "PC / Serial Monitor" as PC

' ========= CONNECTIONS =========
PC -down-> UART : COM3 @ 9600\nRX / TX Commands
APP --> UART : Send/Receive Commands
APP --> DIO : Read Button / Set LED
DIO -left-> BTN : Read GPIO\n(INPUT_PULLUP)
DIO -right-> LED : Write GPIO\n(OUTPUT)

note right of UART
Handles:
- UART Init
- Command Read
- TX Acknowledgement
end note

note bottom of DIO
Handles:
- Pin Config from dio.ini
- GPIO Read/Write
- Optional Debounce
end note

@enduml

### Assumptions & Constraints

| Aspect | Assumption / Constraint |
|--------|--------------------------|
| Board | Arduino Uno (5V logic) |
| Serial | `Serial.begin(9600)`; newline `\n` terminator |
| Buttons | Active‑LOW, `INPUT_PULLUP`, pressed -> GND |
| Debounce | ~30 ms using `millis()` |
| Buffering | Command buffer 24 chars; `\r` ignored |
| Looping | Polling in `loop()`; `delay(10)` tick |

```plantuml
@startuml
start
:setup(): DIO_Init(); Uart_Init(9600);
:print banner;
while (loop)
  :read BTN1/BTN2 (debounce with millis);
  if (edge?) then (yes)
    :LEDx set; optional beep;
    :Serial println(event);
  endif
  :read serial bytes;
  if (line complete?) then (yes)
    :parse cmd;
    if (known) then (yes)
      :control LEDs; echo;
    else (no)
      :println("Unknown command");
    endif
  endif
  :delay(10);
endwhile
@enduml
```

---

## Functional Description

| Function | Description |
|----------|-------------|
| **Button Acquisition** | Poll D2/D3, debounce edges with `millis()` |
| **Serial TX** | `Serial.print/println` for events and banners |
| **Serial RX** | `Serial.available()/read()` into line buffer |
| **Command Parser** | Match `led1_on/off`, `led2_on/off` |
| **Outputs** | Control D8 (LED1), D9 (LED2), D10 (buzzer) |

**Supported Commands**
```
led1_on   led1_off
led2_on   led2_off
```

**Generated Events**
```
button1_pressed   button1_released
button2_pressed   button2_released
```

---

## Implementation of the Module

The sketch is split into five tabs to keep responsibilities clear.

| File (Arduino Tab) | Responsibility |
|--------------------|----------------|
| `main.ino` | Application control loop, debounce and parser |
| `uart.h / uart.ino` | Thin wrapper around `Serial` (init, send, receive) |
| `dio.h / dio.ino` | Pin mapping, read buttons, set LEDs, beep buzzer |

**Key Parameters**
- `DEBOUNCE_MS = 30`
- `PIN_LED1=D8`, `PIN_LED2=D9`, `PIN_BUZ=D10`, `PIN_BTN1=D2`, `PIN_BTN2=D3`
- Command buffer length = 24

---

## Integration and Configuration

### Static Files (Tabs)

| File name | Contents |
|-----------|----------|
| `main.ino` | Setup, loop, debounce, parser |
| `uart.h`   | UART wrapper prototypes |
| `uart.ino` | `Serial.begin`, send/receive helpers |
| `dio.h`    | DIO prototypes and pin constants |
| `dio.ino`  | Pin modes, button reads, LED/Buzzer control |

### Include Structure

```plantuml
@startuml
package "Arduino Project" {
  [main.ino] ..> [uart.h]
  [main.ino] ..> [dio.h]
  [uart.ino] ..> [uart.h]
  [dio.ino]  ..> [dio.h]
}
@enduml
```

---

### Configuration

| Name | Value | Description |
|------|-------|-------------|
| `BAUD` | 9600 | Serial speed |
| `DEBOUNCE_MS` | 30 | Debounce interval (ms) |
| `PIN_LED1` | 8 | D8: LED1 |
| `PIN_LED2` | 9 | D9: LED2 |
| `PIN_BUZ`  | 10 | D10: Buzzer |
| `PIN_BTN1` | 2 | D2: Button 1 (INPUT_PULLUP) |
| `PIN_BTN2` | 3 | D3: Button 2 (INPUT_PULLUP) |

---

**End of Document**

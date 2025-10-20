## Embedded Systems Project Report: UART Data Acquisition & Control System

---

## 1. Introduction

The *UART Data Acquisition & Control System* is developed using the *Arduino Uno* and programmed in *C language*.  
The system enables two push-buttons to send real-time status updates (press/release) via UART to a host PC, while receiving text-based commands to control *two LEDs* and a *buzzer*.  
It demonstrates full bidirectional serial communication with debouncing, event handling, and modular design.

---

## 2. Project Code

*GitHub Repository:*  
https://github.com/exhaustedd15-art/coursework.git


**Local Root Directory**
[link_to_local_root_directory](./code/)

## 3. Test Cases
@startuml
' Test Cases using PlantUML SALT Table Format

salt
{
{T
+ Test Case ID | Test Scenario | Expected Result | Actual Result | Pass/Fail |
| TC-01 | Button press turns LED ON | LED ON, UART "button_pressed" | (Observed) Flicker & multiple prints |   |
| TC-02 | Button release turns LED OFF | LED OFF, UART "button_released" | Delay & missing message sometimes |   |
| TC-03 | UART "led_on" command | LED ON, UART "led_on_ok" | Extra CR/LF in response |   |
| TC-04 | UART "led_off" command | LED OFF, UART "led_off_ok" | Echoed command before ACK |   |
| TC-05 | Invalid UART command | UART "invalid_command" only | Sent twice on CR+LF |   |
| TC-06 | Button & UART interaction | LED responds well | Button override turned LED back ON |   |
| TC-07 | Idle no input | LED OFF, silent UART | As expected, silent |   |
| TC-08 | Rapid button presses | No duplicate events | Bounce caused extra toggles |   |
}
}
@enduml

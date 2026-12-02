# Solar Concentrator with Dual-Axis Sun Tracking

Final year project, BSc Electrical Engineering, UET Lahore (April 2023 to January 2024).

A solar concentrator works best when it faces the Sun. This system turns it on two axes with stepper motors, using the time from a real-time clock to decide where to point. It has an LCD that shows the controller status and a homing mechanism that returns both axes to their reference positions.

Development started on the TI TM4C123GH6PM (Tiva C) and later moved to an ESP32 for Wi-Fi, with an asynchronous web server for remote control.

## What is in this repository

The TM4C123 module drivers written while bringing up each part, as separate Keil uVision projects.

| Folder | What it does |
|---|---|
| `i2c-lcd/` | 16x2 LCD on I2C1 through an I2C backpack (address 0x27), driven in 4-bit mode at 100 kHz |
| `keypad/` | Up, Down, Enter and Menu buttons on falling-edge GPIO interrupts with internal pull-ups, with presses shown on the LCD |
| `stepper-motor/` | Step pulses for a NEMA17 motor through an A4988 driver |
| `gps-neo6m/` | Reads NMEA sentences from a NEO-6M on UART4 at 9600 baud, checks for a fix, converts position to decimal degrees and time to UTC+5 |
| `rtc-ds1307/` | DS1307 real-time clock on I2C1 with BCD conversion, read every second from the SysTick interrupt and printed over UART0 |

**Not included yet:** the integrated application, the sun-tracking algorithm, and the ESP32 firmware and web server.

## Wiring

| Module | Signals | TM4C123 pins |
|---|---|---|
| LCD 16x2 (I2C) | SCL, SDA | PA6, PA7 |
| DS1307 RTC (I2C) | SCL, SDA | PA6, PA7 |
| Keypad | Up, Down, Enter, Menu | PF1, PE2, PF2, PF3 |
| A4988, horizontal axis | DIR, STEP (planned) | PD0, PD1 |
| A4988, vertical axis | DIR, STEP (planned) | PD2, PD3 |
| LDR module | Analog out (planned) | PE1 |
| NEO-6M GPS | TX, RX | PC4, PC5 |

The stand-alone stepper test uses PD0 for STEP and PD1 for DIR.

## Build

Open the `.uvproj` file in a folder with Keil uVision, build, and flash the LaunchPad.

## References

Datasheets for the TM4C123GH6PM, PCF8574, DS1307, A4988 and the NMEA reference manual are available from their manufacturers.

## Author

Aziz Haider

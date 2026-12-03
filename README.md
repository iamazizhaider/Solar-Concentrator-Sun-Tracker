# Solar Concentrator with Dual-Axis Sun Tracking

Final year project, BSc Electrical Engineering, UET Lahore (April 2023 to January 2024).

A heliostat is a mirror that follows the Sun and keeps reflecting its light onto a fixed receiver. This one turns on two axes with stepper motors. It was built as part of a group project on electrically controlled smart coalification: using concentrated sunlight in charcoal production.

<picture>
  <source media="(prefers-color-scheme: dark)" srcset="docs/block-diagram-dark.svg">
  <img alt="Planned charcoal production process: the heliostat dries the wood, which is then burned in a rotary kiln, with temperature and brittleness checks feeding back" src="docs/block-diagram-light.svg">
</picture>

*The overall process as planned. The code in this repository covers the heliostat control.*

## What is in this repository

| Folder | What it is |
|---|---|
| `esp32-controller/` | Final controller (ESP-IDF): sun position, mirror angles, stepper control with limit-switch homing, DS1307 clock, SHT30 driver, and a web interface served from SPIFFS |
| `tm4c123-controller/` | Earlier integrated controller on the TM4C123 |
| `i2c-lcd/`, `keypad/`, `stepper-motor/`, `gps-neo6m/`, `rtc-ds1307/` | TM4C123 bring-up programs, one module each |
| `tests/` | Host tests for the sun position and mirror angle maths |
| `docs/` | Block diagram, and the control flow as planned in the synopsis |

## How the ESP32 controller works

1. On start it homes both axes against limit switches, then joins Wi-Fi and starts a web server.
2. The web page supplies location, date and time.
3. The firmware computes sunrise, solar noon, sunset and the Sun's elevation and azimuth, then the mirror angles needed to reflect light onto the receiver.
4. Between sunrise and sunset it moves the A4988-driven stepper motors (1/16 microstepping, 90:15 gearing). The page requests an update every 10 minutes.
5. The page also has stop and homing controls.

## Build (ESP32)

1. Set `SSID` and `PSWD` in `esp32-controller/main/http_server.h`.
2. Put your own [ipinfo.io](https://ipinfo.io) token in `files/index.html` and `files/page1.html`.
3. In an ESP-IDF shell: `cd esp32-controller && idf.py build flash monitor`.

This cleaned copy has not been rebuilt or run on hardware since the project ended.

## Test

`python3 tests/sun_position_check.py` compares the sun position code with NOAA solar formulas at 12 sample times for 31.5 N, 74.3 E. Elevation and azimuth agree within 1 degree; sunrise (both controllers), solar noon and sunset within 3 minutes.

`python3 tests/mirror_angle_check.py` checks that sunlight reflected off a mirror at the computed angles points at the receiver, for daytime samples across the year.

`python3 tests/tracking_check.py` runs the motor move and homing code against mock motors and checks that the mirror ends each update at the computed angles, including over consecutive days.

## Known issues

- Each move is rounded up to a whole microstep angle, but the firmware records the exact target, so small errors can build up until the next homing.
- If Stop interrupts a move, the firmware still records the target as reached. Press Home before resuming.
- The earlier TM4C123 controller still turns its motors in one direction only.
- The timezone is fixed at UTC+5.

## Wiring (ESP32)

| Signal | GPIO |
|---|---|
| Stepper enable | 27 |
| X axis: direction, step, step feedback, limit switch | 18, 23, 34, 25 |
| Y axis: direction, step, step feedback, limit switch | 14, 19, 33, 26 |

## Author

Aziz Haider

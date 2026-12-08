# Car Parking Assistance System — ATmega32

An embedded parking-assistance prototype for the **ATmega32**. An HC-SR04 ultrasonic sensor measures the distance to an obstacle. The firmware displays the distance on a 16×2 LCD and uses RGB LEDs plus a buzzer to indicate progressively closer parking ranges.

The checked-in AVR Eclipse target preferences specify an **ATmega32 at 16 MHz**.

---

## Features

- HC-SR04 distance measurement using Timer1 Input Capture.
- 16×2 LCD distance display.
- Three LED proximity levels plus an all-LED flashing stop indication.
- Audible warning at the closest distance band.
- Explicit sensor/no-echo indication instead of displaying an old reading as current.

## Distance indication

| Measured distance | LCD status | Red LED | Green LED | Blue LED | Buzzer |
|---|---|:---:|:---:|:---:|:---:|
| 5 cm or less | STOP | Flash | Flash | Flash | ON |
| 6–10 cm | Distance | ON | ON | ON | OFF |
| 11–15 cm | Distance | ON | ON | OFF | OFF |
| 16–20 cm | Distance | ON | OFF | OFF | OFF |
| More than 20 cm | Distance | OFF | OFF | OFF | OFF |
| No complete echo | NO ECHO - SENSOR | ON | OFF | OFF | ON |

The no-echo state is treated as a sensor fault/unknown distance, not as an empty parking space. The buzzer/LED pattern used for this state is an indication for the prototype and must be tested against the actual circuit.

## Hardware and pin map

These assignments are taken from the current source headers:

| Function | ATmega32 pin |
|---|---|
| HC-SR04 Echo / Timer1 ICP | PD6 / ICP1 |
| HC-SR04 Trigger | PD7 |
| LCD RS | PA1 |
| LCD Enable | PA2 |
| LCD data bus | PORTA pins PA3–PA6 (4-bit mode) |
| Red LED | PC0 |
| Green LED | PC1 |
| Blue LED | PC2 |
| Buzzer | PC5 |

The ultrasonic driver uses Timer1 with a prescaler of 8. At 16 MHz, Timer1 counts at 2 MHz (0.5 μs per tick). A complete echo pulse is measured between its rising and falling edges. If no complete pulse is captured within the measurement window, the driver returns `ULTRASONIC_INVALID_DISTANCE` (`0xFFFF`).

## Software structure

Source code is located in `Eclipse_Workspace/Parking_System`:

| File | Responsibility |
|---|---|
| `Parking_System.c` | Main parking-distance and indicator logic |
| `ultrasonic.c/.h` | HC-SR04 trigger and Timer1 Input Capture processing |
| `icu.c/.h` | Timer1 Input Capture peripheral driver |
| `lcd.c/.h` | 16×2 LCD driver |
| `led.c/.h` | RGB LED driver |
| `buzzer.c/.h` | Buzzer output |
| `gpio.c/.h` | GPIO abstraction |
| `hal.h` | Application driver include file |

## Build and simulation

1. Import `Eclipse_Workspace/Parking_System` as an AVR Eclipse / Microchip Studio project.
2. Confirm the target device is **ATmega32** and the clock is **16 MHz**.
3. Build the firmware using the AVR-GCC toolchain configured in the project.
4. Open `Proteus_Simulation/Simulation.pdsprj` and load the generated HEX file into the ATmega32.
5. Confirm the HC-SR04 Echo connection is on PD6/ICP1 and Trigger is on PD7, and verify the LCD/LED/buzzer wiring against the pin map above.

The current source edits have **not** been compiled or run in Proteus. The no-echo timeout, close-range threshold transitions, and actual buzzer/LED wiring still need verification.

## Repository hygiene

The repository currently includes Eclipse workspace metadata and generated Debug outputs. A root `.gitignore` is included to prevent new build/cache files from being added, but already tracked files are not removed by ignore rules.

## Authors

**Abdelrahman Hamada**  
Electronics & Communication Engineering — Cairo University

# HWP1 — Thermostat Controller

A temperature controller for an ATmega2560, written for the Hardware Oriented
Programming course. It holds a space between two setpoints: below the low threshold it
opens the valve and leaves the pump off, above the high threshold it runs the pump and
closes the valve, and between the two it leaves the system alone.

Every driver here is written directly against the hardware registers — there is no
Arduino framework in the build, only `avr-libc`.

## Behaviour

A TMP36 is sampled once a second through the ADC. The conversion-complete interrupt
hands the raw value to a callback, which the main loop converts to centigrade and
compares against the two setpoints. The pump and valve are driven by an LED bank and a
servo standing in for real actuators.

The seven-segment display shows one of three things — the current temperature, the low
setpoint or the high setpoint — selected by three buttons. In a setpoint view, the 4x4
matrix keypad accepts a new value, `#` confirms it and `*` cancels.

Setpoints live in EEPROM so they survive a power cycle. On boot each one is range
checked, and anything outside 10–100 °C is replaced with a built-in default, so a blank
or corrupted EEPROM cannot leave the controller acting on a nonsense threshold.

## How it is put together

A super-loop running at roughly 1 kHz, with the time-critical work moved into
interrupts:

- The ADC conversion-complete ISR delivers readings through a callback rather than
  having the main loop poll and block.
- A 1 Hz timer task triggers the next temperature reading.
- A 1 kHz timer task scans the keypad and buttons, keeping the scan rate independent of
  whatever the main loop is doing.

The ADC value is shared between the ISR and the main loop, so it is read inside a
`cli()`/`sei()` pair to avoid tearing a 16-bit value across an interrupt.

```
src/main.c        Control loop, display and input handling
lib/ADC           Interrupt-driven conversions
lib/TMP36         Sensor read and centigrade conversion
lib/TIM0          Periodic and millisecond task scheduling
lib/DISPLAY       Seven-segment driver
lib/KEYPAD        4x4 matrix scanning
lib/KEY           Button handling
lib/SERVO         PWM positioning
lib/LED, lib/GPIO, lib/serial
lib/mocks         Host-side substitutes for ADC, TIM0, LED and TMP36
```

## Tests

Unity, with two PlatformIO environments. The `windows_test` environment builds the
logic against the mocks in `lib/mocks` and runs on the host, so the parts that don't
touch registers can be tested without a board attached; `megaatmega2560` builds and runs
on the target.

```bash
pio test -e windows_test
pio test -e megaatmega2560
```

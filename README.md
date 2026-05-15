# pico-embedded-comm-system

A wireless text messenger built on the Raspberry Pi Pico (RP2040), put together
over a semester of the Embedded Microcontroller Systems lab (PEMSY) at FAU
Erlangen-Nurnberg. You enter a message with a rotary encoder, it shows up on a
16x2 LCD, and it gets sent over an 868 MHz radio link.

Built by Vaibhav Aher and Samira ([@melinazy](https://github.com/melinazy)).
Every module was soldered by hand on the lab PCB and written from the datasheet
up, with nothing beyond the Pico SDK.

## Progress

| Module | What it does | Tags |
|--------|--------------|------|
| LED driver | dual-colour LEDs on three pins, binary debug output | v0.1 - v0.4 |
| LCD | HD44780 in 4-bit mode with PWM contrast | v0.5 - v0.6 |
| Encoder | rotary input, debounce, long-press, A-Z text entry | v0.7 - v0.9 |
| Temperature | RP2040 internal sensor over the ADC | v0.10 |

Next up: the RFM69W radio link and a mioty IoT uplink.

## Hardware

- Raspberry Pi Pico (RP2040)
- Three dual-colour LEDs on GPIO 11 / 14 / 15
- HD44780 16x2 LCD, 4-bit mode, PWM contrast on GPIO0
- EC11 rotary encoder with push button on GPIO 8 / 9 / 10
- RFM69W 868 MHz radio over SPI
- RP2040 internal temperature sensor (ADC channel 4)

Wiring, resistor codes and diode polarity are written up in docs/HARDWARE.md.

## Build

You need the Pico SDK on the path. From the project root:

    mkdir build && cd build
    export PICO_SDK_PATH=../../pico-sdk
    cmake ..
    make

Hold BOOTSEL while plugging in the Pico, then copy build/pemsy.uf2 onto the
RPI-RP2 drive. Read the serial output with:

    minicom -b 115200 -o -D /dev/ttyACM0

Each milestone has its own test in app/main.c. Swap in the one you want and
rebuild, and run cmake .. again after any CMakeLists.txt change.

## Layout

- app/        milestone test program
- drivers/    one .c/.h pair per module: led, lcd, encoder, adc_sensor
- protocol/   RFM69W and mioty files (coming with the radio milestones)
- docs/       architecture, hardware notes, bug log, design decisions
- scripts/    build and flash helpers

## Notes

The reasoning behind the trickier parts lives in docs/: why led_off() drives the
pins to high impedance, why the PWM wrap has to be 16-bit, the rules we stuck to
inside interrupt handlers. Bugs we ran into and how we fixed them are logged in
docs/BUGS.md, and the bigger design calls are in docs/decisions/.

## License

MIT, see LICENSE.

## Progress
Tracked in CHANGELOG.md and the version tags (v0.1.0 onward).

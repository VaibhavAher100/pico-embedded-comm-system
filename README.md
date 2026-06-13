# pico-embedded-comm-system

A wireless text messenger on the Raspberry Pi Pico (RP2040): type a message on a
rotary encoder, watch it on a 16x2 LCD, and send it over an 868 MHz radio link.
Built from the datasheet up for PEMSY (Praktikum Eingebettete
Mikrocontroller-Systeme) at the LIKE chair, FAU Erlangen-Nurnberg.

The firmware drives five peripheral interfaces (GPIO, PWM, interrupts, ADC, SPI)
on hardware we soldered by hand, down to the SMD resistor codes and the diode
polarity on the LCD. Every driver is written against the Pico SDK alone, with no
third-party libraries, and the design calls and the bugs we hit are written up as
we went.

Built by Vaibhav Aher and Samira ([@melinazy](https://github.com/melinazy)).

## Demo

Board photo and a short clip of the LCD and encoder in action will go in
[`results/`](results/), captured on the hardware.

## Progress

Every milestone maps to a version tag, so the history reads the way the project
actually grew.

| Milestone | What it does | Tags |
|-----------|--------------|------|
| Onboard LED | toolchain plus a GPIO25 blink | v0.1.0 |
| LED driver | dual-colour LEDs on three pins, binary debug output | v0.2.0 - v0.4.0 |
| LCD | HD44780 in 4-bit mode with PWM contrast | v0.5.0 - v0.6.0 |
| Rotary encoder | debounce, long-press, A-Z text entry, LED feedback | v0.7.0 - v0.9.0 |
| Temperature | RP2040 internal sensor over the ADC | v0.10.0 |
| Radio plus mioty | RFM69W link and IoT uplink | next |

## Hardware

- Raspberry Pi Pico (RP2040)
- Three dual-colour LEDs, one green and one red per pin at opposite polarity
- HD44780 16x2 character LCD, 4-bit mode, PWM-driven contrast
- EC11 rotary encoder with push button
- RFM69W 868 MHz radio module on SPI
- RP2040 internal temperature sensor

### Pin map

| Function | Signal | GPIO |
|----------|--------|------|
| LEDs | LED1 / LED2 / LED3 | 11 / 14 / 15 |
| LCD | RS / RW / E | 3 / 2 / 1 |
| LCD | D4 / D5 / D6 / D7 | 4 / 5 / 6 / 7 |
| LCD | contrast (PWM) | 0 |
| Encoder | A / B / button | 9 / 8 / 10 |
| Temperature | internal sensor | ADC ch 4 |
| Radio | RFM69W (SPI) | planned |

Soldering notes, resistor codes and diode polarity are in
[`docs/HARDWARE.md`](docs/HARDWARE.md).

## Build

You need the Pico SDK on the path. From the project root:

    mkdir build && cd build
    export PICO_SDK_PATH=../../pico-sdk
    cmake ..
    make

Hold BOOTSEL while you plug the Pico in, then copy `build/pemsy.uf2` onto the
RPI-RP2 drive. Read the serial output with:

    minicom -b 115200 -o -D /dev/ttyACM0

Each milestone has its own test in `app/main.c`, so swap in the one you want and
rebuild. Run `cmake ..` again after any change to `CMakeLists.txt`, or the build
keeps using the cached one.

## Layout

    app/        milestone test program
    drivers/    one .c/.h pair per module: led, lcd, encoder, adc_sensor
    protocol/   RFM69W and mioty files, landing with the radio milestones
    docs/       architecture, hardware notes, bug log, design decisions
    scripts/    build and flash helpers

## Engineering notes

A few of the decisions that took some figuring out, all written up under `docs/`:

led_off() puts the pins into high impedance. Each pin sits between two LEDs of
opposite polarity, so no output level turns both off, but `GPIO_IN` disconnects
the pin and does it. The PWM contrast wrap has to be 16-bit, since the script
types it as `uint8_t` and silently truncates 31250, while the RP2040 counter
register is a full 16 bits. The encoder interrupt does as little as it can, just
debouncing and raising a flag; the printing and the LCD writes happen back in the
main loop, every shared variable is `volatile`, and nothing calls malloc.

The bugs we hit and how we fixed them are in [`docs/BUGS.md`](docs/BUGS.md), and
the bigger decisions sit in [`docs/decisions/`](docs/decisions/).

## Credits

Vaibhav Aher and Samira ([@melinazy](https://github.com/melinazy)), built for
PEMSY (Praktikum Eingebettete Mikrocontroller-Systeme) at the LIKE chair
(Lehrstuhl fur Informationstechnik mit dem Schwerpunkt Kommunikationselektronik),
FAU Erlangen-Nurnberg, summer 2026.

## License

MIT, see [LICENSE](LICENSE).

# Architecture

The firmware is built up driver by driver, one milestone at a time. Each driver
has a header exposing only what app/main.c needs to call.

## Layers
- app/main.c - the milestone test program. Swapped for each milestone.
- drivers/   - one module per peripheral:
  - led        GPIO LEDs and binary debug output
  - lcd        HD44780 in 4-bit mode plus PWM contrast
  - encoder    rotary encoder, interrupt driven
  - adc_sensor RP2040 internal temperature sensor
- docs/      - hardware notes, bug log, and the decision records (ADRs).

## Rules of thumb
- Pin constants are #defines in headers (ADR-001).
- No dynamic memory anywhere (ADR-005).
- Interrupt handlers stay short: set a flag, do the work in main(). No printf,
  no sleep, no LCD writes inside an ISR. Shared variables are volatile.

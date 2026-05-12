# ADR-003: Track toggle colour in a static variable

Date: 2026-05-12
Status: Accepted

## Context
After led_off() sets a pin to GPIO_IN, gpio_get() reads whatever the external
circuit presents - not the last driven value. led_toggle picked the wrong colour
every time.

## Decision
Track the colour in a `static bool is_green` in led.c. The variable keeps its
value between calls; the hardware follows the software state.

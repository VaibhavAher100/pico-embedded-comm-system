# ADR-002: led_off() drives pins to GPIO_IN

Date: 2026-04-28
Status: Accepted

## Context
Each output drives two LEDs in opposite polarity. HIGH lights the green LED, LOW
lights the red one. There is no driven output level that turns both off.

## Decision
led_off() sets the pins to GPIO_IN (high impedance). With no current path, both
LEDs go dark.

## Consequence
After led_off(), gpio_get() on those pins is unreliable. Tracked separately in
ADR-003.

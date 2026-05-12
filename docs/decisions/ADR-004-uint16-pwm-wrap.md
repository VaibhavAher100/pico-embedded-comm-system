# ADR-004: uint16_t for the PWM wrap parameter

Date: 2026-05-12
Status: Accepted

## Context
Script section 7.5 shows lcd_init_pwm(uint8_t wrap, uint8_t chan_lvl). uint8_t
tops out at 255 but the wrap value is 31250, so it would silently truncate.

## Decision
Use uint16_t for both parameters. The RP2040 PWM wrap register is 16 bits, which
matches the SDK's pwm_set_wrap() parameter exactly.

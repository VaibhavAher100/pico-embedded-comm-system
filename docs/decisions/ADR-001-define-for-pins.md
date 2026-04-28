# ADR-001: Use #define for pin constants

Date: 2026-04-28
Status: Accepted

## Context
The script listing 4.3 shows `const uint LED1 = 11;` in led.h. When both led.c
and main.c include the header, the linker sees LED1 defined in every translation
unit and fails with "multiple definition of LED1".

## Decision
Use `#define LED1 11`. The preprocessor substitutes the text, so no symbol is
emitted and there is no linker conflict.

## Consequence
All pin constants in headers are #defines, never const uint.

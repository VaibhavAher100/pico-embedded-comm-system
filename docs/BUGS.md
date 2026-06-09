# Bug log

| ID  | Milestone | Symptom | Cause | Fix |
|-----|-----------|---------|-------|-----|
| 001 | 4.4 | multiple definition of LED1 | const uint in header | use #define (ADR-001) |
| 002 | 4.4 | too few arguments to led_off | had a pin parameter | led_off(void) |
| 003 | 4.5 | toggle ran once then stopped | semicolon after while(true) | remove it |
| 004 | 4.5 | toggle picked wrong colour | gpio_get unreliable after GPIO_IN | static is_green (ADR-003) |
| 006 | 6.5 | implicit declaration of printf | missing stdio.h in lcd.c | add the include |
| 007 | 6.5 | undefined reference after CMake change | make did not re-run cmake | run cmake .. first |
| 008 | 7.5 | wrong wrap, PWM misbehaves | uint8_t cannot hold 31250 | uint16_t (ADR-004) |

## Notes
- 9.5: the temperature is returned as an integer in hundredths of a degree
  (value x100). Keeps two decimals on display without floats in main().

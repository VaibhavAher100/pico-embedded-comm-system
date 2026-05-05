#if !defined __LED_H
#define __LED_H

#include "pico/stdlib.h"

// Pin constants (Table 4.2)
#define LED1 11
#define LED2 14
#define LED3 15

// ---- Milestone 4.4: Beacon ----
void led_init(void);
void led_green(uint led_pin);
void led_red(uint led_pin);
void led_off(void);

// ---- Milestone 4.5: Blinkbake ----
void led_toggle(uint8_t ledPin);

// ---- Extra / play helpers ----
void led_all_green(void);
void led_all_red(void);
void led_all_on(void);
void led_all_off(void);
void led_blink(uint led_pin, int duration_ms);

// ---- Milestone 5.2: Debugging ----
void led_debugging_green(uint8_t error_code);
void led_debugging_red(uint8_t error_code);

#endif

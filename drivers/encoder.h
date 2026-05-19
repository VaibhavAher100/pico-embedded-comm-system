#if !defined __ENCODER_H
#define __ENCODER_H

#include "pico/stdlib.h"

// Pin assignments (Table 8.5)
#define ENC_A   9    // rotary signal 1
#define ENC_B   8    // rotary signal 2
#define ENC_SW  10   // push button

// Debounce window in ms (section 8.2.5)
#define DEBOUNCE_MS  30

// ---- Milestone 8.2.4 / 8.2.5: pushbutton ----
void     encoder_init(void);
void     irq_handler_rotary(uint gpio, uint32_t events);
uint32_t encoder_get_button_count(void);

// ---- Milestone 8.2.6: rotation ----
int      encoder_get_count(void);

#endif

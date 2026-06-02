#if !defined __ENCODER_H
#define __ENCODER_H

#include "pico/stdlib.h"

#define ENC_A          9
#define ENC_B          8
#define ENC_SW         10

#define LONG_PRESS_MS  1000
#define TEXT_BUF_SIZE  17

void     encoder_init(void);
void     irq_handler_rotary(uint gpio, uint32_t events);
char*    encoder_get_text(void);
bool     encoder_text_saved(void);
char     encoder_current_char(void);
bool     encoder_rotated_cw(void);
bool     encoder_rotated_ccw(void);

#endif

#include "encoder.h"
#include "hardware/gpio.h"

// ISR-shared state (all volatile)
static volatile uint32_t last_irq_time  = 0;
static volatile uint32_t btn_press_time = 0;
static volatile bool     btn_held       = false;
static volatile int      char_index     = 0;
static volatile int      text_pos       = 0;
static volatile bool     text_saved     = false;
static volatile bool     rot_cw         = false;
static volatile bool     rot_ccw        = false;

static char text_buf[TEXT_BUF_SIZE] = {0};

static char current_char(void) {
    int idx = ((char_index % 26) + 26) % 26;
    return 'A' + idx;
}

void irq_handler_rotary(uint gpio, uint32_t events) {
    uint32_t now = to_ms_since_boot(get_absolute_time());
    if ((now - last_irq_time) < 30) return;
    last_irq_time = now;

    // 8.2.7: push button - short press confirms a letter, long press saves
    if (gpio == ENC_SW) {
        if (events & GPIO_IRQ_EDGE_FALL) {
            btn_press_time = now;
            btn_held = true;
        } else if (events & GPIO_IRQ_EDGE_RISE) {
            if (btn_held) {
                uint32_t duration = now - btn_press_time;
                btn_held = false;
                if (duration >= LONG_PRESS_MS) {
                    text_buf[text_pos] = '\0';
                    text_saved = true;
                } else {
                    if (text_pos < TEXT_BUF_SIZE - 1) {
                        text_buf[text_pos] = current_char();
                        text_pos++;
                        char_index = 0;
                    }
                }
            }
        }
    }

    // 8.2.6: rotation sets a flag only; main() drives the LEDs
    if (gpio == ENC_A && (events & GPIO_IRQ_EDGE_FALL)) {
        if (gpio_get(ENC_B)) {
            char_index++;
            rot_cw = true;
        } else {
            char_index--;
            rot_ccw = true;
        }
    }
}

void encoder_init(void) {
    gpio_init(ENC_SW); gpio_set_dir(ENC_SW, GPIO_IN); gpio_pull_up(ENC_SW);
    gpio_init(ENC_A);  gpio_set_dir(ENC_A, GPIO_IN);  gpio_pull_up(ENC_A);
    gpio_init(ENC_B);  gpio_set_dir(ENC_B, GPIO_IN);  gpio_pull_up(ENC_B);

    gpio_set_irq_enabled_with_callback(
        ENC_SW, GPIO_IRQ_EDGE_FALL | GPIO_IRQ_EDGE_RISE, true, &irq_handler_rotary);
    gpio_set_irq_enabled(ENC_A, GPIO_IRQ_EDGE_FALL, true);
}

char* encoder_get_text(void)   { return text_buf; }
bool  encoder_text_saved(void) { return text_saved; }

char encoder_current_char(void) {
    int idx = ((char_index % 26) + 26) % 26;
    return 'A' + idx;
}

bool encoder_rotated_cw(void) {
    if (rot_cw)  { rot_cw  = false; return true; }
    return false;
}

bool encoder_rotated_ccw(void) {
    if (rot_ccw) { rot_ccw = false; return true; }
    return false;
}

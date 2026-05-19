#include "encoder.h"
#include "hardware/gpio.h"

static volatile uint32_t last_irq_time  = 0;
static volatile uint32_t button_count   = 0;
static volatile int      rotation_count = 0;   // +1 CW, -1 CCW

void irq_handler_rotary(uint gpio, uint32_t events) {
    uint32_t now = to_ms_since_boot(get_absolute_time());
    if ((now - last_irq_time) < DEBOUNCE_MS) return;
    last_irq_time = now;

    // 8.2.4 / 8.2.5: button
    if (gpio == ENC_SW && (events & GPIO_IRQ_EDGE_FALL)) {
        button_count++;
    }

    // 8.2.6: on a falling edge of A, B tells us the direction
    if (gpio == ENC_A && (events & GPIO_IRQ_EDGE_FALL)) {
        if (gpio_get(ENC_B)) rotation_count++;   // B HIGH -> clockwise
        else                 rotation_count--;   // B LOW  -> counter-clockwise
    }
}

void encoder_init(void) {
    gpio_init(ENC_SW); gpio_set_dir(ENC_SW, GPIO_IN); gpio_pull_up(ENC_SW);
    gpio_init(ENC_A);  gpio_set_dir(ENC_A, GPIO_IN);  gpio_pull_up(ENC_A);
    gpio_init(ENC_B);  gpio_set_dir(ENC_B, GPIO_IN);  gpio_pull_up(ENC_B);

    // one callback for the core, then enable the extra pin without a new callback
    gpio_set_irq_enabled_with_callback(
        ENC_SW, GPIO_IRQ_EDGE_FALL, true, &irq_handler_rotary);
    gpio_set_irq_enabled(ENC_A, GPIO_IRQ_EDGE_FALL, true);
}

uint32_t encoder_get_button_count(void) { return button_count; }
int      encoder_get_count(void)        { return rotation_count; }

#include "encoder.h"
#include "hardware/gpio.h"

static volatile uint32_t last_irq_time  = 0;
static volatile uint32_t button_count   = 0;

// 8.2.5: reject edges that arrive within the debounce window
void irq_handler_rotary(uint gpio, uint32_t events) {
    uint32_t now = to_ms_since_boot(get_absolute_time());
    if ((now - last_irq_time) < DEBOUNCE_MS) return;
    last_irq_time = now;

    if (gpio == ENC_SW && (events & GPIO_IRQ_EDGE_FALL)) {
        button_count++;
    }
}

void encoder_init(void) {
    gpio_init(ENC_SW);
    gpio_set_dir(ENC_SW, GPIO_IN);
    gpio_pull_up(ENC_SW);

    gpio_set_irq_enabled_with_callback(
        ENC_SW, GPIO_IRQ_EDGE_FALL, true, &irq_handler_rotary);
}

uint32_t encoder_get_button_count(void) {
    return button_count;
}

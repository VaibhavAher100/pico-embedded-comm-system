#include "encoder.h"
#include "hardware/gpio.h"

static volatile uint32_t button_count = 0;

// 8.2.4: count every button interrupt (bounce included, on purpose)
void irq_handler_rotary(uint gpio, uint32_t events) {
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

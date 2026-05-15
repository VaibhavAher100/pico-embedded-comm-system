#include "encoder.h"
#include "hardware/gpio.h"

// Stub for 8.2.4 - finished on hardware in the next lab session.
static volatile uint32_t button_count = 0;

void irq_handler_rotary(uint gpio, uint32_t events) {
    // button detection wired up with the hardware present
    (void)gpio;
    (void)events;
}

void encoder_init(void) {
    gpio_init(ENC_SW);
    gpio_set_dir(ENC_SW, GPIO_IN);
    gpio_pull_up(ENC_SW);
    // IRQ registration added on hardware
}

uint32_t encoder_get_button_count(void) {
    return button_count;
}

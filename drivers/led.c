#include "led.h"
#include "hardware/gpio.h"

// Guard: only allow valid LED pins (section 4.4)
static bool is_valid_led(uint led_pin) {
    return (led_pin == LED1 || led_pin == LED2 || led_pin == LED3);
}

void led_init(void) {
    gpio_init(LED1);
    gpio_init(LED2);
    gpio_init(LED3);
    gpio_set_dir(LED1, GPIO_OUT);
    gpio_set_dir(LED2, GPIO_OUT);
    gpio_set_dir(LED3, GPIO_OUT);
    led_off();
}

// HIGH -> green LED lights up (Fig 4.6 config a)
void led_green(uint led_pin) {
    if (!is_valid_led(led_pin)) return;
    gpio_set_dir(led_pin, GPIO_OUT);
    gpio_put(led_pin, true);
}

// LOW -> red LED lights up (Fig 4.7 config b)
void led_red(uint led_pin) {
    if (!is_valid_led(led_pin)) return;
    gpio_set_dir(led_pin, GPIO_OUT);
    gpio_put(led_pin, false);
}

// Input mode (high impedance) -> both LEDs off on all outputs
// NOTE: declared with a pin parameter but called with none - fixed shortly after
void led_off(uint led_pin) {
    gpio_set_dir(LED1, GPIO_IN);
    gpio_set_dir(LED2, GPIO_IN);
    gpio_set_dir(LED3, GPIO_IN);
}

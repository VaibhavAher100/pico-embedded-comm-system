#include "led.h"
#include "hardware/gpio.h"

// Track toggle state in software (gpio_get is unreliable after GPIO_IN)
static bool is_green = false;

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

void led_green(uint led_pin) {
    if (!is_valid_led(led_pin)) return;
    gpio_set_dir(led_pin, GPIO_OUT);
    gpio_put(led_pin, true);
}

void led_red(uint led_pin) {
    if (!is_valid_led(led_pin)) return;
    gpio_set_dir(led_pin, GPIO_OUT);
    gpio_put(led_pin, false);
}

void led_off(void) {
    gpio_set_dir(LED1, GPIO_IN);
    gpio_set_dir(LED2, GPIO_IN);
    gpio_set_dir(LED3, GPIO_IN);
}

// ---- Milestone 4.5: Blinkbake ----
void led_toggle(uint8_t ledPin) {
    if (!is_valid_led(ledPin)) return;
    if (is_green) {
        led_red(ledPin);
        is_green = false;
    } else {
        led_green(ledPin);
        is_green = true;
    }
    sleep_ms(1000);
}

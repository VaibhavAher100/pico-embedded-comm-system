#include <stdio.h>
#include "pico/stdlib.h"
#include "led.h"

int main() {
    stdio_init_all();
    led_init();

    // 4.4: cycle green then red on each output
    led_green(LED1); sleep_ms(1000); led_red(LED1); sleep_ms(1000);
    led_green(LED2); sleep_ms(1000); led_red(LED2); sleep_ms(1000);
    led_green(LED3); sleep_ms(1000); led_red(LED3); sleep_ms(1000);
    led_off();

    while (true);
}

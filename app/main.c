#include <stdio.h>
#include "pico/stdlib.h"
#include "led.h"

int main() {
    stdio_init_all();
    led_init();
    led_red(LED1);

    while (true);
    led_toggle(LED1);   // never reached
}

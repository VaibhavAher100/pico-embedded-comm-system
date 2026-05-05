#include <stdio.h>
#include "pico/stdlib.h"
#include "led.h"

int main() {
    stdio_init_all();
    led_init();

    // 5.2.1: binary display on green LEDs
    for (uint8_t i = 0; i < 8; i++) {
        led_debugging_green(i);
        sleep_ms(1000);
    }

    // 5.2.2: same states echoed on the serial monitor
    while (true) {
        for (uint8_t i = 0; i < 8; i++) {
            led_debugging_green(i);
            printf("State %d | LED3=%d LED2=%d LED1=%d\n",
                   i, (i & 0x04) ? 1 : 0, (i & 0x02) ? 1 : 0, (i & 0x01) ? 1 : 0);
            sleep_ms(1000);
        }
    }
}

#include <stdio.h>
#include "pico/stdlib.h"
#include "encoder.h"

int main() {
    stdio_init_all();
    encoder_init();
    printf("8.2.4 button test. Press the button.\n");

    uint32_t last = 0;
    while (true) {
        uint32_t c = encoder_get_button_count();
        if (c != last) {          // bounce makes this jump by more than 1
            printf("Button IRQ count: %lu\n", c);
            last = c;
        }
        sleep_ms(50);
    }
}

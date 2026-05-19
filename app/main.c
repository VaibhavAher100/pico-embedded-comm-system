#include <stdio.h>
#include "pico/stdlib.h"
#include "encoder.h"

int main() {
    stdio_init_all();
    encoder_init();
    printf("8.2.6 rotation test. Turn the encoder.\n");

    int last = 0;
    while (true) {
        int c = encoder_get_count();
        if (c > last)      printf("CW   count=%d\n", c);
        else if (c < last) printf("CCW  count=%d\n", c);
        last = c;
        sleep_ms(20);
    }
}

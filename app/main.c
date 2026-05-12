#include <stdio.h>
#include "pico/stdlib.h"
#include "lcd.h"

int main() {
    stdio_init_all();
    lcd_init();
    lcd_init_pwm(31250, 469);   // this panel needs PWM contrast from the start

    while (true);
}

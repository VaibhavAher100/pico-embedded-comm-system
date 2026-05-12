#include <stdio.h>
#include "pico/stdlib.h"
#include "lcd.h"

int main() {
    stdio_init_all();
    lcd_init();
    lcd_init_pwm(31250, 469);

    lcd_print("LIKE");   // LIKE = the chair running this lab

    while (true);
}

#include <stdio.h>
#include "pico/stdlib.h"
#include "lcd.h"

int main() {
    stdio_init_all();
    lcd_init();
    lcd_init_pwm(31250, 469);

    // 7.5: show the PWM contrast sweep, then settle to the two-line output
    lcd_locate(0, 0);
    lcd_print("PWM contrast");
    lcd_cycle_pwm();

    lcd_locate(0, 0);
    lcd_print("microcontroller");
    lcd_locate(1, 0);
    lcd_print("Internship PEMSY");

    while (true);
}

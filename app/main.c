#include <stdio.h>
#include "pico/stdlib.h"
#include "led.h"
#include "lcd.h"
#include "encoder.h"

int main() {
    stdio_init_all();
    led_init();
    lcd_init();
    lcd_init_pwm(31250, 469);
    encoder_init();

    while (true) {
        // Direction feedback on the LEDs instead of the terminal
        if (encoder_rotated_cw()) {
            led_green(LED1);
            sleep_ms(150);
            led_off();
        }
        if (encoder_rotated_ccw()) {
            led_green(LED3);
            sleep_ms(150);
            led_off();
        }

        if (encoder_text_saved()) {
            char *msg = encoder_get_text();
            lcd_locate(0, 0); lcd_print("Saved:          ");
            lcd_locate(1, 0);
            char line[17];
            int i = 0;
            while (msg[i] && i < 16) { line[i] = msg[i]; i++; }
            while (i < 16) line[i++] = ' ';
            line[16] = '\0';
            lcd_print(line);
        } else {
            char *buf = encoder_get_text();
            char  cur = encoder_current_char();
            char line[17];
            int i = 0;
            while (buf[i] && i < 15) { line[i] = buf[i]; i++; }
            line[i++] = cur;
            while (i < 16) line[i++] = ' ';
            line[16] = '\0';
            lcd_locate(0, 0); lcd_print("Enter text:     ");
            lcd_locate(1, 0); lcd_print(line);
        }
        sleep_ms(80);
    }
}

#include <stdio.h>
#include "pico/stdlib.h"
#include "lcd.h"
#include "adc_sensor.h"

int main() {
    stdio_init_all();
    lcd_init();
    lcd_init_pwm(31250, 469);
    adc_initialise();

    char buf[17];
    while (true) {
        uint32_t t = adc_getTemp();
        lcd_locate(0, 0); lcd_print("Temperature:    ");
        lcd_locate(1, 0);
        sprintf(buf, "%u.%02u C        ", (unsigned)(t / 100), (unsigned)(t % 100));
        lcd_print(buf);
        printf("Temp: %u.%02u C\n", (unsigned)(t / 100), (unsigned)(t % 100));
        sleep_ms(1000);
    }
}

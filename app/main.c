#include <stdio.h>
#include "pico/stdlib.h"
#include "lcd.h"

int main() {
    stdio_init_all();
    lcd_init();

    // 6.5: cursor should blink. Backlight is on but contrast looks too faint
    // on this panel - to be sorted out next session.
    while (true);
}

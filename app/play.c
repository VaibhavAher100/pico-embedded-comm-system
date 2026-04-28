/* ================================================================
   play.c - LED pattern experiments
   Not part of any milestone, and never added to CMakeLists.txt.
   Copy a pattern's main() into app/main.c to try it on hardware.
   ================================================================ */

#include <stdio.h>
#include "pico/stdlib.h"
#include "led.h"

/* ---- Pattern 1: Binary Counter (counts 0-7, green=1 red=0) ---- */
/*
int main() {
    stdio_init_all();
    led_init();
    while (true) {
        for (int i = 0; i < 8; i++) {
            if (i & 1) led_green(LED1); else led_red(LED1);
            if (i & 2) led_green(LED2); else led_red(LED2);
            if (i & 4) led_green(LED3); else led_red(LED3);
            sleep_ms(500);
        }
    }
}
*/

/* ---- Pattern 2: Knight Rider sweep ---- */
/*
int main() {
    stdio_init_all();
    led_init();
    led_all_red();
    while (true) {
        led_green(LED1); sleep_ms(200); led_red(LED1);
        led_green(LED2); sleep_ms(200); led_red(LED2);
        led_green(LED3); sleep_ms(200); led_red(LED3);
        led_green(LED2); sleep_ms(200); led_red(LED2);
    }
}
*/

/* ---- Pattern 3: SOS Morse on LED1 (needs led_blink) ---- */
/*
int main() {
    stdio_init_all();
    led_init();
    while (true) {
        led_blink(LED1, 200); led_blink(LED1, 200); led_blink(LED1, 200);
        sleep_ms(400);
        led_blink(LED1, 600); led_blink(LED1, 600); led_blink(LED1, 600);
        sleep_ms(400);
        led_blink(LED1, 200); led_blink(LED1, 200); led_blink(LED1, 200);
        sleep_ms(1000);
    }
}
*/

/* ---- Pattern 4: Traffic light state machine ---- */
/*
int main() {
    stdio_init_all();
    led_init();
    while (true) {
        led_red(LED1); led_off(); sleep_ms(2000);
        led_red(LED1); led_red(LED2); sleep_ms(500);
        led_off(); led_green(LED1); sleep_ms(2000);
        for (int i = 0; i < 3; i++) {
            led_green(LED2); sleep_ms(300);
            led_red(LED2);   sleep_ms(300);
        }
    }
}
*/

/* ---- Pattern 5: Speed control (three rates) ---- */
/*
int main() {
    stdio_init_all();
    led_init();
    while (true) {
        led_green(LED1); sleep_ms(1000); led_red(LED1); sleep_ms(1000);
        led_green(LED2); sleep_ms(500);  led_red(LED2); sleep_ms(500);
        led_green(LED3); sleep_ms(100);  led_red(LED3); sleep_ms(100);
    }
}
*/

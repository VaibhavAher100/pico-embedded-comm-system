/*
#include <stdio.h>
#include "pico/stdlib.h"
#include "led.h"
#include "lcd.h"
#include "SPI.h"
#include "rfm69c.h"   // provided by lab, contains testSPI()

int main() {
    stdio_init_all();
    led_init();
    SPI_Initialize();

    // Milestone 10.12: test SPI using provided testSPI() function
    // Re-plug board before testing to clear any stored radio module state
    if (testSPI()) {
        printf("SPI test PASSED\n");
        led_all_green();   // green = success
    } else {
        printf("SPI test FAILED\n");
        led_all_red();     // red = failure
    }

    while (true);
} */

/*
 //PEMSY.C for SENDING BOARD 

#include <stdio.h>
#include "pico/stdlib.h"

#include "led.h"
#include "lcd.h"
#include "transceiver.h"

int main() {
    stdio_init_all();
    sleep_ms(2000);

    led_init();

    lcd_init();
    lcd_init_pwm(31250, 469);

    lcd_writeCommand(0x01);
    sleep_ms(2);
    lcd_locate(0, 0);
    lcd_print("Sender ready");

    printf("Milestone 10.14 sender with LCD starting...\n");

    transceiver_init();

    printf("Transceiver initialized. Sending broadcast messages...\n");

    while (true) {
        printf("Sending HELLO...\n");

        lcd_writeCommand(0x01);
        sleep_ms(2);
        lcd_locate(0, 0);
        lcd_print("Sending:");
        lcd_locate(1, 0);
        lcd_print("HELLO");

        transceiver_send(0xFF, "HELLO");

        printf("Packet sent interrupt received. Send complete.\n");

        lcd_writeCommand(0x01);
        sleep_ms(2);
        lcd_locate(0, 0);
        lcd_print("Sent:");
        lcd_locate(1, 0);
        lcd_print("HELLO");

        led_debugging_green(7);

        sleep_ms(2000);
    }
}

*/


//PEMSY.C for RECEIVING BOARD 

#include <stdio.h>

#include "pico/stdlib.h"

#include "led.h"
#include "lcd.h"
#include "rfm69c.h"
#include "transceiver.h"

int main() {
    stdio_init_all();
    sleep_ms(2000);

    led_init();

    // Set contrast first, then initialise LCD
    lcd_init_pwm(31250, 469);
    sleep_ms(100);

    lcd_init();

    // LCD self-test BEFORE radio
    lcd_writeCommand(0x01);
    sleep_ms(5);
    lcd_locate(0, 0);
    lcd_print("LCD OK");
    lcd_locate(1, 0);
    lcd_print("Starting RX");

    printf("LCD self-test printed.\n");
    sleep_ms(3000);

    printf("Milestone 10.15 receiver starting...\n");

    transceiver_init();

    lcd_writeCommand(0x01);
    sleep_ms(5);
    lcd_locate(0, 0);
    lcd_print("RX ready");
    lcd_locate(1, 0);
    lcd_print("Waiting...");

    printf("Receiver initialized in RX mode. Waiting for packets...\n");

    while (true) {
        if (transceiver_message_ready()) {
            char *msg = transceiver_get_message();

            printf("Received message: %s\n", msg);

            lcd_writeCommand(0x01);
            sleep_ms(5);

            lcd_locate(0, 0);
            lcd_print("Received:");

            lcd_locate(1, 0);
            lcd_print(msg);

            led_debugging_green(7);

            RFM_RxMode();

            sleep_ms(500);
        }

        sleep_ms(100);
    }
}
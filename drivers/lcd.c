#include "lcd.h"
#include <stdio.h>
#include "hardware/gpio.h"
#include "hardware/pwm.h"

// ---- Milestone 6.5: LCD module (HD44780, 4-bit) ----

static void lcd_gpio_init(void) {
    gpio_init(LCD_RS);   gpio_set_dir(LCD_RS, GPIO_OUT);
    gpio_init(LCD_RW);   gpio_set_dir(LCD_RW, GPIO_OUT);
    gpio_init(LCD_E);    gpio_set_dir(LCD_E,  GPIO_OUT);
    gpio_init(LCD_D4);   gpio_set_dir(LCD_D4, GPIO_OUT);
    gpio_init(LCD_D5);   gpio_set_dir(LCD_D5, GPIO_OUT);
    gpio_init(LCD_D6);   gpio_set_dir(LCD_D6, GPIO_OUT);
    gpio_init(LCD_D7);   gpio_set_dir(LCD_D7, GPIO_OUT);
    gpio_put(LCD_RW, false);   // RW always LOW, we only write
}

static void lcd_pulse_enable(void) {
    gpio_put(LCD_E, true);
    sleep_us(1);
    gpio_put(LCD_E, false);
    sleep_us(1);
}

void lcd_writeNibble(char wNibble) {
    gpio_put(LCD_D4, (wNibble >> 0) & 0x01);
    gpio_put(LCD_D5, (wNibble >> 1) & 0x01);
    gpio_put(LCD_D6, (wNibble >> 2) & 0x01);
    gpio_put(LCD_D7, (wNibble >> 3) & 0x01);
    lcd_pulse_enable();
}

void lcd_writeByte(char wByte) {
    lcd_writeNibble((wByte >> 4) & 0x0F);
    lcd_writeNibble(wByte & 0x0F);
}

void lcd_writeCommand(char wCommand) {
    gpio_put(LCD_RS, false);
    lcd_writeByte(wCommand);
    sleep_ms(5);
}

void lcd_writeData(char wData) {
    gpio_put(LCD_RS, true);
    lcd_writeByte(wData);
    sleep_us(50);
}

void lcd_init(void) {
    lcd_gpio_init();

    sleep_ms(50);                       // module pre-init wait

    gpio_put(LCD_RS, false);
    lcd_writeNibble(0x03); sleep_ms(5); // 8-bit mode x3
    lcd_writeNibble(0x03); sleep_ms(5);
    lcd_writeNibble(0x03); sleep_ms(5);

    lcd_writeNibble(0x02); sleep_ms(5); // switch to 4-bit

    lcd_writeCommand(0x28);             // 2-line, 5x8 font
    lcd_writeCommand(0x0F);             // display on, cursor + blink
    lcd_writeCommand(0x01); sleep_ms(2);// clear
}

// ---- Milestone 7.5: PWM contrast ----

// Fast non-inverted PWM on GPIO0. wrap=31250, chan_lvl=469 gives 4kHz at ~1.5%
// duty on a 125MHz clock. wrap needs 16 bits, so the params are uint16_t.
void lcd_init_pwm(uint16_t wrap, uint16_t chan_lvl) {
    gpio_set_function(LCD_CONTR, GPIO_FUNC_PWM);
    uint slice = pwm_gpio_to_slice_num(LCD_CONTR);
    uint chan  = pwm_gpio_to_channel(LCD_CONTR);
    pwm_set_wrap(slice, wrap);
    pwm_set_chan_level(slice, chan, chan_lvl);
    pwm_set_enabled(slice, true);
}

void lcd_cycle_pwm(void) {
    uint slice = pwm_gpio_to_slice_num(LCD_CONTR);
    uint chan  = pwm_gpio_to_channel(LCD_CONTR);
    uint16_t wrap = 31250;

    for (uint16_t duty = 0; duty <= 100; duty += 5) {
        uint16_t level = (wrap * duty) / 100;
        pwm_set_chan_level(slice, chan, level);
        printf("Duty cycle: %d%% | level: %d\n", duty, level);
        sleep_ms(200);
    }
    pwm_set_chan_level(slice, chan, 469);   // back to ~1.5%
}

// ---- Milestone 6.6: print a string (LCD uses ASCII) ----
void lcd_print(char *str) {
    while (*str) {
        lcd_writeData(*str);
        str++;
    }
}

// ---- Milestone 6.7: position cursor by DDRAM address (Table 6.6) ----
void lcd_locate(uint8_t row, uint8_t col) {
    uint8_t address = (row == 0) ? (LCD_ROW1 + col) : (LCD_ROW2 + col);
    lcd_writeCommand(0x80 | address);   // set DDRAM address, bit7 = 1
}

#include "lcd.h"
#include <stdio.h>
#include "hardware/gpio.h"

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

#if !defined __LCD_H
#define __LCD_H

#include "pico/stdlib.h"

// Pin assignments (Table 6.5)
#define LCD_RS   3
#define LCD_RW   2
#define LCD_E    1
#define LCD_D4   4
#define LCD_D5   5
#define LCD_D6   6
#define LCD_D7   7
#define LCD_CONTR 0   // PWM contrast pin

// DDRAM addresses (Table 6.6)
#define LCD_ROW1 0x00
#define LCD_ROW2 0x40

// ---- Milestone 6.5: LCD module ----
void lcd_writeNibble(char wNibble);
void lcd_writeByte(char wByte);
void lcd_writeCommand(char wCommand);
void lcd_writeData(char wData);
void lcd_init(void);

#endif

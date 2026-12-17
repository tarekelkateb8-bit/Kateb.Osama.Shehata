#ifndef LCD_DRIVER_H
#define LCD_DRIVER_H

#include <Arduino.h>

void LCD_Init(void);
void LCD_Clear(void);
void LCD_SetCursor(uint8_t col, uint8_t row);
void LCD_Print(const char* text);
void LCD_BacklightOn(void);
void LCD_BacklightOff(void);

#endif
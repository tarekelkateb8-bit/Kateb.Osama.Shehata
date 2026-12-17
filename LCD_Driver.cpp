#include "LCD_Driver.h"
#include <Wire.h>
#include <LiquidCrystal_I2C.h>

// LCD Configuration
#define LCD_ADDRESS 0x27
#define LCD_COLUMNS 16
#define LCD_ROWS    2

// LCD Object
LiquidCrystal_I2C lcd(LCD_ADDRESS, LCD_COLUMNS, LCD_ROWS);

// =================================
//          LCD FUNCTIONS
// =================================1

void LCD_Init(void)
{
    lcd.init();
    lcd.backlight();
    lcd.clear();
}

void LCD_Clear(void)
{
    lcd.clear();
}

void LCD_SetCursor(uint8_t col, uint8_t row)
{
    lcd.setCursor(col, row);
}

void LCD_Print(const char* text)
{
    lcd.print(text);
}

void LCD_BacklightOn(void)
{
    lcd.backlight();
}

void LCD_BacklightOff(void)
{
    lcd.noBacklight();
}
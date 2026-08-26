#include <Arduino.h>
#include <LiquidCrystal_I2C.h>
#include <Wire.h>

#include "animations.h"

constexpr uint8_t LCD_ADDRESS = 0x27;
constexpr uint8_t LCD_COLUMNS = 16;
constexpr uint8_t LCD_ROWS = 2;
constexpr uint16_t INTRO_TIME_MS = 3000;

LiquidCrystal_I2C lcd(LCD_ADDRESS, LCD_COLUMNS, LCD_ROWS);

void setup()
{
  Wire.begin();
  Wire.setClock(100000);

  lcd.init();
  lcd.backlight();
  initializeAnimations(lcd);

  lcd.setCursor(0, 0);
  lcd.print("CH32V003 + LCD");
  lcd.setCursor(0, 1);
  lcd.print("Demo iniciando...");

  delay(INTRO_TIME_MS);
  lcd.clear();
}

void loop()
{
  runAnimations();
}

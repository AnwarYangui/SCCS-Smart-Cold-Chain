#include "display.h"
#include "config.h"
#include <Wire.h>
#include <LiquidCrystal_I2C.h>

LiquidCrystal_I2C lcd(0x27, 16, 2);   // adresse I2C, 16 colonnes, 2 lignes

void beginDisplay() {
  Wire.begin(LCD_SDA_PIN, LCD_SCL_PIN);
  lcd.init();
  lcd.backlight();
}

void updateDisplay(const SensorData &data, const SystemStatus &status) {
  // Ligne 1 : temperature de stockage et humidite
  // (les espaces a la fin effacent l'ancien texte)
  lcd.setCursor(0, 0);
  lcd.print("T:");
  lcd.print(data.storageTemp, 1);
  lcd.print("C H:");
  lcd.print(data.humidity, 0);
  lcd.print("%    ");

  // Ligne 2 : etat du systeme et cause de l'alarme
  lcd.setCursor(0, 1);
  if (status.state == ALARM) {
    if (status.tempAlarm && status.doorAlarm) {
      lcd.print("ALARME TEMP+PORT");
    } else if (status.tempAlarm) {
      lcd.print("ALARME: TEMP    ");
    } else {
      lcd.print("ALARME: PORTE   ");
    }
  } else if (status.state == DOOR_OPEN) {
    lcd.print("PORTE OUVERTE   ");
  } else if (status.state == COOLING) {
    lcd.print("REFROIDISSEMENT ");
  } else {
    lcd.print("NORMAL          ");
  }
}

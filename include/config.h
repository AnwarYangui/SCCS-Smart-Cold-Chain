#pragma once

// ----- Broches (identiques au schema diagram.json) -----
#define DS18B20_PIN   16   // temperature de stockage
#define DHT_PIN       15   // temperature et humidite ambiantes
#define DOOR_PIN       4   // bouton qui simule la porte
#define LDR_PIN       34   // capteur de luminosite
#define GREEN_LED_PIN 18
#define RED_LED_PIN   19
#define BUZZER_PIN    23
#define RELAY_PIN      5   // relais = compresseur simule
#define LCD_SDA_PIN   21
#define LCD_SCL_PIN   22

// ----- Seuils de temperature (en degres C) -----
const float TEMP_ALARM = 8.0;      // alarme si T > 8
const float COOLING_START = 5.0;   // froid active si T > 5
const float COOLING_STOP = 3.0;    // froid arrete si T <= 3

// Valeur LDR : plus il y a de lumiere, plus la valeur est petite
const int LIGHT_THRESHOLD = 2000;

// ----- Temporisations (en millisecondes) -----
const unsigned long DOOR_DELAY = 30000;
const unsigned long DS18B20_INTERVAL = 1000;
const unsigned long DHT_INTERVAL = 2000;
const unsigned long DISPLAY_INTERVAL = 500;
const unsigned long SERIAL_INTERVAL = 2000;

#include <Arduino.h>
#include "config.h"
#include "sensors.h"
#include "controller.h"
#include "alarm.h"
#include "display.h"

SensorData data;
SystemStatus status;

unsigned long lastDisplay = 0;
unsigned long lastSerial = 0;

// Affiche toutes les mesures sur le moniteur serie
void printStatus() {
  const char *stateNames[] = {"NORMAL", "COOLING", "DOOR_OPEN", "ALARM"};

  Serial.println("------------------------------");
  Serial.print("Temperature stockage : ");
  Serial.println(data.storageTemp, 1);
  Serial.print("Temperature ambiante : ");
  Serial.println(data.ambientTemp, 1);
  Serial.print("Humidite (%)         : ");
  Serial.println(data.humidity, 0);
  Serial.print("Porte                : ");
  Serial.println(data.doorOpen ? "OUVERTE" : "FERMEE");
  Serial.print("Lumiere              : ");
  Serial.println(data.lightOn ? "OUI" : "NON");
  Serial.print("Refroidissement      : ");
  Serial.println(status.cooling ? "ACTIF" : "ARRETE");
  Serial.print("Etat                 : ");
  Serial.println(stateNames[status.state]);
}

void setup() {
  Serial.begin(115200);
  beginAlarm();
  beginDisplay();
  beginSensors(data);
}

// Boucle principale : aucune attente avec delay()
void loop() {
  updateSensors(data);
  updateController(data, status);
  updateAlarm(status);

  unsigned long now = millis();

  if (now - lastDisplay >= DISPLAY_INTERVAL) {
    lastDisplay = now;
    updateDisplay(data, status);
  }

  if (now - lastSerial >= SERIAL_INTERVAL) {
    lastSerial = now;
    printStatus();
  }
}

#include "sensors.h"
#include "config.h"
#include <DHT.h>
#include <OneWire.h>
#include <DallasTemperature.h>

OneWire oneWire(DS18B20_PIN);
DallasTemperature ds18b20(&oneWire);
DHT dht(DHT_PIN, DHT22);

unsigned long lastDsRead = 0;
unsigned long lastDhtRead = 0;

// Lit la temperature de stockage (on garde l'ancienne valeur si la lecture echoue)
void readStorageTemp(SensorData &data) {
  float t = ds18b20.getTempCByIndex(0);
  if (t != DEVICE_DISCONNECTED_C) {
    data.storageTemp = t;
  }
}

void readAmbient(SensorData &data) {
  data.ambientTemp = dht.readTemperature();
  data.humidity = dht.readHumidity();
}

void beginSensors(SensorData &data) {
  pinMode(DOOR_PIN, INPUT_PULLUP);
  dht.begin();
  ds18b20.begin();

  // Premiere mesure au demarrage (attente autorisee ici, hors de loop)
  ds18b20.requestTemperatures();
  readStorageTemp(data);
  readAmbient(data);

  // Ensuite le DS18B20 ne bloque plus le programme
  ds18b20.setWaitForConversion(false);
  ds18b20.requestTemperatures();
}

void updateSensors(SensorData &data) {
  unsigned long now = millis();

  // Porte et lumiere : lecture a chaque tour
  data.doorOpen = (digitalRead(DOOR_PIN) == LOW);   // bouton appuye = porte ouverte
  data.lightOn = (analogRead(LDR_PIN) < LIGHT_THRESHOLD);

  // DS18B20 : on lit la mesure demandee 1 s avant, puis on en demande une autre
  if (now - lastDsRead >= DS18B20_INTERVAL) {
    lastDsRead = now;
    readStorageTemp(data);
    ds18b20.requestTemperatures();
  }

  if (now - lastDhtRead >= DHT_INTERVAL) {
    lastDhtRead = now;
    readAmbient(data);
  }
}

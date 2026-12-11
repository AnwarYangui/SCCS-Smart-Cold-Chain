#pragma once
#include <Arduino.h>

// Toutes les mesures du systeme
struct SensorData {
  float storageTemp = NAN;
  float ambientTemp = NAN;
  float humidity = NAN;
  bool doorOpen = false;
  bool lightOn = false;
};

void beginSensors(SensorData &data);
void updateSensors(SensorData &data);

#pragma once
#include "sensors.h"

// Les 4 etats du systeme
enum SystemState { NORMAL, COOLING, DOOR_OPEN, ALARM };

struct SystemStatus {
  SystemState state = NORMAL;
  bool cooling = false;     // compresseur en marche
  bool tempAlarm = false;   // temperature trop elevee
  bool doorAlarm = false;   // porte ouverte trop longtemps
};

void updateController(const SensorData &data, SystemStatus &status);

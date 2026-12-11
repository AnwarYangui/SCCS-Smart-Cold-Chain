#include "controller.h"
#include "config.h"

unsigned long lastDoorClosed = 0;   // dernier instant ou la porte etait fermee

void updateController(const SensorData &data, SystemStatus &status) {
  unsigned long now = millis();

  // 1) Refroidissement avec hysteresis (entre 3 et 5 : on ne change rien)
  if (data.storageTemp > COOLING_START) {
    status.cooling = true;
  } else if (data.storageTemp <= COOLING_STOP) {
    status.cooling = false;
  }

  // 2) Alarme temperature
  status.tempAlarm = (data.storageTemp > TEMP_ALARM);

  // 3) Alarme porte, sans delay()
  if (!data.doorOpen) {
    lastDoorClosed = now;
  }
  status.doorAlarm = (now - lastDoorClosed >= DOOR_DELAY);

  // 4) Choix de l'etat, du plus prioritaire au moins prioritaire
  if (status.tempAlarm || status.doorAlarm) {
    status.state = ALARM;
  } else if (data.doorOpen) {
    status.state = DOOR_OPEN;
  } else if (status.cooling) {
    status.state = COOLING;
  } else {
    status.state = NORMAL;
  }
}

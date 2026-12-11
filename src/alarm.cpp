#include "alarm.h"
#include "config.h"

bool buzzerOn = false;

void beginAlarm() {
  pinMode(GREEN_LED_PIN, OUTPUT);
  pinMode(RED_LED_PIN, OUTPUT);
  pinMode(BUZZER_PIN, OUTPUT);
  pinMode(RELAY_PIN, OUTPUT);
}

// Commande toutes les sorties : relais, LEDs et buzzer
void updateAlarm(const SystemStatus &status) {
  bool alarm = (status.state == ALARM);

  // Le froid reste actif meme pendant une alarme
  digitalWrite(RELAY_PIN, status.cooling ? HIGH : LOW);

  // Rouge = alarme, vert = normal ou refroidissement, aucune = porte ouverte
  digitalWrite(RED_LED_PIN, alarm ? HIGH : LOW);
  digitalWrite(GREEN_LED_PIN, (status.state == NORMAL || status.state == COOLING) ? HIGH : LOW);

  // On appelle tone() / noTone() seulement quand l'alarme change
  if (alarm && !buzzerOn) {
    tone(BUZZER_PIN, 2000);
    buzzerOn = true;
  } else if (!alarm && buzzerOn) {
    noTone(BUZZER_PIN);
    buzzerOn = false;
  }
}

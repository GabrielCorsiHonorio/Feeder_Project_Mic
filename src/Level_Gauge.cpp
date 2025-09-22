#include "Arduino.h"
#include "Level_Gauge.hpp"
#include "States.hpp"
#include "PinIO.hpp"

void handleLevelGauge() {
  digitalWrite(PIN_TRIG, LOW);
  delayMicroseconds(2);
  digitalWrite(PIN_TRIG, HIGH);
  delayMicroseconds(10);
  digitalWrite(PIN_TRIG, LOW);

  long duration = pulseIn(PIN_ECHO, HIGH);
  float distance = (duration * 0.0343) / 2;
  Serial.printf("Nível: %.2f cm\n", distance);

  if (!isTestMode){
    CurrentState = DEEP_SLEEP;
  }
  
}
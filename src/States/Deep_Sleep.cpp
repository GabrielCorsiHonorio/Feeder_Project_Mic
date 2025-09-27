#include "States/Deep_Sleep.hpp"

#include "Arduino.h"

void handleDeepSleep() {
  Serial.println("Entrando em deep sleep por 2 minutos...");
  esp_sleep_enable_timer_wakeup(120000000);
  esp_deep_sleep_start();
}

#include "Arduino.h"
#include "Deep_Sleep.hpp"


void handleDeepSleep() {
  Serial.println("Entrando em deep sleep por 2 minutos...");
  esp_sleep_enable_timer_wakeup(120000000);
  esp_deep_sleep_start();
}

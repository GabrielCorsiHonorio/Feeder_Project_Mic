#include "Functions/wifi_manager.hpp"
#include "States.hpp"

#include <WiFi.h>    
#include <ESPAsyncWebServer.h>



extern AsyncWebServer server;
extern String apSSID;
extern String apPassword;


// Função auxiliar (declare ela no wifi_manager.hpp se precisar usar fora)
static bool waitForWiFiConnection(unsigned long timeoutMs = 10000) {
  unsigned long start = millis();
  while (WiFi.status() != WL_CONNECTED && millis() - start < timeoutMs) {
    delay(100);
  }
  return WiFi.status() == WL_CONNECTED;
}



bool handleConnection(String savedSSID, String savedPass) {
  if (savedSSID.length() > 0) {
    Serial.println("Conectando ao WiFi salvo...");
    WiFi.begin(savedSSID.c_str(), savedPass.c_str());
    if (waitForWiFiConnection()) {
      Serial.println("Conectado com sucesso!");
      return true;
    } else {
      Serial.println("Falha na conexão.");
      return false;
    }
  }
  return false;
}





#include "wifi_manager.hpp"
#include <WiFi.h>
#include <ESPAsyncWebServer.h>
#include <Preferences.h>
#include "States.hpp"

// Variáveis externas (definidas em outro módulo ou no .ino)
extern Preferences prefs;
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



void handleConnection() {
  String savedSSID = prefs.getString("ssid", "");
  String savedPass = prefs.getString("pass", "");

  if (savedSSID.length() > 0) {
    Serial.println("Conectando ao WiFi salvo...");
    WiFi.begin(savedSSID.c_str(), savedPass.c_str());
    if (waitForWiFiConnection()) {
      CurrentState = STAND_BY;
      return;
    }
  }
  CurrentState = ACCESS_POINT;
}

void handleAccessPoint() {
  Serial.println("Iniciando AP para configuração...");
  WiFi.softAP(apSSID.c_str(), apPassword.c_str());
  Serial.println(WiFi.softAPIP());

  server.on("/", HTTP_GET, [](AsyncWebServerRequest *request) {
    request->send(200, "text/html",
      "<form action='/get' method='GET'>"
      "<input type='text' name='ssid' placeholder='SSID'>"
      "<input type='text' name='pass' placeholder='Password'>"
      "<input type='submit' value='Submit'></form>");
  });

  server.on("/get", HTTP_GET, [](AsyncWebServerRequest *request) {
    String ssid = request->getParam("ssid")->value();
    String pass = request->getParam("pass")->value();
    prefs.putString("ssid", ssid);
    prefs.putString("pass", pass);
    request->send(200, "text/html", "Credenciais salvas. Reiniciando...");
    delay(2000);
    ESP.restart();
  });

  server.begin();
}


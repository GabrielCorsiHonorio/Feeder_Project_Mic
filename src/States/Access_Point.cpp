#include "States/Access_Point.hpp"
#include "States.hpp"
#include "Functions/wifi_manager.hpp"
#include "Functions/Variables_Preferences.hpp"

#include <WiFi.h>    
#include <ESPAsyncWebServer.h>


extern AsyncWebServer server;
extern String apSSID;
extern String apPassword;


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

  Serial.printf("Tentando conectar na rede: %s\n", ssid.c_str());

  if (handleConnection(ssid, pass)) {
    // Só salva se conectou!
    
    setSSID(ssid);
    setPass(pass);
    request->send(200, "text/html", "Conectado! Reiniciando...");
    delay(200);
    WiFi.softAPdisconnect(true);
    server.end();
    handleEvent(Event::SET_NET_3); //aponta para o handleCommand
  } else {
    request->send(200, "text/html", "Falha na conexão. Volte e tente de novo.");
    handleEvent(Event::UNAVAILABLE_NET_2); //aponta para o handleAccesPoint
  }
  });

  server.begin();
}
#include <Arduino_JSON.h>
#include <Preferences.h>

#include "Stand_By.hpp"
#include "States.hpp"
#include "Request.hpp"

extern String feederID;
extern Preferences prefs;

extern const char* serverToolsGetTime;

void handleStandBy() {
  String url = String(serverToolsGetTime) + "&id=" + feederID;
  String response = httpGETRequest(url.c_str());
  JSONVar data = JSON.parse(response);

  if (response.length() == 0) {
    Serial.println("Erro: resposta do servidor vazia.");
    return;
}


  if (JSON.typeof(data) != "undefined") {
    String currentTime = (const char*)data["time"];
    prefs.begin("feeder", false);
    prefs.putString("time", currentTime);
    prefs.end();
    Serial.println("Horário atualizado salvo na NVS: " + currentTime);
  }
    if (!isTestMode) {
    CurrentState = FEEDER;
  }
}

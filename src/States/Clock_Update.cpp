#include "States/Clock_Update.hpp"
#include "States.hpp"
#include "Functions/Request.hpp"
#include "Functions/Variables_Preferences.hpp"

#include <Arduino_JSON.h>


extern String feederID;


extern const char* serverToolsGetTime;

void handleClockUpdate() {
  String url = String(serverToolsGetTime) + "&id=" + feederID;
  String response = httpGETRequest(url.c_str());
  JSONVar data = JSON.parse(response);

  if (response.length() == 0) {
    Serial.println("Erro: resposta do servidor vazia.");
}


  if (JSON.typeof(data) != "undefined") {
    String currentTime = (const char*)data["time"];


    setTime(currentTime);
    Serial.println("Horário atualizado salvo na NVS: " + currentTime);
  }

  handleEvent(Event::READ2WORK_8);
}

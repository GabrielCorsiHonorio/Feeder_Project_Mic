#include "States/Stand_By.hpp"
#include "States.hpp"
#include "Functions/Request.hpp"
#include "Functions/Variables_Preferences.hpp"

#include <Arduino_JSON.h>


extern String feederID;


extern const char* serverToolsGetConfig;


void handleStandBy() {
  for (int i = 0; i < 10; i++) {
    String url = String(serverToolsGetConfig) + "&id=" + feederID;
    String response = httpGETRequest(url.c_str());
    JSONVar data = JSON.parse(response);

    if (response.length() == 0) {
      Serial.println("Erro: resposta do servidor vazia.");
      return;
    }

    if (JSON.typeof(data) != "undefined") {
      JSONVar schedule = data["Schedule"];
      String portion  = (const char*)data["Portion"];


      String scheduleStr = JSON.stringify(schedule);


      setSchedule(scheduleStr);
      setPortion(portion);

      Serial.println("Cronograma salvo na NVS: " + scheduleStr);
      Serial.println("Porção salva na NVS: " + portion);

      break; 
    }
  }

  handleEvent(Event::COMPLETE_CONFIG_7);
}


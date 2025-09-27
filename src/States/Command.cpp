#include "States/Command.hpp"
#include "States.hpp"
#include "Functions/Variables_Preferences.hpp"



void handleCommand() {

  if (getSSID().length() > 0) {
    if (getSchedule().length() > 0 && getPortion().length() > 0){

        Serial.println("Schedule carregado:");
        for (int i = 0; i < getSchedule().length(); i++) {
          Serial.println((int)getSchedule()[i]);
        }

        Serial.println("Portion carregado: " + String((int)getPortion));
        handleEvent(Event::READ2WORK_8);
    }else{
        handleEvent(Event::NO_CONFIG_4);
    }
  }else{

     handleEvent(Event::NO_NET_1);
  }
}
#include <ESPAsyncWebServer.h>
#include <Preferences.h>


#include "wifi_manager.hpp"
#include "States.hpp"
#include "Request.hpp"
#include "PinIO.hpp"

#include "Stand_By.hpp"
#include "Feed.hpp"
#include "Level_Gauge.hpp"
#include "Deep_Sleep.hpp"

String feederID;

const char* apSSID = "Feeder";
const char* apPassword = "CC2025";

bool isTestMode = true; 

AsyncWebServer server(80);

State CurrentState = CONNECTION;

Preferences prefs;

// Defina qual parte você quer testar (apenas um)
//#define TEST_CONNECTION
 #define TEST_FEED
// #define TEST_LEVEL
//#define TEST_SLEEP

#ifdef TEST_FEED
  const int PIN_BUTTON = 14;
#endif

void setup() {
  Serial.begin(115200);

  prefs.begin("feeder", false); 
  
  feederID = prefs.getString("feeder_id", "");
  if (feederID.length() == 0) {
    feederID = "FEEDER-001";
    prefs.putString("feeder_id", feederID);
    Serial.println("Novo ID salvo na NVS: " + feederID);
  } else {
    Serial.println("ID carregado da NVS: " + feederID);
  }

  prefs.end(); 

  pinMode(PIN_TRIG, OUTPUT);
  pinMode(PIN_ECHO, INPUT);
  pinMode(PIN_MOTOR, OUTPUT);

  #ifdef TEST_FEED
    pinMode(PIN_BUTTON, INPUT);
  #endif
}




void loop() {
    #ifdef TEST_CONNECTION
    switch (CurrentState) {
        case CONNECTION: handleConnection(); break;
        case ACCESS_POINT: handleAccessPoint(); break;
        case STAND_BY: handleStandBy(); break;
        default: break; 
    }
    #endif

    #ifdef TEST_FEED
      if (digitalRead(PIN_BUTTON) == HIGH){
          digitalWrite(PIN_MOTOR, HIGH);
      }else{
        digitalWrite(PIN_MOTOR, LOW);
      }
      

    #endif

    #ifdef TEST_LEVEL
    handleLevelGauge();
    delay(3000);
    #endif

    #ifdef TEST_SLEEP
        switch (CurrentState) {
        case CONNECTION: handleConnection(); break;
        case ACCESS_POINT: handleAccessPoint(); break;
        case STAND_BY: handleStandBy(); break;
        case DEEP_SLEEP: handleDeepSleep(); break;
        default: break; 
    }
    #endif
}



// void loop() {
//   switch (CurrentState) {
//     case CONNECTION: handleConnection(); break;
//     case ACCESS_POINT: handleAccessPoint(); break;
//     case STAND_BY: handleStandBy(); break;
//     case FEEDER: handleFeeder(); break;
//     case LEVEL_GAUGE: handleLevelGauge(); break;
//     case DEEP_SLEEP: handleDeepSleep(); break;
//   }
// }
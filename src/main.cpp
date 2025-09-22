#include <Arduino.h>
#include <WiFi.h>
#include <HTTPClient.h>
#include <Arduino_JSON.h>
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

AsyncWebServer server(80);

State CurrentState = CONNECTION;

Preferences prefs;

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
}

void loop() {
  switch (CurrentState) {
    case CONNECTION: handleConnection(); break;
    case ACCESS_POINT: handleAccessPoint(); break;
    case STAND_BY: handleStandBy(); break;
    case FEEDER: handleFeeder(); break;
    case LEVEL_GAUGE: handleLevelGauge(); break;
    case DEEP_SLEEP: handleDeepSleep(); break;
  }
}







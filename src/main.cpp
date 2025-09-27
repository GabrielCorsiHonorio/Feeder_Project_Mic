#include <Arduino.h>
#include <ESPAsyncWebServer.h>
#include <map>
#include <functional>



#include "States.hpp"
#include "States/Command.hpp"
#include "States/Access_Point.hpp"
#include "States/Stand_By.hpp"
#include "States/Clock_Update.hpp"
#include "States/Select.hpp"
#include "States/Feed.hpp"
#include "States/Level_Gauge.hpp"
#include "States/Send_Report.hpp"
#include "States/Deep_Sleep.hpp"


#include "Functions/wifi_manager.hpp"
#include "Functions/Request.hpp"
#include "Functions/PinIO.hpp"

String feederID;

const char* apSSID = "Feeder";
const char* apPassword = "CC2025";

bool isTestMode = true; 

AsyncWebServer server(80);


void setup() {
  Serial.begin(115200);


  pinMode(PIN_TRIG, OUTPUT);
  pinMode(PIN_ECHO, INPUT);
  pinMode(PIN_MOTOR, OUTPUT);

}




void loop() {

}



std::map<State, std::function<void()>> stateHandlers = {
    { State::COMMAND, handleCommand },
    { State::ACCESS_POINT, handleAccessPoint },
    { State::STAND_BY, handleStandBy },
    { State::CLOCK_UPDATE, handleClockUpdate },
    { State::SELECT, handleSelect},
    { State::FEED, handleFeeder },
    { State::LEVEL_GAUGE, handleLevelGauge },
    { State::SEND_REPORT, handleSendReport },
};
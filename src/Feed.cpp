#include <Arduino.h>
#include "Feed.hpp"


#include "States.hpp"
#include "PinIO.hpp"


void handleFeeder() {
  digitalWrite(PIN_MOTOR, HIGH);
  delay(1000);
  digitalWrite(PIN_MOTOR, LOW);

  if (!isTestMode){
    CurrentState = LEVEL_GAUGE;
  }
  
}

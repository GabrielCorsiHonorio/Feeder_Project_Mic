
#include "States/Feed.hpp"
#include "States.hpp"
#include "Functions/PinIO.hpp"

#include <Arduino.h>


void handleFeeder() {
  digitalWrite(PIN_MOTOR, HIGH);
  delay(1000);
  digitalWrite(PIN_MOTOR, LOW);

  if (!isTestMode){
    handleEvent(Event::FEED_DONE_11);
  }
  
}

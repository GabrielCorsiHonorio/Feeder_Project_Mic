#include "States/Select.hpp"
#include "States.hpp"

bool FirmwareUpdate = false; 
bool ScheduleUpdate = false; 

bool Decision;

void handleSelect(){

    if(FirmwareUpdate == true){

        handleEvent(Event::FIRMWARE_DECISION_18);

    }else if(ScheduleUpdate == true){

        handleEvent(Event::SCHEDULE_DECISION_14);

    }else{



        if(Decision == true){
            handleEvent(Event::FOOD_DECISIION_10);
        }else{
            handleEvent(Event::NO_DECISION_13);

        }

    }
    
    
}
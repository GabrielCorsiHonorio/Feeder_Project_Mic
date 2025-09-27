#include "States.hpp"
#include <map>

State CurrentState = State::COMMAND;

// Função que aplica a transição
using Transition = std::map<Event, State>;
static std::map<State, Transition> fsm = {
    { State::COMMAND, {
        { Event::NO_NET_1, State::ACCESS_POINT },
        { Event::NO_CONFIG_4, State::STAND_BY },
        { Event::READ2WORK_8, State::CLOCK_UPDATE }
    }},
    { State::ACCESS_POINT, {
        { Event::UNAVAILABLE_NET_2, State::ACCESS_POINT },
        { Event::SET_NET_3, State::COMMAND }
    }},
    { State::STAND_BY, {
        { Event::PORTION_CONFIG_5, State::SET_PORTION },
        { Event::COMPLETE_CONFIG_7, State::COMMAND }
    }},
    { State::SET_PORTION, {
        { Event::SAVE_CONFIG_6, State::COMMAND }
    }},
    { State::CLOCK_UPDATE, { 
        { Event::CALL2SERVER_9, State::SELECT } 
    }},
    { State::SELECT, { 
        { Event::FOOD_DECISIION_10, State::FEED },
        { Event::NO_DECISION_13, State::SEND_REPORT },
        { Event::SCHEDULE_DECISION_14, State::SCHEDULE_UPDATE },
        { Event::FIRMWARE_DECISION_18, State::FIRMWARE_UPDATE } 
    }},
    { State::FEED, { 
        { Event::FEED_DONE_11, State::LEVEL_GAUGE } 
    }},
    { State::LEVEL_GAUGE, { 
        { Event::GAUGE_DONE_12, State::SEND_REPORT}
    }},
    { State::SCHEDULE_UPDATE, { 
        { Event::SCHEDULE_DONE_15, State::SELECT}
    }},
    { State::SEND_REPORT, { 
        { Event::WORK_DONE_16, State::DEEP_SLEEP}
    }},
    { State::FIRMWARE_UPDATE, { 
        { Event::FIRMWARE_DONE_19, State::COMMAND}
    }},
    { State::DEEP_SLEEP, { 
        { Event::WAKE_UP_17, State::COMMAND}
    }},

};

void handleEvent(Event evt) {
    auto it = fsm.find(CurrentState);
    if (it != fsm.end()) {
        auto next = it->second.find(evt);
        if (next != it->second.end()) {
            CurrentState = next->second;
        }
    }
}

#pragma once
#include <string>
#include <iostream>
#include <memory>
#include "../Action/Action.h"

enum class EventType {
    BELIEF_ADDITION,        // +b
    BELIEF_DELETION,        // -b
    GOAL_ADDITION,          // +!g
    GOAL_DELETION,          // -!g
    TEST_GOAL_ADDITION,     // +?g
    TEST_GOAL_DELETION,     // -?g
    INTERNAL_EXECUTION,     // .p
    EXTERNAL_EXECUTION,     // !e
    NONE                    // 
};

class Event {
public:
    Event(EventType eventType, std::shared_ptr<Action> action);

    EventType GetEventType() const { return this->eventType; }

private:
    EventType eventType;
    std::shared_ptr<Action> action;
};
#pragma once
#include <string>
#include <iostream>
#include <memory>
#include "../Action/Action.h"

/**
 * @enum EventType
 * @brief Represents the various types of events in the BDI system.
 */
enum class EventType {
    BELIEF_ADDITION,        ///< +b : Belief addition
    BELIEF_DELETION,        ///< -b : Belief deletion
    GOAL_ADDITION,          ///< +!g : Goal addition
    GOAL_DELETION,          ///< -!g : Goal deletion
    TEST_GOAL_ADDITION,     ///< +?g : Test goal addition
    TEST_GOAL_DELETION,     ///< -?g : Test goal deletion
    INTERNAL_EXECUTION,     ///< .p : Internal action execution
    EXTERNAL_EXECUTION,     ///< !e : External action execution
    NONE                    ///< No event type or null event
};

/**
 * @class Event
 * @brief Represents an event generated within the BDI architecture.
 * 
 * An event consists of an EventType and an associated Action.
 */
class Event {
public:
    /**
     * @brief Constructs a new Event object.
     * 
     * @param eventType The type of the event.
     * @param action A shared pointer to the action associated with this event.
     */
    Event(EventType eventType, std::shared_ptr<Action> action);

    /**
     * @brief Gets the type of the event.
     * 
     * @return EventType The event type.
     */
    EventType GetEventType() const { return this->eventType; }

private:
    EventType eventType;                ///< The specific type of the event.
    std::shared_ptr<Action> action;     ///< The action associated with the event.
};
#pragma once
#include <cstdlib>
#include <string>
#include <iostream>
#include <memory>

class Action;
class Fact;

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
     */
    Event(EventType eventType, std::shared_ptr<Fact> fact);

    /**
     * @brief Gets the type of the event.
     * 
     * @return EventType The event type.
     */
    EventType GetEventType() const { return this->eventType; }

    /**
     * @brief Gets the fact associated with the event.
     *
     * @return std::shared_ptr<Fact> The fact associated with the event.
     */
    std::shared_ptr<Fact> GetFact() const { return this->fact; }

private:
    EventType eventType;                ///< The specific type of the event.
    std::shared_ptr<Fact> fact;         ///< The fact associated with the event.
};
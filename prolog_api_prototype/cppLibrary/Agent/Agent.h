#pragma once
#include "SWI-cpp2.cpp"
#include <algorithm>
#include <memory>
#include <queue>
#include <string>
#include <vector>

class Plan;
class Belief;
class Event;

/**
 * @class Agent
 * @brief Represents a BDI (Belief-Desire-Intention) agent.
 * 
 * The Agent class manages the agent's beliefs, plans, intentions, and an event queue.
 * It executes the reasoning cycle to process events and execute intentions.
 */
class Agent {
public:
  /**
   * @brief Constructs a new Agent object.
   * 
   * @param agentName The name of the agent.
   * @param plans A vector of shared pointers to the agent's plans.
   * @param beliefs A vector of shared pointers to the agent's beliefs.
   */
  Agent(std::string agentName, std::vector<std::shared_ptr<Plan>> plans, std::vector<std::shared_ptr<Belief>> beliefs);

  /**
   * @brief Adds an event to the agent's event queue.
   * 
   * @param currentEvent The event to be handled.
   */
  void HandleEvent(std::shared_ptr<Event> currentEvent);

  /**
   * @brief Executes a single step of the agent's reasoning cycle.
   * 
   * Processes events from the event queue and executes the next action
   * from the current intention.
   */
  void ReasoningCycle();
  
  /// @name Getters
  /// Methods to access the agent's internal state.
  ///@{
  
  /**
   * @brief Gets the name of the agent.
   * @return std::string The agent's name.
   */
  std::string GetAgentName() const { return this->agentName; }

  /**
   * @brief Gets the plans available to the agent.
   * @return std::vector<std::shared_ptr<Plan>> The list of plans.
   */
  std::vector<std::shared_ptr<Plan>> GetPlans() const { return this->plans; }

  /**
   * @brief Gets the agent's current intentions.
   * @return std::vector<std::shared_ptr<Plan>> The list of active intentions.
   */
  std::vector<std::shared_ptr<Plan>> GetIntentions() const { return this->intentions; }

  /**
   * @brief Gets the agent's beliefs.
   * @return std::vector<std::shared_ptr<Belief>> The list of beliefs.
   */
  std::vector<std::shared_ptr<Belief>> GetBeliefs() const { return this->beliefs; }

  /**
   * @brief Gets the event queue.
   * @return std::queue<std::shared_ptr<Event>> The queue of pending events.
   */
  std::queue<std::shared_ptr<Event>> GetEventQueue() const { return this->eventQueue; }
  
  ///@}

private:
  int planIndex;                                  ///< Index of the currently executing plan among intentions.
  std::string agentName;                          ///< The name of the agent.
  std::vector<std::shared_ptr<Plan>> plans;       ///< The library of plans the agent can use.
  std::vector<std::shared_ptr<Plan>> intentions;  ///< The plans currently selected for execution.
  std::vector<std::shared_ptr<Belief>> beliefs;   ///< The agent's belief base.
  std::queue<std::shared_ptr<Event>> eventQueue;  ///< The queue of events waiting to be processed.
};

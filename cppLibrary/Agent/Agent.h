#pragma once
#include "SWI-cpp2.cpp"
#include <algorithm>
#include <memory>
#include <queue>
#include <string>
#include <vector>
#include <queue>

class Plan;
class Belief;
class Event;

class Agent {
public:
  Agent(std::string agentName, std::vector<std::shared_ptr<Plan>> plans, std::vector<std::shared_ptr<Belief>> beliefs);

  void HandleEvent(std::shared_ptr<Event> currentEvent);
  void ReasoningCycle();
  
  /// All the GET methods
  std::string GetAgentName() const { return this->agentName; }
  std::vector<std::shared_ptr<Plan>> GetPlans() const { return this->plans; }
  std::vector<std::shared_ptr<Plan>> GetIntentions() const { return this->intentions; }
  std::vector<std::shared_ptr<Belief>> GetBeliefs() const { return this->beliefs; }
  std::queue<std::shared_ptr<Event>> GetEventQueue() const { return this->eventQueue; }

private:
  int planIndex;
  std::string agentName;
  std::vector<std::shared_ptr<Plan>> plans;
  std::vector<std::shared_ptr<Plan>> intentions;
  std::vector<std::shared_ptr<Belief>> beliefs;
  std::queue<std::shared_ptr<Event>> eventQueue;
};

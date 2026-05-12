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
  Agent(std::string agentName, std::vector<Plan> plans, std::vector<Belief> beliefs);

  void HandleEvent(std::shared_ptr<Event> currentEvent);
  void ReasoningCycle();
  
  /// All the GET methods
  std::string GetAgentName() const { return this->agentName; }
  std::vector<Plan> GetPlans() const { return this->plans; }
  std::vector<Plan> GetIntentions() const { return this->intentions; }
  std::vector<Belief> GetBeliefs() const { return this->beliefs; }
  std::queue<std::shared_ptr<Event>> GetEventQueue() const { return this->eventQueue; }

private:
  std::string agentName;
  std::vector<Plan> plans;
  std::vector<Plan> intentions;
  std::vector<Belief> beliefs;
  std::queue<std::shared_ptr<Event>> eventQueue;
};

#pragma once
#include <string>
#include <vector>
#include <memory>
#include "Belief/Nodes/Belief.h"
#include "Belief/Core/Types.h"
#include "Plan/Plan.h"

//  Agent dentro Agnet Speak sono le entità principali
//  che vengono utilizzate e che funzionano all'interno del sistema
class Agent {
public:
  Agent(std::string name, std::vector<Belief> beliefs, std::vector<Plan> plans);
  
  ~Agent() = default;

  // Modernized getters
  const std::string& GetName() const { return name; }
  const std::vector<Belief>& GetBeliefs() const { return Beliefs; }
  std::vector<Belief>& GetBeliefs() { return Beliefs; } 
  void ReasoningCicle();

  // Logic methods (to be implemented/updated)
  void AddBelief(Belief b);

private:
  std::string name;
  std::vector<Belief> Beliefs;
  std::vector<Plan>   Plans;
  std::vector<Plan>   Intentions;
  std::vector<Event>  Events;
};

#pragma once
#include <string>
#include <vector>
#include <memory>
#include "Plan/Plan.h"

//  Agent dentro Agnet Speak sono le entità principali
//  che vengono utilizzate e che funzionano all'interno del sistema
class Agent {
public:
  Agent(std::string name, const std::vector<Belief>& beliefs, const std::vector<Plan>& plans, const std::vector<std::string>& goals);
  ~Agent() = default;
  
private:
  std::string name;
  std::vector<Belief> beliefs;
  std::vector<Plan> plans;
  std::vector<std::string> intentions;
};

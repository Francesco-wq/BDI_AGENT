#pragma once 
#include <cstddef>
#include <memory>
#include <vector>
#include "../Belief/Belief.h"
#include "../Event/Event.h"
#include "Instruction.h"

class Plan {
public:
    Plan(Belief b, std::vector<std::shared_ptr<Instruction>> ins )
    : instructions(std::move(ins)), belief(std::move(b)) { this->instructionCounter = 0; };

    Belief GetPlanBelief() const { return this->belief; }
    void ExecuteActions();
    bool operator==(const Plan& other) const { return belief == other.belief; }

private:
    std::vector<std::shared_ptr<Instruction>> instructions;   
    Belief belief;
    size_t instructionCounter;                
};

#pragma once 
#include <cstddef>
#include <memory>
#include <vector>
#include "../Belief/Belief.h"
#include "../Event/Event.h"
#include "Instruction.h"

class Plan {
public:
    Plan(Belief b, std::vector<Instruction> ins )
    :belief(b), instructions(ins) { this->instructionCounter = 0; };

    Belief GetPlanBelief() const { return this->belief; }
    void ExecuteActions();
    bool operator==(const Plan& other) const {
        return belief == other.belief;
    }
private:
    std::vector<Instruction> instructions;   
    size_t instructionCounter;                
    Belief belief;
};

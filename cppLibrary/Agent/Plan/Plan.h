#pragma once 
#include <cstddef>
#include <memory>
#include <vector>
#include "../Belief/Core/Types.h"
#include "../Belief/Nodes/Belief.h"
#include "../Belief/Eval/EvalVisitor.h"
#include "../Event/Event.h"
#include "Instruction.h"

class Plan {
public:
    Plan(std::vector<std::unique_ptr<Instruction>> Instructions, std::shared_ptr<Node> context, Belief triggerEvent);
    
    Plan(const Plan&) = delete; 
    Plan& operator=(const Plan&) = delete;
    Plan(Plan&&) = default;
    Plan& operator=(Plan&&) = default;
    ~Plan() = default;
    
    bool EvaluateContext(const std::vector<Belief> &agentBelief);
    void ExecuteActions();

    bool operator==(const Plan& other) const {
        return this->context == other.context && this->Instructions == other.Instructions;
    }
    
private:
    std::vector<std::unique_ptr<Instruction>> Instructions;   
    std::shared_ptr<Node> context;                           
    size_t instructionCounter;                
    Belief triggerEvent;
};

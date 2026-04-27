#pragma once
#include "../Instruction.h"
#include "../../Event/Event.h"
#include <SWI-cpp2.h>
#include <vector>

class DelBelief : public Instruction {
public:
    DelBelief(std::vector<Event> &event, std::vector<Belief> &agentBelief, Belief beliefToDel, std::string agentName) 
    : Instruction(event, agentBelief), beliefToDel(std::move(beliefToDel)), agentName(std::move(agentName)) {}
    
    void Execute() override {
        for(auto belief : this->beliefToDel.GetBelief())
            PlCall(this->agentName+"belief:retract(" + belief + ").");
    }
    
    ~DelBelief() override = default;
    
    const std::vector<Event>& GetEvent() const { return agentEvents; }
    const Belief& GetBelief() const { return this->beliefToDel; }
    
private:



    Belief beliefToDel;
    std::string agentName;
};
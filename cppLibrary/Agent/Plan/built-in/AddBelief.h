#pragma once
#include "../Instruction.h"
#include "../../Event/Event.h"
#include "../../Belief/Belief.h"
#include <SWI-cpp2.h>

#include <vector>
#include <iostream>

class AddBelief : public Instruction {
public:
    AddBelief(std::vector<Event> &event, std::vector<Belief> &agentBelief, Belief beliefToAdd, std::string agentName) 
    : Instruction(event, agentBelief), beliefToAdd(beliefToAdd), agentName(agentName) {}
    
    void Execute() override {
        for(auto b : this->beliefToAdd.GetBelief()) {
            std::string fact = b;
            if (!fact.empty() && fact.back() == '.') {
                fact.pop_back();
            }
            std::cout << "Aggiungo belief: " << fact << std::endl; 
            PlCall(this->agentName+"belief:assertz(" + fact + ").");
        }
    }
    
    ~AddBelief() override = default;
    
    const std::vector<Event>& GetEvent() const { return agentEvents; }
    const Belief& GetBelief() const { return this->beliefToAdd; }
    
private:
    Belief beliefToAdd;
    std::string agentName;
};
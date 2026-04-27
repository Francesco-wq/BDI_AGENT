#pragma once
#include "../Instruction.h"
#include "../../Event/Event.h"
#include "../../Plan/Plan.h"
#include <SWI-cpp2.h>
#include <vector>

class AddPlan: public Instruction {
public:
    AddPlan(std::vector<Event> &event, std::vector<Belief> &agentBelief, std::vector<Plan> &agentPlan,  Plan planToAdd, std::string agentName) 
    : Instruction(event, agentBelief), planToAdd(std::move(planToAdd)), agentPlan(agentPlan), agentName(std::move(agentName)) {}
    
    void Execute() override {
        for(auto plan : this->planToAdd.GetPlanBelief().GetBelief())
            PlCall(this->agentName+"plan:assertz(" + plan + ").");
        this->agentPlan.push_back(this->planToAdd);
    }
    
    ~AddPlan() override = default;
    
    const std::vector<Event>& GetEvent() const { return agentEvents; }
    
private:
    Plan planToAdd;
    std::vector<Plan> &agentPlan;
    std::string agentName;
};
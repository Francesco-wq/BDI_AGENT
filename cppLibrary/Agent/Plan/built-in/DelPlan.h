#pragma once
#include "../Instruction.h"
#include "../../Event/Event.h"
#include "../../Plan/Plan.h"
#include <SWI-cpp2.h>
#include <vector>
#include <algorithm>

class DelPlan: public Instruction {
public:
    DelPlan(std::vector<Event> &event, std::vector<Belief> &agentBelief, std::vector<Plan> &agentPlan,  Plan planToDel, std::string agentName) 
    : Instruction(event, agentBelief), planToDel(std::move(planToDel)), agentPlan(agentPlan), agentName(std::move(agentName)) {}
    
    void Execute() override {
        for(auto plan : this->planToDel.GetPlanBelief().GetBelief())
            PlCall(this->agentName+"plan:retract(" + plan + ").");
        auto it = std::find(this->agentPlan.begin(), this->agentPlan.end(), this->planToDel);
        if (it != this->agentPlan.end()) {
            this->agentPlan.erase(it);
        }
    }
    
    ~DelPlan() override = default;
    
    const std::vector<Event>& GetEvent() const { return agentEvents; }
    
private:
    Plan planToDel;
    std::vector<Plan> &agentPlan;
    std::string agentName;
};
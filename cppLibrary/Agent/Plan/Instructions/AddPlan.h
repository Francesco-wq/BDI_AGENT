#pragma once
#include "../Instruction.h"
#include "../Plan.h"
#include <vector>

class AddPlan : public Instruction {
public: 
    AddPlan(std::vector<Event> &event, Plan p, std::vector<Plan> &agentPlan);
    void Execute() override;
private:
    Plan plan;
    std::vector<Plan> &agentPlans;
};

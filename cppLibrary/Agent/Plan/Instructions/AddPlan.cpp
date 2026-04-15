#include "AddPlan.h"

AddPlan::AddPlan(std::vector<Event> &event, Plan p, std::vector<Plan> &agentPlan)
    : Instruction(event), plan(std::move(p)), agentPlans(agentPlan) {}

void AddPlan::Execute() {
    this->agentPlans.push_back(std::move(this->plan));
}

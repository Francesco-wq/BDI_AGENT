#include "DelPlan.h"

DelPlan::DelPlan(std::vector<Event> &event, Plan p, std::vector<Plan> &agentPlan)
    : Instruction(event), plan(std::move(p)), agentPlans(agentPlan) {}

void DelPlan::Execute() {
    // Keeping it empty as in the original implementation
}

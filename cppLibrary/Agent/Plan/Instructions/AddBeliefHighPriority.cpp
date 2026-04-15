#include "AddBeliefHighPriority.h"

AddBeliefHighPriority::AddBeliefHighPriority(std::vector<Event> &event, Belief b, std::vector<Belief> &agentBelief):
    Instruction(event), belief(std::move(b)), agentBelief(agentBelief) {}

void AddBeliefHighPriority::Execute() {
    this->agentBelief.insert(this->agentBelief.begin(), this->belief);
}

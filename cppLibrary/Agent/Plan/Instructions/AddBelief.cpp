#include "AddBelief.h"

AddBelief::AddBelief(std::vector<Event> &event, Belief b, std::vector<Belief> &agentBelief)
    : Instruction(event), belief(std::move(b)), agentBelief(agentBelief) {}

void AddBelief::Execute() { this->agentBelief.push_back(this->belief); }

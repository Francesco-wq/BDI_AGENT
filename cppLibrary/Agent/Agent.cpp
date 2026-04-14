#include "Agent.h"
#include <string>
#include <vector>

Agent::Agent(std::string name, std::vector<Belief> beliefs, std::vector<Plan> plans) 
    : name(std::move(name)), Beliefs(std::move(beliefs)), AvailablePlans(std::move(plans)) {
        this->ReasoningCicle();
}

void Agent::ReasoningCicle() {
    Event event = this->Events.at(0);
    this->Events.erase(this->Events.begin());
    
}
void Agent::AddBelief(Belief b) {
    Beliefs.push_back(std::move(b));
}
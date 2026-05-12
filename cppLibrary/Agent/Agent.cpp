#include "Agent.h"
#include "Action/Action.h"
#include "PrologUtils/PrologUtils.h"
#include "Fact/Fact.h"
#include <SWI-cpp2.h>

Agent::Agent(std::string agentName, std::vector<Plan> plans, std::vector<Belief> beliefs) 
    : agentName(agentName), plans(plans), beliefs(beliefs) {
        for (auto& plan : plans) {
            PlCall("assertz(" + plan.GetFactString(agentName) + ").");
        }
        for (auto& belief : beliefs) {
            PlCall("assertz(" + belief.GetFactString(agentName) + ").");
        }
}

void Agent::HandleEvent(std::shared_ptr<Event> currentEvent) { 

}

void Agent::ReasoningCycle() { 
    
}
    
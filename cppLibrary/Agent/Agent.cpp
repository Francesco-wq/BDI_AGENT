#include "Agent.h"
#include "Action/Action.h"
#include "PrologUtils/PrologUtils.h"
#include "Fact/Fact.h"
#include "Event/Event.h"
#include <SWI-cpp2.h>
#include <memory>

Agent::Agent(std::string agentName, std::vector<std::shared_ptr<Plan>> plans, std::vector<std::shared_ptr<Belief>> beliefs) 
    : agentName(agentName), plans(plans), beliefs(beliefs) {
        for (auto& plan : plans) {
            PlCall("assertz(" + plan->GetFactString(agentName) + ").");
        }
        for (auto& belief : beliefs) {
            PlCall("assertz(" + belief->GetFactString(agentName) + ").");
        }
}

void Agent::HandleEvent(std::shared_ptr<Event> currentEvent) { 
    this->eventQueue.push(currentEvent);
}

void Agent::ReasoningCycle() { 
    if(!this->eventQueue.empty()) {
        std::shared_ptr<Event> currentEvent = this->eventQueue.front();
        this->eventQueue.pop();
    }
    if(!this->intentions.empty()) {
        std::shared_ptr<Plan> currentPlan = this->intentions.at((this->planIndex)%this->intentions.size());
        std::shared_ptr<Event> event = currentPlan->ExecuteAction();
        if(event->GetEventType() != EventType::NONE) {
            this->eventQueue.push(event);
        }
        if(currentPlan->End()) 
            this->intentions.erase(this->intentions.begin() + (this->planIndex)%this->intentions.size());
        else this->planIndex++;
    }
}
    
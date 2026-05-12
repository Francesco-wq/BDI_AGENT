#include <iostream>
#include "Action.h"
#include "SWI-cpp2.cpp"
#include "../Fact/Fact.h"
#include "../Agent.h"
#include "../PrologUtils/PrologUtils.h"
#include "../Event/Event.h"

std::shared_ptr<Event> AddFact::Execute(){
    PlCall("assert(" + this->fact->GetFactString(this->agente->GetAgentName()) + ")");
    return std::make_shared<Event>(EventType::NONE, std::shared_ptr<Action>(this));
}

std::shared_ptr<Event> DelFact::Execute(){
    PlCall("retract(" + this->fact->GetFactString(this->agente->GetAgentName()) + ")");
    return std::make_shared<Event>(EventType::NONE, std::shared_ptr<Action>(this));
}

std::shared_ptr<Event> AddGoal::Execute() {  
    std::cout << GetFactId(this->plan, this->agente->GetAgentName(), false).size();
    return std::make_shared<Event>(EventType::NONE, std::shared_ptr<Action>(this));
}

std::shared_ptr<Event> DelGoal::Execute(){
    return std::make_shared<Event>(EventType::NONE, std::shared_ptr<Action>(this));
}

std::shared_ptr<Event> TestGoal::Execute(){
    return std::make_shared<Event>(EventType::NONE, std::shared_ptr<Action>(this));
}

std::shared_ptr<Event> ExcIntAction::Execute(){
    return std::make_shared<Event>(EventType::NONE, std::shared_ptr<Action>(this));
}

std::shared_ptr<Event> ExcExtAction::Execute(){
    return std::make_shared<Event>(EventType::NONE, std::shared_ptr<Action>(this));
}
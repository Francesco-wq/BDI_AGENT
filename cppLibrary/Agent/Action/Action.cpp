#include <iostream>
#include "Action.h"
#include "SWI-cpp2.cpp"
#include "../Fact/Fact.h"
#include "../Agent.h"
#include "../PrologUtils/PrologUtils.h"

void AddFact::Execute(){
    PlCall("assert(" + this->fact->GetFactString(this->agente->GetAgentName()) + ")");
}

void DelFact::Execute(){
    PlCall("retract(" + this->fact->GetFactString(this->agente->GetAgentName()) + ")");
}

void AddGoal::Execute() {  
    std::cout << GetFactId(this->plan, this->agente->GetAgentName(), false).size();
}

void DelGoal::Execute(){
    
}

void TestGoal::Execute(){

}

void ExcIntAction::Execute(){

}

void ExcExtAction::Execute(){

}
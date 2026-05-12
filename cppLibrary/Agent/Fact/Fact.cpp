#include "Fact.h"

int ID = 0;

std::string Belief::GetFactString(std::string agentName) const {
    return "fact(b," + std::to_string(this->id) + ", " 
                        + agentName + ", "
                        + this->functor + ", " 
                        + "[" + this->args + "], " 
                        + "[" + this->annots + "], " 
                        + "(" + this->rules + "))";
}

std::string Plan::GetFactString(std::string agentName) const {
    return "fact(p," + std::to_string(this->id) + ", " 
                        + agentName + ", "
                        + this->functor + ", " 
                        + "[" + this->args + "], " 
                        + "[" + this->annots + "], " 
                        + "(" + this->rules + "))";
}

void Plan::ExecuteAction() {
    if(this->actionPointer < this->actions.size()) {
        this->actions[this->actionPointer]->Execute();
        this->actionPointer++;
    }
}

bool Plan::End() const {
    return this->actionPointer >= this->actions.size();
}
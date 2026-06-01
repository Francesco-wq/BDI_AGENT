#include "Fact.h"
#include <memory>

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

std::shared_ptr<Event> Plan::ExecuteAction() {
    std::shared_ptr<Event> event;
    if(this->actionPointer < this->actions.size()) {
        event = this->actions[this->actionPointer]->Execute();
        this->actionPointer++;
    }
    return event;
}

bool Plan::End() const {
    return this->actionPointer >= this->actions.size();
}
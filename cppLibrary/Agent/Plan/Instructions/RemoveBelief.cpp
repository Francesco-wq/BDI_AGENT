#include "RemoveBelief.h"
#include <map>

RemoveBelief::RemoveBelief(std::vector<Event> &event, Belief b, std::vector<Belief> &agentBelief)
    : Instruction(event), belief(std::move(b)), agentBelief(agentBelief) {}

void RemoveBelief::Execute() {
    for(auto it = this->agentBelief.begin(); it != this->agentBelief.end(); ) {
        std::map<std::string, MemItem> memory;
        if(it->Match(this->belief.GetTerms(), this->belief.GetAnnotations(), this->belief.GetName(), memory)) {
            it = this->agentBelief.erase(it);
        } else {
            it++;
        }
    }
}

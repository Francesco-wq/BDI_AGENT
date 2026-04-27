#include "../Instruction.h"
#include "../../Event/Event.h"
#include <vector>

class AddBelief : public Instruction {
public:
    AddBelief(std::vector<Event> &event, std::vector<Belief> &agentBelief, Belief beliefToAdd, std::string agentName) 
    : Instruction(event, agentBelief), beliefToAdd(std::move(beliefToAdd)), agentName(std::move(agentName)) {}
    void Execute() override {
        for(auto belief : this->beliefToAdd.GetBelief())
            PlCall(this->agentName+"belief:assertz(" + belief + ").");
    }
    ~AddBelief() override = default;
    const std::vector<Event>& GetEvent() const { return agentEvents; }
    const Belief& GetBelief() const { return this->beliefToAdd; }
private:
    Belief beliefToAdd;
    std::string agentName;
};
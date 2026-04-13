#include "../Plan.h"

class AddBelief : Instruction {
public:
    AddBelief(Belief b, std::vector<Belief> &agentBelief)
    : belief(b), agentBelief(agentBelief) {}
    
    void Execute() {    
        this->agentBelief.push_back(this->belief);
    }

private:
    Belief belief;
    std::vector<Belief> agentBelief;
};


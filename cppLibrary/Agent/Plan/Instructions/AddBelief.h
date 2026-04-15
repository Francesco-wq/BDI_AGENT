#pragma once
#include "../Instruction.h"
#include "../../Belief/Nodes/Belief.h"
#include <vector>

class AddBelief : public Instruction {
public:
    AddBelief(std::vector<Event> &event, Belief b, std::vector<Belief> &agentBelief);
    void Execute() override;

private:
    Belief belief;
    std::vector<Belief> &agentBelief;
};

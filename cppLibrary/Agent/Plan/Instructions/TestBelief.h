#pragma once
#include "../Instruction.h"
#include "../../Belief/Nodes/Belief.h"
#include <vector>

class TestBelief : public Instruction {
public:
    TestBelief(std::vector<Event> &event, Belief b, std::vector<Belief> &agentBelief);
    void Execute() override;
    bool GetResult() const;
private:
    Belief belief;
    std::vector<Belief> &agentBelief;
    bool result;
};

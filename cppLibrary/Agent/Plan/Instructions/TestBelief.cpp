#include "TestBelief.h"
#include <map>

TestBelief::TestBelief(std::vector<Event> &event, Belief b, std::vector<Belief> &agentBelief)
    : Instruction(event), belief(std::move(b)), agentBelief(agentBelief), result(false) {}

void TestBelief::Execute() {
    std::map<std::string, MemItem> memory;
    this->result = this->belief.Match(this->belief.GetTerms(), this->belief.GetAnnotations(), this->belief.GetName(), memory);
}

bool TestBelief::GetResult() const { return this->result; }

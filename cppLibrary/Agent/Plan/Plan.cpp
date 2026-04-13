#include "Plan.h"
#include "../Belief/Visitor.h"
#include "../Belief/EvalVisitor.h"
#include <utility>
#include <vector>
#include <memory>
#include <map>
#include <string>

// Plan Implementations
Plan::Plan(std::vector<std::unique_ptr<Instruction>> Instructions, std::shared_ptr<Node> context) 
    : Instructions(std::move(Instructions)), context(std::move(context)), instructionCounter(0) {}

bool Plan::EvaluateContext(const std::vector<Belief> &agentBelief) {
    EvalVisitor eval(agentBelief);   
    return std::any_cast<bool>(context->accept(eval));
}

void Plan::ExecuteActions() {
    if(this->instructionCounter < this->Instructions.size()) {
        this->Instructions.at(this->instructionCounter)->Execute();
        this->instructionCounter++;
    }
}

// AddBelief Implementation
AddBelief::AddBelief(Belief b, std::vector<Belief> &agentBelief)
    : belief(std::move(b)), agentBelief(agentBelief) {}

void AddBelief::Execute() {    
    this->agentBelief.push_back(this->belief);
}

// RemoveBelief Implementation
RemoveBelief::RemoveBelief(Belief b, std::vector<Belief> &agentBelief)
    : belief(std::move(b)), agentBelief(agentBelief) {}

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

// AddPlan Implementation
AddPlan::AddPlan(Plan p, std::vector<Plan> &agentPlan)
    : plan(std::move(p)), agentPlans(agentPlan) {}

void AddPlan::Execute() {
    this->agentPlans.push_back(std::move(this->plan));
}

// DelPlan Implementation
DelPlan::DelPlan(Plan p, std::vector<Plan> &agentPlan)
    : plan(std::move(p)), agentPlans(agentPlan) {}

void DelPlan::Execute() {
    // To be implemented as needed
}

TestBelief::TestBelief(Belief b, std::vector<Belief> &agentBelief)
    : belief(std::move(b)), agentBelief(agentBelief) {}

void TestBelief::Execute() {
 
}

bool TestBelief::GetResult() const { return this->result; }

AddBeliefHighPriority::AddBeliefHighPriority(Belief b, std::vector<Belief> &agentBelief):
belief(std::move(b)), agentBelief(agentBelief) {}

void AddBeliefHighPriority::Execute() {
    this->agentBelief.insert(this->agentBelief.begin(), this->belief);
}

    

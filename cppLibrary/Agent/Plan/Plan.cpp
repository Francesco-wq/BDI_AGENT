#include "Plan.h"
#include "../Belief/Visitor.h"
#include "../Belief/EvalVisitor.h"
#include <utility>
#include <vector>
#include <memory>
#include <map>
#include <string>

Plan::Plan(std::vector<std::unique_ptr<Instruction>> Instructions, std::shared_ptr<Node> context) 
    : Instructions(std::move(Instructions)), context(std::move(context)), instructionCounter(0) {}

// Serve per valutare se il contesto in questione 
// è soddisfatto o meno, in caso affermativo
// il piano viene eseguito
bool Plan::EvaluateContext(const std::vector<Belief> &agentBelief) {
    EvalVisitor eval(agentBelief);   
    return std::any_cast<bool>(context->accept(eval));
}

//  Esegue le istruzioni presenti all'interno del piano
//  una alla volta, fin quando non vengono eseguite tutte
void Plan::ExecuteActions() {
    if(this->instructionCounter < this->Instructions.size()) {
        this->Instructions.at(this->instructionCounter)->Execute();
        this->instructionCounter++;
    }
}

AddBelief::AddBelief(std::vector<Event> &event, Belief b, std::vector<Belief> &agentBelief)
    : Instruction(event), belief(std::move(b)), agentBelief(agentBelief) {}

void AddBelief::Execute() { this->agentBelief.push_back(this->belief); }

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

AddPlan::AddPlan(std::vector<Event> &event, Plan p, std::vector<Plan> &agentPlan)
    : Instruction(event), plan(std::move(p)), agentPlans(agentPlan) {}

void AddPlan::Execute() {
    this->agentPlans.push_back(std::move(this->plan));
}

DelPlan::DelPlan(std::vector<Event> &event, Plan p, std::vector<Plan> &agentPlan)
    : Instruction(event), plan(std::move(p)), agentPlans(agentPlan) {}

void DelPlan::Execute() {
}

TestBelief::TestBelief(std::vector<Event> &event, Belief b, std::vector<Belief> &agentBelief)
    : Instruction(event), belief(std::move(b)), agentBelief(agentBelief) {}

//  Execute the match inside the belief
//  and set the result value based on the match
void TestBelief::Execute() {
    std::map<std::string, MemItem> memory;
    this->result = this->belief.Match(this->belief.GetTerms(), this->belief.GetAnnotations(), this->belief.GetName(), memory);
}

bool TestBelief::GetResult() const { return this->result; }

AddBeliefHighPriority::AddBeliefHighPriority(std::vector<Event> &event, Belief b, std::vector<Belief> &agentBelief):
    Instruction(event), belief(std::move(b)), agentBelief(agentBelief) {}

void AddBeliefHighPriority::Execute() {
    this->agentBelief.insert(this->agentBelief.begin(), this->belief);
}

    

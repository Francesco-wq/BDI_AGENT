#include "Plan.h"
#include <variant>
#include <any>

Plan::Plan(std::vector<std::unique_ptr<Instruction>> Instructions, std::shared_ptr<Node> context, Belief triggerEvent) 
    : Instructions(std::move(Instructions)), context(std::move(context)), instructionCounter(0), triggerEvent(std::move(triggerEvent)) {}

bool Plan::EvaluateContext(const std::vector<Belief> &agentBelief) {
    EvalVisitor eval(agentBelief);   
    return std::any_cast<bool>(std::visit(eval, *this->context));
}

void Plan::ExecuteActions() {
    if(this->instructionCounter < this->Instructions.size()) {
        this->Instructions.at(this->instructionCounter)->Execute();
        this->instructionCounter++;
    }
}

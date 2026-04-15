#include "EvalVisitor.h"
#include <any>
#include <variant>

EvalVisitor::EvalVisitor(const std::vector<Belief> &agentBelief) 
    : agentBelief(agentBelief), memory(internalMemory) {}

EvalVisitor::EvalVisitor(const std::vector<Belief> &agentBelief, std::map<std::string, MemItem> &externalMemory) 
    : agentBelief(agentBelief), memory(externalMemory) {}

std::any EvalVisitor::operator()(CostantNode<std::string> &node) { 
    if(this->memory.count(node.GetValue())) {
        return this->memory[node.GetValue()];
    }
    return node.GetValue(); 
}

std::any EvalVisitor::operator()(Belief &node) {
    return node.Evaluate(this->agentBelief, this->memory);
}

std::any EvalVisitor::operator()(NOT &node) {
    return !std::any_cast<bool>(std::visit(*this, *node.operand));
}

std::any EvalVisitor::operator()(EXIST &node) {
    if (node.operand) return std::visit(*this, *node.operand);
    return {};
}

std::any EvalVisitor::operator()(AND &node) {
    return std::any_cast<bool>(std::visit(*this, *node.left)) && std::any_cast<bool>(std::visit(*this, *node.right));
}

std::any EvalVisitor::operator()(OR &node) {
    return std::any_cast<bool>(std::visit(*this, *node.left)) || std::any_cast<bool>(std::visit(*this, *node.right));
}

std::any EvalVisitor::operator()(SUM &node) {
    return std::any_cast<int>(std::visit(*this, *node.left)) + std::any_cast<int>(std::visit(*this, *node.right));
}

std::any EvalVisitor::operator()(SUB &node) {
    return std::any_cast<int>(std::visit(*this, *node.left)) - std::any_cast<int>(std::visit(*this, *node.right));
}

std::any EvalVisitor::operator()(MUL &node) {
    return std::any_cast<int>(std::visit(*this, *node.left)) * std::any_cast<int>(std::visit(*this, *node.right));
}

std::any EvalVisitor::operator()(DIV &node) {
    return std::any_cast<int>(std::visit(*this, *node.left)) / std::any_cast<int>(std::visit(*this, *node.right));
}

std::any EvalVisitor::operator()(EQ &node) {
    if (!node.left || !node.right) return false;
    auto l = std::visit(*this, *node.left);
    auto r = std::visit(*this, *node.right);
    if (l.type() == typeid(int) && r.type() == typeid(int)) return std::any_cast<int>(l) == std::any_cast<int>(r);
    if (l.type() == typeid(double) && r.type() == typeid(double)) return std::any_cast<double>(l) == std::any_cast<double>(r);
    if (l.type() == typeid(std::string) && r.type() == typeid(std::string)) return std::any_cast<std::string>(l) == std::any_cast<std::string>(r);
    return false;
}

std::any EvalVisitor::operator()(NEQ &node) {
    if (!node.left || !node.right) return true;
    auto l = std::visit(*this, *node.left);
    auto r = std::visit(*this, *node.right);
    if (l.type() == typeid(int) && r.type() == typeid(int)) return std::any_cast<int>(l) != std::any_cast<int>(r);
    if (l.type() == typeid(double) && r.type() == typeid(double)) return std::any_cast<double>(l) != std::any_cast<double>(r);
    if (l.type() == typeid(std::string) && r.type() == typeid(std::string)) return std::any_cast<std::string>(l) != std::any_cast<std::string>(r);
    return true;
}

std::any EvalVisitor::operator()(GT &node) {
    if (!node.left || !node.right) return false;
    auto l = std::visit(*this, *node.left);
    auto r = std::visit(*this, *node.right);
    if (l.type() == typeid(int) && r.type() == typeid(int)) return std::any_cast<int>(l) > std::any_cast<int>(r);
    return false;
}

std::any EvalVisitor::operator()(LT &node) {
    if (!node.left || !node.right) return false;
    auto l = std::visit(*this, *node.left);
    auto r = std::visit(*this, *node.right);
    if (l.type() == typeid(int) && r.type() == typeid(int)) return std::any_cast<int>(l) < std::any_cast<int>(r);
    return false;
}

std::any EvalVisitor::operator()(GE &node) {
    if (!node.left || !node.right) return false;
    auto l = std::visit(*this, *node.left);
    auto r = std::visit(*this, *node.right);
    if (l.type() == typeid(int) && r.type() == typeid(int)) return std::any_cast<int>(l) >= std::any_cast<int>(r);
    return false;
}

std::any EvalVisitor::operator()(LE &node) {
    if (!node.left || !node.right) return false;
    auto l = std::visit(*this, *node.left);
    auto r = std::visit(*this, *node.right);
    if (l.type() == typeid(int) && r.type() == typeid(int)) return std::any_cast<int>(l) <= std::any_cast<int>(r);
    return false;
}

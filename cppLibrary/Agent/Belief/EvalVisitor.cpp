#include "EvalVisitor.h"
#include "Visitor.h"
#include <any>

std::any EvalVisitor::Visit(Belief &node) {
    return node.Evaluate(this->agentBelief, this->memory);
}

std::any EvalVisitor::Visit(UnaryOp &node) {
    if (node.operand) return node.operand->accept(*this);
    return {};
}

std::any EvalVisitor::Visit(NOT &node) {
    return !std::any_cast<bool>(node.operand->accept(*this));
}

std::any EvalVisitor::Visit(AND &node) {
    return std::any_cast<bool>(node.left->accept(*this)) && std::any_cast<bool>(node.right->accept(*this));
}

std::any EvalVisitor::Visit(OR &node) {
    return std::any_cast<bool>(node.left->accept(*this)) || std::any_cast<bool>(node.right->accept(*this));
}

std::any EvalVisitor::Visit(BinaryOp &node) {
    return {};
}

std::any EvalVisitor::Visit(SUM &node) {
    return std::any_cast<int>(node.left->accept(*this)) + std::any_cast<int>(node.right->accept(*this));
}

std::any EvalVisitor::Visit(SUB &node) {
    return std::any_cast<int>(node.left->accept(*this)) - std::any_cast<int>(node.right->accept(*this));
}

std::any EvalVisitor::Visit(MUL &node) {
    return std::any_cast<int>(node.left->accept(*this)) * std::any_cast<int>(node.right->accept(*this));
}

std::any EvalVisitor::Visit(DIV &node) {
    return std::any_cast<int>(node.left->accept(*this)) / std::any_cast<int>(node.right->accept(*this));
}

std::any EvalVisitor::Visit(EQ &node) {
    if (!node.left || !node.right) return false;
    auto l = node.left->accept(*this);
    auto r = node.right->accept(*this);
    if (l.type() == typeid(int) && r.type() == typeid(int)) return std::any_cast<int>(l) == std::any_cast<int>(r);
    if (l.type() == typeid(double) && r.type() == typeid(double)) return std::any_cast<double>(l) == std::any_cast<double>(r);
    if (l.type() == typeid(std::string) && r.type() == typeid(std::string)) return std::any_cast<std::string>(l) == std::any_cast<std::string>(r);
    return false;
}

std::any EvalVisitor::Visit(NEQ &node) {
    // Correctly implement NEQ without invalid static_cast
    if (!node.left || !node.right) return true;
    auto l = node.left->accept(*this);
    auto r = node.right->accept(*this);
    if (l.type() == typeid(int) && r.type() == typeid(int)) return std::any_cast<int>(l) != std::any_cast<int>(r);
    if (l.type() == typeid(double) && r.type() == typeid(double)) return std::any_cast<double>(l) != std::any_cast<double>(r);
    if (l.type() == typeid(std::string) && r.type() == typeid(std::string)) return std::any_cast<std::string>(l) != std::any_cast<std::string>(r);
    return true;
}

std::any EvalVisitor::Visit(GT &node) {
    if (!node.left || !node.right) return false;
    auto l = node.left->accept(*this);
    auto r = node.right->accept(*this);
    if (l.type() == typeid(int) && r.type() == typeid(int)) return std::any_cast<int>(l) > std::any_cast<int>(r);
    return false;
}

std::any EvalVisitor::Visit(LT &node) {
    if (!node.left || !node.right) return false;
    auto l = node.left->accept(*this);
    auto r = node.right->accept(*this);
    if (l.type() == typeid(int) && r.type() == typeid(int)) return std::any_cast<int>(l) < std::any_cast<int>(r);
    return false;
}

std::any EvalVisitor::Visit(GE &node) {
    if (!node.left || !node.right) return false;
    auto l = node.left->accept(*this);
    auto r = node.right->accept(*this);
    if (l.type() == typeid(int) && r.type() == typeid(int)) return std::any_cast<int>(l) >= std::any_cast<int>(r);
    return false;
}

std::any EvalVisitor::Visit(LE &node) {
    if (!node.left || !node.right) return false;
    auto l = node.left->accept(*this);
    auto r = node.right->accept(*this);
    if (l.type() == typeid(int) && r.type() == typeid(int)) return std::any_cast<int>(l) <= std::any_cast<int>(r);
    return false;
}
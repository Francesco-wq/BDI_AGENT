#include "EvalVisitor.h"
#include "../Nodes/Node.h"
#include "../Nodes/SpecialOp.h"
#include <any>
#include <variant>
#include <algorithm>
#include <cctype>

EvalVisitor::EvalVisitor(const std::vector<Belief> &agentBelief) 
    : agentBelief(agentBelief), memory(internalMemory), on_success(nullptr) {}

EvalVisitor::EvalVisitor(const std::vector<Belief> &agentBelief, std::map<std::string, MemItem> &externalMemory) 
    : agentBelief(agentBelief), memory(externalMemory), on_success(nullptr) {}

std::any EvalVisitor::operator()(CostantNode<std::string> &node) { 
    if(this->memory.count(node.GetValue())) {
        return this->memory[node.GetValue()];
    }
    // Se il nome inizia con una maiuscola o è _, lo trattiamo come una variabile (convenzione Prolog)
    // Altrimenti è un atomo/stringa
    if (!node.GetValue().empty() && (isupper(node.GetValue()[0]) || node.GetValue()[0] == '_')) {
        return MemItem(node.GetValue(), node.GetValue() == "_" ? ANONYMOUS : VARIABLE);
    }
    return node.GetValue(); 
}

std::any EvalVisitor::operator()(Belief &node) {
    return node.Evaluate(this->agentBelief, this->memory, this->on_success);
}

std::any EvalVisitor::operator()(NOT &node) {
    // Negation as failure: ha successo se il goal fallisce (non chiama mai on_success)
    bool found = false;
    EvalVisitor subEval(this->agentBelief, this->memory);
    subEval.SetCallback([&](const auto& m) {
        found = true;
    });
    std::visit(subEval, *node.operand);
    
    if (!found) {
        if (this->on_success) this->on_success(this->memory);
        return true;
    }
    return false;
}

std::any EvalVisitor::operator()(EXIST &node) {
    if (node.operand) return std::visit(*this, *node.operand);
    return {};
}

std::any EvalVisitor::operator()(AND &node) {
    bool overall_success = false;
    auto original_callback = this->on_success;
    
    // Valutiamo il lato sinistro
    EvalVisitor leftEval(this->agentBelief, this->memory);
    leftEval.SetCallback([&](const std::map<std::string, MemItem>& m1) {
        // Per ogni soluzione del lato sinistro, valutiamo il lato destro
        // Creiamo una copia della memoria per la valutazione del lato destro
        std::map<std::string, MemItem> nextMemory = m1;
        EvalVisitor rightEval(this->agentBelief, nextMemory);
        rightEval.SetCallback(original_callback);
        if (std::any_cast<bool>(std::visit(rightEval, *node.right))) {
            overall_success = true;
        }
    });
    
    std::visit(leftEval, *node.left);
    return overall_success;
}

std::any EvalVisitor::operator()(OR &node) {
    bool s1 = std::any_cast<bool>(std::visit(*this, *node.left));
    bool s2 = std::any_cast<bool>(std::visit(*this, *node.right));
    return s1 || s2;
}

std::any EvalVisitor::operator()(SUM &node) {
    auto l = std::visit(*this, *node.left);
    auto r = std::visit(*this, *node.right);
    int lv = (l.type() == typeid(MemItem)) ? std::stoi(std::any_cast<MemItem>(l).GetValue()) : (l.type() == typeid(int) ? std::any_cast<int>(l) : 0);
    int rv = (r.type() == typeid(MemItem)) ? std::stoi(std::any_cast<MemItem>(r).GetValue()) : (r.type() == typeid(int) ? std::any_cast<int>(r) : 0);
    return lv + rv;
}

std::any EvalVisitor::operator()(SUB &node) {
    auto l = std::visit(*this, *node.left);
    auto r = std::visit(*this, *node.right);
    int lv = (l.type() == typeid(MemItem)) ? std::stoi(std::any_cast<MemItem>(l).GetValue()) : (l.type() == typeid(int) ? std::any_cast<int>(l) : 0);
    int rv = (r.type() == typeid(MemItem)) ? std::stoi(std::any_cast<MemItem>(r).GetValue()) : (r.type() == typeid(int) ? std::any_cast<int>(r) : 0);
    return lv - rv;
}

std::any EvalVisitor::operator()(MUL &node) {
    auto l = std::visit(*this, *node.left);
    auto r = std::visit(*this, *node.right);
    int lv = (l.type() == typeid(MemItem)) ? std::stoi(std::any_cast<MemItem>(l).GetValue()) : (l.type() == typeid(int) ? std::any_cast<int>(l) : 0);
    int rv = (r.type() == typeid(MemItem)) ? std::stoi(std::any_cast<MemItem>(r).GetValue()) : (r.type() == typeid(int) ? std::any_cast<int>(r) : 0);
    return lv * rv;
}

std::any EvalVisitor::operator()(DIV &node) {
    auto l = std::visit(*this, *node.left);
    auto r = std::visit(*this, *node.right);
    int lv = (l.type() == typeid(MemItem)) ? std::stoi(std::any_cast<MemItem>(l).GetValue()) : (l.type() == typeid(int) ? std::any_cast<int>(l) : 0);
    int rv = (r.type() == typeid(MemItem)) ? std::stoi(std::any_cast<MemItem>(r).GetValue()) : (r.type() == typeid(int) ? std::any_cast<int>(r) : 1);
    return lv / rv;
}

static bool CompareAny(std::any a, std::any b) {
    if (a.type() == typeid(int) && b.type() == typeid(int)) return std::any_cast<int>(a) == std::any_cast<int>(b);
    if (a.type() == typeid(double) && b.type() == typeid(double)) return std::any_cast<double>(a) == std::any_cast<double>(b);
    if (a.type() == typeid(std::string) && b.type() == typeid(std::string)) return std::any_cast<std::string>(a) == std::any_cast<std::string>(b);
    if (a.type() == typeid(MemItem) && b.type() == typeid(MemItem)) {
        auto ma = std::any_cast<MemItem>(a);
        auto mb = std::any_cast<MemItem>(b);
        std::map<std::string, MemItem> dummy;
        return ma.Match(mb, dummy); // Match senza binding persistenti per uguaglianza strutturale
    }
    return false;
}

std::any EvalVisitor::operator()(EQ &node) {
    if (!node.left || !node.right) return false;
    auto l = std::visit(*this, *node.left);
    auto r = std::visit(*this, *node.right);
    bool result = CompareAny(l, r);
    if (result && this->on_success) this->on_success(this->memory);
    return result;
}

std::any EvalVisitor::operator()(NEQ &node) {
    if (!node.left || !node.right) return true;
    auto l = std::visit(*this, *node.left);
    auto r = std::visit(*this, *node.right);
    
    bool are_unifiable = false;
    if (l.type() == typeid(MemItem) && r.type() == typeid(MemItem)) {
        std::map<std::string, MemItem> tempMemory = this->memory;
        are_unifiable = std::any_cast<MemItem>(l).Match(std::any_cast<MemItem>(r), tempMemory);
    } else {
        are_unifiable = CompareAny(l, r);
    }

    if (!are_unifiable) {
        if (this->on_success) this->on_success(this->memory);
        return true;
    }
    return false;
}

std::any EvalVisitor::operator()(GT &node) {
    auto l = std::visit(*this, *node.left);
    auto r = std::visit(*this, *node.right);
    int lv = (l.type() == typeid(int) ? std::any_cast<int>(l) : 0);
    int rv = (r.type() == typeid(int) ? std::any_cast<int>(r) : 0);
    bool res = lv > rv;
    if (res && this->on_success) this->on_success(this->memory);
    return res;
}

std::any EvalVisitor::operator()(LT &node) {
    auto l = std::visit(*this, *node.left);
    auto r = std::visit(*this, *node.right);
    int lv = (l.type() == typeid(int) ? std::any_cast<int>(l) : 0);
    int rv = (r.type() == typeid(int) ? std::any_cast<int>(r) : 0);
    bool res = lv < rv;
    if (res && this->on_success) this->on_success(this->memory);
    return res;
}

std::any EvalVisitor::operator()(GE &node) {
    auto l = std::visit(*this, *node.left);
    auto r = std::visit(*this, *node.right);
    int lv = (l.type() == typeid(int) ? std::any_cast<int>(l) : 0);
    int rv = (r.type() == typeid(int) ? std::any_cast<int>(r) : 0);
    bool res = lv >= rv;
    if (res && this->on_success) this->on_success(this->memory);
    return res;
}

std::any EvalVisitor::operator()(LE &node) {
    auto l = std::visit(*this, *node.left);
    auto r = std::visit(*this, *node.right);
    int lv = (l.type() == typeid(int) ? std::any_cast<int>(l) : 0);
    int rv = (r.type() == typeid(int) ? std::any_cast<int>(r) : 0);
    bool res = lv <= rv;
    if (res && this->on_success) this->on_success(this->memory);
    return res;
}

std::any EvalVisitor::operator()(UNIFY &node) {
    auto l = std::visit(*this, *node.left);
    auto r = std::visit(*this, *node.right);
    if (l.type() == typeid(MemItem) && r.type() == typeid(MemItem)) {
        if (std::any_cast<MemItem>(l).Match(std::any_cast<MemItem>(r), this->memory)) {
            if (this->on_success) this->on_success(this->memory);
            return true;
        }
    }
    return false;
}

std::any EvalVisitor::operator()(FINDALL &node) {
    std::vector<MemItem> results;
    
    // Eseguiamo il goal con un callback che raccoglie i risultati
    EvalVisitor goalEval(this->agentBelief, this->memory);
    goalEval.SetCallback([&](const std::map<std::string, MemItem>& m) {
        // Valutiamo il termine 'term' con la memoria risultante
        EvalVisitor termEval(this->agentBelief, const_cast<std::map<std::string, MemItem>&>(m));
        auto val = std::visit(termEval, *node.term);
        if (val.type() == typeid(MemItem)) {
            results.push_back(std::any_cast<MemItem>(val));
        } else if (val.type() == typeid(std::string)) {
            results.push_back(MemItem(std::any_cast<std::string>(val), STRUCT));
        } else if (val.type() == typeid(int)) {
            results.push_back(MemItem(std::to_string(std::any_cast<int>(val)), INT));
        }
    });
    
    std::visit(goalEval, *node.goal);
    
    // Creiamo la lista dei risultati
    MemItem resultList(results, VECTOR);
    
    // Unifichiamo la lista con il nodo 'result'
    EvalVisitor unifyEval(this->agentBelief, this->memory);
    auto resNode = std::visit(unifyEval, *node.result);
    if (resNode.type() == typeid(MemItem)) {
        if (resultList.Match(std::any_cast<MemItem>(resNode), this->memory)) {
            if (this->on_success) this->on_success(this->memory);
            return true;
        }
    }
    
    return false;
}

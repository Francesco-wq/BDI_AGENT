#include "Visitor.h"
#include "EvalVisitor.h"
#include <any>
#include <map>
#include <string>
#include <vector>

// Belief Implementation
Belief::Belief(std::string name, std::vector<Term> terms, std::vector<Annotation> annotations, std::shared_ptr<Node> rule)
    : name(std::move(name)), rule(std::move(rule)), terms(std::move(terms)), annotations(std::move(annotations)) {}

std::any Belief::accept(Visitor &v) { return v.Visit(*this); }

bool Belief::Match(const std::vector<Term> &queryTerms, const std::vector<Annotation> &queryAnnotations, std::string queryName, std::map<std::string, MemItem> &memory) const {
    if (this->name != queryName || queryTerms.size() != this->terms.size() || this->annotations.size() <= queryAnnotations.size()) return false;
    
    for (size_t i = 0; i < queryTerms.size(); i++) 
        if (!this->terms[i].Match(queryTerms[i], memory)) return false;

    for (size_t i = 0; i < queryAnnotations.size(); i++) 
        if(!(this->annotations[i]).Match(queryAnnotations[i], memory)) return false;

    return true;
}

bool Belief::Evaluate(const std::vector<Belief> &agentBelief, std::map<std::string, MemItem> &memory) {
  for (auto &belief : agentBelief) 
    if (belief.Match(this->terms, this->annotations, this->name, memory) && this->rule == nullptr) return true;
  EvalVisitor eval(agentBelief, memory);
  return std::any_cast<bool>(this->rule->accept(eval));
}

// UnaryOp Implementations
UnaryOp::UnaryOp(std::shared_ptr<Node> operand) : operand(std::move(operand)) {}
std::any UnaryOp::accept(Visitor &v) { return v.Visit(*this); }

NOT::NOT(std::shared_ptr<Node> operand) : UnaryOp(std::move(operand)) {}
std::any NOT::accept(Visitor &v) { return v.Visit(*this); }

EXIST::EXIST(std::shared_ptr<Node> operand) : UnaryOp(std::move(operand)) {}
std::any EXIST::accept(Visitor &v) { return v.Visit(*this); }

// BinaryOp Implementations
BinaryOp::BinaryOp(std::shared_ptr<Node> left, std::shared_ptr<Node> right) : left(std::move(left)), right(std::move(right)) {}
std::any BinaryOp::accept(Visitor &v) { return v.Visit(*this); }

AND::AND(std::shared_ptr<Node> left, std::shared_ptr<Node> right) : BinaryOp(std::move(left), std::move(right)) {}
std::any AND::accept(Visitor &v) { return v.Visit(*this); }

OR::OR(std::shared_ptr<Node> left, std::shared_ptr<Node> right) : BinaryOp(std::move(left), std::move(right)) {}
std::any OR::accept(Visitor &v) { return v.Visit(*this); }

SUM::SUM(std::shared_ptr<Node> left, std::shared_ptr<Node> right) : BinaryOp(std::move(left), std::move(right)) {}
std::any SUM::accept(Visitor &v) { return v.Visit(*this); }

SUB::SUB(std::shared_ptr<Node> left, std::shared_ptr<Node> right) : BinaryOp(std::move(left), std::move(right)) {}
std::any SUB::accept(Visitor &v) { return v.Visit(*this); }

MUL::MUL(std::shared_ptr<Node> left, std::shared_ptr<Node> right) : BinaryOp(std::move(left), std::move(right)) {}
std::any MUL::accept(Visitor &v) { return v.Visit(*this); }

DIV::DIV(std::shared_ptr<Node> left, std::shared_ptr<Node> right) : BinaryOp(std::move(left), std::move(right)) {}
std::any DIV::accept(Visitor &v) { return v.Visit(*this); }

EQ::EQ(std::shared_ptr<Node> left, std::shared_ptr<Node> right) : BinaryOp(std::move(left), std::move(right)) {}
std::any EQ::accept(Visitor &v) { return v.Visit(*this); }

NEQ::NEQ(std::shared_ptr<Node> left, std::shared_ptr<Node> right) : BinaryOp(std::move(left), std::move(right)) {}
std::any NEQ::accept(Visitor &v) { return v.Visit(*this); }

GT::GT(std::shared_ptr<Node> left, std::shared_ptr<Node> right) : BinaryOp(std::move(left), std::move(right)) {}
std::any GT::accept(Visitor &v) { return v.Visit(*this); }

LT::LT(std::shared_ptr<Node> left, std::shared_ptr<Node> right) : BinaryOp(std::move(left), std::move(right)) {}
std::any LT::accept(Visitor &v) { return v.Visit(*this); }

GE::GE(std::shared_ptr<Node> left, std::shared_ptr<Node> right) : BinaryOp(std::move(left), std::move(right)) {}
std::any GE::accept(Visitor &v) { return v.Visit(*this); }

LE::LE(std::shared_ptr<Node> left, std::shared_ptr<Node> right) : BinaryOp(std::move(left), std::move(right)) {}
std::any LE::accept(Visitor &v) { return v.Visit(*this); }

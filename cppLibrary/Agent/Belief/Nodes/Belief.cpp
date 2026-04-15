#include "Belief.h"
#include "../Eval/EvalVisitor.h"
#include <any>
#include <variant>

Belief::Belief(std::string name, std::vector<Term> terms, std::vector<Annotation> annotations, std::shared_ptr<Node> rule)
    : name(std::move(name)), rule(std::move(rule)), terms(std::move(terms)), annotations(std::move(annotations)) {}

bool Belief::Match(const std::vector<Term> &queryTerms, const std::vector<Annotation> &queryAnnotations, std::string queryName, std::map<std::string, MemItem> &memory) const {
    if (this->name != queryName || queryTerms.size() != this->terms.size() || this->annotations.size() < queryAnnotations.size()) return false;
    
    for (size_t i = 0; i < queryTerms.size(); i++) 
        if (!this->terms[i].Match(queryTerms[i], memory)) return false;

    for (size_t i = 0; i < queryAnnotations.size(); i++) {
        bool found = false;
        for (const auto& annot : this->annotations) {
            std::map<std::string, MemItem> tempMemory = memory;
            if (annot.Match(queryAnnotations[i], tempMemory)) {
                memory = tempMemory;
                found = true;
                break;
            }
        }
        if (!found) return false;
    }

    return true;
}

bool Belief::Evaluate(const std::vector<Belief> &agentBelief, std::map<std::string, MemItem> &memory) {
  for (auto &belief : agentBelief) 
    if (belief.Match(this->terms, this->annotations, this->name, memory) && this->rule == nullptr) return true;
  
  if (this->rule) {
      EvalVisitor eval(agentBelief, memory);
      return std::any_cast<bool>(std::visit(eval, *this->rule));
  }
  return false;
}

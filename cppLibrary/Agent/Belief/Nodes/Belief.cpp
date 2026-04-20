#include "Belief.h"
#include "Node.h"
#include "../Eval/EvalVisitor.h"
#include <any>
#include <variant>

Belief::Belief(std::string name, std::vector<Term> terms, std::vector<Annotation> annotations, std::shared_ptr<Node> rule)
    : name(std::move(name)), rule(std::move(rule)), terms(std::move(terms)), annotations(std::move(annotations)) {}
    // prova

bool Belief::Evaluate(const std::vector<Belief> &agentBelief, std::map<std::string, MemItem> &memory, std::function<void(const std::map<std::string, MemItem>&)> on_success) {
    /// Non dovrei far pià rifermento all struttura del visitor 
    /// ma direttamente alla api di prolog
    bool found_at_least_one = false;
    
    for (auto &belief : agentBelief) {
        std::map<std::string, MemItem> tempMemory = memory;
        if (belief.Match(this->terms, this->annotations, this->name, tempMemory)) {
            if (!belief.HasRule()) {
                // Fatto elementare senza regole: successo
                if (on_success) on_success(tempMemory);
                found_at_least_one = true;
            } else {
                // Il belief ha delle regole: le valutiamo con backtracking
                EvalVisitor eval(agentBelief, tempMemory);
                eval.SetCallback(on_success);
                if (std::any_cast<bool>(std::visit(eval, *belief.GetRule()))) {
                    found_at_least_one = true;
                }
            }
        }
    }
    return found_at_least_one;
}

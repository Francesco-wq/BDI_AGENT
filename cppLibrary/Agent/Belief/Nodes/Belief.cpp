#include "Belief.h"
#include "Node.h"
#include "../Eval/EvalVisitor.h"
#include <any>
#include <variant>

Belief::Belief(std::string functor, std::vector<Arg> args, std::vector<Annotation> annotations, std::shared_ptr<Node> rule)
    : functName(std::move(functor)), rule(std::move(rule)), args(std::move(args)), annotations(std::move(annotations)) {}

bool Belief::Match(const std::vector<Arg> &queryTerms, const std::vector<Annotation> &queryAnnotations, std::string queryName, std::map<std::string, MemItem> &memory) const {
    //  Controlla se il nome del belief è uguale al nome passato
    //  Controlla se la dimensione dei termini è uguale a quella passata
    //  Controlla se la dimnesione delle annotazioni è minore o uguale a quella passata
    if (this->functName != queryName || queryTerms.size() != this->args.size() || this->annotations.size() < queryAnnotations.size()) return false;
    
    //  Confronto tra termini
    //  Controlla se i termini sono uguali 
    //  e se in caso di variabili, rispettino il 
    //  match con quest'ultime. 
    //  In caso contrario il Match fallisce
    for (size_t i = 0; i < queryTerms.size(); i++) 
        if (!this->args[i].Match(queryTerms[i], memory)) return false;

    //  Confronto tra annotazioni
    //  Controlla le annotazioni del Belief sono un sottinsieme 
    //  delle annotazioni passate. 
    //  In caso contrario il Match fallisce 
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

    //  Se passa tutti i controlli allora il Match 
    //  termina con successo
    return true;
}

bool Belief::Evaluate(const std::vector<Belief> &agentBelief, std::map<std::string, MemItem> &memory, std::function<void(const std::map<std::string, MemItem>&)> on_success) {
    bool found_at_least_one = false;
    
    for (auto &belief : agentBelief) {
        std::map<std::string, MemItem> tempMemory = memory;
        if (belief.Match(this->args, this->annotations, this->functName, tempMemory)) {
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

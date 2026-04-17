#include "Belief.h"
#include "../Eval/EvalVisitor.h"
#include <any>
#include <variant>

Belief::Belief(std::string name, std::vector<Term> terms, std::vector<Annotation> annotations, std::shared_ptr<Node> rule)
    : name(std::move(name)), rule(std::move(rule)), terms(std::move(terms)), annotations(std::move(annotations)) {}

bool Belief::Match(const std::vector<Term> &queryTerms, const std::vector<Annotation> &queryAnnotations, std::string queryName, std::map<std::string, MemItem> &memory) const {
    //  Controlla se il nome del belief è uguale al nome passato
    //  Controlla se la dimensione dei termini è uguale a quella passata
    //  Controlla se la dimnesione delle annotazioni è minore o uguale a quella passata
    if (this->name != queryName || queryTerms.size() != this->terms.size() || this->annotations.size() < queryAnnotations.size()) return false;
    
    //  Confronto tra termini
    //  Controlla se i termini sono uguali 
    //  e se in caso di variabili, rispettino il 
    //  match con quest'ultime. 
    //  In caso contrario il Match fallisce
    for (size_t i = 0; i < queryTerms.size(); i++) 
        if (!this->terms[i].Match(queryTerms[i], memory)) return false;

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

bool Belief::Evaluate(const std::vector<Belief> &agentBelief, std::map<std::string, MemItem> &memory) {
  //    Fa prima un controllo per verificare che il 
  //    Belief effettivamente matchi con le annotazioni e 
  //    i termini dei belief presenti nell'agente
  for (auto &belief : agentBelief) 
    if (belief.Match(this->terms, this->annotations, this->name, memory)) {
        
        //  Se il Belief contiene delle regole allora esce dal ciclo
        //  per valutarle. 
        //  In caso contrario termina con successo
        if (this->rule == nullptr) { return true; } 
        else { break; }
    }

    //  Se non ha trovato un match diretto e non ci sono regole, 
    //  allora il belief non esiste/è falso
    if (this->rule == nullptr) return false;

    //  Valuta le regole del Belief e ritorna il 
    //  loro risultato finale
    EvalVisitor eval(agentBelief, memory);
    return std::any_cast<bool>(std::visit(eval, *this->rule));
}

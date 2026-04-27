#pragma once
#include <SWI-cpp2.h>
#include "../Instruction.h"
#include "../../Belief/Belief.h"
#include "../../Event/Event.h"
#include <vector>
#include <string>
#include <iostream>

//  Deve solamente eseguire la funzione PlQuery in 
//  modo da recuperare tutti i valori validi per quel 
//  determinato agente
class EvaluateBelief : public Instruction {
public:
    EvaluateBelief(std::vector<Event> &event, std::vector<Belief> &agentBelief, std::string agentName, std::string beliefName, PlTermv pltArgs)
    : Instruction(event, agentBelief), beliefName(std::move(beliefName)), pltArgs(pltArgs), agentName(std::move(agentName)) {}

    void Execute() override {
        // Prepariamo la stringa della query
        std::string q_str = agentName + "belief(" + this->belief.GetPrologQuery();
        std::cout << "Eseguo query: " << q_str << std::endl; 
        // Rimuoviamo il punto finale per il parsing
        if (!q_str.empty() && q_str.back() == '.') {
            q_str.pop_back();
        }
        q_str += ")";

        try {
            // Parsiamo la stringa in un termine Prolog
            PlTerm goal = PlTerm_var();

            if (PL_chars_to_term(q_str.c_str(), goal.C_)) {
                // Usiamo PlQuery per eseguire il goal tramite 'call'
                PlQuery q("call", PlTermv(goal));
                
                this->result = false;
                // Verifichiamo se esiste almeno una soluzione
                if (q.next_solution()) {
                    this->result = true;    
                }
            }
        } catch (const PlException& ex) {
            std::cerr << "Prolog Error in EvaluateBelief: " << ex.what() << std::endl;
            this->result = false;
        }
    }

    ~EvaluateBelief() override = default;

    // GetResult per verificare l'esito della valutazione
    // COmmento solo per fare il commit
    bool GetResult() const { return result; }

private: 
    std::string beliefName;
    PlTermv pltArgs;
    std::string agentName;
    bool result = false;
};
#include "SWI-cpp2.cpp"
#include <string>
#include <vector>
#include <algorithm>
#include "Belief.h"
#include "Plan.h"

// A cosa serve un'agente e cosa fa? 
class Agent {
public:
    Agent(std::string agentName, std::vector<Plan> plans, std::vector<Belief> beliefs)
    :agentName(agentName){
        
        std::string plansMod = this->agentName + "p";
        std::string belfsMod = this->agentName + "b";

        // Carica il modulo base del BDI agent per poter fare 
        // Matching tra event e annotazioni sia per belief che 
        // per i piani presenti nell'agente 
        std::string initModule =    ": (assert((match_annots([], _))), "
                                    "assert((match_annots([H|T], L) :- member(H, L), match_annots(T, L))), "
                                    "assert((match_trigger(TE, PA, E, EA) :- TE = E, match_annots(PA, EA)))" 
                                    ")";
        PlCall((plansMod + initModule).c_str());
        PlCall((belfsMod + initModule).c_str());

        // Carica i piani dell'agente all'interno 
        // dell'agente
        // Possibile formato del piano in prolog: 
        // plan(ID, trigger, annots, context)
        for (auto& p : plans) {
            PlCall(("assert(" + p.GetPlanString(this->agentName) + ").").c_str());
        }
        
        // Carica le credenze dell'agente all'interno 
        // dell'agente 
        // Possibile formato della credenza in prolog: 
        // belief(ID, functionr, args, annots, rules)
        for (auto& b : beliefs) {
            PlCall((belfsMod + ":(assert(" + b.GetBeliefString(this->agentName) + "))").c_str());
        }
    }

    void ReasoningCycle() {
        //  Cerco di eseguire un'intenzione alla volta 
        //  escludendo sempre quelle che sono fallite 
        this->intentions[this->executeIntentions%this->intentions.size()].ExecuteAction();
        
        //  Se l'intenzione è finita la rimuovo dalle intenzioni 
        //  dell'agente
        if(this->intentions[this->executeIntentions%this->intentions.size()].End()) {
            this->intentions.erase(this->intentions.begin() + this->executeIntentions);
        } else {
            this->executeIntentions++;
        }
    }

private:
    // Nome dell'agente 
    std::string agentName;
    
    // Insierme di credenze dell'agente 
    std::vector<Plan> plans;
    std::vector<Plan> intentions;
    int executeIntentions = 0;
};
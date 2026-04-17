#include "Agent.h"
#include <string>
#include <vector>

Agent::Agent(std::string name, std::vector<Belief> beliefs, std::vector<Plan> plans) 
    : name(std::move(name)), Beliefs(std::move(beliefs)), Plans(std::move(plans)) {
        this->ReasoningCicle();
}

void Agent::ReasoningCicle() {
    if (this->Events.empty()) return;

    //  Prende il primo evento presente nella lista 
    //  degli eventi
    Event event = this->Events.at(0);
    bool foundPlan = false;
    this->Events.erase(this->Events.begin());

    //  Valuta tra tutti i piani disponibili
    //  se il piano è in grado di soddisfare l'evento
    //  e se il piano è in grado di soddisfare il contesto
    for(auto &plan : this->Plans) {
        if(plan.EvaluateContext(this->Beliefs)) { 
            //  Se l'intenzione è già presente all'interno 
            //  dei piani disponibili allora non l'aggiunge 
            for(auto &plan2 : this->Intentions){ if(plan == plan2) { foundPlan = true; break; } }
            //  Se il piano non è presente tra i 
            if (!foundPlan) this->Intentions.push_back(std::move(plan)); 
        }
    }
    
}
void Agent::AddBelief(Belief b) {
    Beliefs.push_back(std::move(b));
}
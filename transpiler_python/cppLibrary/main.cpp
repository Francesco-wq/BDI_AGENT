#include <iostream>
#include "include/Agent.h"

// Implementazione di PrintAction (da Plan.h)
void PrintAction::execute(Agent* agent) {
    std::cout << "[Action] Eseguo PrintAction: " << text << std::endl;
}

// Nuova azione per aggiungere un belief
class AddBeliefAction : public Action {
    std::string belief;
public:
    AddBeliefAction(const std::string& b) : belief(b) {}
    
    void execute(Agent* agent) override {
        std::cout << "[Action] Eseguo AddBeliefAction..." << std::endl;
        agent->addBelief(belief);
    }
};

// Nuova azione per aggiungere un subgoal (generare un evento)
class AddSubgoalAction : public Action {
    std::string subgoal;
public:
    AddSubgoalAction(const std::string& sg) : subgoal(sg) {}
    
    void execute(Agent* agent) override {
        std::cout << "[Action] Eseguo AddSubgoalAction: genero il sub-goal " << subgoal << std::endl;
        agent->addEvent(std::make_unique<Event>(Event::Type::ADD_GOAL, subgoal));
    }
};

int main() {
    std::cout << "--- Inizio Simulazione BDI Agent ---" << std::endl;

    // Inizializza l'Agente
    Agent bdi_agent;

    // 1. Creiamo il piano per "+!saluta"
    std::unique_ptr<Plan> greetPlan = std::make_unique<Plan>("Plan_Saluta", "+!saluta", "true");
    greetPlan->addAction(new PrintAction("Ciao, sono un agente BDI!"));
    greetPlan->addAction(new AddBeliefAction("conosce(utente)")); // Azione complessa: aggiunge un belief
    greetPlan->addAction(new AddSubgoalAction("+!chiacchiera"));  // Azione complessa: nuovo subgoal

    // 2. Creiamo un piano per il nuovo subgoal "+!chiacchiera"
    std::unique_ptr<Plan> chatPlan = std::make_unique<Plan>("Plan_Chiacchiera", "+!chiacchiera", "true");
    chatPlan->addAction(new PrintAction("Che bel tempo oggi, vero?"));
    
    // Aggiungiamo i piani alla Plan Library
    bdi_agent.addPlan(std::move(greetPlan));
    bdi_agent.addPlan(std::move(chatPlan));

    // Aggiungiamo l'evento iniziale (Goal) alla coda per innescare il primo piano
    bdi_agent.addEvent(std::make_unique<Event>(Event::Type::ADD_GOAL, "+!saluta"));

    // Simuliamo 6 cicli di ragionamento per permettere all'agente di sbrigare tutto
    for(int i = 1; i <= 6; ++i) {
        std::cout << "\n--- Ciclo di Ragionamento " << i << " ---" << std::endl;
        bdi_agent.reasoningCycle();
    }

    std::cout << "\n--- Fine Simulazione ---" << std::endl;

    return 0;
}

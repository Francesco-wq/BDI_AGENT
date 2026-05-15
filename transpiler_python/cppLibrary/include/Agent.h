#ifndef AGENT_H
#define AGENT_H

#include "Event.h"
#include "Plan.h"
#include "Intention.h"
#include <queue>
#include <vector>
#include <memory>
#include <iostream>

// Nota: se hai SWI-cpp2.h disponibile, qui puoi includere le API Prolog
// #include <SWI-cpp2.h>

class Agent {
private:
    std::queue<std::unique_ptr<Event>> eventQueue;
    std::vector<std::unique_ptr<Plan>> planLibrary;
    std::vector<std::unique_ptr<Intention>> intentions;

public:
    Agent() {}

    void addEvent(std::unique_ptr<Event> e) {
        eventQueue.push(std::move(e));
        std::cout << "[Agent] Evento aggiunto in coda." << std::endl;
    }

    void addPlan(std::unique_ptr<Plan> p) {
        planLibrary.push_back(std::move(p));
    }

    // Aggiunge un belief al sistema, che potrebbe innescare nuovi piani o aggiornare il Prolog
    void addBelief(const std::string& belief) {
        std::cout << "[Agent] Aggiungo Belief: " << belief << std::endl;
        // In una vera integrazione, qui farai assert in Prolog:
        // engine.execute("asserta(" + belief + ").");

        // AgentSpeak di solito genera un evento "+belief" quando si aggiunge un fatto
        addEvent(std::make_unique<Event>(Event::Type::ADD_BELIEF, "+belief(" + belief + ")"));
    }

    // Ciclo di ragionamento principale
    void reasoningCycle() {
        // 1. Processare la coda degli eventi
        if (!eventQueue.empty()) {
            std::unique_ptr<Event> currentEvent = std::move(eventQueue.front());
            eventQueue.pop();

            std::cout << "[Reasoning Cycle] Gestione evento: " << currentEvent->content << std::endl;

            // Simulazione del Matchmaking: cerco un piano applicabile
            // N.B: Qui integreresti SWI-Prolog per fare l'unificazione del contesto!
            Plan* selectedPlan = nullptr;
            for (auto& plan : planLibrary) {
                if (plan->triggering_event == currentEvent->content) {
                    // Trovato match del trigger. In futuro, Prolog valuterà plan->context
                    std::cout << "[Reasoning Cycle] Match trovato per piano: " << plan->id << std::endl;
                    selectedPlan = plan.get();
                    break;
                }
            }

            // 2. Creare una nuova Intenzione se il piano è trovato
            if (selectedPlan) {
                intentions.push_back(std::make_unique<Intention>(selectedPlan));
                std::cout << "[Reasoning Cycle] Nuova Intenzione creata per piano " << selectedPlan->id << std::endl;
            } else {
                std::cout << "[Reasoning Cycle] Nessun piano applicabile per l'evento." << std::endl;
            }
        }

        // 3. Esecuzione delle Intenzioni (Round-Robin)
        executeIntentions();
    }

private:
    void executeIntentions() {
        if (intentions.empty()) return;

        // Simuliamo l'esecuzione del primo step dell'intenzione più vecchia
        // (o le esegui in round-robin)
        std::cout << "[Execution] Eseguo step intenzioni correnti..." << std::endl;
        
        for (auto it = intentions.begin(); it != intentions.end(); ) {
            (*it)->executeNextStep(this);
            
            if ((*it)->isFinished()) {
                std::cout << "[Execution] Intenzione per " << (*it)->current_plan->id << " completata." << std::endl;
                it = intentions.erase(it);
            } else {
                ++it;
            }
        }
    }
};

#endif // AGENT_H

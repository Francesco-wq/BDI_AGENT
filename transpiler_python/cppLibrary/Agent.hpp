/**
 * @file Agent.hpp
 * @brief Definizione del motore principale dell'agente BDI.
 */

#ifndef BDI_AGENT_HPP
#define BDI_AGENT_HPP

#include "BeliefBase.hpp"
#include "Event.hpp"
#include "Intention.hpp"
#include "Plan.hpp"
#include <deque>
#include <vector>
#include <memory>
#include <iostream>

namespace bdi {

/**
 * @class Agent
 * @brief Rappresenta un agente BDI completo.
 * 
 * L'agente coordina la base di conoscenza, la libreria dei piani, 
 * la coda degli eventi e l'esecuzione delle intenzioni tramite il ciclo di ragionamento.
 */
class Agent {
private:
    std::string name;                                 /**< Nome univoco dell'agente. */
    BeliefBase belief_base;                           /**< Memoria delle credenze. */
    std::vector<std::unique_ptr<Plan>> plan_library;  /**< Set di piani disponibili. */
    std::deque<Event> event_queue;                    /**< Coda FIFO degli eventi da processare. */
    std::vector<std::unique_ptr<Intention>> intentions; /**< Lista delle intenzioni attive. */
    size_t next_intention_idx = 0;                    /**< Indice per lo scheduler Round-Robin. */

public:
    /** @brief Costruttore dell'agente. @param n Nome dell'agente. */
    Agent(std::string n) : name(std::move(n)) {}

    /** @brief Restituisce il nome dell'agente. */
    std::string getName() const { return name; }
    
    /** @brief Registra un nuovo piano nella libreria dell'agente. */
    void registerPlan(Plan* p) { plan_library.emplace_back(p); }
    
    /** @brief Inserisce un evento nella coda. */
    void postEvent(const Event& e) { event_queue.push_back(e); }
    
    /** @brief Fornisce l'accesso alla Belief Base. */
    BeliefBase& getBeliefBase() { return belief_base; }

    /**
     * @brief Esegue un singolo ciclo di ragionamento BDI.
     * 
     * Il ciclo comprende:
     * 1. Selezione di un evento e attivazione di un eventuale nuovo piano.
     * 2. Esecuzione di un singolo passo di un'intenzione attiva (Round-Robin).
     */
    void reasoningCycle() {
        // 1. Elaborazione Evento
        if (!event_queue.empty()) {
            Event e = std::move(event_queue.front());
            event_queue.pop_front();

            for (const auto& p : plan_library) {
                Substitution subst;
                if (p->match(e, subst) && p->check_context(subst, belief_base)) {
                    std::cout << "[" << name << "] Triggered plan for: " << e.literal.functor << std::endl;
                    intentions.push_back(std::make_unique<Intention>(name, p->clone(), std::move(subst), this));
                    break; 
                }
            }
        }

        // 2. Esecuzione Intenzione (Scheduling Round-Robin)
        if (!intentions.empty()) {
            if (next_intention_idx >= intentions.size()) next_intention_idx = 0;

            auto& intention = intentions[next_intention_idx];
            ExecutionStatus status = intention->run_step();

            if (status == ExecutionStatus::SUCCESS || status == ExecutionStatus::FAILED) {
                std::cout << "[" << name << "] Intention " << (status == ExecutionStatus::SUCCESS ? "SUCCESS" : "FAILED") << std::endl;
                intentions.erase(intentions.begin() + next_intention_idx);
                // Indice rimane invariato perché l'elemento successivo slitta qui
            } else {
                next_intention_idx++;
            }
        }
    }
};

// --- Implementazioni inline di Intention per risolvere la dipendenza circolare con Agent ---

inline void Intention::post_event(const Event& e) { owner->postEvent(e); }
inline bool Intention::check_belief(const Literal& query) const { return owner->getBeliefBase().contains(query); }
inline std::vector<Substitution> Intention::query_beliefs(const Literal& query) const { return owner->getBeliefBase().query(query); }
inline void Intention::add_belief(const std::string& functor, const std::vector<Term>& args) { owner->getBeliefBase().add(functor, args); }
inline void Intention::remove_belief(const std::string& functor, const std::vector<Term>& args) { owner->getBeliefBase().remove(functor, args); }

} // namespace bdi

#endif

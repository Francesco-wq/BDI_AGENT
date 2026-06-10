/**
 * @file Intention.hpp
 * @brief Gestione delle intenzioni (piani in esecuzione).
 */

#ifndef BDI_INTENTION_HPP
#define BDI_INTENTION_HPP

#include "AgentContext.hpp"
#include "Plan.hpp"
#include <memory>
#include <iostream>
#include <chrono>

namespace bdi {

class Agent; // Dichiarazione preventiva per evitare inclusione circolare

/**
 * @class Intention
 * @brief Rappresenta un'istanza attiva di un piano in fase di esecuzione.
 * 
 * Quando l'agente sceglie di eseguire un piano per rispondere a un evento,
 * crea un'Intention. L'Intention memorizza il contesto di esecuzione locale,
 * come il programma pointer (passo corrente) e le variabili logiche unificate (Substitution).
 * 
 * Implementa l'interfaccia AgentContext per fornire al piano in esecuzione 
 * un accesso protetto e limitato per interagire con l'agente proprietario 
 * (es. querying della Belief Base o esecuzione di azioni sull'ambiente).
 */
class Intention : public AgentContext {
private:
    std::string agent_name;        /**< Nome dell'agente proprietario. */
    std::unique_ptr<Plan> plan;    /**< Il codice del piano in esecuzione. */
    Agent* owner;                  /**< Puntatore all'agente per l'accesso a BB e coda eventi. */
    bool action_started = false;   /**< Stato interno per la gestione delle azioni asincrone. */
    bool action_completed = false; /**< Stato interno per la gestione delle azioni asincrone. */
    long long wake_up_time = 0;    /**< Tempo in cui l'intenzione si risveglierà se sospesa. */

public:
    /** @var subst Lo stack delle variabili locali a questa intenzione. */
    Substitution subst;
    
    /** @var triggering_event L'evento che ha scatenato questo piano. */
    Event triggering_event;

    /**
     * @brief Costruttore dell'intenzione.
     * @param name Nome dell'agente.
     * @param p Puntatore unico al piano da eseguire.
     * @param s Sostituzioni iniziali (dal match del trigger).
     * @param a Puntatore all'agente che possiede l'intenzione.
     * @param trig L'evento trigger originale (usato per -!goal).
     */
    Intention(std::string name, std::unique_ptr<Plan> p, Substitution s, Agent* a, Event trig) 
        : agent_name(std::move(name)), plan(std::move(p)), owner(a), subst(std::move(s)), triggering_event(std::move(trig)) {}

    /** @brief Esegue il passo corrente del piano. */
    ExecutionStatus run_step() {
        if (wake_up_time > 0) {
            auto now = std::chrono::duration_cast<std::chrono::milliseconds>(std::chrono::system_clock::now().time_since_epoch()).count();
            if (now < wake_up_time) return ExecutionStatus::SUSPENDED;
            wake_up_time = 0;
        }
        return plan->execute_step(subst, *this);
    }

    // Implementazione AgentContext
    std::string get_agent_name() const override { return agent_name; }
    
    /** @brief Esegue un'azione nell'ambiente */
    void act_on_environment(const std::string& action, const std::vector<Term>& args) override {
        std::cout << "[" << agent_name << "] ENV Action: " << action << std::endl;
        action_started = true;
        action_completed = true; 
    }

    bool is_action_started() const override { return action_started; }
    bool is_action_completed() const override { return action_completed; }
    bool environment_action_failed() const override { return false; }
    void reset_action_status() override { action_started = false; action_completed = false; }
    
    void suspend_for(long long ms) override {
        auto now = std::chrono::duration_cast<std::chrono::milliseconds>(std::chrono::system_clock::now().time_since_epoch()).count();
        wake_up_time = now + ms;
    }

    /** @brief Inoltra la richiesta di post_event all'agente proprietario. */
    void post_event(const Event& e) override;
    /** @brief Consulta la Belief Base dell'agente proprietario. */
    bool check_belief(const Literal& query) const override;
    /** @brief Esegue una query sulla Belief Base dell'agente proprietario. */
    std::vector<Substitution> query_beliefs(const Literal& query) const override;
    /** @brief Aggiunge una credenza all'agente proprietario. */
    void add_belief(const std::string& functor, const std::vector<Term>& args) override;
    /** @brief Rimuove una credenza dall'agente proprietario. */
    void remove_belief(const std::string& functor, const std::vector<Term>& args) override;

    /** @brief Esegue una funzione custom tramite l'agente proprietario. */
    bool execute_custom_action(const std::string& name, const std::vector<Term>& args, Substitution& subst) override;
};

} // namespace bdi

#endif

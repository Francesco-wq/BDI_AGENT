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

namespace bdi {

class Agent; // Dichiarazione preventiva per evitare inclusione circolare

/**
 * @class Intention
 * @brief Rappresenta un'istanza attiva di un piano in fase di esecuzione.
 * 
 * Implementa AgentContext per fornire al piano un'interfaccia protetta 
 * per interagire con l'agente proprietario.
 */
class Intention : public AgentContext {
private:
    std::string agent_name;       /**< Nome dell'agente proprietario. */
    std::unique_ptr<Plan> plan;   /**< Il codice del piano in esecuzione. */
    Agent* owner;                 /**< Puntatore all'agente per l'accesso a BB e coda eventi. */
    bool action_started = false;  /**< Stato interno per la gestione delle azioni asincrone. */
    bool action_completed = false;/**< Stato interno per la gestione delle azioni asincrone. */

public:
    /** @var subst Lo stack delle variabili locali a questa intenzione. */
    Substitution subst;

    /**
     * @brief Costruttore dell'intenzione.
     * @param name Nome dell'agente.
     * @param p Puntatore unico al piano da eseguire.
     * @param s Sostituzioni iniziali (dal match del trigger).
     * @param a Puntatore all'agente che possiede l'intenzione.
     */
    Intention(std::string name, std::unique_ptr<Plan> p, Substitution s, Agent* a) 
        : agent_name(std::move(name)), plan(std::move(p)), owner(a), subst(std::move(s)) {}

    /** @brief Esegue il passo corrente del piano. */
    ExecutionStatus run_step() {
        return plan->execute_step(subst, *this);
    }

    // Implementazione AgentContext
    std::string get_agent_name() const override { return agent_name; }
    
    /** @brief Esegue un'azione nell'ambiente (implementazione mock). */
    void act_on_environment(const std::string& action, const std::vector<Term>& args) override {
        std::cout << "[" << agent_name << "] ENV Action: " << action << std::endl;
        action_started = true;
        action_completed = true; 
    }

    bool is_action_started() const override { return action_started; }
    bool is_action_completed() const override { return action_completed; }
    bool environment_action_failed() const override { return false; }
    void reset_action_status() override { action_started = false; action_completed = false; }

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

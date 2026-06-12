/**
 * @file Intention.hpp
 * @brief Gestione delle intenzioni (piani in esecuzione).
 */

#ifndef BDI_INTENTION_HPP
#define BDI_INTENTION_HPP

#include <chrono>
#include <iostream>
#include <memory>

#include "AgentContext.hpp"
#include "Plan.hpp"

namespace bdi {

class Agent; // Forward decl per rompere il ciclo Agent ↔ Intention.

/**
 * @class Intention
 * @brief Istanza attiva di un piano in fase di esecuzione.
 *
 * Quando l'agente sceglie un piano per rispondere a un evento, crea un'Intention.
 * Memorizza il contesto di esecuzione locale: passo corrente e variabili logiche
 * (Substitution). Implementa AgentContext per dare al piano un accesso protetto
 * all'agente proprietario (BeliefBase, coda eventi, azioni custom).
 *
 * @note I metodi post_event, check_belief ecc. sono dichiarati qui ma definiti
 *       in Agent.hpp, dopo la definizione completa di Agent, per rompere il ciclo.
 */
class Intention : public AgentContext {
private:
    std::string        agent_name;
    std::unique_ptr<Plan> plan;
    Agent*             owner;
    bool               action_started   = false;
    bool               action_completed = false;
    long long          wake_up_time     = 0; ///< ms epoch per il risveglio da suspend_for.

public:
    Substitution subst;           ///< Variabili locali all'intenzione corrente.
    Event        triggering_event; ///< Evento che ha scatenato il piano (usato per -!goal).

    Intention(std::string name, std::unique_ptr<Plan> p, Substitution s, Agent* a, Event trig)
        : agent_name(std::move(name)), plan(std::move(p)), owner(a),
          subst(std::move(s)), triggering_event(std::move(trig)) {}

    /** @brief Esegue il passo corrente del piano, rispettando la sospensione. */
    ExecutionStatus run_step() {
        if (wake_up_time > 0) {
            auto now = std::chrono::duration_cast<std::chrono::milliseconds>(
                std::chrono::system_clock::now().time_since_epoch()).count();
            if (now < wake_up_time) return ExecutionStatus::SUSPENDED;
            wake_up_time = 0;
        }
        return plan->execute_step(subst, *this);
    }

    // ── Implementazione AgentContext ──────────────────────────────────────────

    std::string get_agent_name() const override { return agent_name; }

    void act_on_environment(const std::string& action,
                            [[maybe_unused]] const std::vector<Term>& args) override {
        std::cout << "[" << agent_name << "] ENV Action: " << action << std::endl;
        action_started   = true;
        action_completed = true;
    }

    bool is_action_started()        const override { return action_started;   }
    bool is_action_completed()      const override { return action_completed; }
    bool environment_action_failed() const override { return false;            }

    void reset_action_status() override {
        action_started   = false;
        action_completed = false;
    }

    void suspend_for(long long ms) override {
        auto now = std::chrono::duration_cast<std::chrono::milliseconds>(
            std::chrono::system_clock::now().time_since_epoch()).count();
        wake_up_time = now + ms;
    }

    // Definiti inline in Agent.hpp dopo la definizione completa di Agent.
    void post_event(const Event& e)                                              override;
    bool check_belief(const Literal& query)                               const  override;
    std::vector<Substitution> query_beliefs(const Literal& query)         const  override;
    void add_belief(const std::string& functor, const std::vector<Term>& args)   override;
    void remove_belief(const std::string& functor, const std::vector<Term>& args) override;
    bool execute_custom_action(const std::string& name,
                               const std::vector<Term>& args,
                               Substitution& subst)                              override;
};

} // namespace bdi

#endif // BDI_INTENTION_HPP

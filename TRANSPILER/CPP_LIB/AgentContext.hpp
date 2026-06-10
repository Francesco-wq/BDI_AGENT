/**
 * @file AgentContext.hpp
 * @brief Interfaccia di esecuzione per i piani dell'agente.
 * 
 * Definisce il protocollo di comunicazione tra l'esecuzione di un piano (Intention)
 * e lo stato interno dell'agente (Belief Base, Event Queue).
 */

#ifndef BDI_AGENT_CONTEXT_HPP
#define BDI_AGENT_CONTEXT_HPP

#include "Types.hpp"
#include "Event.hpp"
#include <functional>

namespace bdi {

/** @enum ExecutionStatus Rappresenta lo stato di avanzamento di un'intenzione. */
enum class ExecutionStatus {
    RUNNING,  // Il piano sta ancora eseguendo i suoi passi. 
    SUCCESS,  // Il piano è terminato con successo. 
    FAILED,   // Il piano è fallito.
    SUSPENDED // L'intenzione è sospesa
};

class AgentContext;

/** @brief Definizione di una funzione custom per l'utente. */
using CustomAction = std::function<bool(AgentContext&, const std::vector<Term>&, Substitution&)>;

/**
 * @class AgentContext
 * @brief Interfaccia astratta che fornisce l'accesso allo stato dell'agente e all'ambiente.
 * 
 * Questa interfaccia agisce come un proxy o "ponte" sicuro tra i piani (compilati o
 * runtime) e l'agente reale. Evita che i piani abbiano accesso diretto incontrollato
 * all'intero oggetto Agent. Fornisce primitive per:
 * - Operare sull'ambiente esterno (act_on_environment)
 * - Lanciare nuovi sub-task (post_event)
 * - Manipolare la conoscenza (check_belief, add_belief, remove_belief, query_beliefs)
 * - Eseguire estensioni definite dall'utente (execute_custom_action)
 */
class AgentContext {
public:
    virtual ~AgentContext() = default;

    /** @brief Esegue un'azione nell'ambiente esterno. */
    virtual void act_on_environment(const std::string& action, const std::vector<Term>& args) = 0;
    /** @brief Verifica se l'azione corrente è iniziata. */
    virtual bool is_action_started() const = 0;
    /** @brief Verifica se l'azione corrente è completata. */
    virtual bool is_action_completed() const = 0;
    /** @brief Verifica se l'ultima azione nell'ambiente è fallita. */
    virtual bool environment_action_failed() const = 0;
    /** @brief Resetta lo stato delle azioni per il prossimo passo. */
    virtual void reset_action_status() = 0;
    /** @brief Restituisce il nome identificativo dell'agente. */
    virtual std::string get_agent_name() const = 0;
    /** @brief Inserisce un nuovo evento nella coda dell'agente (es: sotto-obiettivi). */
    virtual void post_event(const Event& e) = 0;
    /** @brief Verifica se una credenza esiste nella Belief Base. */
    virtual bool check_belief(const Literal& query) const = 0;
    /** 
     * @brief Esegue una query complessa e restituisce tutte le possibili unificazioni.
     * @return Vettore di mappe di sostituzione (una per ogni fatto che unifica).
     */
    virtual std::vector<Substitution> query_beliefs(const Literal& query) const = 0;
    /** @brief Aggiunge internamente una nuova credenza. */
    virtual void add_belief(const std::string& functor, const std::vector<Term>& args) = 0;
    /** @brief Rimuove internamente una credenza esistente. */
    virtual void remove_belief(const std::string& functor, const std::vector<Term>& args) = 0;
    /** @brief Esegue una funzione custom registrata dal programmatore. */
    virtual bool execute_custom_action(const std::string& name, const std::vector<Term>& args, Substitution& subst) = 0;
    /** @brief Sospende l'intenzione corrente per un certo numero di millisecondi. */
    virtual void suspend_for(long long ms) = 0;
};

} // namespace bdi

#endif

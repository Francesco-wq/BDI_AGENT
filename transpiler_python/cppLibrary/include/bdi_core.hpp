#ifndef BDI_CORE_HPP
#define BDI_CORE_HPP

#include <string>
#include <vector>
#include <map>
#include <variant>
#include <iostream>
#include <memory>
#include <algorithm>

namespace bdi {

// Un Termine può essere una stringa o un numero (per ora)
using Term = std::variant<std::string, double>;

// Tabella delle sostituzioni (mappa Variabile -> Valore)
using Substitution = std::map<std::string, Term>;

// Stato di esecuzione di un'intenzione
enum class ExecutionStatus {
    RUNNING,
    SUCCESS,
    FAILED
};

// Rappresenta un Evento (es. +!allarme)
struct Event {
    std::string trigger_type; // "+", "+!", etc.
    std::string functor;      // "allarme"
    std::vector<Term> args;   // Argomenti dell'evento

    Event(std::string t, std::string f, std::vector<Term> a) 
        : trigger_type(t), functor(f), args(a) {}
};

// Interfaccia per l'interazione con l'ambiente e lo stato dell'agente durante l'esecuzione
class AgentContext {
public:
    virtual ~AgentContext() = default;
    virtual void act_on_environment(const std::string& action, const std::vector<Term>& args) = 0;
    virtual bool is_action_started() = 0;
    virtual bool is_action_completed() = 0;
    virtual bool environment_action_failed() = 0;
    virtual void reset_action_status() = 0;
};

// Base di conoscenza (Belief Base) semplificata
class BeliefBase {
private:
    struct Fact {
        std::string functor;
        std::vector<Term> args;
    };
    std::vector<Fact> facts;

public:
    void add(const std::string& functor, const std::vector<Term>& args) {
        facts.push_back({functor, args});
    }

    bool contains(const std::string& functor, const std::vector<Term>& target_args) const {
        for (const auto& f : facts) {
            if (f.functor == functor && f.args.size() == target_args.size()) {
                bool match = true;
                for (size_t i = 0; i < target_args.size(); ++i) {
                    if (f.args[i] != target_args[i]) {
                        match = false;
                        break;
                    }
                }
                if (match) return true;
            }
        }
        return false;
    }
};

// Classe Base Astratta per i Piani (quelli generati ereditano da qui)
class Plan {
public:
    virtual ~Plan() = default;
    virtual bool match(const Event& event, Substitution& subst) = 0;
    virtual bool check_context(const Substitution& subst, const BeliefBase& bb) = 0;
    virtual ExecutionStatus execute_step(Substitution& subst, AgentContext& ctx) = 0;
    
    // Metodo per creare una copia fresca del piano quando viene selezionato
    virtual Plan* clone() const = 0;
};

// Un'Intenzione è un piano in corso di esecuzione con le sue variabili unificate
struct Intention : public AgentContext {
    std::unique_ptr<Plan> plan;
    Substitution subst;
    bool action_started = false;
    bool action_completed = false;

    Intention(Plan* p, const Substitution& s) : plan(p), subst(s) {}

    // Implementazione AgentContext
    void act_on_environment(const std::string& action, const std::vector<Term>& args) override {
        std::cout << "[ENV] Eseguo azione su ambiente: " << action << std::endl;
        action_started = true;
        // Simuliamo completamento immediato per semplicità
        action_completed = true; 
    }
    bool is_action_started() override { return action_started; }
    bool is_action_completed() override { return action_completed; }
    bool environment_action_failed() override { return false; }
    void reset_action_status() override { action_started = false; action_completed = false; }
};

// Il Motore dell'Agente
class Agent {
private:
    std::vector<std::unique_ptr<Plan>> planLibrary;
    std::vector<Event> eventQueue;
    std::vector<std::unique_ptr<Intention>> intentions;
    BeliefBase beliefBase;

public:
    void registerPlan(Plan* p) {
        planLibrary.push_back(std::unique_ptr<Plan>(p));
    }

    void postEvent(const Event& e) {
        eventQueue.push_back(e);
    }

    BeliefBase& getBeliefBase() { return beliefBase; }

    void reasoningCycle() {
        // 1. Selezione Evento
        if (!eventQueue.empty()) {
            Event e = eventQueue.front();
            eventQueue.erase(eventQueue.begin());

            // 2. Selezione Piano (Match & Context)
            for (const auto& p : planLibrary) {
                Substitution subst;
                if (p->match(e, subst)) {
                    if (p->check_context(subst, beliefBase)) {
                        std::cout << "[CORE] Piano selezionato per evento: " << e.functor << std::endl;
                        intentions.push_back(std::make_unique<Intention>(p->clone(), subst));
                        break; 
                    }
                }
            }
        }

        // 3. Esecuzione Intenzioni
        for (auto it = intentions.begin(); it != intentions.end(); ) {
            ExecutionStatus status = (*it)->plan->execute_step((*it)->subst, *(*it));
            if (status == ExecutionStatus::SUCCESS) {
                std::cout << "[CORE] Intenzione completata con successo." << std::endl;
                it = intentions.erase(it);
            } else if (status == ExecutionStatus::FAILED) {
                std::cout << "[CORE] Intenzione fallita." << std::endl;
                it = intentions.erase(it);
            } else {
                ++it;
            }
        }
    }
};

} // namespace bdi

#endif // BDI_CORE_HPP

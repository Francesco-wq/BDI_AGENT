/**
 * @file Agent.hpp
 * @brief Definizione del motore principale dell'agente BDI.
 * 
 * Questo file contiene la classe "Agent", che è letteralmente il cervello
 * dell'agente. Immagina la classe Agent come il direttore d'orchestra che coordina
 * tutte le altre parti: la memoria (BeliefBase), la libreria di azioni (Piani), 
 * e le cose da fare (Eventi e Intenzioni).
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
#include <unordered_map>
#include <functional>

namespace bdi {

/**
 * @class Agent
 * @brief Rappresenta un agente BDI completo.
 * 
 * L'agente coordina:
 * - Le Credenze (quello che sa del mondo)
 * - La Libreria dei Piani (quello che sa fare)
 * - La Coda degli Eventi (gli stimoli o i nuovi obiettivi che gli arrivano)
 * - Le Intenzioni (i piani che ha attualmente deciso di mettere in pratica)
 */
class Agent {
private:
    // Il nome del nostro agente (es: "robot_pulitore").
    std::string name;                                 
    // Il "database" della memoria: tutte le sue credenze (fatti noti).
    BeliefBase belief_base;                           
    // Il "manuale di istruzioni": l'elenco di tutti i piani disponibili 
    // all'interno dell'agente
    std::vector<std::unique_ptr<Plan>> plan_library;  
    // La coda delle cose da gestire (FIFO: il primo che entra è il primo ad essere servito).
    std::deque<Event> event_queue;                    
    // La lista dei lavori "in corso" (i piani scelti che sta eseguendo passo passo).
    std::vector<std::unique_ptr<Intention>> intentions; 
    // Un segnalibro che gli ricorda quale lavoro deve portare avanti in questo turno.
    size_t next_intention_idx = 0;                    
    
    // Registro delle funzioni custom dell'utente
    std::unordered_map<std::string, CustomAction> custom_actions;

public:
    /** 
     * @brief Costruttore dell'agente. 
     * @param n Il nome che vogliamo dare a questo agente.
     * Quando creiamo un agente, gli diamo semplicemente un nome per iniziare.
     * Per poi quanto riguarda l'aggiunta di belief e piani questo avverrà in una fase successiva
     * tramite l'utilizzo di appositi metodi. 
     */
    Agent(std::string n) : name(std::move(n)) {}

    /** @brief Restituisce il nome dell'agente. */
    std::string getName() const { return name; }
    
    /** 
     * @brief Aggiunge un nuovo piano al suo "manuale di istruzioni". 
     * Questo viene solitamente fatto all'inizio quando si caricano i file .asl
     */
    void registerPlan(Plan* p) { plan_library.emplace_back(p); }
    
    /** 
     * @brief Inserisce un nuovo stimolo o obiettivo nella coda delle cose da fare. 
     */
    void postEvent(const Event& e) { event_queue.push_back(e); }
    
    /** 
     * @brief Permette di accedere e leggere la memoria (Belief Base) dell'agente. 
     */
    BeliefBase& getBeliefBase() { return belief_base; }

    /** @brief Registra una funzione custom associandola a un funtore (es. ".somma"). */
    void registerCustomAction(const std::string& action_name, CustomAction action) {
        custom_actions[action_name] = std::move(action);
    }

    /** @brief Tenta di eseguire una funzione custom registrata. */
    bool executeCustomAction(const std::string& action_name, AgentContext& ctx, const std::vector<Term>& args, Substitution& subst) {
        auto it = custom_actions.find(action_name);
        if (it != custom_actions.end()) {
            return it->second(ctx, args, subst);
        }
        std::cerr << "[Warning] Azione interna custom non trovata: " << action_name << std::endl;
        return false;
    }

    /**
     * @brief Il "Battito Cardiaco" dell'agente. Esegue un singolo ciclo di pensiero/azione.
     * 
     * Questo metodo è il nucleo dell'intelligenza. Si divide in due parti:
     * Pensiero (Scelta del Piano): Guarda se c'è qualcosa di nuovo da fare (un evento) e, se sì, trova il piano giusto.
     * Azione (Esecuzione): Fa un singolo passo in avanti su uno dei lavori (intenzioni) già iniziati.
     */
    void reasoningCycle() {
        // Se la coda degli eventi non è vuota
        // estrae l'evento più vecchio (il primo della fila)
        if (!event_queue.empty()) {
            Event e = std::move(event_queue.front());
            event_queue.pop_front();

            // Ora sfoglia tutto il suo "manuale di istruzioni" (plan_library)
            for (const auto& p : plan_library) {
                Substitution subst;
                
                // Cerca di "incastrare" l'evento con il piano (match) 
                // E controlla se la situazione lo permette (check_context)
                if (p->match(e, subst) && p->check_context(subst, belief_base)) {
                    std::cout << "[" << name << "] Triggered plan for: " << e.literal.functor << std::endl;
                    
                    // Se trova il piano giusto, lo "clona" (ne fa una copia operativa), ci inserisce le variabili trovate,
                    // e lo aggiunge alla lista dei lavori in corso (intentions).
                    intentions.push_back(std::make_unique<Intention>(name, p->clone(), std::move(subst), this));
                    
                    // Siccome ha trovato un piano che va bene, smette di cercare (break)
                    break; 
                }
            }
        }

        // Se c'è almeno un lavoro in corso...
        if (!intentions.empty()) {
            
            // Si assicura che il segnalibro (next_intention_idx) non sia finito fuori dalla lista.
            // Se lo è, ricomincia dal primo lavoro (Girotondo / Round-Robin).
            if (next_intention_idx >= intentions.size()) next_intention_idx = 0;

            // Prende il lavoro indicato dal segnalibro
            auto& intention = intentions[next_intention_idx];
            
            // Gli fa fare UN SOLO PASSO in avanti (run_step)
            ExecutionStatus status = intention->run_step();

            // Controlla com'è andato quel passo:
            if (status == ExecutionStatus::SUCCESS || status == ExecutionStatus::FAILED) {
                // Se il lavoro è FINITO (con successo o con fallimento)
                std::cout << "[" << name << "] Intention " << (status == ExecutionStatus::SUCCESS ? "SUCCESS" : "FAILED") << std::endl;
                
                // Lo cancella dalla lista dei lavori in corso
                intentions.erase(intentions.begin() + next_intention_idx);
                
                // Nota: non sposta in avanti il segnalibro qui, perché cancellando un elemento,
                // quello successivo "scivola" automaticamente in questa posizione.
            } else {
                // Se il lavoro NON è finito (status == RUNNING), lo lascia lì,
                // ma sposta il segnalibro in avanti così al prossimo ciclo di ragionamento 
                // darà attenzione a un altro lavoro (multitasking!)
                next_intention_idx++;
            }
        }
    }
};

// Siccome la classe "Intention" ha bisogno di chiamare metodi dell'Agente, e l'Agente 
// ha bisogno della classe Intention, abbiamo un problema di chi "nasce prima".
// La soluzione è scrivere il codice operativo di Intention qui in fondo (inline), 
// dopo che la classe Agent è stata completamente definita!
inline void Intention::post_event(const Event& e) { owner->postEvent(e); }
inline bool Intention::check_belief(const Literal& query) const { return owner->getBeliefBase().contains(query); }
inline std::vector<Substitution> Intention::query_beliefs(const Literal& query) const { return owner->getBeliefBase().query(query); }
inline void Intention::add_belief(const std::string& functor, const std::vector<Term>& args) { owner->getBeliefBase().add(functor, args); }
inline void Intention::remove_belief(const std::string& functor, const std::vector<Term>& args) { owner->getBeliefBase().remove(Literal(functor, args)); }
inline bool Intention::execute_custom_action(const std::string& name, const std::vector<Term>& args, Substitution& subst) { return owner->executeCustomAction(name, *this, args, subst); }

} // namespace bdi

#endif

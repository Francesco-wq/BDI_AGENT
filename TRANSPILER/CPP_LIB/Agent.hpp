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
 * L'agente coordina tutti i sottosistemi principali dell'architettura BDI:
 * - **Credenze (Beliefs)**: Gestite dalla `BeliefBase`, memorizzano lo stato del mondo percepito.
 * - **Libreria dei Piani (Plan Library)**: Un catalogo di oggetti `Plan`, ossia le strategie per rispondere a eventi o raggiungere obiettivi.
 * - **Coda degli Eventi (Event Queue)**: Gli stimoli interni o esterni, processati rigorosamente FIFO.
 * - **Intenzioni (Intentions)**: Lo stato di esecuzione attiva dei piani.
 * 
 * La responsabilità principale di `Agent` è eseguire il metodo `reasoningCycle()`, 
 * che ad ogni tick preleva eventi, seleziona i piani applicabili e avanza l'esecuzione 
 * di un'intenzione alla volta in modo round-robin.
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
    // La coda, FIFO, delle cose da gestire 
    std::deque<Event> event_queue;                    
    // La lista dei lavori "in corso" (i piani scelti che sta eseguendo passo passo).
    std::vector<std::unique_ptr<Intention>> intentions; 
    // Un segnalibro che gli ricorda quale lavoro deve portare avanti in questo turno.
    size_t next_intention_idx = 0;                    
    // Registro delle funzioni custom dell'utente "ANCORA DA DECIDIERE O DA RIVEDERE"
    std::unordered_map<std::string, CustomAction> custom_actions;

    // Directory statica per la comunicazione Multi-Agente
    static inline std::unordered_map<std::string, Agent*> directory;

public:
    /** 
     * @brief Costruttore dell'agente. 
     * @param n Il nome che vogliamo dare a questo agente.
     * Quando creiamo un agente, gli diamo semplicemente un nome per iniziare.
     * Per poi quanto riguarda l'aggiunta di belief e piani questo avverrà in una fase successiva
     * tramite l'utilizzo di appositi metodi. 
     */
    Agent(std::string n) : name(std::move(n)) {
        directory[name] = this;
    }

    ~Agent() {
        directory.erase(name);
    }

    /** @brief Recupera un agente dalla directory tramite nome. */
    static Agent* get_agent(const std::string& n) {
        auto it = directory.find(n);
        return it != directory.end() ? it->second : nullptr;
    }

    /** @brief Invia in broadcast un evento a tutti gli agenti tranne il mittente. */
    static void broadcast_event(const Event& e, const std::string& sender) {
        for (auto& pair : directory) {
            if (pair.first != sender) pair.second->postEvent(e);
        }
    }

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

    /** @brief Registra una funzione custom associandola a un funtore. */
    void registerCustomAction(const std::string& action_name, CustomAction action) {
        custom_actions[action_name] = std::move(action);
    }

    /** @brief Tenta di eseguire una funzione custom registrata. */
    bool executeCustomAction(const std::string& action_name, AgentContext& ctx, const std::vector<Term>& args, Substitution& subst) {
        auto it = custom_actions.find(action_name);
        if (it != custom_actions.end()) return it->second(ctx, args, subst); 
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

            // Sfoglia tutti i piani presenti all'interno dell'agente 
            for (const auto& p : plan_library) {
                Substitution subst;
                
                // Cerca di vedere se l'evento è presente e controlla 
                // se il piano è eseguibile
                if (p->match(e, subst) && p->check_context(subst, belief_base)) {
                    std::cout << "[" << name << "] Triggered plan for: " << e.literal.functor << std::endl;
                    
                    // e lo aggiunge alla lista dei lavori in corso intentions.
                    // Appena trova il piano giusto smette di cercare e quindi esce dal ciclo 
                    intentions.push_back(std::make_unique<Intention>(name, p->clone(), std::move(subst), this, e));
                    break; 
                }
            }
        }

        // Se c'è un intenzione in corso, esegue un passo di quella intenzione 
        if (!intentions.empty()) {
            
            // Si assicura che il segnalibro non sia finito fuori dalla lista.
            // Se lo è, ricomincia dal primo lavoro
            if (next_intention_idx >= intentions.size()) next_intention_idx = 0;

            // Prende il lavoro indicato dal segnalibro
            auto& intention = intentions[next_intention_idx];
            
            // Gli fa fare un solo passo in avanti 
            ExecutionStatus status = intention->run_step();

            // Controlla com'è andato quel passo
            if (status == ExecutionStatus::SUCCESS || status == ExecutionStatus::FAILED) {
                if (status == ExecutionStatus::FAILED) {
                    // Genera evento di fallimento per permettere un piano di recovery (-!goal o -?goal)
                    if (intention->triggering_event.trigger_type == "+!") {
                        postEvent(Event("-!", intention->triggering_event.literal));
                    } else if (intention->triggering_event.trigger_type == "+?") {
                        postEvent(Event("-?", intention->triggering_event.literal));
                    }
                }
                
                // Se il lavoro è finito (con successo o con fallimento)
                // Lo cancella dalla lista dei lavori in corso
                intentions.erase(intentions.begin() + next_intention_idx);
                
                // Nota: non sposta in avanti il segnalibro qui, perché cancellando un elemento,
                // quello successivo "scivola" automaticamente in questa posizione.
            } else if (status == ExecutionStatus::RUNNING || status == ExecutionStatus::SUSPENDED) {
                // Se il lavoro NON è finito (o è in attesa), lo lascia lì,
                // ma sposta il segnalibro in avanti così al prossimo ciclo di ragionamento 
                // darà attenzione a un altro lavoro (multitasking!)
                next_intention_idx++;
            }
        }
    }
};

// Siccome la classe "Intention" ha bisogno di chiamare metodi dell'Agente, e l'Agente 
// ha bisogno della classe Intention, abbiamo un problema di dipendenza circolare.
// La soluzione è scrivere il codice operativo di Intention qui in fondo (inline), 
// dopo che la classe Agent è stata definita
inline void Intention::post_event(const Event& e) { owner->postEvent(e); }
inline bool Intention::check_belief(const Literal& query) const { return owner->getBeliefBase().contains(query); }
inline std::vector<Substitution> Intention::query_beliefs(const Literal& query) const { return owner->getBeliefBase().query(query); }
inline void Intention::add_belief(const std::string& functor, const std::vector<Term>& args) { owner->getBeliefBase().add(functor, args); }
inline void Intention::remove_belief(const std::string& functor, const std::vector<Term>& args) { owner->getBeliefBase().remove(Literal(functor, args)); }
inline bool Intention::execute_custom_action(const std::string& name, const std::vector<Term>& args, Substitution& subst) { return owner->executeCustomAction(name, *this, args, subst); }

} // namespace bdi

#endif

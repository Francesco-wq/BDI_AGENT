#include "bdi_agent_node.hpp"
#include <godot_cpp/classes/engine.hpp>
#include <godot_cpp/variant/utility_functions.hpp>

#include "../generated/generated_bdi_register.hpp"

namespace godot {

/**
 * @brief Converte un termine BDI in un termine Godot. 
 * 
 * Questa funzione viene utilizzata per convertire i termini BDI in termini Godot 
 * per poterli utilizzare nel motore di gioco. 
 * @param term Il termine BDI da convertire.
 * @return Il termine Godot equivalente al termine BDI.
*/
Variant bdi_term_to_variant(const bdi::Term& term) {
    
    // Prende il tipo di termine e lo converte 
    // in base al type in un termine Godot.
    switch (term.type) {
        case bdi::Type::STRING:
            return String(std::get<std::string>(term.value).c_str());
        case bdi::Type::NUMBER:
            return std::get<double>(term.value);
        case bdi::Type::VARIABLE:
            return String(term.to_string().c_str());
        case bdi::Type::LIST: {
            
            // Array in godot
            // std::holds_alternative serve per capire se effettivamente 
            // il termine contenuto in term.value sia effettivamente 
            // un std::vector<bdi::Term> o meno
            // Se è così allora il termine è una lista di termini
            // e viene salvato come array in godot
            Array arr;
            if (std::holds_alternative<std::vector<bdi::Term>>(term.value)) {
                const auto& vec = std::get<std::vector<bdi::Term>>(term.value);
                for (const auto& t : vec) {
                    arr.push_back(bdi_term_to_variant(t));
                }
            }
            return arr;
        }
        case bdi::Type::LIST_CONS: {
            
            // Caso per le liste di tipo Cons [Head|Tail]
            // Si estrae il puntatore alla struttura ListCons e si convertono 
            // la testa e la coda aggiungendole all'array Godot
            Array arr;
            if (std::holds_alternative<std::shared_ptr<bdi::ListCons>>(term.value)) {
                const auto& lc = std::get<std::shared_ptr<bdi::ListCons>>(term.value);
                arr.push_back(bdi_term_to_variant(lc->head));
                arr.push_back(bdi_term_to_variant(lc->tail));
            }
            return arr;
        }
        case bdi::Type::COMPOUND: {
            
            // Caso per i termini composti o letterali
            // Vengono salvati all'interno di un Dictionary Godot che contiene 
            // il nome del funtore e la lista degli argomenti del termine
            Dictionary dict;
            if (std::holds_alternative<std::shared_ptr<bdi::Literal>>(term.value)) {
                const auto& lit = std::get<std::shared_ptr<bdi::Literal>>(term.value);
                dict["functor"] = String(lit->functor.c_str());
                Array args;
                for (const auto& arg : lit->args) {
                    args.push_back(bdi_term_to_variant(arg));
                }
                dict["args"] = args;
            }
            return dict;
        }
        default:
            return Variant();
    }
}

/**
 * @brief Converte un termine Godot in un termine BDI. 
 * 
 * Questa funzione viene utilizzata per convertire i termini Godot in termini BDI 
 * per poterli utilizzare nel motore BDI.
 * @param var Il termine Godot da convertire.
 * @return Il termine BDI equivalente al termine Godot.
*/
bdi::Term variant_to_bdi_term(const Variant& var) {
    
    // Controlla se il tipo Godot è un intero o un float
    // in tal caso lo converte in un termine numerico BDI
    if (var.get_type() == Variant::Type::INT || var.get_type() == Variant::Type::FLOAT) {
        return bdi::Term(double(var));
    } else if (var.get_type() == Variant::Type::STRING) {
        
        // Se è una stringa, controlla la prima lettera: 
        // se inizia con la maiuscola viene considerata una variabile logica, 
        // altrimenti è una stringa o un atomo semplice
        std::string s = String(var).utf8().get_data();
        if (!s.empty() && std::isupper(s[0])) {
            return bdi::Term(s, true);
        }
        return bdi::Term(s);
    } else if (var.get_type() == Variant::Type::ARRAY) {
        
        // Se il dato Godot è un Array, cicla sugli elementi 
        // e li converte ricorsivamente in un vettore di Term BDI
        Array arr = var;
        std::vector<bdi::Term> vec;
        for (int i = 0; i < arr.size(); ++i) {
            vec.push_back(variant_to_bdi_term(arr[i]));
        }
        return bdi::Term(vec);
    } else if (var.get_type() == Variant::Type::DICTIONARY) {
        
        // Se il dato Godot è un Dictionary con funtore e argomenti, 
        // costruisce un letterale BDI composto
        Dictionary dict = var;
        if (dict.has("functor") && dict.has("args")) {
            std::string functor = String(dict["functor"]).utf8().get_data();
            Array args_arr = dict["args"];
            std::vector<bdi::Term> args;
            for (int i = 0; i < args_arr.size(); ++i) {
                args.push_back(variant_to_bdi_term(args_arr[i]));
            }
            return bdi::Term(bdi::Literal(functor, args));
        }
    }
    return bdi::Term("");
}

/**
 * @brief Registra i metodi di BDIActionHandle in ClassDB.
 * 
 * Questa funzione rende disponibili i metodi complete e fail 
 * all'interno dell'ambiente di Godot e per GDScript.
*/
void BDIActionHandle::_bind_methods() {
    ClassDB::bind_method(D_METHOD("complete"), &BDIActionHandle::complete);
    ClassDB::bind_method(D_METHOD("fail"), &BDIActionHandle::fail);
}

/**
 * @brief Inizializza l'handle per la gestione delle azioni.
 * @param p_intention L'intenzione associata all'azione.
 * @param p_node Il nodo BDIAgentNative associato.
*/
void BDIActionHandle::init(bdi::Intention* p_intention, BDIAgentNative* p_node) {
    intention = p_intention;
    agent_node = p_node;
    resolved = false;
}

/**
 * @brief Completa l'azione con successo.
 * 
 * Notifica all'intenzione dell'agente che l'azione esterna 
 * richiesta è stata eseguita correttamente.
*/
void BDIActionHandle::complete() {
    if (resolved || !intention) return;
    intention->set_action_completed(true);
    intention->set_action_failed(false);
    resolved = true;
}

/**
 * @brief Segnala il fallimento dell'azione.
 * 
 * Notifica all'intenzione dell'agente che l'azione esterna 
 * è fallita durante l'esecuzione.
*/
void BDIActionHandle::fail() {
    if (resolved || !intention) return;
    intention->set_action_completed(true);
    intention->set_action_failed(true);
    resolved = true;
}

/**
 * @brief Registra i metodi, le proprietà ed i segnali di BDIAgentNative in ClassDB.
 * 
 * Configura la classe per l'Inspector di Godot, registrando le proprietà 
 * dell'agente e il segnale environment_action.
*/
void BDIAgentNative::_bind_methods() {
    // Registrazione dei getter e setter per i parametri dell'agente
    ClassDB::bind_method(D_METHOD("set_agent_name", "name"), &BDIAgentNative::set_agent_name);
    ClassDB::bind_method(D_METHOD("get_agent_name"), &BDIAgentNative::get_agent_name);
    
    ClassDB::bind_method(D_METHOD("set_cycles_per_frame", "cycles"), &BDIAgentNative::set_cycles_per_frame);
    ClassDB::bind_method(D_METHOD("get_cycles_per_frame"), &BDIAgentNative::get_cycles_per_frame);
    
    ClassDB::bind_method(D_METHOD("set_active", "active"), &BDIAgentNative::set_active);
    ClassDB::bind_method(D_METHOD("is_active"), &BDIAgentNative::is_active);

    // Registrazione dei metodi chiamabili da GDScript per gestire credenze ed eventi
    ClassDB::bind_method(D_METHOD("add_belief", "functor", "args"), &BDIAgentNative::add_belief);
    ClassDB::bind_method(D_METHOD("remove_belief", "functor", "args"), &BDIAgentNative::remove_belief);
    ClassDB::bind_method(D_METHOD("check_belief", "functor", "args"), &BDIAgentNative::check_belief);
    ClassDB::bind_method(D_METHOD("post_event", "trigger_type", "functor", "args"), &BDIAgentNative::post_event);

    // Esposizione delle proprietà visibili nell'Inspector di Godot
    ADD_PROPERTY(PropertyInfo(Variant::STRING, "agent_name"), "set_agent_name", "get_agent_name");
    ADD_PROPERTY(PropertyInfo(Variant::INT, "cycles_per_frame"), "set_cycles_per_frame", "get_cycles_per_frame");
    ADD_PROPERTY(PropertyInfo(Variant::BOOL, "active"), "set_active", "is_active");

    // Segnale emetto quando il motore BDI richiede un'azione fisica sull'ambiente
    ADD_SIGNAL(MethodInfo("environment_action", PropertyInfo(Variant::STRING, "action_name"), PropertyInfo(Variant::ARRAY, "args"), PropertyInfo(Variant::OBJECT, "action_handle")));
}

/**
 * @brief Costruttore della classe BDIAgentNative.
*/
BDIAgentNative::BDIAgentNative() {
}

/**
 * @brief Distruttore della classe BDIAgentNative.
 * 
 * Dealloca e libera la memoria associata all'agente BDI nativo C++.
*/
BDIAgentNative::~BDIAgentNative() {
    if (agent) {
        delete agent;
        agent = nullptr;
    }
}

/**
 * @brief Inizializzazione del nodo al caricamento della scena.
 * 
 * Istanzia il motore dell'agente C++, applica la configurazione dei piani 
 * generati automaticamente dal traspilatore ed invia il goal iniziale +!start.
 * Questo metodo viene chiamato nel momento in cui viene creato il nuovo nodo all'
 * intero dell'ambiente di godot 
*/
void BDIAgentNative::_ready() {
    
    // Se siamo all'interno dell'Editor di Godot non avviamo la logica BDI
    if (Engine::get_singleton()->is_editor_hint()) { return; }

    // Istanzia il nuovo agente BDI passando il nome configurato
    std::string name_std = agent_name.utf8().get_data();
    agent = new bdi::Agent(name_std);

    // Configura i piani e le credenze dell'agente dal file generato dal traspilatore
    if (!setup_agent_by_name(name_std, agent, this)) {
        UtilityFunctions::printerr("[BDI Plugin] Impossibile trovare la configurazione generata per l'agente: ", agent_name);
    }

    // Imposta la callback per catturare le azioni sull'ambiente ed invia l'evento iniziale +!start
    agent->setEnvActionCallback([this](const std::string& action, const std::vector<bdi::Term>& args, bdi::Intention* intention) {
        this->handle_env_action(action, args, intention);
    });

    agent->postEvent(bdi::Event("+!", "start", {}));
}

/**
 * @brief Eseguito ad ogni frame del gioco.
 * 
 * Fa avanzare il ciclo di ragionamento BDI per il numero di cicli 
 * specificato nel parametro cycles_per_frame.
 * @param delta Tempo trascorso dall'ultimo frame.
*/
void BDIAgentNative::_process(double delta) {
    if (Engine::get_singleton()->is_editor_hint()) {
        return;
    }
    if (!active || !agent) return;

    // Esegue i cicli di ragionamento dell'agente ad ogni frame
    for (int i = 0; i < cycles_per_frame; ++i) {
        agent->reasoningCycle();
    }
}

/**
 * @brief Imposta il nome dell'agente.
 * @param p_name Il nuovo nome dell'agente.
*/
void BDIAgentNative::set_agent_name(const String& p_name) {
    agent_name = p_name;
}

/**
 * @brief Restituisce il nome dell'agente.
 * @return Il nome dell'agente.
*/
String BDIAgentNative::get_agent_name() const {
    return agent_name;
}

/**
 * @brief Imposta il numero di cicli per frame.
 * @param p_cycles Il numero di cicli da eseguire per frame.
*/
void BDIAgentNative::set_cycles_per_frame(int p_cycles) {
    cycles_per_frame = p_cycles;
}

/**
 * @brief Restituisce il numero di cicli per frame.
 * @return Il numero di cicli impostato.
*/
int BDIAgentNative::get_cycles_per_frame() const {
    return cycles_per_frame;
}

/**
 * @brief Attiva o disattiva l'agente.
 * @param p_active Stato di attivazione.
*/
void BDIAgentNative::set_active(bool p_active) {
    active = p_active;
}

/**
 * @brief Verifica se l'agente è attivo.
 * @return true se attivo, false altrimenti.
*/
bool BDIAgentNative::is_active() const {
    return active;
}

/**
 * @brief Aggiunge una credenza alla memoria dell'agente da GDScript.
 * @param functor Il nome del predicato.
 * @param args La lista degli argomenti del predicato.
*/
void BDIAgentNative::add_belief(const String& functor, const Array& args) {
    if (!agent) return;
    std::string func_std = functor.utf8().get_data();
    std::vector<bdi::Term> terms;
    for (int i = 0; i < args.size(); ++i) {
        terms.push_back(variant_to_bdi_term(args[i]));
    }

    // Aggiunge il belief alla memoria dell'agente
    std::vector<bdi::Term> annots = { bdi::Term(bdi::Literal("source", { bdi::Term("percept") })) };
    agent->getBeliefBase().add(func_std, terms, annots);

    // Aggiunge un evento per notificare la modifica alla memoria dell'agente
    agent->postEvent(bdi::Event("+", func_std, terms, annots));
}

/**
 * @brief Rimuove una credenza dalla memoria dell'agente da GDScript.
 * @param functor Il nome del predicato da rimuovere.
 * @param args La lista degli argomenti del predicato da rimuovere.
*/
void BDIAgentNative::remove_belief(const String& functor, const Array& args) {
    if (!agent) return;
    std::string func_std = functor.utf8().get_data();
    std::vector<bdi::Term> terms;
    for (int i = 0; i < args.size(); ++i) {
        terms.push_back(variant_to_bdi_term(args[i]));
    }
    bdi::Literal lit(func_std, terms);

    // Rimuove un belief dall'agente
    agent->getBeliefBase().remove(lit);

    // Aggiunge un evento per notificare la modifica alla memoria dell'agente
    std::vector<bdi::Term> annots = { bdi::Term(bdi::Literal("source", { bdi::Term("percept") })) };
    agent->postEvent(bdi::Event("-", func_std, terms, annots));
}

/**
 * @brief Verifica se una credenza è presente nella memoria dell'agente.
 * @param functor Il nome del predicato.
 * @param args La lista degli argomenti del predicato.
 * @return true se la credenza è presente, false altrimenti.
*/
bool BDIAgentNative::check_belief(const String& functor, const Array& args) {
    if (!agent) return false;
    std::vector<bdi::Term> terms;

    // Converte gli argomenti da GDScript a bdi::Term 
    // e li inserisce in un vettore di termini
    for (int i = 0; i < args.size(); ++i) {
        terms.push_back(variant_to_bdi_term(args[i]));
    }

    // Verifica se una credenza è presente nella memoria dell'agente 
    // e ritorna il risultato della funzione
    return agent->getBeliefBase().contains(bdi::Literal(functor.utf8().get_data(), terms));
}

/**
 * @brief Invia un nuovo evento alla coda dell'agente BDI da GDScript.
 * @param trigger_type Il tipo di trigger (es. "+!").
 * @param functor Il nome dell'evento.
 * @param args La lista degli argomenti dell'evento.
*/
void BDIAgentNative::post_event(const String& trigger_type, const String& functor, const Array& args) {
    
    // Controlla che l'istanza dell'agente C++ sia valida
    if (!agent) return;
    
    // Converte le stringhe Godot per il tipo di trigger (es. "+!") 
    // e per il funtore (es. "ispeziona") in stringhe C++ UTF-8
    std::string tr_std = trigger_type.utf8().get_data();
    std::string func_std = functor.utf8().get_data();
    
    // Cicla sugli argomenti dell'Array Godot 
    // e li converte ricorsivamente in un vettore di Term BDI
    std::vector<bdi::Term> terms;
    for (int i = 0; i < args.size(); ++i) {
        terms.push_back(variant_to_bdi_term(args[i]));
    }
    
    // Crea ed inserisce il nuovo evento nella coda degli eventi (Event Queue) 
    // dell'agente BDI per essere processato al ciclo successivo
    agent->postEvent(bdi::Event(tr_std, func_std, terms));
}

/**
 * @brief Gestisce le azioni esterne sull'ambiente emettendo il segnale Godot.
 * 
 * Converte gli argomenti dell'azione da termini BDI a Variant Godot, 
 * crea l'oggetto handle ed emette il segnale environment_action per GDScript.
 * @param action Il nome dell'azione richiesta.
 * @param args Gli argomenti dell'azione.
 * @param intention L'intenzione associata all'azione.
*/
void BDIAgentNative::handle_env_action(const std::string& action, const std::vector<bdi::Term>& args, bdi::Intention* intention) {
    
    // Converte il vettore di argomenti C++ dell'azione 
    // in un Array nativo di Godot per poterlo passare a GDScript
    Array godot_args;
    for (const auto& arg : args) {
        godot_args.push_back(bdi_term_to_variant(arg));
    }
    
    // Crea ed istanzia l'oggetto handle BDIActionHandle 
    // usando il puntatore smart Ref di Godot
    Ref<BDIActionHandle> handle;
    handle.instantiate();
    
    // Inizializza l'handle con l'intenzione corrente che si è messa in attesa 
    // e con il riferimento a questo nodo nativo
    handle->init(intention, this);
    
    // Emette il segnale environment_action verso GDScript, 
    // passando il nome dell'azione, gli argomenti e l'handle 
    // che GDScript userà per sbloccare l'intenzione tramite .complete()
    emit_signal("environment_action", String(action.c_str()), godot_args, handle);
}

} // namespace godot

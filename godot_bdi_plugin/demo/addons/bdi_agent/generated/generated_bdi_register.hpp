/**
 * @file GDRegister_template.j2
 * @brief Template Jinja2 per la generazione del registro globale di setup degli agenti (generated_bdi_register.hpp).
 * 
 * Questo template genera la funzione d'ingresso `setup_agent_by_name`, utilizzata dai nodi C++
 * del plugin Godot per associare dinamicamente il nome dell'agente configurato nell'Editor Godot
 * alle sue corrispondenti routine C++ di setup (`setup_agent_<name>`).
 * 
 * @param agents Lista degli agenti registrati nel sistema.
 */
#ifndef GENERATED_BDI_REGISTER_HPP
#define GENERATED_BDI_REGISTER_HPP

#include "generated_agent_setup.hpp"
#include <string>

namespace bdi {
    class Agent;
}

namespace godot {
    class BDIAgentNative;
}

/**
 * @brief Configura un agente BDI in base al nome univoco specificato.
 * 
 * Questa funzione dispatch seleziona ed esegue la funzione di setup generata
 * corrispondente al nome dell'agente passato dall'engine di Godot.
 * 
 * @param name Il nome dell'agente da configurare (es. "cleaner_robot").
 * @param agent Puntatore all'istanza dell'agente BDI nativo.
 * @param node Puntatore al nodo Godot BDIAgentNative associato.
 * @return true se l'agente è stato trovato ed inizializzato con successo, false altrimenti.
 */
inline bool setup_agent_by_name(const std::string& name, bdi::Agent* agent, godot::BDIAgentNative* node) {
    if (name == "cleaner_robot") {
        setup_agent_cleaner_robot(agent, node);
        return true;
    }
    if (name == "smart_robot") {
        setup_agent_smart_robot(agent, node);
        return true;
    }
    return false;
}

#endif // GENERATED_BDI_REGISTER_HPP
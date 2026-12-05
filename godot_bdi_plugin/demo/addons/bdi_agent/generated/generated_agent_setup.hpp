/**
 * @file GDAgent_template.j2
 * @brief Template Jinja2 per la generazione del file di configurazione degli agenti Godot (generated_agent_setup.hpp).
 * 
 * Questo template genera funzioni inline C++ (`setup_agent_<name>`) che inizializzano le istanze di `bdi::Agent`
 * per l'integrazione con Godot:
 * - Registrazione dei piani tradotti dal transpiler nella PlanLibrary.
 * - Inserimento delle credenze e fatti iniziali nella BeliefBase.
 * - Registrazione delle regole logiche Prolog-style nel ResolutionEngine.
 * 
 * @param agents Lista degli agenti tradotti dal transpiler.
 */
#pragma once
#include <iostream>
#include <vector>
#include "TRANSPILER/CPP_LIB/bdi_core.hpp"
#include "generated_agent_plans.cpp"

namespace godot {
    class BDIAgentNative;
}


/**
 * @brief Inizializza un agente BDI specifico in ambiente Godot.
 * 
 * Configura la PlanLibrary, la BeliefBase ed il ResolutionEngine per l'agente 'cleaner_robot'.
 * 
 * @param a Puntatore all'istanza dell'agente BDI nativo.
 * @param node Puntatore al nodo Godot BDIAgentNative associato.
 */
inline void setup_agent_cleaner_robot(bdi::Agent* a, godot::BDIAgentNative* node) {
    // Registrazione dei piani compilati
    a->registerPlan(new Plan_Static_cleaner_robot_0());
    a->registerPlan(new Plan_Static_cleaner_robot_1());
    a->registerPlan(new Plan_Static_cleaner_robot_2());
    a->registerPlan(new Plan_Static_cleaner_robot_3());
    a->registerPlan(new Plan_Static_cleaner_robot_4());
    a->registerPlan(new Plan_Static_cleaner_robot_5());
    a->registerPlan(new Plan_Static_cleaner_robot_6());

    // Popolamento delle credenze iniziali
    a->getBeliefBase().add(
        "batteria",
        { bdi::Term(100.0) },
        {  }
    );
    a->getBeliefBase().add(
        "posizione",
        { bdi::Term("caricabatterie") },
        {  }
    );
    a->getBeliefBase().add(
        "stanza",
        { bdi::Term("cucina") },
        {  }
    );
    a->getBeliefBase().add(
        "stanza",
        { bdi::Term("soggiorno") },
        {  }
    );
    a->getBeliefBase().add(
        "sporco",
        { bdi::Term("soggiorno") },
        {  }
    );

    // Inserimento delle regole deduttive
}
/**
 * @brief Inizializza un agente BDI specifico in ambiente Godot.
 * 
 * Configura la PlanLibrary, la BeliefBase ed il ResolutionEngine per l'agente 'smart_robot'.
 * 
 * @param a Puntatore all'istanza dell'agente BDI nativo.
 * @param node Puntatore al nodo Godot BDIAgentNative associato.
 */
inline void setup_agent_smart_robot(bdi::Agent* a, godot::BDIAgentNative* node) {
    // Registrazione dei piani compilati
    a->registerPlan(new Plan_Static_smart_robot_0());
    a->registerPlan(new Plan_Static_smart_robot_1());
    a->registerPlan(new Plan_Static_smart_robot_2());
    a->registerPlan(new Plan_Static_smart_robot_3());

    // Popolamento delle credenze iniziali
    a->getBeliefBase().add(
        "battery_level",
        { bdi::Term(80.0) },
        {  }
    );
    a->getBeliefBase().add(
        "dirt_detected",
        { bdi::Term("cucina") },
        {  }
    );
    a->getBeliefBase().add(
        "dirt_detected",
        { bdi::Term("soggiorno") },
        {  }
    );

    // Inserimento delle regole deduttive
}
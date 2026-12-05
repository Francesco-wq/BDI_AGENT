/**
 * @file GDAgent_template.j2
 * @brief Jinja2 template for generating the Godot agent setup file (generated_agent_setup.hpp).
 * 
 * This template generates inline C++ functions (`setup_agent_<name>`) that initialize `bdi::Agent` instances
 * for Godot integration:
 * - Registering transpiled plans in the PlanLibrary.
 * - Inserting initial facts and beliefs into the BeliefBase.
 * - Registering Prolog-style deductive rules into the ResolutionEngine.
 * 
 * @param agents List of agents translated by the transpiler.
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
 * @brief Initializes a specific BDI agent in the Godot environment.
 * 
 * Configures the PlanLibrary, BeliefBase, and ResolutionEngine for agent 'cleaner_robot'.
 * 
 * @param a Pointer to the native BDI agent instance.
 * @param node Pointer to the associated Godot BDIAgentNative node.
 */
inline void setup_agent_cleaner_robot(bdi::Agent* a, godot::BDIAgentNative* node) {
    // Register compiled plans
    a->registerPlan(new Plan_Static_cleaner_robot_0());
    a->registerPlan(new Plan_Static_cleaner_robot_1());
    a->registerPlan(new Plan_Static_cleaner_robot_2());
    a->registerPlan(new Plan_Static_cleaner_robot_3());
    a->registerPlan(new Plan_Static_cleaner_robot_4());
    a->registerPlan(new Plan_Static_cleaner_robot_5());
    a->registerPlan(new Plan_Static_cleaner_robot_6());

    // Populate initial beliefs
    a->getBeliefBase().add(
        "batteria",
        { bdi::Term(100.0) },
        { bdi::Term(bdi::Literal("source", { bdi::Term("self") })) }
    );
    a->getBeliefBase().add(
        "posizione",
        { bdi::Term("caricabatterie") },
        { bdi::Term(bdi::Literal("source", { bdi::Term("self") })) }
    );
    a->getBeliefBase().add(
        "stanza",
        { bdi::Term("cucina") },
        { bdi::Term(bdi::Literal("source", { bdi::Term("self") })) }
    );
    a->getBeliefBase().add(
        "stanza",
        { bdi::Term("soggiorno") },
        { bdi::Term(bdi::Literal("source", { bdi::Term("self") })) }
    );
    a->getBeliefBase().add(
        "sporco",
        { bdi::Term("soggiorno") },
        { bdi::Term(bdi::Literal("source", { bdi::Term("self") })) }
    );

    // Insert deductive rules
}
/**
 * @brief Initializes a specific BDI agent in the Godot environment.
 * 
 * Configures the PlanLibrary, BeliefBase, and ResolutionEngine for agent 'smart_robot'.
 * 
 * @param a Pointer to the native BDI agent instance.
 * @param node Pointer to the associated Godot BDIAgentNative node.
 */
inline void setup_agent_smart_robot(bdi::Agent* a, godot::BDIAgentNative* node) {
    // Register compiled plans
    a->registerPlan(new Plan_Static_smart_robot_0());
    a->registerPlan(new Plan_Static_smart_robot_1());
    a->registerPlan(new Plan_Static_smart_robot_2());
    a->registerPlan(new Plan_Static_smart_robot_3());

    // Populate initial beliefs
    a->getBeliefBase().add(
        "battery_level",
        { bdi::Term(15.0) },
        { bdi::Term(bdi::Literal("source", { bdi::Term("self") })) }
    );
    a->getBeliefBase().add(
        "dirt_detected",
        { bdi::Term("cucina") },
        { bdi::Term(bdi::Literal("source", { bdi::Term("self") })) }
    );
    a->getBeliefBase().add(
        "dirt_detected",
        { bdi::Term("salotto") },
        { bdi::Term(bdi::Literal("source", { bdi::Term("self") })) }
    );

    // Insert deductive rules
    a->getResolutionEngine().add_clause(bdi::Clause(
        bdi::Literal(
                        "low_battery", 
                        {  },
                        { bdi::Term(bdi::Literal("source", { bdi::Term("self") })) }
                    ),
        {
                bdi::Literal(
                    "battery_level", 
                    { bdi::Term("B", true) },
                    {  }
                )
        }
    ));
    a->getResolutionEngine().add_clause(bdi::Clause(
        bdi::Literal(
                        "needs_cleaning", 
                        { bdi::Term("Room", true) },
                        { bdi::Term(bdi::Literal("source", { bdi::Term("self") })) }
                    ),
        {
                bdi::Literal(
                    "dirt_detected", 
                    { bdi::Term("Room", true) },
                    {  }
                ),
                bdi::Literal(
                    "~not~", 
                    { bdi::Term("low_battery") },
                    {  }
                )
        }
    ));
}
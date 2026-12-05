/**
 * @file Main_template.j2
 * @brief Jinja2 template for generating the entry point (main.cpp) of the standalone Multi-Agent System (MAS).
 * 
 * This template takes the list of agents translated by the transpiler and synthesizes
 * the `main.cpp` source file. The generated file handles:
 * - Instantiating BDI agents (`bdi::Agent`).
 * - Registering compiled static plans.
 * - Initializing the knowledge base (facts and deductive rules).
 * - Spawning a dedicated persistent C++ thread for each agent (`std::thread`).
 * - Running reasoning cycles (`reasoningCycle`) in parallel.
 * 
 * @param agents List of agent objects containing name, plans, beliefs, and logical rules.
 */
#include <iostream>
#include <vector>
#include <thread>
#include <atomic>
#include <chrono>
#include "../CPP_LIB/bdi_core.hpp"
#include "generated_agent_plans.cpp"



/**
 * @brief Main function of the generated standalone program.
 * 
 * Configures all agents defined in the AgentSpeak specifications, enqueues
 * initial events, and manages persistent multithreaded execution of BDI cycles.
 * 
 * @return 0 upon successful completion.
 */
int main() {
    std::cout << "--- Starting BDI Multi-Agent System ---" << std::endl;
    std::vector<bdi::Agent*> agents;
    {
        // Instantiate BDI agent
        bdi::Agent* a = new bdi::Agent("cleaner_robot");
        agents.push_back(a);

        // Register compiled plans in the agent's PlanLibrary
        a->registerPlan(new Plan_Static_cleaner_robot_0());
        a->registerPlan(new Plan_Static_cleaner_robot_1());
        a->registerPlan(new Plan_Static_cleaner_robot_2());
        a->registerPlan(new Plan_Static_cleaner_robot_3());
        a->registerPlan(new Plan_Static_cleaner_robot_4());
        a->registerPlan(new Plan_Static_cleaner_robot_5());
        a->registerPlan(new Plan_Static_cleaner_robot_6());

        // Initialize initial facts in the BeliefBase
        a->getBeliefBase().add(
            "battery",
            { bdi::Term(100.0) },
            { bdi::Term(bdi::Literal("source", { bdi::Term("self") })) }
        );
        a->getBeliefBase().add(
            "position",
            { bdi::Term("chargestation") },
            { bdi::Term(bdi::Literal("source", { bdi::Term("self") })) }
        );
        a->getBeliefBase().add(
            "room",
            { bdi::Term("kitchen") },
            { bdi::Term(bdi::Literal("source", { bdi::Term("self") })) }
        );
        a->getBeliefBase().add(
            "room",
            { bdi::Term("living_room") },
            { bdi::Term(bdi::Literal("source", { bdi::Term("self") })) }
        );
        a->getBeliefBase().add(
            "dirty",
            { bdi::Term("living_room") },
            { bdi::Term(bdi::Literal("source", { bdi::Term("self") })) }
        );

        // Initialize Prolog-style logical rules in the ResolutionEngine
    }
    {
        // Instantiate BDI agent
        bdi::Agent* a = new bdi::Agent("smart_robot");
        agents.push_back(a);

        // Register compiled plans in the agent's PlanLibrary
        a->registerPlan(new Plan_Static_smart_robot_0());
        a->registerPlan(new Plan_Static_smart_robot_1());
        a->registerPlan(new Plan_Static_smart_robot_2());
        a->registerPlan(new Plan_Static_smart_robot_3());

        // Initialize initial facts in the BeliefBase
        a->getBeliefBase().add(
            "battery_level",
            { bdi::Term(15.0) },
            { bdi::Term(bdi::Literal("source", { bdi::Term("self") })) }
        );
        a->getBeliefBase().add(
            "dirt_detected",
            { bdi::Term("kitchen") },
            { bdi::Term(bdi::Literal("source", { bdi::Term("self") })) }
        );
        a->getBeliefBase().add(
            "dirt_detected",
            { bdi::Term("living_room") },
            { bdi::Term(bdi::Literal("source", { bdi::Term("self") })) }
        );

        // Initialize Prolog-style logical rules in the ResolutionEngine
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

    // Dispatch initial startup event to the first agent
    if (!agents.empty())
        agents[0]->postEvent(bdi::Event("+!", "start", {}));

    /**
     * @brief Multithreaded parallel execution of BDI reasoning cycles.
     * Each agent runs in a dedicated, persistent std::thread.
     */
    std::vector<std::thread> agent_threads;
    agent_threads.reserve(agents.size());

    for (auto* agent : agents) {
        agent_threads.emplace_back([agent]() {
            for (int cycle = 1; cycle <= 150; ++cycle) {
                agent->reasoningCycle();
                std::this_thread::sleep_for(std::chrono::milliseconds(5));
            }
        });
    }

    // Wait for all agent threads to complete
    for (auto& t : agent_threads) {
        if (t.joinable()) {
            t.join();
        }
    }

    // Clean up dynamically allocated resources
    for (auto* agent : agents) {
        delete agent;
    }

    return 0;
}
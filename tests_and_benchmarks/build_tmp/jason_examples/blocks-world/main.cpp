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
        bdi::Agent* a = new bdi::Agent("agent");
        agents.push_back(a);

        // Register compiled plans in the agent's PlanLibrary
        a->registerPlan(new Plan_Static_agent_0());
        a->registerPlan(new Plan_Static_agent_1());
        a->registerPlan(new Plan_Static_agent_2());
        a->registerPlan(new Plan_Static_agent_3());
        a->registerPlan(new Plan_Static_agent_4());
        a->registerPlan(new Plan_Static_agent_5());
        a->registerPlan(new Plan_Static_agent_6());
        a->registerPlan(new Plan_Static_agent_7());
        a->registerPlan(new Plan_Static_agent_8());

        // Initialize initial facts in the BeliefBase
        a->getBeliefBase().add(
            "clear",
            { bdi::Term("table") },
            { bdi::Term(bdi::Literal("source", { bdi::Term("self") })) }
        );

        // Initialize Prolog-style logical rules in the ResolutionEngine
        a->getResolutionEngine().add_clause(bdi::Clause(
            bdi::Literal(
                            "clear", 
                            { bdi::Term("X", true) },
                            { bdi::Term(bdi::Literal("source", { bdi::Term("self") })) }
                        ),
            {
                    bdi::Literal(
                        "~not~", 
                        { bdi::Term(bdi::Literal("on", { bdi::Term("__anon_1", true),bdi::Term("X", true) })) },
                        {  }
                    )
            }
        ));
        a->getResolutionEngine().add_clause(bdi::Clause(
            bdi::Literal(
                            "tower", 
                            { bdi::Term(std::vector<bdi::Term>{ bdi::Term("X", true) }) },
                            { bdi::Term(bdi::Literal("source", { bdi::Term("self") })) }
                        ),
            {
                    bdi::Literal(
                        "on", 
                        { bdi::Term("X", true),bdi::Term("table") },
                        {  }
                    )
            }
        ));
        a->getResolutionEngine().add_clause(bdi::Clause(
            bdi::Literal(
                            "tower", 
                            { bdi::Term(bdi::ListCons(bdi::Term("X", true), bdi::Term(bdi::ListCons(bdi::Term("Y", true), bdi::Term("T", true))))) },
                            { bdi::Term(bdi::Literal("source", { bdi::Term("self") })) }
                        ),
            {
                    bdi::Literal(
                        "on", 
                        { bdi::Term("X", true),bdi::Term("Y", true) },
                        {  }
                    ),
                    bdi::Literal(
                        "tower", 
                        { bdi::Term(bdi::ListCons(bdi::Term("Y", true), bdi::Term("T", true))) },
                        {  }
                    )
            }
        ));
    }
    {
        // Instantiate BDI agent
        bdi::Agent* a = new bdi::Agent("agent_c");
        agents.push_back(a);

        // Register compiled plans in the agent's PlanLibrary
        a->registerPlan(new Plan_Static_agent_c_0());
        a->registerPlan(new Plan_Static_agent_c_1());
        a->registerPlan(new Plan_Static_agent_c_2());
        a->registerPlan(new Plan_Static_agent_c_3());
        a->registerPlan(new Plan_Static_agent_c_4());
        a->registerPlan(new Plan_Static_agent_c_5());
        a->registerPlan(new Plan_Static_agent_c_6());

        // Initialize initial facts in the BeliefBase
        a->getBeliefBase().add(
            "clear",
            { bdi::Term("table") },
            { bdi::Term(bdi::Literal("source", { bdi::Term("self") })) }
        );

        // Initialize Prolog-style logical rules in the ResolutionEngine
        a->getResolutionEngine().add_clause(bdi::Clause(
            bdi::Literal(
                            "clear", 
                            { bdi::Term("X", true) },
                            { bdi::Term(bdi::Literal("source", { bdi::Term("self") })) }
                        ),
            {
                    bdi::Literal(
                        "~not~", 
                        { bdi::Term(bdi::Literal("on", { bdi::Term("Y", true),bdi::Term("X", true) })) },
                        {  }
                    )
            }
        ));
        a->getResolutionEngine().add_clause(bdi::Clause(
            bdi::Literal(
                            "tower", 
                            { bdi::Term(std::vector<bdi::Term>{ bdi::Term("X", true) }) },
                            { bdi::Term(bdi::Literal("source", { bdi::Term("self") })) }
                        ),
            {
                    bdi::Literal(
                        "on", 
                        { bdi::Term("X", true),bdi::Term("table") },
                        {  }
                    )
            }
        ));
        a->getResolutionEngine().add_clause(bdi::Clause(
            bdi::Literal(
                            "tower", 
                            { bdi::Term(bdi::ListCons(bdi::Term("X", true), bdi::Term(bdi::ListCons(bdi::Term("Y", true), bdi::Term("T", true))))) },
                            { bdi::Term(bdi::Literal("source", { bdi::Term("self") })) }
                        ),
            {
                    bdi::Literal(
                        "on", 
                        { bdi::Term("X", true),bdi::Term("Y", true) },
                        {  }
                    ),
                    bdi::Literal(
                        "tower", 
                        { bdi::Term(bdi::ListCons(bdi::Term("Y", true), bdi::Term("T", true))) },
                        {  }
                    )
            }
        ));
    }
    {
        // Instantiate BDI agent
        bdi::Agent* a = new bdi::Agent("agent_g");
        agents.push_back(a);

        // Register compiled plans in the agent's PlanLibrary
        a->registerPlan(new Plan_Static_agent_g_0());
        a->registerPlan(new Plan_Static_agent_g_1());
        a->registerPlan(new Plan_Static_agent_g_2());

        // Initialize initial facts in the BeliefBase
        a->getBeliefBase().add(
            "clear",
            { bdi::Term("table") },
            { bdi::Term(bdi::Literal("source", { bdi::Term("self") })) }
        );

        // Initialize Prolog-style logical rules in the ResolutionEngine
        a->getResolutionEngine().add_clause(bdi::Clause(
            bdi::Literal(
                            "clear", 
                            { bdi::Term("X", true) },
                            { bdi::Term(bdi::Literal("source", { bdi::Term("self") })) }
                        ),
            {
                    bdi::Literal(
                        "~not~", 
                        { bdi::Term(bdi::Literal("on", { bdi::Term("Y", true),bdi::Term("X", true) })) },
                        {  }
                    )
            }
        ));
        a->getResolutionEngine().add_clause(bdi::Clause(
            bdi::Literal(
                            "tower", 
                            { bdi::Term(std::vector<bdi::Term>{ bdi::Term("X", true) }) },
                            { bdi::Term(bdi::Literal("source", { bdi::Term("self") })) }
                        ),
            {
                    bdi::Literal(
                        "on", 
                        { bdi::Term("X", true),bdi::Term("table") },
                        {  }
                    )
            }
        ));
        a->getResolutionEngine().add_clause(bdi::Clause(
            bdi::Literal(
                            "tower", 
                            { bdi::Term(bdi::ListCons(bdi::Term("X", true), bdi::Term(bdi::ListCons(bdi::Term("Y", true), bdi::Term("T", true))))) },
                            { bdi::Term(bdi::Literal("source", { bdi::Term("self") })) }
                        ),
            {
                    bdi::Literal(
                        "on", 
                        { bdi::Term("X", true),bdi::Term("Y", true) },
                        {  }
                    ),
                    bdi::Literal(
                        "tower", 
                        { bdi::Term(bdi::ListCons(bdi::Term("Y", true), bdi::Term("T", true))) },
                        {  }
                    )
            }
        ));
        a->getResolutionEngine().add_clause(bdi::Clause(
            bdi::Literal(
                            "allowed", 
                            { bdi::Term("X", true),bdi::Term("Y", true) },
                            { bdi::Term(bdi::Literal("source", { bdi::Term("self") })) }
                        ),
            {
                    bdi::Literal(
                        "clear", 
                        { bdi::Term("X", true) },
                        {  }
                    ),
                    bdi::Literal(
                        "clear", 
                        { bdi::Term("Y", true) },
                        {  }
                    ),
                    bdi::Literal(
                        "~not~", 
                        { bdi::Term(bdi::Literal("on", { bdi::Term("X", true),bdi::Term("Y", true) })) },
                        {  }
                    )
            }
        ));
        a->getResolutionEngine().add_clause(bdi::Clause(
            bdi::Literal(
                            "a_goal", 
                            { bdi::Term("S", true),bdi::Term("G", true) },
                            { bdi::Term(bdi::Literal("source", { bdi::Term("self") })) }
                        ),
            {
            }
        ));
    }
    {
        // Instantiate BDI agent
        bdi::Agent* a = new bdi::Agent("agent_p");
        agents.push_back(a);

        // Register compiled plans in the agent's PlanLibrary
        a->registerPlan(new Plan_Static_agent_p_0());
        a->registerPlan(new Plan_Static_agent_p_1());
        a->registerPlan(new Plan_Static_agent_p_2());
        a->registerPlan(new Plan_Static_agent_p_3());
        a->registerPlan(new Plan_Static_agent_p_4());
        a->registerPlan(new Plan_Static_agent_p_5());

        // Initialize initial facts in the BeliefBase
        a->getBeliefBase().add(
            "clear",
            { bdi::Term("table") },
            { bdi::Term(bdi::Literal("source", { bdi::Term("self") })) }
        );

        // Initialize Prolog-style logical rules in the ResolutionEngine
        a->getResolutionEngine().add_clause(bdi::Clause(
            bdi::Literal(
                            "clear", 
                            { bdi::Term("X", true) },
                            { bdi::Term(bdi::Literal("source", { bdi::Term("self") })) }
                        ),
            {
                    bdi::Literal(
                        "~not~", 
                        { bdi::Term(bdi::Literal("on", { bdi::Term("Y", true),bdi::Term("X", true) })) },
                        {  }
                    )
            }
        ));
        a->getResolutionEngine().add_clause(bdi::Clause(
            bdi::Literal(
                            "tower", 
                            { bdi::Term(std::vector<bdi::Term>{ bdi::Term("X", true) }) },
                            { bdi::Term(bdi::Literal("source", { bdi::Term("self") })) }
                        ),
            {
                    bdi::Literal(
                        "on", 
                        { bdi::Term("X", true),bdi::Term("table") },
                        {  }
                    )
            }
        ));
        a->getResolutionEngine().add_clause(bdi::Clause(
            bdi::Literal(
                            "tower", 
                            { bdi::Term(bdi::ListCons(bdi::Term("X", true), bdi::Term(bdi::ListCons(bdi::Term("Y", true), bdi::Term("T", true))))) },
                            { bdi::Term(bdi::Literal("source", { bdi::Term("self") })) }
                        ),
            {
                    bdi::Literal(
                        "on", 
                        { bdi::Term("X", true),bdi::Term("Y", true) },
                        {  }
                    ),
                    bdi::Literal(
                        "tower", 
                        { bdi::Term(bdi::ListCons(bdi::Term("Y", true), bdi::Term("T", true))) },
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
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
        bdi::Agent* a = new bdi::Agent("blind");
        agents.push_back(a);

        // Register compiled plans in the agent's PlanLibrary
        a->registerPlan(new Plan_Static_blind_0());
        a->registerPlan(new Plan_Static_blind_1());
        a->registerPlan(new Plan_Static_blind_2());
        a->registerPlan(new Plan_Static_blind_3());
        a->registerPlan(new Plan_Static_blind_4());

        // Initialize initial facts in the BeliefBase

        // Initialize Prolog-style logical rules in the ResolutionEngine
    }
    {
        // Instantiate BDI agent
        bdi::Agent* a = new bdi::Agent("normative");
        agents.push_back(a);

        // Register compiled plans in the agent's PlanLibrary
        a->registerPlan(new Plan_Static_normative_0());
        a->registerPlan(new Plan_Static_normative_1());
        a->registerPlan(new Plan_Static_normative_2());
        a->registerPlan(new Plan_Static_normative_3());
        a->registerPlan(new Plan_Static_normative_4());
        a->registerPlan(new Plan_Static_normative_5());
        a->registerPlan(new Plan_Static_normative_6());

        // Initialize initial facts in the BeliefBase

        // Initialize Prolog-style logical rules in the ResolutionEngine
    }
    {
        // Instantiate BDI agent
        bdi::Agent* a = new bdi::Agent("reputation");
        agents.push_back(a);

        // Register compiled plans in the agent's PlanLibrary
        a->registerPlan(new Plan_Static_reputation_0());
        a->registerPlan(new Plan_Static_reputation_1());
        a->registerPlan(new Plan_Static_reputation_2());
        a->registerPlan(new Plan_Static_reputation_3());
        a->registerPlan(new Plan_Static_reputation_4());
        a->registerPlan(new Plan_Static_reputation_5());
        a->registerPlan(new Plan_Static_reputation_6());
        a->registerPlan(new Plan_Static_reputation_7());

        // Initialize initial facts in the BeliefBase

        // Initialize Prolog-style logical rules in the ResolutionEngine
    }
    {
        // Instantiate BDI agent
        bdi::Agent* a = new bdi::Agent("strategic");
        agents.push_back(a);

        // Register compiled plans in the agent's PlanLibrary
        a->registerPlan(new Plan_Static_strategic_0());
        a->registerPlan(new Plan_Static_strategic_1());
        a->registerPlan(new Plan_Static_strategic_2());
        a->registerPlan(new Plan_Static_strategic_3());
        a->registerPlan(new Plan_Static_strategic_4());

        // Initialize initial facts in the BeliefBase

        // Initialize Prolog-style logical rules in the ResolutionEngine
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
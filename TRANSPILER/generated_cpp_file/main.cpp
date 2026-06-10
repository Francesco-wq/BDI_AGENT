/**
 * @file main.cpp
 * @brief Entry point del Sistema Multi-Agente generato.
 * 
 * Questo file istanzia gli agenti e avvia il ciclo di ragionamento.
 * Generato automaticamente dal transpiler.
 */
#include <iostream>
#include <vector>
#include <unistd.h>
#include "../CPP_LIB/bdi_core.hpp"
#include "generated_agent_plans.cpp"

int main() {
    std::cout << "--- Avvio Sistema Multi-Agente BDI ---" << std::endl;
    std::vector<bdi::Agent*> agents;
    {
        bdi::Agent* a = new bdi::Agent("list_test");
        agents.push_back(a);
        a->registerPlan(new Plan_Static_list_test_0());
        a->getBeliefBase().add(
            "test",
            { bdi::Term(1.0) },
            {  }
        );
    }

    if (!agents.empty())
        agents[0]->postEvent(bdi::Event("+!", "start", {}));

    for (int cycle = 1; cycle <= 50; ++cycle) {
        std::cout << "\n--- Ciclo MAS " << cycle << " ---" << std::endl;
        for (auto* agent : agents)
            agent->reasoningCycle();
        usleep(100000);
    }

    for (auto* agent : agents) delete agent;
    return 0;
}
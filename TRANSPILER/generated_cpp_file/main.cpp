
#include <iostream>
#include <vector>
#include <unistd.h>
#include "../CPP_LIB/bdi_core.hpp"
#include "generated_agent_plans.cpp"

int main() {
    std::cout << "--- Avvio Sistema Multi-Agente BDI ---" << std::endl;
    std::vector<bdi::Agent*> agents;
    {
        bdi::Agent* a = new bdi::Agent("cleaner_robot");
        agents.push_back(a);
        a->registerPlan(new Plan_Static_cleaner_robot_0());
        a->registerPlan(new Plan_Static_cleaner_robot_1());
        a->registerPlan(new Plan_Static_cleaner_robot_2());
        a->registerPlan(new Plan_Static_cleaner_robot_3());
        a->registerPlan(new Plan_Static_cleaner_robot_4());
        a->registerPlan(new Plan_Static_cleaner_robot_5());
        a->registerPlan(new Plan_Static_cleaner_robot_6());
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
    }
    {
        bdi::Agent* a = new bdi::Agent("factory_manager");
        agents.push_back(a);
        a->registerPlan(new Plan_Static_factory_manager_0());
        a->registerPlan(new Plan_Static_factory_manager_1());
        a->registerPlan(new Plan_Static_factory_manager_2());
        a->registerPlan(new Plan_Static_factory_manager_3());
        a->registerPlan(new Plan_Static_factory_manager_4());
        a->registerPlan(new Plan_Static_factory_manager_5());
        a->registerPlan(new Plan_Static_factory_manager_6());
        a->registerPlan(new Plan_Static_factory_manager_7());
        a->registerPlan(new Plan_Static_factory_manager_8());
        a->getBeliefBase().add(
            "macchina",
            { bdi::Term("tornio"),bdi::Term("operativa") },
            {  }
        );
        a->getBeliefBase().add(
            "macchina",
            { bdi::Term("pressa"),bdi::Term("operativa") },
            {  }
        );
        a->getBeliefBase().add(
            "macchina",
            { bdi::Term("saldatrice"),bdi::Term("operativa") },
            {  }
        );
        a->getBeliefBase().add(
            "produzione",
            { bdi::Term("attiva") },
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
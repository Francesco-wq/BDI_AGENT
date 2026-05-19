
#include <iostream>
#include <vector>
#include <unistd.h>
#include "../cppLibrary/bdi_core.hpp"
#include "generated_agent_plans.cpp"

int main() {
    std::cout << "--- Avvio Sistema Multi-Agente BDI ---" << std::endl;

    std::vector<bdi::Agent*> agents;
    
    
    {
        bdi::Agent* a = new bdi::Agent("robot");
        agents.push_back(a);
        
        // Registrazione piani per robot
        
        a->registerPlan(new Plan_Static_robot_0());
        

        // Beliefs iniziali
        
        a->getBeliefBase().add("batteria", 
            {  "100.0"   },
            {  }
        );
        
    }
    
    {
        bdi::Agent* a = new bdi::Agent("cleaner_robot");
        agents.push_back(a);
        
        // Registrazione piani per cleaner_robot
        
        a->registerPlan(new Plan_Static_cleaner_robot_0());
        
        a->registerPlan(new Plan_Static_cleaner_robot_1());
        
        a->registerPlan(new Plan_Static_cleaner_robot_2());
        
        a->registerPlan(new Plan_Static_cleaner_robot_3());
        
        a->registerPlan(new Plan_Static_cleaner_robot_4());
        
        a->registerPlan(new Plan_Static_cleaner_robot_5());
        
        a->registerPlan(new Plan_Static_cleaner_robot_6());
        

        // Beliefs iniziali
        
        a->getBeliefBase().add("batteria", 
            {  "100.0"   },
            {  }
        );
        
        a->getBeliefBase().add("posizione", 
            {  ""   },
            {  }
        );
        
        a->getBeliefBase().add("stanza", 
            {  ""   },
            {  }
        );
        
        a->getBeliefBase().add("stanza", 
            {  ""   },
            {  }
        );
        
        a->getBeliefBase().add("sporco", 
            {  ""   },
            {  }
        );
        
    }
    
    {
        bdi::Agent* a = new bdi::Agent("factory_manager");
        agents.push_back(a);
        
        // Registrazione piani per factory_manager
        
        a->registerPlan(new Plan_Static_factory_manager_0());
        
        a->registerPlan(new Plan_Static_factory_manager_1());
        
        a->registerPlan(new Plan_Static_factory_manager_2());
        
        a->registerPlan(new Plan_Static_factory_manager_3());
        
        a->registerPlan(new Plan_Static_factory_manager_4());
        
        a->registerPlan(new Plan_Static_factory_manager_5());
        
        a->registerPlan(new Plan_Static_factory_manager_6());
        
        a->registerPlan(new Plan_Static_factory_manager_7());
        
        a->registerPlan(new Plan_Static_factory_manager_8());
        

        // Beliefs iniziali
        
        a->getBeliefBase().add("macchina", 
            {  "" ,  ""   },
            {  }
        );
        
        a->getBeliefBase().add("macchina", 
            {  "" ,  ""   },
            {  }
        );
        
        a->getBeliefBase().add("macchina", 
            {  "" ,  ""   },
            {  }
        );
        
        a->getBeliefBase().add("produzione", 
            {  ""   },
            {  }
        );
        
    }
    

    // Evento iniziale di esempio per il primo agente
    if (!agents.empty()) {
        agents[0]->postEvent(bdi::Event("+!", "allarme", {"mario", "stanza1"}));
    }

    for (int cycle = 1; cycle <= 10; ++cycle) {
        std::cout << "\n--- Ciclo MAS " << cycle << " ---" << std::endl;
        for (auto agent : agents) {
            agent->reasoningCycle();
        }
        usleep(100000);
    }

    for (auto agent : agents) delete agent;
    return 0;
}
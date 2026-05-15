#include <iostream>
#include <unistd.h>
#include "cppLibrary/include/bdi_core.hpp"
#include "generated_agent_plans.cpp"

int main() {
    std::cout << "--- Avvio Agente BDI (Transpiled) ---" << std::endl;

    // 1. Inizializza il motore dell'Agente
    bdi::Agent myAgent;

    // 2. Registra il piano generato dal transpiler (Plan_Static_Plan_0)
    myAgent.registerPlan(new Plan_Static_Plan_0());

    // 3. Setup della conoscenza iniziale (Belief Base)
    myAgent.getBeliefBase().add("alleato", {"mario"});

    // 4. Inseriamo l'evento che innesca il piano
    myAgent.postEvent(bdi::Event("+!", "allarme", {"mario", "stanza1"}));

    // 5. Eseguiamo il ciclo di ragionamento per alcuni passi
    for (int i = 1; i <= 5; ++i) {
        std::cout << "\n--- Step di Ragionamento " << i << " ---" << std::endl;
        myAgent.reasoningCycle();
        usleep(50000); 
    }

    std::cout << "\n--- Fine Simulazione ---" << std::endl;

    return 0;
}

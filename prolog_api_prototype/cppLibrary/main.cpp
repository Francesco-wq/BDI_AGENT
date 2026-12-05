#include <iostream>
#include <SWI-cpp2.h>
#include "Agent/Agent.h"
#include "Agent/Action/Action.h"
#include "Agent/Fact/Fact.h"
#include "Agent/PrologUtils/PrologUtils.h"

int main(int argc, char *argv[]) {
    PlEngine engine(argc, argv);
    std::vector<Belief> beliefs = {
        Belief("energia", "80", "", "true"),
        Belief("posizione", "cucina", "", "true")
    };

    std::vector<Plan> plans = {
        Plan("cucina", "", "", "true"),
        Plan("cucina", "", "", "(fact(b, _, mario, energia, [E], _, _), E > 50)")
    };

    Agent* agent = new Agent("mario", plans, beliefs);
    try {
        PlTermv pav_consult(1);
        (void)pav_consult[0].unify_term(PlTerm_atom("sistema.pl")); 
        (void)PlQuery("consult", pav_consult).next_solution();

        std::cout << "AGENTE CREATO :) \n";
        
        std::cout << "--- Test GetFactId su Belief ---" << std::endl;
        std::vector<int> b_ids = GetFactId(&beliefs[0], "mario", false);
        for(int id : b_ids) {
            std::cout << "Found Belief ID: " << id << std::endl;
        }

        std::cout << "Testing GetFactId on Plan 1..." << std::endl;
        std::vector<int> p_ids = GetFactId(&plans[1], "mario", true);
        for(int id : p_ids) {
            std::cout << "Found Plan ID: " << id << std::endl;
        }

    } catch (const PlException& ex) {
        std::cerr << "ERRORE PROLOG: " << ex.as_string() << std::endl;
    }

    delete agent;
    return 0;
}

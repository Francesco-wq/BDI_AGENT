#include "Agent.h"
#include <SWI-cpp2.h>
#include <string>
#include <vector>
#include <iostream>

Agent::Agent(std::string name, const std::vector<Belief>& beliefs, const std::vector<Plan>& plans, const std::vector<std::string>& goals) 
: name(name), beliefs(beliefs), plans(plans), intentions(goals) {
    //  Carico tutti i belief dell'agente dentro un'agente chiamato agentbelief:: 
    for(auto belief : this->beliefs) {
        for(auto b : belief.GetBelief()) {
            std::string fact = b;
            if (!fact.empty() && fact.back() == '.') {
                fact.pop_back();
            }
            std::cout << "Aggiungo belief: " << fact << std::endl; 
            PlCall(name+"belief:assertz(" + fact + ").");
        }
    }

    //  Carico il "belief", se così si può dire, del piano 
    for(auto plan : this->plans) {
        for(auto pl : plan.GetPlanBelief().GetBelief()) {
            std::string fact = pl;
            if (!fact.empty() && fact.back() == '.') {
                fact.pop_back();
            }
            PlCall(name+"plan:assertz(" + fact + ").");
        }
    }
}
#include "Agent.h"
#include <string>
#include <vector>

Agent::Agent(std::string name, std::vector<Belief> beliefs, std::vector<Plan> plans, std::vector<std::string> goals) 
: name(name), beliefs(beliefs), plans(plans) {
    //  Carico tutti i belief dell'agente dentro un'agente chiamato agentbelief:: 
    for(auto belief : this->beliefs) {
        for(auto b : belief.GetBelief()) {
            PlCall(name+"belief:assertz(" + b + ").");
        }
    }

    //  Carico il "belief", se così si può dire, del piano 
    //  le istruzioni e il corpo del piano non viene preso in 
    //  considerazione da Prolog e verrà gestito lato c++
    for(auto plans : this->plans) {
        for(auto pl : plans.GetPlanBelief().GetBelief()) {
            PlCall(name+"plan:assertz(" + pl + ").");
        }
    }
}
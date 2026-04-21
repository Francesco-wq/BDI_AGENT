#include "Belief.h"

Belief::Belief(std::string functor, std::string parameters, std::string rules, Annotation annotations):
    functor(functor), parameters(parameters), rules(rules), annotations(annotations) {}

bool Belief::Evaluate(std::vector<Belief> agentBelief){
    std::string AgentString = "";
    
    //  Crea la string dei belief e del context dell'agente. 
    //  Non so se bisogna mettere sempre questa parte per ogni valutazione 
    //  o se bisogna solo farlo una volta e poi lo si riesce sempre ad aggiornare
    for(auto &belief : agentBelief){ 
        AgentString += belief.GetRuleString() + "\n";
    }

    return true;
}

std::string Belief::GetRuleString(){
    //  Serve metodo per convertire le annotazioni in stringa per 
    //  poi aggiungerle al belief in modo da creare un belief valido 
    //  che valuti e mathci le annotazioni come fa in agentspeak
    std::string annotationsString = ""; 
    for(int i = 0; i < this->annotations.size(); i++){
        annotationsString += this->annotations[i] + ", ";
    }
    if(this->annotations.size() > 0){
        annotationsString = "[" + annotationsString + "]";
    }

    return this->functor + "(" + this->parameters + annotationsString + ")" + " :-" + this->rules;
}   
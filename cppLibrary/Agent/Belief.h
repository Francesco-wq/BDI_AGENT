#include <string>
#include <iostream>

class Belief {
    //  functor(args)[annots]:- rules.
    std::string functor;  
    std::string args;
    std::string annots;
    std::string rules;

public:
    static int id;

    Belief(std::string functor, std::string args, std::string annots, std::string rules) 
    :functor(functor), args(args), annots(annots), rules(rules) {Belief::id++;}

    //  Ritorna la funzione in formato prolog
    //  belief(ID, FUNCTOR, ARGS, ANNTS, RULES)
    std::string GetBeliefString(std::string agentName) const {
        // fact(TIPO_DI_FATTO, ID, NOME_AGENTE, NOME_BELIEF, ARGOMENTI, ANN, RULE)
        return "fact(b," + std::to_string(Belief::id) + ", " 
                         + agentName + ", "
                         + functor + ", " 
                         + "[" + args + "], " 
                         + "[" + annots + "], " 
                         + "(" + rules + ")).";
    }
};

int Belief::id = 0;
#include "Belief.h"
int Belief::nextId = 0;

Belief::Belief(std::string functor ,std::string args, std::vector<std::string> annotations, std::string rules) 
: functor(std::move(functor)), args(std::move(args)) {
    Belief::nextId++;
    this->vectorBeliefs.push_back("belief(" + std::to_string(Belief::nextId) + ", " + this->functor + "(" + this->args + ")) :- " + rules + ".");
    for(int i = 0; i<annotations.size(); i++){
        this->vectorBeliefs.push_back("annotations(" + std::to_string(Belief::nextId) + ", " + annotations[i] + ").");
    }
}

//  Utile per quando si vuole prendere il belief e valutarlo con 
//  un'evaluate nelle varie funzioni di agente
std::string Belief::GetPrologQuery() {
    std::string str = "";
    for(auto b : this->vectorBeliefs) str += b + "," ;
    str.pop_back(); // elimina e rimuove l'ultima virgola 
    return str;
}
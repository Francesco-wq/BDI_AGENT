#include "Belief.h"

Belief::Belief(std::string functor ,std::string args, std::vector<std::string> annotations, std::string rules) {
    Belief::nextId++;
    this->vectorBeliefs.push_back("belief(" + std::to_string(Belief::nextId) + ", " + functor + "(" + args + ")) :- " + rules + ".");
    for(int i = 0; i<annotations.size(); i++){
        this->vectorBeliefs.push_back("annotations(" + std::to_string(Belief::nextId) + ", " + annotations[i] + ").");
    }
}
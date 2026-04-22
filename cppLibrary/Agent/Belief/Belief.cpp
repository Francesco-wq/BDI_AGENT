#include "Belief.h"

Belief::Belief(std::string functor ,std::string args, std::vector<std::string> annotations, std::string rules) {
    Belief::next_id++;
    this->prologBelief = "belief(" + std::to_string(Belief::next_id) + ", " + functor + "(" + args + ")) :- " + rules + ".";
    for(int i = 0; i<annotations.size(); i++){
        this->prologBelief += "annotations(" + std::to_string(Belief::next_id) + ", " + annotations[i] + ").";
    }
}
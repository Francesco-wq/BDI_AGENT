#include "Belief.h"

Belief::Belief(std::string functor, std::string terms, std::string annotations, std::string rules) {
    this->beliefString = functor;
    this->beliefString += "(" + terms + ;
    this->beliefString += " :- " + rules + ".";
}
   
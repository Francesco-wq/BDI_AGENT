#pragma once
#include <SWI-cpp2.h>

#include <vector>
#include <string>

class Belief {
public:
    // Il costruttore memorizza sia i fatti Prolog che i componenti per generare la Query
    Belief(std::string functor, std::string args, std::vector<std::string> annotations = {}, std::string rules = ""); 
    
    // Ritorna la stringa dei fatti (usata per caricare la KB)
    std::vector<std::string> GetBelief() const { return this->vectorBeliefs; } 

    // Ritorna la stringa della Query (usata per l'Evaluate)
    // Esempio: belief(ID, p(1)), annotations(ID, a)
    std::string GetPrologQuery();
    bool operator==(const Belief& other) const {
        return vectorBeliefs == other.vectorBeliefs;
    }

    ~Belief() {}

private:
    // Componenti necessari per ricostruire la query in Evaluate
    std::string functor;
    std::string args;
    //  Non è che contiene tutti i belief o almeno, 
    //  contiene un solo belief che viene suddiviso in vari 
    //  belief, uno per ogni annotazione del belief iniziale
    std::vector<std::string> vectorBeliefs;

    static int nextId;
};
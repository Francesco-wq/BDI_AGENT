#pragma once 
#include <cstddef>
#include <vector>
#include "../Belief/Visitor.h"
#include "../Belief/EvalVisitor.h"

class Instruction{
public:
    virtual void Execute() = 0;
    virtual ~Instruction() = default;
};

class Plan{
public:
    // Il piano ha delle azioni da eseguire, dei criteri
    Plan(std::vector<Instruction> Instructions, Node* context) : Instructions(Instructions), context(context) {}
    ~Plan() = default;

    bool EvaluateContext(std::vector<Belief> agentBelief) {
        EvalVisitor eval(agentBelief);   
        return std::any_cast<bool>(context->accept(eval));
    }

    // Esesgue sempre l'instruzione è presente all'indirizzo
    // corrispondente a instructionCounter
    void ExecuteActions() {
        if(this->instructionCounter < this->Instructions.size()) {
            this->Instructions.at(this->instructionCounter).Execute();
            this->instructionCounter++;
        }
    }

private:
    std::vector<Instruction> Instructions;   //  la lista di azioni presenti all'interno del piano
    Node* context;                           //  il contesto del piano che deve essere soddisfatto per poter eseguire il piano
    int   instructionCounter;                //  il numero di istruzioni presenti all'interno del piano
};

// Istruzione creata per aggiungere un belief 
// all'interno della lista 
class AddBelief : Instruction {
public:
    AddBelief(Belief b, std::vector<Belief> &agentBelief)
    : belief(b), agentBelief(agentBelief) {}
    
    void Execute() {    
        this->agentBelief.push_back(this->belief);
    }

private:
    Belief belief;
    std::vector<Belief> agentBelief;
};

// Istruzione creata per rimuovere un belief 
// dalla lista dei belief nell'agente
class RemoveBelief : Instruction {
public:
    RemoveBelief(Belief b, std::vector<Belief> &agentBelief):
    belief(b), agentBelief(agentBelief) {}

    void Execute() {
        for(size_t i = 0; i < this->agentBelief.size(); i++) {
            std::map<std::string, MemItem> memory;
            if(this->agentBelief.at(i).Match(this->belief.GetTerms(), this->belief.GetAnnotations(), this->belief.GetName(), memory)) 
                this->agentBelief.erase(this->agentBelief.begin()+i);
        }
    }
private:
    Belief belief;
    std::vector<Belief> agentBelief;
};

class AddPlan : Instruction {
public: 
    AddPlan(Plan p, std::vector<Plan> &agentPlan):
    plan(p), agentPlans(agentPlan) {}

    void Execute() {
        this->agentPlans.push_back(this->plan);
    }
private:
    Plan plan;
    std::vector<Plan> agentPlans;
};

class DelPlan : Instruction {
public:
    DelPlan(Plan p, std::vector<Plan> &agentPlan): 
    plan(p), agentPlans(agentPlan){}

    //  Non so se in questo caso si debbano eliminare tutti
    //  i piani presenti all'interno dell'agente con il 
    //  nome del piano passato o se si fa una delete 
    //  più pratica devo controllare
    void Execute() {
        
    }
private:
    Plan plan;
    std::vector<Plan> agentPlans;

};
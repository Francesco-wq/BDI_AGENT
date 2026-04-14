#pragma once 
#include <cstddef>
#include <cwchar>
#include <memory>
#include <vector>
#include "../Belief/Visitor.h"
#include "../Belief/EvalVisitor.h"
#include "../Event/Event.h"

//  Instruction è la classe base per tutte le istruzioni
//  dentro la classe stessa di instruction viene anche passata 
//  la pila di eventi presenti all'interno dell'agente
class Instruction{
public:
    Instruction(std::vector<Event> &event) : event(std::move(event)) {}
    virtual void Execute() = 0;
    virtual ~Instruction() = default;
    std::vector<Event> GetEvent() const { return event; }
private:
    std::vector<Event> event;
};

class Plan{
public:
    // Il piano ha delle azioni da eseguire, dei criteri
    Plan(std::vector<std::unique_ptr<Instruction>> Instructions, std::shared_ptr<Node> context);
    
    // Avoid accidental copies due to unique_ptr
    Plan(const Plan&) = delete; 
    Plan& operator=(const Plan&) = delete;
    Plan(Plan&&) = default;
    Plan& operator=(Plan&&) = default;
    ~Plan() = default;
    bool EvaluateContext(const std::vector<Belief> &agentBelief);

    // Esesgue sempre l'instruzione è presente all'indirizzo
    // corrispondente a instructionCounter
    void ExecuteActions();

    bool operator==(const Plan& other) const {
        return this->context == other.context && this->Instructions == other.Instructions;
    }
private:
    //  la lista di azioni presenti all'interno del piano
    std::vector<std::unique_ptr<Instruction>> Instructions;   
    //  il contesto del piano che deve essere soddisfatto per poter eseguire il piano
    std::shared_ptr<Node> context;                           
    //  il numero di istruzioni presenti all'interno del piano
    size_t instructionCounter;                
};

// Istruzione creata per aggiungere un belief 
// all'interno della lista, questo AddBelief può 
// essere visto come un AddBeleif low priority 
// perchè il belief viene aggiunto alla fine della lista
class AddBelief : public Instruction {
public:
    AddBelief(std::vector<Event> &event, Belief b, std::vector<Belief> &agentBelief);
    void Execute() override;

private:
    Belief belief;
    std::vector<Belief> &agentBelief;
};

// Istruzione creata per aggiungere un belief 
// all'interno della lista, questo AddBelief può 
// essere visto come un AddBeleif high priority 
// perchè il belief viene aggiunto all'inizio della lista
class AddBeliefHighPriority : public Instruction {
public:
    AddBeliefHighPriority(std::vector<Event> &event, Belief b, std::vector<Belief> &agentBelief);
    void Execute() override;

private:
    Belief belief;
    std::vector<Belief> &agentBelief;
};

// Istruzione creata per rimuovere un belief 
// dalla lista dei belief nell'agente
class RemoveBelief : public Instruction {
public:
    RemoveBelief(std::vector<Event> &event, Belief b, std::vector<Belief> &agentBelief);
    void Execute() override;
private:
    Belief belief;
    std::vector<Belief> &agentBelief;
};

// Istruzione create per aggiungere un 
// paino all'interno del proprio agente
class AddPlan : public Instruction {
public: 
    AddPlan(std::vector<Event> &event, Plan p, std::vector<Plan> &agentPlan);
    void Execute() override;
private:
    Plan plan;
    std::vector<Plan> &agentPlans;
};

// Istruzione per rimuovere un piano dalla 
// lista dei piani dell'agente
class DelPlan : public Instruction {
public:
    DelPlan(std::vector<Event> &event, Plan p, std::vector<Plan> &agentPlan);
    void Execute() override;
private:
    Plan plan;
    std::vector<Plan> &agentPlans;
};

// Istruzione per verificare se un determinato 
// Belief è presente all'interno della lista 
// di belief dell'agente 
// ?belief <-- istruzione
class TestBelief : public Instruction {
public:
    TestBelief(std::vector<Event> &event, Belief b, std::vector<Belief> &agentBelief);
    void Execute() override;
    bool GetResult() const;
private:
    Belief belief;
    std::vector<Belief> &agentBelief;
    bool result;
};


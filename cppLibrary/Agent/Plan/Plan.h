#pragma once 
#include <cstddef>
#include <memory>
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
    Plan(std::vector<std::unique_ptr<Instruction>> Instructions, std::shared_ptr<Node> context);
    
    Plan(const Plan&) = delete; // Avoid accidental copies due to unique_ptr
    Plan& operator=(const Plan&) = delete;
    Plan(Plan&&) = default;
    Plan& operator=(Plan&&) = default;
    ~Plan() = default;

    bool EvaluateContext(const std::vector<Belief> &agentBelief);

    // Esesgue sempre l'instruzione è presente all'indirizzo
    // corrispondente a instructionCounter
    void ExecuteActions();

private:
    std::vector<std::unique_ptr<Instruction>> Instructions;   //  la lista di azioni presenti all'interno del piano
    std::shared_ptr<Node> context;                           //  il contesto del piano che deve essere soddisfatto per poter eseguire il piano
    size_t instructionCounter;                //  il numero di istruzioni presenti all'interno del piano
};

// Istruzione creata per aggiungere un belief 
// all'interno della lista 
class AddBelief : public Instruction {
public:
    AddBelief(Belief b, std::vector<Belief> &agentBelief);
    void Execute() override;

private:
    Belief belief;
    std::vector<Belief> &agentBelief;
};

// Istruzione creata per rimuovere un belief 
// dalla lista dei belief nell'agente
class RemoveBelief : public Instruction {
public:
    RemoveBelief(Belief b, std::vector<Belief> &agentBelief);
    void Execute() override;
private:
    Belief belief;
    std::vector<Belief> &agentBelief;
};

class AddPlan : public Instruction {
public: 
    AddPlan(Plan p, std::vector<Plan> &agentPlan);
    void Execute() override;
private:
    Plan plan;
    std::vector<Plan> &agentPlans;
};

class DelPlan : public Instruction {
public:
    DelPlan(Plan p, std::vector<Plan> &agentPlan);
    void Execute() override;
private:
    Plan plan;
    std::vector<Plan> &agentPlans;

};

class TestBelief : public Instruction {
public:
    TestBelief(Belief b, std::vector<Belief> &agentBelief);
    void Execute() override;
    bool GetResult() const;
private:
    Belief belief;
    std::vector<Belief> &agentBelief;
    bool result;
};
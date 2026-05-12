#pragma once
#include <string>
#include <SWI-cpp2.h>

class Agent; 
class Fact;  
class Plan;  
class Event; 

class Action {
public:
    Action(Agent *agente) : agente(agente) {}
    virtual std::shared_ptr<Event> Execute() = 0;
    Agent *GetAgent() const { return agente; }
protected:
    Agent *agente;
};

/// +belief
/// +plan
class AddFact : public Action {
public:
    AddFact(Agent *agente, Fact* fact) : Action(agente), fact(fact) {}
    std::shared_ptr<Event> Execute();
private:
    Fact* fact;
};

/// -belief
/// -plan
class DelFact : public Action {
public:
    DelFact(Agent *agente, Fact* fact) : Action(agente), fact(fact){}
    std::shared_ptr<Event> Execute();
private:
    Fact* fact;
};

/// !goal
class AddGoal : public Action {
public:
    AddGoal(Agent *agente, Plan* plan) : Action(agente) {}
    std::shared_ptr<Event> Execute();
private:
    Plan* plan;
};

/// -goal
class DelGoal : public Action {
public:
    DelGoal(Agent *agente, Plan* plan) : Action(agente) {}
    std::shared_ptr<Event> Execute();
private:
    Plan* plan;
};

/// ?goal
class TestGoal : public Action {
public:
    TestGoal(Agent *agente) : Action(agente) {}
    std::shared_ptr<Event> Execute();
};

/// esempio: 
/// .print(hello);
class ExcIntAction : public Action {
public:
    ExcIntAction(Agent *agente) : Action(agente) {}
    std::shared_ptr<Event> Execute();
};

/// esempio: 
/// action(eat);
class ExcExtAction : public Action {
public:
    ExcExtAction(Agent *agente) : Action(agente) {}
    std::shared_ptr<Event> Execute();
};
#include <string>
#include <iostream>
#include "../Action/Action.h"

extern int ID;

class Fact {
public:
    Fact(std::string functor, std::string args, std::string annots, std::string rules) 
    :functor(functor), args(args), annots(annots), rules(rules) {this->id = ID++;}

    virtual std::string GetFactString(std::string agentName) const = 0;

    std::string GetFunctor() const { return this->functor; }
    std::string GetArgs() const { return this->args; }
    std::string GetAnnots() const { return this->annots; }
    std::string GetRules() const { return this->rules; }
    int GetID() const { return this->id; }

protected:
    //  functor(args)[annots]:- rules.
    std::string functor;  
    std::string args;
    std::string annots;
    std::string rules;
    int id;
};

class Belief : public Fact {

public:
    Belief(std::string functor, std::string args, std::string annots, std::string rules) 
    :Fact(functor, args, annots, rules) {}
    std::string GetFactString(std::string agentName) const;
};

class Plan : public Fact {

public:
    Plan(std::string functor, std::string args, std::string annots, std::string rules) 
    :Fact(functor, args, annots, rules) {}

    std::string GetFactString(std::string agentName) const;
    std::shared_ptr<Event> ExecuteAction();
    bool End() const;

private:
    std::vector<std::shared_ptr<Action>> actions;
    int actionPointer = 0;
};
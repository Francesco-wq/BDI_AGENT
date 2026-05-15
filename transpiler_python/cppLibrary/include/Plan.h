#ifndef PLAN_H
#define PLAN_H

#include <string>
#include <vector>

class Agent; // Forward declaration

// Forward declaration di un'azione astratta (potrebbe essere un print, un sub-goal, ecc.)
class Action {
public:
    virtual ~Action() = default;
    virtual void execute(Agent* agent) = 0;
};

class PrintAction : public Action {
    std::string text;
public:
    PrintAction(const std::string& t) : text(t) {}
    void execute(Agent* agent) override;
};

class Plan {
public:
    std::string id;
    std::string triggering_event; // Es: "+!saluta(X)"
    std::string context;          // Es: "amico(X)"
    std::vector<Action*> body;    // Le azioni da eseguire

    Plan(const std::string& i, const std::string& trigger, const std::string& ctx) 
        : id(i), triggering_event(trigger), context(ctx) {}
    
    ~Plan() {
        for(auto a : body) delete a;
    }
    
    void addAction(Action* action) {
        body.push_back(action);
    }
};

#endif // PLAN_H

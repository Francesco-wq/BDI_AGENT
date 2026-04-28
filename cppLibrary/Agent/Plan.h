#include <string>
#include <iostream>
#include <vector>
#include "Action.h"

class Plan {
    std::string trigger;
    std::string args;
    std::string annots;
    std::string context;
    int actionPointer = 0; 

    //  Devo ancora definire bene cosa è un'azione 
    //  e come dovrebbe funzionare
    std::vector<Action> actions;

public:
    static int id;
    
    Plan(std::string trigger, std::string args, std::string annots, std::string context, std::vector<Action> actions)
    :trigger(trigger), args(args), annots(annots), context(context), actions(actions) {}

    std::string GetPlanString() const {
        return "plan(" + std::to_string(Plan::id) + ", " 
                         + trigger + ", " 
                         + args + ", " 
                         + annots + ", " 
                         + context + 
                    ")";
    }

    void ExecuteAction() {
        if(this->actionPointer < this->actions.size()) {
            this->actions[this->actionPointer].Execute();
            this->actionPointer++;
        }
    }

    bool End() {
        return this->actionPointer == this->actions.size();
    }
};

int Plan::id = 0;
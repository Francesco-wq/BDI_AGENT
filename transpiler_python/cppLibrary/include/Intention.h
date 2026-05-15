#ifndef INTENTION_H
#define INTENTION_H

#include "Plan.h"
#include <vector>

class Intention {
public:
    Plan* current_plan;
    int current_step;

    Intention(Plan* p) : current_plan(p), current_step(0) {}

    // Ritorna true se l'intenzione è completata
    bool isFinished() const {
        return current_step >= current_plan->body.size();
    }

    void executeNextStep(Agent* agent) {
        if (!isFinished()) {
            current_plan->body[current_step]->execute(agent);
            current_step++;
        }
    }
};

#endif // INTENTION_H

#include "../Instruction.h"
#include "../../Event/Event.h"
#include <vector>

class AddBelief : Instruction {
public:
    AddBelief(std::vector<Event> &event, std::vector<Belief> &belief) : Instruction(event, belief) {}
    void Execute() override {
        
    }
    ~AddBelief() override = default;
    const std::vector<Event>& GetEvent() const { return agentEvents; }
    const std::vector<Belief>& GetBeliefs() const { return agentBeliefs; }
private:
    std::vector<Event> agentEvents;
    std::vector<Belief> agentBeliefs;

};
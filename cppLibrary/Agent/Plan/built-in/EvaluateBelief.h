#include "../Instruction.h"
#include "../../Belief/Belief.h"
#include "../../Event/Event.h"
#include <vector>
#include <string>

class EvaluateBelief : Instruction {
public:
    EvaluateBelief(std::vector<Event> &event, std::vector<Belief> &agentBelief, std::string agentName, Belief belief)
    : Instruction(event, agentBelief), belief(std::move(belief)), agentName(std::move(agentName)) {}
    void Execute() override {
        PlQuery q(this->belief.GetPrologQuery()); 
        this->result = false;
        while(q.next_solution() ) {
            this->result = true;    
        }
    }
    ~EvaluateBelief() override = default;
    const std::vector<Event>& GetEvent() const { return agentEvents; }
    const bool& GetResult() const { return result; }

private: 
    Belief belief;
    std::vector<std::string> agentBelief;
    std::vector<Event> agentEvents;
    std::string agentName;
    bool result = false;
};
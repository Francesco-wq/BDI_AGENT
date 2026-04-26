#pragma once
#include <vector>
#include <memory>
#include "../Event/Event.h"
#include "../Belief/Belief.h"

// Tutti i tipi di Istruzioni che possono essere presenti 
// all'interno di un piano in AgentSpeak 
// -> simbolo: azione       | azione esterna
// -> simbolo: .azione      | azione interna da implementare: .print .send .broadcast .myname .member [.wait(sc) (opt.)] 
// -> simbolo: !            | creazione di un subgoal
// -> simbolo: !!           | fork di un intenzione (opzionale)
// -> simbolo: ?            | test belief
// -> simbolo: +            | aggiunta di un belief
// -> simbolo: -            | rimozione di un belief
// -> simbolo: -+           | update di un belief
// -> simbolo: +>           | aggiunta di un beleif prioritario
class Instruction {
public:
    Instruction(std::vector<Event> &event, std::vector<Belief> &belief) : agentEvents(std::move(event)), agentBeliefs(std::move(belief)) {
        this->Execute();
    }
    virtual void Execute() = 0;
    virtual ~Instruction() = default;
    const std::vector<Event>& GetEvent() const { return agentEvents; }
    const std::vector<Belief>& GetBeliefs() const { return agentBeliefs; }

protected:
    std::vector<Event> agentEvents;
    std::vector<Belief> agentBeliefs;
};

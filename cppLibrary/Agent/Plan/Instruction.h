#pragma once
#include <vector>
#include <memory>
#include "../Event/Event.h"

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
    Instruction(std::vector<Event> &event) : event(std::move(event)) {}
    virtual void Execute() = 0;
    virtual ~Instruction() = default;
    const std::vector<Event>& GetEvent() const { return event; }

protected:
    std::vector<Event> event;
};

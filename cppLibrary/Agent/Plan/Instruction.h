#pragma once
#include <vector>
#include <memory>
#include "../Event/Event.h"

class Instruction {
public:
    Instruction(std::vector<Event> &event) : event(std::move(event)) {}
    virtual void Execute() = 0;
    virtual ~Instruction() = default;
    const std::vector<Event>& GetEvent() const { return event; }

protected:
    std::vector<Event> event;
};

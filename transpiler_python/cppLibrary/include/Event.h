#ifndef EVENT_H
#define EVENT_H

#include <string>
#include <memory>

class Event {
public:
    enum class Type {
        ADD_BELIEF,
        REMOVE_BELIEF,
        ADD_GOAL
    };

    Type type;
    std::string content; // Es: "+!saluta(mario)" o "pioggia(oggi)"

    Event(Type t, const std::string& c) : type(t), content(c) {}
    virtual ~Event() = default;
};

#endif // EVENT_H

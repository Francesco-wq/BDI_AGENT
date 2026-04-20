#pragma once
#include "../Core/Types.h"
#include <memory>

class UNIFY {
public:
    std::shared_ptr<Node> left;
    std::shared_ptr<Node> right;
    UNIFY(std::shared_ptr<Node> left, std::shared_ptr<Node> right)
        : left(std::move(left)), right(std::move(right)) {}
};

class FINDALL {
public:
    std::shared_ptr<Node> term;    // X
    std::shared_ptr<Node> goal;    // G
    std::shared_ptr<Node> result;  // L
    FINDALL(std::shared_ptr<Node> term, std::shared_ptr<Node> goal, std::shared_ptr<Node> result)
        : term(std::move(term)), goal(std::move(goal)), result(std::move(result)) {}
};

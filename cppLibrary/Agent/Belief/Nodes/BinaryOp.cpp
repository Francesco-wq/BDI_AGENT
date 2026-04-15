#include "BinaryOp.h"

BinaryOp::BinaryOp(std::shared_ptr<Node> left, std::shared_ptr<Node> right) 
    : left(std::move(left)), right(std::move(right)) {}

#include "UnaryOp.h"

UnaryOp::UnaryOp(std::shared_ptr<Node> operand) : operand(std::move(operand)) {}

NOT::NOT(std::shared_ptr<Node> operand) : UnaryOp(std::move(operand)) {}

EXIST::EXIST(std::shared_ptr<Node> operand) : UnaryOp(std::move(operand)) {}

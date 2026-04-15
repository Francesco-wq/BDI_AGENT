#pragma once
#include "../Core/Types.h"
#include <memory>

class UnaryOp {
public:
  std::shared_ptr<Node> operand;
  UnaryOp(std::shared_ptr<Node> operand);
};

class NOT : public UnaryOp {
public:
  NOT(std::shared_ptr<Node> operand);
};

class EXIST : public UnaryOp {
public:
  EXIST(std::shared_ptr<Node> operand);
};

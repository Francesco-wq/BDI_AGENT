#pragma once
#include <string>

template <typename T> 
class CostantNode {
public:
  CostantNode(T val) : value(val) {}
  T GetValue() const { return this->value; }

private:
  T value;
};

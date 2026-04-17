#pragma once
#include "../Core/Types.h"
#include <memory>

class BinaryOp {
public:
  std::shared_ptr<Node> left;
  std::shared_ptr<Node> right;
  BinaryOp(std::shared_ptr<Node> left, std::shared_ptr<Node> right);
};

//  Tutti gli operatori logici e aritmetici
//  binari che dovrebbero essere presente nelle 
//  regole di un belief. 
//  using BinaryOp::BinaryOp; serve per ereditare il costruttore
//  in modo tale da non doverlo riscrevere per ogni classe
class AND : public BinaryOp { public: using BinaryOp::BinaryOp; };
class OR  : public BinaryOp { public: using BinaryOp::BinaryOp; };
class SUM : public BinaryOp { public: using BinaryOp::BinaryOp; };
class SUB : public BinaryOp { public: using BinaryOp::BinaryOp; };
class MUL : public BinaryOp { public: using BinaryOp::BinaryOp; };
class DIV : public BinaryOp { public: using BinaryOp::BinaryOp; };
class EQ  : public BinaryOp { public: using BinaryOp::BinaryOp; };
class NEQ : public BinaryOp { public: using BinaryOp::BinaryOp; };
class GT  : public BinaryOp { public: using BinaryOp::BinaryOp; };
class LT  : public BinaryOp { public: using BinaryOp::BinaryOp; };
class GE  : public BinaryOp { public: using BinaryOp::BinaryOp; };
class LE  : public BinaryOp { public: using BinaryOp::BinaryOp; };

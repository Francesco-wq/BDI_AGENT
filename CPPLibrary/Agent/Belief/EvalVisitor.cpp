#pragma once
#include "Visitor.h"
#include <any>
#include <map>
#include <string>
#include <vector>

class Belief;

class EvalVisitor : public Visitor {

  //  Memoria del visitor in cui salvo tutte le variabili
  //  presenti dentro lo "scope" (in realtà per scope intendo) 
  std::map<std::string, MemItem> internalMemory;
  
  //  Memoria che viene passata ai vari belief interni 
  //  della rule del belief selezionato, così nel caso
  //  in cui venisse inizializzata o messa una variabile 
  //  a quel livello può essere utilizzata amche dai vari 
  //  livelli successivi
  std::map<std::string, MemItem> &memory;

  //  Serve semplicemete per prendere i vari Belief
  //  esistenti dentro l'agente che sta chiamando 
  //  la funzione Evaluate. 
  //  Serve per dare del contesto
  std::vector<Belief> agentBelief;

public:

  //  Per la prima che viene chiamato EvalVisitor
  EvalVisitor(std::vector<Belief> agentBelief = {}) 
  : agentBelief(agentBelief), memory(internalMemory) {}

  // Costruttore con bindings iniziali (per contesti annidati)
  EvalVisitor(std::vector<Belief> agentBelief, std::map<std::string, MemItem> &externalMemory) 
  : agentBelief(agentBelief), memory(externalMemory) {}

  //  Ritorna il valore del Nodo quando si arriva ad una costante
  std::any Visit(CostantNode<int> &node)        override { return node.GetValue(); }
  std::any Visit(CostantNode<double> &node)     override { return node.GetValue(); }
  std::any Visit(CostantNode<std::string> &node) override { 
    //  Semplicemente controllo se la stringa presente 
    //  è effettivamente una variabile derivata da un
    //  o da altri variabili pre definite.
    //  In tal caso ritorno il valore della variabile 
    //  presente in memoria, sennò ritorno semplicemente 
    //  il valore del nodo
    if(this->memory.count(node.GetValue())) {
      MemItem item = this->memory[node.GetValue()];
      if (item.GetType() == INT) {
          try { return std::stoi(item.GetValue()); } catch (...) { return item.GetValue(); }
      }
      if (item.GetType() == FLOAT) {
          try { return std::stod(item.GetValue()); } catch (...) { return item.GetValue(); }
      }
      return item.GetValue();
    }
    return node.GetValue(); 
  }

  //  Se si prende un belief fa la valutazione del belief
  std::any Visit(Belief &node)        override { return node.Evaluate(this->agentBelief, this->memory); }
  std::any Visit(UnaryOp &node)       override { return {}; }
  std::any Visit(BinaryOp &node)      override { return {}; }
  std::any Visit(NOT &node)           override { return !std::any_cast<bool>(node.operand->accept(*this)); }
  std::any Visit(AND &node)           override { return std::any_cast<bool>(node.left->accept(*this)) && std::any_cast<bool>(node.right->accept(*this)); }
  std::any Visit(OR &node)            override { return std::any_cast<bool>(node.left->accept(*this)) || std::any_cast<bool>(node.right->accept(*this)); }
  std::any Visit(SUM &node)           override { return std::any_cast<int>(node.left->accept(*this)) + std::any_cast<int>(node.right->accept(*this)); }
  std::any Visit(SUB &node)           override { return std::any_cast<int>(node.left->accept(*this)) - std::any_cast<int>(node.right->accept(*this)); }
  std::any Visit(MUL &node)           override { return std::any_cast<int>(node.left->accept(*this)) * std::any_cast<int>(node.right->accept(*this)); }
  std::any Visit(DIV &node)           override { return std::any_cast<int>(node.left->accept(*this)) / std::any_cast<int>(node.right->accept(*this)); }

  std::any Visit(EQ &node) override {
    auto left = node.left->accept(*this);
    auto right = node.right->accept(*this);
    if (left.type() == typeid(int) && right.type() == typeid(int))                 return std::any_cast<int>(left) == std::any_cast<int>(right);
    if (left.type() == typeid(std::string) && right.type() == typeid(std::string)) return std::any_cast<std::string>(left) == std::any_cast<std::string>(right);
    if (left.type() == typeid(double) && right.type() == typeid(double))           return std::any_cast<double>(left) == std::any_cast<double>(right);
    return false;
  }

  std::any Visit(NEQ &node) override {
    auto left = node.left->accept(*this);
    auto right = node.right->accept(*this);
    if (left.type() == typeid(int) && right.type() == typeid(int))                 return std::any_cast<int>(left) != std::any_cast<int>(right);
    if (left.type() == typeid(std::string) && right.type() == typeid(std::string)) return std::any_cast<std::string>(left) != std::any_cast<std::string>(right);
    if (left.type() == typeid(double) && right.type() == typeid(double))           return std::any_cast<double>(left) != std::any_cast<double>(right);
    return true;
  }

  std::any Visit(GT &node) override {
    auto left = node.left->accept(*this);
    auto right = node.right->accept(*this);
    if (left.type() == typeid(int) && right.type() == typeid(int)) return std::any_cast<int>(left) > std::any_cast<int>(right);
    return false;
  }

  std::any Visit(LT &node) override {
    auto left = node.left->accept(*this);
    auto right = node.right->accept(*this);
    if (left.type() == typeid(int) && right.type() == typeid(int))
      return std::any_cast<int>(left) < std::any_cast<int>(right);
    return false;
  }

  std::any Visit(GE &node) override {
    auto left = node.left->accept(*this);
    auto right = node.right->accept(*this);
    if (left.type() == typeid(int) && right.type() == typeid(int)) return std::any_cast<int>(left) >= std::any_cast<int>(right);
    return false;
  }

  std::any Visit(LE &node) override {
    auto left = node.left->accept(*this);
    auto right = node.right->accept(*this);
    if (left.type() == typeid(int) && right.type() == typeid(int))  return std::any_cast<int>(left) <= std::any_cast<int>(right);
    return false;
  }
};
#pragma once
#include "../Core/Types.h"
#include "../Nodes/Node.h"
#include <any>
#include <map>
#include <string>
#include <vector>

#include <functional>

class EvalVisitor {
  std::map<std::string, MemItem> internalMemory;
  std::map<std::string, MemItem> &memory;
  const std::vector<Belief> &agentBelief;
  
  // Callback per il backtracking: viene chiamata ogni volta che viene trovata una soluzione (unificazione)
  // Se ritorna true, la ricerca può fermarsi (opzionale, per ora la usiamo per not e findall)
  std::function<void(const std::map<std::string, MemItem>&)> on_success;

public:
  EvalVisitor(const std::vector<Belief> &agentBelief);
  EvalVisitor(const std::vector<Belief> &agentBelief, std::map<std::string, MemItem> &externalMemory);
  
  // Imposta il callback per le soluzioni
  void SetCallback(std::function<void(const std::map<std::string, MemItem>&)> cb) { on_success = cb; }

  std::any operator()(CostantNode<int> &node)         { return node.GetValue(); }
  std::any operator()(CostantNode<double> &node)      { return node.GetValue(); }
  std::any operator()(CostantNode<std::string> &node);

  std::any operator()(Belief &node);
  std::any operator()(NOT &node);
  std::any operator()(EXIST &node);
  std::any operator()(AND &node);
  std::any operator()(OR &node);
  std::any operator()(SUM &node);
  std::any operator()(SUB &node);
  std::any operator()(MUL &node);
  std::any operator()(DIV &node);
  std::any operator()(EQ &node);
  std::any operator()(NEQ &node);
  std::any operator()(GT &node);
  std::any operator()(LT &node);
  std::any operator()(GE &node);
  std::any operator()(LE &node);
  std::any operator()(UNIFY &node);
  std::any operator()(FINDALL &node);
};

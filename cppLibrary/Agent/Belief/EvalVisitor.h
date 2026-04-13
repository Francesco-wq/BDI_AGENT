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
  const std::vector<Belief> &agentBelief;

public:

  //  Per la prima che viene chiamato EvalVisitor
  EvalVisitor(const std::vector<Belief> &agentBelief) 
  : agentBelief(agentBelief), memory(internalMemory) {}

  // Costruttore con bindings iniziali (per contesti annidati)
  EvalVisitor(const std::vector<Belief> &agentBelief, std::map<std::string, MemItem> &externalMemory) 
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
      return this->memory[node.GetValue()];
    }
    return node.GetValue(); 
  }

  //  Se si prende un belief fa la valutazione del belief
  std::any Visit(Belief &node)        override;
  std::any Visit(UnaryOp &node)       override;
  std::any Visit(BinaryOp &node)      override;
  std::any Visit(NOT &node)           override;
  std::any Visit(AND &node)           override;
  std::any Visit(OR &node)            override;
  std::any Visit(SUM &node)           override;
  std::any Visit(SUB &node)           override;
  std::any Visit(MUL &node)           override;
  std::any Visit(DIV &node)           override;
  std::any Visit(EQ &node)            override;
  std::any Visit(NEQ &node)           override;
  std::any Visit(GT &node)            override;
  std::any Visit(LT &node)            override;
  std::any Visit(GE &node)            override;
  std::any Visit(LE &node)            override;
};

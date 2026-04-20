#pragma once
#include "../Core/Types.h"
#include "../Core/Term.h"
#include "../Core/Annotation.h"
#include <string>
#include <vector>
#include <map>
#include <memory>

//  Classe che serve per rappresentare i vari Belief all'interno del 
//  programma.
//  Un belief è composto da quattro parti: 
//  nome(Termini)[Annotazioni] :- Regole 
//  Esempi di Belief:
//  prova(X, Y)[A]
//  prova :- regole
//  prova(X, Y)[A] :- regole
//  prova(_, Y)[_, _]
//  ----------------------------------------------------------------
//  Difatti si è pensato di dividere concettualmente il Belief 
//  in quattro parti: 
//  std::string name(std::vector<Term> terms) [std::vector<Annotations>annotations] Node* rules;
//  Queste quattro parti verranno inserite come attributi privati nel Belief

//// RINOMINAZIONE
/// Belief = Atomo
/// Termine 
/// 
//  Nella parte di Evaluate di un possibile beleif runnato 
//  da prolog e non da sottostrutture devo andare a fare una chiamata
//  che chiama una API di prolog per valutarne la correttezza

#include <functional>

class Belief {
public:
  Belief(std::string name, std::vector<Term> terms = {}, std::vector<Annotation> annotations = {}, std::shared_ptr<Node> rule = nullptr);
  
  bool Evaluate(const std::vector<Belief> &agentBelief, std::map<std::string, MemItem> &memory, std::function<void(const std::map<std::string, MemItem>&)> on_success = nullptr);

  std::string             GetName()        const { return this->name; }
  const std::vector<Term>&       GetTerms()       const { return this->terms; }
  const std::vector<Annotation>& GetAnnotations() const { return this->annotations;}
  bool                    HasRule()        const { return (bool)this->rule; }
  std::shared_ptr<Node>   GetRule()         const { return this->rule; }

private:
  std::string name; // <- da modificare un functName
  std::shared_ptr<Node> rule;
  std::vector<Term> terms; // <- argomenti 
  std::vector<Annotation> annotations; // <- 
};

#pragma once
#include "EvalVisitor.h"
#include "Visitor.h"

//  Passo alla funzione Match una lista di parametri
//  e il nome del belief
bool Belief::Match(const std::vector<Term> &queryTerms, const std::vector<Annotation> &queryAnnotations, std::string queryName, std::map<std::string, MemItem> &memory) {
  //  Nella funzione Match si sta facendo il Match tra il
  //  Belief presente e quello passato. 
  //  Nel caso delle annotazioni il belief cerca un'altro 
  //  belief che abbia un numero maggiore o ugule di annotazioni
  //  questo perchè per poter fare il match serve che siano un
  //  sottoinsieme
  if (this->name != queryName || queryTerms.size() != this->terms.size() || this->annotations.size() <= queryAnnotations.size()) return false;
  
  // Match dei parametri (Terms) - Ordinato
  for (size_t i = 0; i < queryTerms.size(); i++) 
    if (!const_cast<Term&>(this->terms[i]).Match(queryTerms[i], memory)) return false;

  //  Match delle annotazioni del belief con quelle passate per 
  //  poter fare il match.
  //  Si controlla che le annotazioni presenti dentro il queryoutterms 
  //  siano presenti o meno le annotations passate devono essere 
  //  un sottoinisieme di quelle nel belief
  for (size_t i = 0; i < queryAnnotations.size(); i++) 
    if(!(this->annotations[i]).Match(queryAnnotations[i], memory)) return false;

  return true;
}

bool Belief::Evaluate(std::vector<Belief> agentBelief, std::map<std::string, MemItem> &memory) {
  for (auto &belief : agentBelief) {
    // Guardo se il belief è presente all'interno dei
    //  belief dell'agente, se è presente è il numero di rule
    //  è vuoto ritorno true
    //  Passiamo anche le annotazioni del belief corrente per il match
    if (belief.Match(this->terms, this->annotations, this->name, memory) && this->rule == nullptr) return true;
  }
  
  //  Nel caso in cui il beleif dovesse essere presente e il match esistesse
  //  allora si controlla se il belief è effettivamente valido
  //  e lo si fa andando a valutare le regole presenti nel belief 
  //  nel contesto dell'agente
  EvalVisitor eval(agentBelief, memory);

  // Se il belief è presente ma ha delle rule allora
  // devo valutare le varie rule
  return std::any_cast<bool>(this->rule->accept(eval));
}
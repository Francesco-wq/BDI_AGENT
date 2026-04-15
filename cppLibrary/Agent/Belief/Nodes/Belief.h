#pragma once
#include "../Core/Types.h"
#include "../Core/Term.h"
#include "../Core/Annotation.h"
#include <string>
#include <vector>
#include <map>
#include <memory>

class Belief {
public:
  Belief(std::string name, std::vector<Term> terms = {}, std::vector<Annotation> annotations = {}, std::shared_ptr<Node> rule = nullptr);
  
  bool Match(const std::vector<Term> &queryTerms, const std::vector<Annotation> &queryAnnotations, std::string queryName, std::map<std::string, MemItem> &memory) const;
  bool Evaluate(const std::vector<Belief> &agentBelief, std::map<std::string, MemItem> &rmbVAR);
  std::string             GetName()        const { return this->name; }
  const std::vector<Term>&       GetTerms()       const { return this->terms; }
  const std::vector<Annotation>& GetAnnotations() const { return this->annotations;}

private:
  std::string name;
  std::shared_ptr<Node> rule;
  std::vector<Term> terms;
  std::vector<Annotation> annotations;
};

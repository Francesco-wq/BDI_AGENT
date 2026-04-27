#pragma once
#include "Types.h"
#include <string>
#include <vector>
#include <map>

//  MemItem serve principalmente come classe padre 
//  sia per Term che per Annotation. 
//  Tutti i metodi e le cose definite qui sono prese 
//  pari pari dalle sottoclassi. 
//  L'unica distinzione che c'è tra un Term e una Annotazione 
//  sta in MatchStyle style.
//  Nel primo caso sarà presa come un Vector eseguendo un confronto
//  più rigido, mentre nel secondo sarà preso com un insieme e sarà 
//  fatto un controllo più soft
class MemItem {
public:
  MemItem();
  MemItem(std::string value, DType type, MatchStyle style = VECTOR);
  MemItem(std::string value, std::vector<MemItem> list_value, MatchStyle style = VECTOR);
  MemItem(std::vector<MemItem> list_value, MatchStyle style = VECTOR);
  MemItem(MemItem head, MemItem tail); // Constructor for HEAD_TAIL
  MemItem Resolve(const std::map<std::string, MemItem> &memory) const;
  virtual ~MemItem();

  MemItem GetMemItem() const { return *this; }
  const std::vector<MemItem>& GetListValue() const { return this->list_value; }
  std::string GetValue() const { return this->value; }
  DType GetType() const { return this->type; }
  MatchStyle GetMatchStyle() const { return this->style; }

  virtual bool Match(const MemItem &query, std::map<std::string, MemItem> &memory) const;

protected:
  std::string value;
  std::vector<MemItem> list_value;
  DType type;
  MatchStyle style;
};

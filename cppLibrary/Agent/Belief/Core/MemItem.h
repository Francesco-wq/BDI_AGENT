#pragma once
#include "Types.h"
#include <string>
#include <vector>
#include <map>

class MemItem {
public:
  MemItem();
  MemItem(std::string value, DType type, MatchStyle style = VECTOR);
  MemItem(std::string value, std::vector<MemItem> list_value, MatchStyle style = VECTOR);
  MemItem(std::vector<MemItem> list_value, MatchStyle style = VECTOR);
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

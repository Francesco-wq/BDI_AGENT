#pragma once
#include "MemItem.h"

class Term : public MemItem {
public:
  Term(std::string value, DType type);
  Term(std::string value, std::vector<MemItem> list_value);
  Term(std::vector<MemItem> list_value);
  bool Match(const MemItem &query, std::map<std::string, MemItem> &memory) const override;
};

#pragma once
#include "MemItem.h"

class Annotation : public MemItem {
public:
  Annotation(std::string value, DType type);
  Annotation(std::string value, std::vector<MemItem> list_value);
  Annotation(std::vector<MemItem> list_value);
  bool Match(const MemItem &query, std::map<std::string, MemItem> &memory) const override;
};

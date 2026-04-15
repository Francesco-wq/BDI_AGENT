#include "MemItem.h"
#include <map>
#include <string>
#include <vector>

MemItem::MemItem() : type(ANONYMOUS), style(VECTOR) {}

MemItem::MemItem(std::string value, DType type, MatchStyle style) 
    : value(std::move(value)), type(type), style(style) {}

MemItem::MemItem(std::string value, std::vector<MemItem> list_value, MatchStyle style)
    : value(std::move(value)), list_value(std::move(list_value)), type(STRUCT), style(style) {}

MemItem::MemItem(std::vector<MemItem> list_value, MatchStyle style)
    : list_value(std::move(list_value)), type(LIST), style(style) {}

MemItem::~MemItem() {}

bool MemItem::Match(const MemItem &query, std::map<std::string, MemItem> &memory) const {
  if (query.GetType() == ANONYMOUS) return true;

  if (query.GetType() == VARIABLE) {
    if (memory.count(query.GetValue())) return this->Match(memory.at(query.GetValue()), memory);
    memory[query.GetValue()] = *this;
    return true;
  }

  if ((this->type == LIST && query.GetType() == LIST) || (this->type == STRUCT && query.GetType() == STRUCT)) {
    if (this->type == STRUCT && this->value != query.GetValue()) return false;
    const auto &queryList = query.GetListValue();
    const auto &thisList  = this->GetListValue();
    if (this->style == VECTOR) {
      if (thisList.size() != queryList.size()) return false;
      for (size_t i = 0; i < thisList.size(); i++) {
        if (!thisList[i].Match(queryList[i], memory)) return false;
      }
      return true;
    } else {
      for (const auto &qItem : queryList) {
        bool found = false;
        for (const auto &dItem : thisList) {
          std::map<std::string, MemItem> tempMemory = memory;
          if (dItem.Match(qItem, tempMemory)) {
            memory = tempMemory; 
            found = true;
            break;
          }
        }
        if (!found) return false;
      }
      return true;
    }
  }

  if (this->type == query.GetType() && this->value == query.GetValue()) return true;
  return false;
}

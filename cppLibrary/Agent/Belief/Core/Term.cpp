#include "Term.h"
#include <map>
#include <string>
#include <vector>

Term::Term(std::string value, DType type) : MemItem(std::move(value), type, VECTOR) {}
Term::Term(std::string value, std::vector<MemItem> list_value) : MemItem(std::move(value), std::move(list_value), VECTOR) {}
Term::Term(std::vector<MemItem> list_value) : MemItem(std::move(list_value), VECTOR) {}

bool Term::Match(const MemItem &query, std::map<std::string, MemItem> &memory) const { 
    return MemItem::Match(query, memory); 
}

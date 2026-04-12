#include "Visitor.h"
#include <map>
#include <string>

bool Annotation::Match(const MemItem &query, std::map<std::string, MemItem> &memory) {
    return MemItem::Match(query, memory);
}

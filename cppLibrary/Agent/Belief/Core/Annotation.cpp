#include "Annotation.h"
#include <map>
#include <string>
#include <vector>

//  Costruttori della classe Annotation
//  Questi costruttori servono per creare un Annotation
//  con un valore, un tipo e come stile di Match Set
Annotation::Annotation(std::string value, DType type) : MemItem(std::move(value), type, SET) {}
Annotation::Annotation(std::string value, std::vector<MemItem> list_value) : MemItem(std::move(value), std::move(list_value), SET) {}
Annotation::Annotation(std::vector<MemItem> list_value) : MemItem(std::move(list_value), SET) {}

bool Annotation::Match(const MemItem &query, std::map<std::string, MemItem> &memory) const { 
    return MemItem::Match(query, memory); 
}

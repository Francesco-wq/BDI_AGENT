#include "Arg.h"
#include <map>
#include <string>
#include <vector>

//  Costruttori della classe Arg
//  Questi costruttori servono per creare un Arg
//  con un valore, un tipo e con stile di match VECTOR
//  per cui il match sarà più rigido
//  funt(term, term)[annot ]
Arg::Arg(std::string value, DType type) : MemItem(std::move(value), type, VECTOR) {}
Arg::Arg(std::string value, std::vector<MemItem> list_value) : MemItem(std::move(value), std::move(list_value), VECTOR) {}
Arg::Arg(std::vector<MemItem> list_value) : MemItem(std::move(list_value), VECTOR) {}

bool Arg::Match(const MemItem &query, std::map<std::string, MemItem> &memory) const { 
    return MemItem::Match(query, memory); 
}

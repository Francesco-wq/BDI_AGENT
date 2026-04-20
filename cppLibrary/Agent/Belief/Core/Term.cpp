#include "Term.h"
#include <map>
#include <string>
#include <vector>

//  Costruttori della classe Term
//  Questi costruttori servono per creare un Term
//  con un valore, un tipo e con stile di match VECTOR
//  per cui il match sarà più rigido
//  funt(term, term)[annot ]
Term::Term(std::string value, DType type) : MemItem(std::move(value), type, VECTOR) {}
Term::Term(std::string value, std::vector<MemItem> list_value) : MemItem(std::move(value), std::move(list_value), VECTOR) {}
Term::Term(std::vector<MemItem> list_value) : MemItem(std::move(list_value), VECTOR) {}

bool Term::Match(const MemItem &query, std::map<std::string, MemItem> &memory) const { 
    return MemItem::Match(query, memory); 
}

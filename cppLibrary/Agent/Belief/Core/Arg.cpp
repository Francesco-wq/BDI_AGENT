#include "Arg.h"
#include <map>
#include <string>
#include <vector>

//  Costruttori della classe Arg
//  Questi costruttori servono per creare un Arg
//  con un valore, un tipo e con stile di match VECTOR
//  per cui il match sarà più rigido
//  funt(term, term)[annot ]
Arg::Arg(const MemItem &mi) : MemItem(mi) {}
Arg::Arg(std::string value, DType type) : MemItem(std::move(value), type, VECTOR) {}
Arg::Arg(std::string value, std::vector<MemItem> list_value) : MemItem(std::move(value), std::move(list_value), VECTOR) {}
Arg::Arg(std::vector<MemItem> list_value) : MemItem(std::move(list_value), VECTOR) {}
Arg::Arg(Arg head, Arg tail) : MemItem(std::move(head), std::move(tail)) {}
Arg Arg::Resolve(const std::map<std::string, MemItem> &memory) const {
    MemItem resolved = MemItem::Resolve(memory);
    if (resolved.GetType() == LIST) return Arg(resolved.GetListValue());
    if (resolved.GetType() == HEAD_TAIL) return Arg(Arg(resolved.GetListValue()[0]), Arg(resolved.GetListValue()[1]));
    return Arg(resolved.GetValue(), resolved.GetType());
}

bool Arg::Match(const MemItem &query, std::map<std::string, MemItem> &memory) const { 
    return MemItem::Match(query, memory); 
}

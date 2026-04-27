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

MemItem::MemItem(MemItem head, MemItem tail) : type(HEAD_TAIL), style(VECTOR) {
    this->list_value.push_back(std::move(head));
    this->list_value.push_back(std::move(tail));
}

MemItem MemItem::Resolve(const std::map<std::string, MemItem> &memory) const {
    if (this->type == VARIABLE) {
        if (memory.count(this->value)) return memory.at(this->value).Resolve(memory);
        return *this;
    }
    if (this->type == LIST || this->type == STRUCT || this->type == HEAD_TAIL) {
        std::vector<MemItem> resolvedList;
        for (const auto& item : this->list_value) {
            resolvedList.push_back(item.Resolve(memory));
        }
        MemItem resolved = *this;
        resolved.list_value = resolvedList;
        // Se è un HEAD_TAIL che si è risolto completamente in una lista piatta, potremmo volerlo convertire?
        // In realtà non è necessario se Match lo gestisce.
        return resolved;
    }
    return *this;
}

MemItem::~MemItem() {}

bool MemItem::Match(const MemItem &query, std::map<std::string, MemItem> &memory) const {
  //  Se è anonimo vuol dire che qualsiasi cosa c'è 
  //  va bene e non deve neanche essere memorizzata 
  //  es prova(_)[_] _ -> trattino == anonimo
  if (query.GetType() == ANONYMOUS) return true;

  //  Si guarda se è una variabile, se esiste già 
  //  viene fatto il match con il valore memorizzato 
  //  altrimenti viene memorizzato il valore a quella variabile
  // Se il chiamante (this) è una variabile
  if (this->type == VARIABLE) {
    if (memory.count(this->value)) return memory.at(this->value).Match(query, memory);
    memory[this->value] = query;
    return true;
  }

  // Se l'argomento (query) è una variabile
  if (query.GetType() == VARIABLE) {
    if (memory.count(query.GetValue())) return this->Match(memory.at(query.GetValue()), memory);
    memory[query.GetValue()] = *this;
    return true;
  }

  //  Per liste e struct il ragionamento è molto simile con
  //  la differenza che le struct hanno un nome e le liste no
  if ((this->type == LIST && query.GetType() == LIST) || 
      (this->type == STRUCT && query.GetType() == STRUCT) ||
      (this->type == LIST && query.GetType() == HEAD_TAIL) ||
      (this->type == HEAD_TAIL && query.GetType() == LIST)) {
    
    // Caso unificazione lista con [H|T]
    if ((this->type == LIST && query.GetType() == HEAD_TAIL) ||
        (this->type == HEAD_TAIL && query.GetType() == LIST)) {
        
        const MemItem* listPtr = (this->type == LIST) ? this : &query;
        const MemItem* htPtr   = (this->type == HEAD_TAIL) ? this : &query;

        if (listPtr->list_value.empty()) return false; // [] non unifica con [H|T]
        
        // Unifica la testa
        if (!listPtr->list_value[0].Match(htPtr->list_value[0], memory)) return false;
        
        // Unifica la coda
        std::vector<MemItem> tailElements(listPtr->list_value.begin() + 1, listPtr->list_value.end());
        MemItem tailList(tailElements, VECTOR);
        return tailList.Match(htPtr->list_value[1], memory);
    }

    //  Se è una struct si controlla che il nome sia lo stesso
    if (this->type == STRUCT && this->value != query.GetValue()) return false;
    
    //  Si prende la lista di valori passati 
    //  e la lista dei valori presenti in questo MemItem
    const auto &queryList = query.GetListValue();
    const auto &thisList  = this->GetListValue();

    //  Se lo stile preso è VECTOR allora si fa il match elemento per elemento
    //  e le liste devono essere della stessa dimensione e devono avere 
    //  tutti i valori matchati
    if (this->style == VECTOR) {
      if (thisList.size() != queryList.size()) return false;
      for (size_t i = 0; i < thisList.size(); i++) {
        if (!thisList[i].Match(queryList[i], memory)) return false;
      }
      return true;
    } else {
      
      //  Se non è come sile vector ma SET (e non può essere altrimenti) 
      //  si fa un confronto tra tutti i valori per vedere se c'è match
      //  Se anche solo un matcha ritorna false sennò li valuta tutti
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

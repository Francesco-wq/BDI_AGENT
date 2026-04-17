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
  //  Se è anonimo vuol dire che qualsiasi cosa c'è 
  //  va bene e non deve neanche essere memorizzata 
  //  es prova(_)[_] _ -> trattino == anonimo
  if (query.GetType() == ANONYMOUS) return true;

  //  Si guarda se è una variabile, se esiste già 
  //  viene fatto il match con il valore memorizzato 
  //  altrimenti viene memorizzato il valore a quella variabile
  if (query.GetType() == VARIABLE) {
    if (memory.count(query.GetValue())) return this->Match(memory.at(query.GetValue()), memory);
    memory[query.GetValue()] = *this;
    return true;
  }

  //  Per liste e struct il ragionamento è molto simile con
  //  la differenza che le struct hanno un nome e le liste no
  if ((this->type == LIST && query.GetType() == LIST) || (this->type == STRUCT && query.GetType() == STRUCT)) {
    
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

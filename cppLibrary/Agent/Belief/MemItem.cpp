#include "Visitor.h"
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

// All'incirca dovrebbe andare 
bool MemItem::Match(const MemItem &query, std::map<std::string, MemItem> &memory) const {
  if (query.GetType() == ANONYMOUS) return true;

  // Gestione Variabili diverso tra quello che c'è nelle Annotazioni e 
  // quello che è presente nei termini, però in ogni caso i vari termini
  // e variabili sono passati e salvati in memoria
  if (query.GetType() == VARIABLE) {
    // Se la variabile è già in memoria, il valore attuale deve matchare con quello salvato
    if (memory.count(query.GetValue())) return this->Match(memory.at(query.GetValue()), memory);
    // Salvataggio della variabile in memoria
    memory[query.GetValue()] = *this;
    return true;
  }

  // Gestione Strutture e Liste
  if ((this->type == LIST && query.GetType() == LIST) || (this->type == STRUCT && query.GetType() == STRUCT)) {
    
    // Se il tipo è una Struttura e non una lista allora 
    // si fa anche il paragone tra i due funtori e se sono 
    // uguali si vè avanti sennoò la funzione match ritorna 
    // false e termina
    if (this->type == STRUCT && this->value != query.GetValue()) return false;
    const auto &queryList = query.GetListValue();
    const auto &thisList  = this->GetListValue();
    if (this->style == VECTOR) {
      // Match ordinato (Vector style)
      if (thisList.size() != queryList.size()) return false;
      for (size_t i = 0; i < thisList.size(); i++) {
        // Chiamata ricorsiva: usa il metodo Match dell'elemento (che è un MemItem)
        // Grazie al flag MatchStyle, la ricorsione funzionerà correttamente anche se l'oggetto è "sliced"
        if (!thisList[i].Match(queryList[i], memory)) return false;
      }
      return true;
    } else {
      // Match non ordinato (Set style) - Subset match
      // Ogni elemento della query deve trovare un match in 'this'
      for (const auto &qItem : queryList) {
        bool found = false;
        for (const auto &dItem : thisList) {
          // Creiamo una copia temporanea della memoria per non sporcarla in caso di match fallito parzialmente?
          // In realtà, il matching di set con variabili è complesso. 
          // Per ora implementiamo una versione semplice:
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

  // Match di base per costanti (INT, FLOAT, STRING)
  if (this->type == query.GetType() && this->value == query.GetValue()) return true;
  return false;
}

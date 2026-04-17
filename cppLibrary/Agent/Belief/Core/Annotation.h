#pragma once
#include "MemItem.h"

/////////////////////////////////////////////////////////////////////
/// Le Annotazioni sono molto simili ai Parametri 
/// con due differenze:
/// Una annotazione del tipo:
/// belief(a, b, c)[a, x, y]
/// può matchare con annotazioni del tipo
/// belief(a, b, c)[x, y, z, a, b, c, d]
/// Per cui il match può essere fatto o viene fatto 
/// anche quando l'ordine non è lo stesso 
/// e anche quando l'insieme delle annotazioni in 
/// query è un sottoinsieme dell'insieme delle annotazioni in 
/// belief
/////////////////////////////////////////////////////////////////////
class Annotation : public MemItem {
public:
  Annotation(std::string value, DType type);
  Annotation(std::string value, std::vector<MemItem> list_value);
  Annotation(std::vector<MemItem> list_value);
  bool Match(const MemItem &query, std::map<std::string, MemItem> &memory) const override;
};

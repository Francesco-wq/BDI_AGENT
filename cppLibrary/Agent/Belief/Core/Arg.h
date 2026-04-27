#pragma once
#include "MemItem.h"

///////////////////////////////////////////////////////////////////
/// Notazioni per entrambi le classi Param e Annotation 
/// STRUCT: composta cone value = nome del Param e dell'Annotation
///         list_value = i vari Valori dentro la struct e o la lista 
/// lista  = [list_value]
/// struct = value(list_value)
///////////////////////////////////////////////////////////////////
/// Classe Param e BELIEF vanno implementate nel file Belief.cpp
/// e nel file Param.cpp
/// Tipi di Param:
/// Param("5", INT)
/// Param("ciao", STRING)
/// Param("X", VARIABLE)
/// L'unica differenza tra struct e lista e 
/// che la lista non ha un nominativo mentre 
/// la struct si
/// Param("ciao", {"a, b"}) <-- Struct
/// Param({"a", "v", "x"})  <-- Lista
///////////////////////////////////////////////////////////////////
class Arg : public MemItem {
public:
  Arg(const MemItem &mi);
  Arg(std::string value, DType type);
  Arg(std::string value, std::vector<MemItem> list_value);
  Arg(std::vector<MemItem> list_value);
  Arg(Arg head, Arg tail);
  Arg Resolve(const std::map<std::string, MemItem> &memory) const;
  bool Match(const MemItem &query, std::map<std::string, MemItem> &memory) const override;
};

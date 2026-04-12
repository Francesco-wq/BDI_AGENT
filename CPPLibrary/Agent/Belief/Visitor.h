#pragma once
#include <any>
#include <iostream>
#include <map>
#include <string>
#include <vector>

//  Un parametro può essere:
//  - INT: numero intero   es: 5
//  - FLOAT: numero float  es: 5.5
//  - VARIABLE: variabile  es: X
//  - STRUCT: struttura    es: struttura(X, Y)
//  - LIST: lista          es: ["CIAO", "appp"]
//  - ANONYMOUS: anonimo   es: _ vuol dire che prende tutti i belief non gli importa di salvare il valore
enum DType { INT, FLOAT, VARIABLE, STRUCT, LIST, ANONYMOUS };

class Term;
class Annotation;
class Belief;
class UnaryOp;
class NOT;
class EXIST;
class BinaryOp;
class AND;
class OR;
class SUM;
class SUB;
class MUL;
class DIV;
class EQ;
class NEQ;
class GT;
class LT;
class GE;
class LE;
template <typename T> class CostantNode;
class EvalVisitor;

class Visitor {
public:
  virtual ~Visitor() = default;
  virtual std::any Visit(Belief &node) = 0;
  virtual std::any Visit(UnaryOp &node) = 0;
  virtual std::any Visit(NOT &node) = 0;
  virtual std::any Visit(BinaryOp &node) = 0;
  virtual std::any Visit(AND &node) = 0;
  virtual std::any Visit(OR &node) = 0;
  virtual std::any Visit(SUM &node) = 0;
  virtual std::any Visit(SUB &node) = 0;
  virtual std::any Visit(MUL &node) = 0;
  virtual std::any Visit(DIV &node) = 0;
  virtual std::any Visit(EQ &node) = 0;
  virtual std::any Visit(NEQ &node) = 0;
  virtual std::any Visit(GT &node) = 0;
  virtual std::any Visit(LT &node) = 0;
  virtual std::any Visit(GE &node) = 0;
  virtual std::any Visit(LE &node) = 0;
  virtual std::any Visit(CostantNode<int> &node) = 0;
  virtual std::any Visit(CostantNode<double> &node) = 0;
  virtual std::any Visit(CostantNode<std::string> &node) = 0;
};

class Node {
public:
  virtual ~Node() = default;
  virtual std::any accept(Visitor &v) = 0;
};

template <typename T> class CostantNode : public Node {
public:
  CostantNode(T val) : value(val) {}
  std::any accept(Visitor &v) override { return v.Visit(*this); }
  T GetValue() const { return this->value; }

private:
  T value;
};

enum MatchStyle { VECTOR, SET };

class MemItem {
public:
  MemItem(std::string value, DType type, MatchStyle style = VECTOR) : value(value), type(type), style(style) {}
  MemItem(std::string value, std::vector<MemItem> list_value, MatchStyle style = VECTOR)
      : value(value), list_value(list_value), type(STRUCT), style(style) {}
  MemItem(std::vector<MemItem> list_value, MatchStyle style = VECTOR)
      : list_value(list_value), type(LIST), style(style) {}
  virtual ~MemItem() {}

  MemItem GetMemItem() const { return *this; }
  std::vector<MemItem> GetListValue() const { return this->list_value; }
  std::string GetValue() const { return this->value; }
  DType GetType() const { return this->type; }
  MatchStyle GetMatchStyle() const { return this->style; }

  virtual bool Match(const MemItem &query, std::map<std::string, MemItem> &memory);

protected:
  std::string value;
  std::vector<MemItem> list_value;
  DType type;
  MatchStyle style;
};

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
class Term : public MemItem {
public:
  Term(std::string value, DType type) : MemItem(value, type, VECTOR) {}
  Term(std::string value, std::vector<MemItem> list_value) : MemItem(value, list_value, VECTOR) {}
  Term(std::vector<MemItem> list_value) : MemItem(list_value, VECTOR) {}
  bool Match(const MemItem &query, std::map<std::string, MemItem> &memory) override;
};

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
  Annotation(std::string value, DType type) : MemItem(value, type, SET) {}
  Annotation(std::string value, std::vector<MemItem> list_value) : MemItem(value, list_value, SET) {}
  Annotation(std::vector<MemItem> list_value) : MemItem(list_value, SET) {}
  bool Match(const MemItem &query, std::map<std::string, MemItem> &memory) override;
};

class Belief : public Node {
public:
  Belief(std::string name, std::vector<Term> terms = {}, std::vector<Annotation> annotations = {}, Node *rule = nullptr)
  : name(name), terms(terms), annotations(annotations), rule(rule) {}
  
  std::any accept(Visitor &v) override { return v.Visit(*this); }
  
  bool Match(const std::vector<Term> &queryTerms, const std::vector<Annotation> &queryAnnotations, std::string queryName, std::map<std::string, MemItem> &memory);
  bool Evaluate(std::vector<Belief> agentBelief, std::map<std::string, MemItem> &rmbVAR);
  std::string             GetName()        const { return this->name; }
  std::vector<Term>       GetTerms()       const { return this->terms; }
  std::vector<Annotation> GetAnnotations() const { return this->annotations;}

private:
  std::string name;
  Node *rule;
  std::vector<Term> terms;
  std::vector<Annotation> annotations;
};
///////////////////////////////////////////////////////////////////

class UnaryOp : public Node {
public:
  Node *operand;
  UnaryOp(Node *operand) : operand(operand) {}
  std::any accept(Visitor &v) override { return v.Visit(*this); }
};

class NOT : public UnaryOp {
public:
  NOT(Node *operand) : UnaryOp(operand) {}
  std::any accept(Visitor &v) override { return v.Visit(*this); }
};

class EXIST : public UnaryOp {
public:
  EXIST(Node *operand) : UnaryOp(operand) {}
  std::any accept(Visitor &v) override { return v.Visit(*this); }
};

class BinaryOp : public Node {
public:
  Node *left;
  Node *right;
  BinaryOp(Node *left, Node *right) : left(left), right(right) {}
  std::any accept(Visitor &v) override { return v.Visit(*this); }
};

class AND : public BinaryOp {
public:
  AND(Node *left, Node *right) : BinaryOp(left, right) {}
  std::any accept(Visitor &v) override { return v.Visit(*this); }
};

class OR : public BinaryOp {
public:
  OR(Node *left, Node *right) : BinaryOp(left, right) {}
  std::any accept(Visitor &v) override { return v.Visit(*this); }
};

class SUM : public BinaryOp {
public:
  SUM(Node *left, Node *right) : BinaryOp(left, right) {}
  std::any accept(Visitor &v) override { return v.Visit(*this); }
};

class SUB : public BinaryOp {
public:
  SUB(Node *left, Node *right) : BinaryOp(left, right) {}
  std::any accept(Visitor &v) override { return v.Visit(*this); }
};

class MUL : public BinaryOp {
public:
  MUL(Node *left, Node *right) : BinaryOp(left, right) {}
  std::any accept(Visitor &v) override { return v.Visit(*this); }
};

class DIV : public BinaryOp {
public:
  DIV(Node *left, Node *right) : BinaryOp(left, right) {}
  std::any accept(Visitor &v) override { return v.Visit(*this); }
};

class EQ : public BinaryOp {
public:
  EQ(Node *left, Node *right) : BinaryOp(left, right) {}
  std::any accept(Visitor &v) override { return v.Visit(*this); }
};

class NEQ : public BinaryOp {
public:
  NEQ(Node *left, Node *right) : BinaryOp(left, right) {}
  std::any accept(Visitor &v) override { return v.Visit(*this); }
};

class GT : public BinaryOp {
public:
  GT(Node *left, Node *right) : BinaryOp(left, right) {}
  std::any accept(Visitor &v) override { return v.Visit(*this); }
};

class LT : public BinaryOp {
public:
  LT(Node *left, Node *right) : BinaryOp(left, right) {}
  std::any accept(Visitor &v) override { return v.Visit(*this); }
};

class GE : public BinaryOp {
public:
  GE(Node *left, Node *right) : BinaryOp(left, right) {}
  std::any accept(Visitor &v) override { return v.Visit(*this); }
};

class LE : public BinaryOp {
public:
  LE(Node *left, Node *right) : BinaryOp(left, right) {}
  std::any accept(Visitor &v) override { return v.Visit(*this); }
};
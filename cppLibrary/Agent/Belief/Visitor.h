#pragma once
#include <any>
#include <iostream>
#include <map>
#include <memory>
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
  MemItem();
  MemItem(std::string value, DType type, MatchStyle style = VECTOR);
  MemItem(std::string value, std::vector<MemItem> list_value, MatchStyle style = VECTOR);
  MemItem(std::vector<MemItem> list_value, MatchStyle style = VECTOR);
  virtual ~MemItem();

  MemItem GetMemItem() const { return *this; }
  const std::vector<MemItem>& GetListValue() const { return this->list_value; }
  std::string GetValue() const { return this->value; }
  DType GetType() const { return this->type; }
  MatchStyle GetMatchStyle() const { return this->style; }

  virtual bool Match(const MemItem &query, std::map<std::string, MemItem> &memory) const;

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
  Term(std::string value, DType type);
  Term(std::string value, std::vector<MemItem> list_value);
  Term(std::vector<MemItem> list_value);
  bool Match(const MemItem &query, std::map<std::string, MemItem> &memory) const override;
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
  Annotation(std::string value, DType type);
  Annotation(std::string value, std::vector<MemItem> list_value);
  Annotation(std::vector<MemItem> list_value);
  bool Match(const MemItem &query, std::map<std::string, MemItem> &memory) const override;
};

class Belief : public Node {
public:
  Belief(std::string name, std::vector<Term> terms = {}, std::vector<Annotation> annotations = {}, std::shared_ptr<Node> rule = nullptr);
  
  std::any accept(Visitor &v) override;
  
  bool Match(const std::vector<Term> &queryTerms, const std::vector<Annotation> &queryAnnotations, std::string queryName, std::map<std::string, MemItem> &memory) const;
  bool Evaluate(const std::vector<Belief> &agentBelief, std::map<std::string, MemItem> &rmbVAR);
  std::string             GetName()        const { return this->name; }
  const std::vector<Term>&       GetTerms()       const { return this->terms; }
  const std::vector<Annotation>& GetAnnotations() const { return this->annotations;}

private:
  std::string name;
  std::shared_ptr<Node> rule;
  std::vector<Term> terms;
  std::vector<Annotation> annotations;
};
///////////////////////////////////////////////////////////////////

class UnaryOp : public Node {
public:
  std::shared_ptr<Node> operand;
  UnaryOp(std::shared_ptr<Node> operand);
  std::any accept(Visitor &v) override;
};

class NOT : public UnaryOp {
public:
  NOT(std::shared_ptr<Node> operand);
  std::any accept(Visitor &v) override;
};

class EXIST : public UnaryOp {
public:
  EXIST(std::shared_ptr<Node> operand);
  std::any accept(Visitor &v) override;
};

class BinaryOp : public Node {
public:
  std::shared_ptr<Node> left;
  std::shared_ptr<Node> right;
  BinaryOp(std::shared_ptr<Node> left, std::shared_ptr<Node> right);
  std::any accept(Visitor &v) override;
};

class AND : public BinaryOp {
public:
  AND(std::shared_ptr<Node> left, std::shared_ptr<Node> right);
  std::any accept(Visitor &v) override;
};

class OR : public BinaryOp {
public:
  OR(std::shared_ptr<Node> left, std::shared_ptr<Node> right);
  std::any accept(Visitor &v) override;
};

class SUM : public BinaryOp {
public:
  SUM(std::shared_ptr<Node> left, std::shared_ptr<Node> right);
  std::any accept(Visitor &v) override;
};

class SUB : public BinaryOp {
public:
  SUB(std::shared_ptr<Node> left, std::shared_ptr<Node> right);
  std::any accept(Visitor &v) override;
};

class MUL : public BinaryOp {
public:
  MUL(std::shared_ptr<Node> left, std::shared_ptr<Node> right);
  std::any accept(Visitor &v) override;
};

class DIV : public BinaryOp {
public:
  DIV(std::shared_ptr<Node> left, std::shared_ptr<Node> right);
  std::any accept(Visitor &v) override;
};

class EQ : public BinaryOp {
public:
  EQ(std::shared_ptr<Node> left, std::shared_ptr<Node> right);
  std::any accept(Visitor &v) override;
};

class NEQ : public BinaryOp {
public:
  NEQ(std::shared_ptr<Node> left, std::shared_ptr<Node> right);
  std::any accept(Visitor &v) override;
};

class GT : public BinaryOp {
public:
  GT(std::shared_ptr<Node> left, std::shared_ptr<Node> right);
  std::any accept(Visitor &v) override;
};

class LT : public BinaryOp {
public:
  LT(std::shared_ptr<Node> left, std::shared_ptr<Node> right);
  std::any accept(Visitor &v) override;
};

class GE : public BinaryOp {
public:
  GE(std::shared_ptr<Node> left, std::shared_ptr<Node> right);
  std::any accept(Visitor &v) override;
};

class LE : public BinaryOp {
public:
  LE(std::shared_ptr<Node> left, std::shared_ptr<Node> right);
  std::any accept(Visitor &v) override;
};
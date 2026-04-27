#pragma once
#include <variant>
#include <memory>
#include <string>

// Forward declarations of concrete node types
class Belief;
class NOT;
class EXIST;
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
class AND;
class OR;
class UNIFY;
class FINDALL;
#include "../Nodes/CostantNode.h"

// Forward declaration of Node structure
struct Node;

// Enums
enum DType { LITERAL, INT, FLOAT, VARIABLE, STRUCT, LIST, ANONYMOUS, HEAD_TAIL };
//  Inbase al valore dello style del MemType cambia il modo di 
//  valutare il match tra due belief, controlla se fare il match 
//  con Belief e sottobelief o se farlo con le Annotazioni 
//  VECTOR -> Belief
//  SET    -> Annotazioni
enum MatchStyle { VECTOR, SET };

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
template <typename T> class CostantNode;

// Node variant definition
using Node = std::variant<
    Belief,
    NOT, EXIST,
    AND, OR,
    SUM, SUB, MUL, DIV,
    EQ, NEQ, GT, LT, GE, LE,
    CostantNode<int>,
    CostantNode<double>,
    CostantNode<std::string>
>;

// Enums
enum DType { INT, FLOAT, VARIABLE, STRUCT, LIST, ANONYMOUS };
enum MatchStyle { VECTOR, SET };

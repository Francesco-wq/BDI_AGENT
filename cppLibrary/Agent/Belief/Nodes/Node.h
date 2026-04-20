#pragma once
#include "../Core/Types.h"
#include "Belief.h"
#include "UnaryOp.h"
#include "BinaryOp.h"
#include "SpecialOp.h"
#include "CostantNode.h"
#include <variant>
#include <string>

// Definizione completa di Node come struct che eredita da std::variant
// Questo risolve i problemi di dipendenza circolare e completezza dei tipi.
struct Node : std::variant<
    Belief,
    NOT, EXIST,
    AND, OR,
    SUM, SUB, MUL, DIV,
    EQ, NEQ, GT, LT, GE, LE,
    UNIFY, FINDALL,
    CostantNode<int>,
    CostantNode<double>,
    CostantNode<std::string>
> {
    using std::variant<
        Belief,
        NOT, EXIST,
        AND, OR,
        SUM, SUB, MUL, DIV,
        EQ, NEQ, GT, LT, GE, LE,
        UNIFY, FINDALL,
        CostantNode<int>,
        CostantNode<double>,
        CostantNode<std::string>
    >::variant;
};

#include <iostream>
#include <vector>
#include <map>
#include <memory>
#include <string>
#include "Agent/Agent.h"
#include "Agent/Belief/Nodes/Node.h"
#include "Agent/Belief/Nodes/Belief.h"
#include "Agent/Belief/Nodes/UnaryOp.h"
#include "Agent/Belief/Nodes/BinaryOp.h"
#include "Agent/Belief/Nodes/SpecialOp.h"
#include "Agent/Belief/Nodes/CostantNode.h"
#include "Agent/Belief/Core/Term.h"
#include "Agent/Belief/Core/Annotation.h"
#include "Agent/Belief/Core/Types.h"

void print_memory(const std::map<std::string, MemItem>& memory) {
    if (memory.empty()) {
        std::cout << "       {}" << std::endl;
        return;
    }
    for (auto const& [var, item] : memory) {
        std::cout << "       " << var << " = " << item.GetValue() << std::endl;
    }
}

int main() {
    std::vector<Belief> kb;
    
    // Fatti: letter(a), letter(b), letter(c)
    kb.push_back(Belief("letter", {Term("a", STRUCT)}));
    kb.push_back(Belief("letter", {Term("b", STRUCT)}));
    kb.push_back(Belief("letter", {Term("c", STRUCT)}));
    
    // Fatti: word(ab), word(bc)
    kb.push_back(Belief("word", {Term("ab", STRUCT)}));
    kb.push_back(Belief("word", {Term("bc", STRUCT)}));

    std::cout << "=== TEST PROLOG ENHANCEMENTS ===" << std::endl;

    // 1. Test Backtracking: letter(X)
    std::cout << "\n1. Test Backtracking: letter(X)" << std::endl;
    Belief query_backtrack("letter", {Term("X", VARIABLE)});
    int solutions = 0;
    std::map<std::string, MemItem> mem1;
    query_backtrack.Evaluate(kb, mem1, [&](const auto& m) {
        solutions++;
        std::cout << "   Soluzione " << solutions << ":" << std::endl;
        print_memory(m);
    });

    // 2. Test Negation as Failure: not(letter(d))
    std::cout << "\n2. Test Negation as Failure: not(letter(d))" << std::endl;
    auto not_goal = std::make_shared<Node>(Belief("letter", {Term("d", STRUCT)}));
    Node query_not = NOT(not_goal);
    std::map<std::string, MemItem> mem2;
    EvalVisitor visitor2(kb, mem2);
    bool success_not = std::any_cast<bool>(std::visit(visitor2, query_not));
    std::cout << "   not(letter(d)) -> " << (success_not ? "SUCCESS" : "FAIL") << std::endl;

    // 3. Test Non-Unification: X \= a
    std::cout << "\n3. Test Non-Unification: X \\= a (con X=b)" << std::endl;
    std::map<std::string, MemItem> mem3;
    mem3["X"] = MemItem("b", STRUCT);
    auto left = std::make_shared<Node>(CostantNode<std::string>("X"));
    auto right = std::make_shared<Node>(CostantNode<std::string>("a"));
    Node query_neq = NEQ(left, right);
    EvalVisitor visitor3(kb, mem3);
    bool success_neq = std::any_cast<bool>(std::visit(visitor3, query_neq));
    std::cout << "   b \\= a -> " << (success_neq ? "SUCCESS" : "FAIL") << std::endl;

    // 4. Test findall: findall(X, letter(X), L)
    std::cout << "\n4. Test findall: findall(X, letter(X), L)" << std::endl;
    auto findall_term = std::make_shared<Node>(CostantNode<std::string>("X"));
    auto findall_goal = std::make_shared<Node>(Belief("letter", {Term("X", VARIABLE)}));
    auto findall_res  = std::make_shared<Node>(CostantNode<std::string>("L"));
    Node query_findall = FINDALL(findall_term, findall_goal, findall_res);
    std::map<std::string, MemItem> mem4;
    EvalVisitor visitor4(kb, mem4);
    bool success_findall = std::any_cast<bool>(std::visit(visitor4, query_findall));
    if (success_findall) {
        std::cout << "   findall SUCCESS:" << std::endl;
        print_memory(mem4);
    } else {
        std::cout << "   findall FAIL" << std::endl;
    }

    std::cout << "\n=== FINE TEST ===" << std::endl;
    return 0;
}

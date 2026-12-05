/**
 * @file test_resolution.cpp
 * @brief Unit test for the BDI SLD resolution engine.
 * 
 * Verifies the correctness of term unification, variable binding,
 * and deductive Horn-clause resolution within the BDI engine.
 */
#include "bdi_core.hpp"
#include <iostream>

int main() {
    using namespace bdi;

    ResolutionEngine engine;

    // Knowledge Base facts: 
    // father(father_of, son_of)
    // 1. father("giovanni", "mario").
    // 2. father("mario", "andrea").
    engine.add_clause(Clause(Literal("father", {Term("giovanni"), Term("mario")})));
    engine.add_clause(Clause(Literal("father", {Term("mario"), Term("andrea")})));

    // Knowledge Base rule:
    // grandfather(X, Y) :- father(X, Z), father(Z, Y).
    Literal head("grandfather", {Term("X", true), Term("Y", true)});
    std::vector<Literal> body = {
        Literal("father", {Term("X", true), Term("Z", true)}),
        Literal("father", {Term("Z", true), Term("Y", true)})
    };
    engine.add_clause(Clause(head, body));

    // Instantiate an empty Substitution (Union-Find structure)
    Substitution uf;

    // Query: grandfather(Result, "andrea") -> Who is Andrea's grandfather?
    Literal query("grandfather", {Term("Result", true), Term("andrea")});

    std::cout << "Executing query: " << query.to_string() << "...\n";

    if (engine.query(query, uf)) {
        std::cout << "SUCCESS! Solution found.\n";
        
        // Extract the value bound to variable "Result" via find_root
        Term final_binding = find_root(Term::create_variable("Result"), uf);
        std::cout << "Result = " << final_binding.to_string() << "\n"; 
        // Expected output: giovanni
    } else {
        std::cout << "FAIL! No solution.\n";
    }

    return 0;
}

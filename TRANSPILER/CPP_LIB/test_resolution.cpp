/**
 * @file test_resolution.cpp
 * @brief Esempio di test per l'engine di risoluzione BDI.
 * 
 * Questo file contiene un semplice esempio per verificare la
 * correttezza del processo di unificazione e della risoluzione logica
 * all'interno del motore BDI.
 */
#include "bdi_core.hpp"
#include <iostream>

int main() {
    using namespace bdi;

    ResolutionEngine engine;

    // Fatti della KB: 
    // padre(padre_di, figlio_di)
    // 1. padre("giovanni", "mario").
    // 2. padre("mario", "andrea").
    engine.add_clause(Clause(Literal("padre", {Term("giovanni"), Term("mario")})));
    engine.add_clause(Clause(Literal("padre", {Term("mario"), Term("andrea")})));

    // Regola della KB:
    // nonno(X, Y) :- padre(X, Z), padre(Z, Y).
    Literal head("nonno", {Term("X", true), Term("Y", true)});
    std::vector<Literal> body = {
        Literal("padre", {Term("X", true), Term("Z", true)}),
        Literal("padre", {Term("Z", true), Term("Y", true)})
    };
    engine.add_clause(Clause(head, body));

    // Instanziamo la nostra struttura Union-Find vuota
    Substitution uf;

    // Query: nonno(X, "andrea") -> Chi è il nonno di Andrea?
    Literal query("nonno", {Term("Risultato", true), Term("andrea")});

    std::cout << "Esecuzione della query: " << query.to_string() << "...\n";

    if (engine.query(query, uf)) {
        std::cout << "SUCCESS! Soluzione trovata.\n";
        
        // Nella nostra query abbiamo usato la variabile "Risultato". 
        // Vediamo a cosa è stata legata estraendola dall'Union-Find tramite resolve()
        Term final_binding = uf.resolve("Risultato");
        std::cout << "Risultato = " << final_binding.to_string() << "\n"; 
        // Output atteso: giovanni
    } else {
        std::cout << "FAIL! Nessuna soluzione.\n";
    }

    return 0;
}

#include <iostream>
#include <vector>
#include <map>
#include <memory>
#include <string>
#include "Agent/Agent.h"
#include "Agent/Belief/Nodes/Belief.h"
#include "Agent/Belief/Core/Term.h"
#include "Agent/Belief/Core/Annotation.h"
#include "Agent/Belief/Core/Types.h"

void print_test_result(const std::string& test_name, bool success, const std::map<std::string, MemItem>& memory = {}) {
    std::cout << "[TEST] " << test_name << " -> " << (success ? "PASS" : "FAIL") << std::endl;
    if (success && !memory.empty()) {
        for (auto const& [var, item] : memory) {
            std::cout << "       Unificazione: " << var << " = " << item.GetValue() << std::endl;
        }
    }
    std::cout << "----------------------------------------------------" << std::endl;
}

int main() {
    std::vector<Belief> knowledge_base;
    
    knowledge_base.push_back(Belief("temperatura", 
        {Term("25", INT)}, 
        {Annotation("source", {Term("sensor1", INT)}), Annotation("precision", {Term("high", INT)})}
    ));

    knowledge_base.push_back(Belief("posizione", 
        {Term("10", INT), Term("20", INT), Term("30", INT)}
    ));

    knowledge_base.push_back(Belief("utente", 
        {Term("Mario", STRUCT), Term("Amministratore", STRUCT)}
    ));

    Agent agent("TestAgent", std::move(knowledge_base), {});
    const auto& beliefs = agent.GetBeliefs();

    std::cout << "=== AVVIO TEST UNITARI BELIEF ===" << std::endl;
    std::map<std::string, MemItem> memory;

    memory.clear();
    Belief q1("posizione", {Term("10", INT), Term("20", INT), Term("30", INT)});
    print_test_result("Match Esatto posizione(10,20,30)", q1.Evaluate(beliefs, memory));

    memory.clear();
    Belief q2("temperatura", {Term("T", VARIABLE)});
    print_test_result("Unificazione Variabile T", q2.Evaluate(beliefs, memory), memory);

    memory.clear();
    Belief q3("posizione", {Term("X", VARIABLE), Term("Y", VARIABLE), Term("Z", VARIABLE)});
    print_test_result("Unificazione Multiple X,Y,Z", q3.Evaluate(beliefs, memory), memory);

    memory.clear();
    Belief q4("utente", {Term("_", ANONYMOUS), Term("Amministratore", STRUCT)});
    print_test_result("Match con Anonimo (_)", q4.Evaluate(beliefs, memory), memory);

    memory.clear();
    Belief q5("temperatura", {Term("25", INT)}, {Annotation("source", {Term("sensor1", INT)})});
    print_test_result("Match Sottoinsieme Annotazioni [source]", q5.Evaluate(beliefs, memory));

    memory.clear();
    Belief q6("posizione", {Term("10", INT), Term("20", INT)});
    print_test_result("Fallimento per Arità Errata (2 invece di 3)", q6.Evaluate(beliefs, memory));

    memory.clear();
    Belief q7("temperatura", {Term("100", INT)});
    print_test_result("Fallimento per Valore Errato (100 invece di 25)", q7.Evaluate(beliefs, memory));

    std::cout << "=== FINE TEST ===" << std::endl;

    return 0;
}

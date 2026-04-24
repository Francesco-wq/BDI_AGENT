#include <iostream>
#include <vector>
#include <map>
#include <memory>
#include <string>
#include <chrono>
#include <iomanip>
#include "Agent/Belief/Nodes/Node.h"
#include "Agent/Belief/Nodes/Belief.h"
#include "Agent/Belief/Nodes/UnaryOp.h"
#include "Agent/Belief/Nodes/BinaryOp.h"
#include "Agent/Belief/Nodes/SpecialOp.h"
#include "Agent/Belief/Nodes/CostantNode.h"
#include "Agent/Belief/Core/Arg.h"
#include "Agent/Belief/Core/Annotation.h"
#include "Agent/Belief/Core/Types.h"
#include "Agent/Belief/Eval/EvalVisitor.h"

using namespace std;
using namespace std::chrono;

// Helper per stampare la memoria in modo leggibile
void print_memory(const string& test_name, const map<string, MemItem>& memory) {
    cout << "[TEST] " << test_name << endl;
    if (memory.empty()) {
        cout << "       Nessun binding (successo vuoto o fallimento)" << endl;
        return;
    }
    for (auto const& [var, item] : memory) {
        cout << "       " << var << " => " << item.GetValue() << " (" << item.GetType() << ")" << endl;
    }
}

// Funzione per misurare il tempo di esecuzione
template<typename Func>
double benchmark(Func f, int iterations = 1000) {
    auto start = high_resolution_clock::now();
    for (int i = 0; i < iterations; ++i) {
        f();
    }
    auto end = high_resolution_clock::now();
    return duration<double, milli>(end - start).count() / iterations;
}

int main() {
    cout << "==========================================================" << endl;
    cout << "   BENCHMARK & TEST SYSTEM: BDI AGENT BELIEF ENGINE" << endl;
    cout << "==========================================================" << endl;

    // --- 1. SETUP BASE DI CONOSCENZA (KB) ---
    vector<Belief> kb;
    // Definiamo dei fatti: colore(mela, rosso), colore(limone, giallo), colore(fragola, rosso)
    kb.push_back(Belief("colore", {Arg("mela", STRUCT), Arg("rosso", STRUCT)}));
    kb.push_back(Belief("colore", {Arg("limone", STRUCT), Arg("giallo", STRUCT)}));
    kb.push_back(Belief("colore", {Arg("fragola", STRUCT), Arg("rosso", STRUCT)}));
    
    // Fatti per backtracking: numero(1), numero(2), ..., numero(5)
    for(int i=1; i<=5; ++i) {
        kb.push_back(Belief("numero", {Arg(to_string(i), INT)}));
    }

    // --- 2. TEST DI UNIFICAZIONE SEMPLICE (=) ---
    cout << "\n[1] TEST UNIFICAZIONE (X = rosso)" << endl;
    {
        map<string, MemItem> mem;
        auto left = make_shared<Node>(CostantNode<string>("X"));
        auto right = make_shared<Node>(CostantNode<string>("rosso"));
        Node unify_node = UNIFY(left, right);
        
        EvalVisitor visitor(kb, mem);
        bool res = any_cast<bool>(visit(visitor, unify_node));
        cout << "    Risultato: " << (res ? "SUCCESS" : "FAIL") << endl;
        print_memory("Unificazione Variabile", mem);
        
        auto time = benchmark([&](){
            map<string, MemItem> m;
            EvalVisitor v(kb, m);
            visit(v, unify_node);
        });
        cout << fixed << setprecision(5) << "    Tempo medio: " << time << " ms" << endl;
    }

    // --- 3. TEST BACKTRACKING (colore(Oggetto, rosso)) ---
    cout << "\n[2] TEST BACKTRACKING (Trova tutti gli oggetti rossi)" << endl;
    {
        Belief query("colore", {Arg("Oggetto", VARIABLE), Arg("rosso", STRUCT)});
        int count = 0;
        map<string, MemItem> mem;
        
        query.Evaluate(kb, mem, [&](const auto& m) {
            count++;
            string label = "Soluzione #" + to_string(count);
            print_memory(label, m);
        });
        
        auto time = benchmark([&](){
            map<string, MemItem> m;
            query.Evaluate(kb, m, [](const auto&){});
        });
        cout << "    Totale soluzioni: " << count << endl;
        cout << "    Tempo medio ricerca: " << time << " ms" << endl;
    }

    // --- 4. TEST LOGICA COMPLESSA (AND: numero(X) & X > 3) ---
    cout << "\n[3] TEST AND + FILTRO (numero(X) AND X > 3)" << endl;
    {
        auto left_goal = make_shared<Node>(Belief("numero", {Arg("X", VARIABLE)}));
        auto filter_l = make_shared<Node>(CostantNode<string>("X"));
        auto filter_r = make_shared<Node>(CostantNode<int>(3));
        auto right_goal = make_shared<Node>(GT(filter_l, filter_r));
        
        Node and_node = AND(left_goal, right_goal);
        
        map<string, MemItem> mem;
        int count = 0;
        EvalVisitor visitor(kb, mem);
        visitor.SetCallback([&](const auto& m) {
            count++;
            print_memory("Filtro X > 3", m);
        });
        
        visit(visitor, and_node);
        cout << "    Soluzioni trovate: " << count << " (attese: 2 [4, 5])" << endl;
    }

    // --- 5. TEST FINDALL (Raccogli tutti i numeri in una lista L) ---
    cout << "\n[4] TEST FINDALL (L = [1, 2, 3, 4, 5])" << endl;
    {
        auto f_term = make_shared<Node>(CostantNode<string>("X"));
        auto f_goal = make_shared<Node>(Belief("numero", {Arg("X", VARIABLE)}));
        auto f_res  = make_shared<Node>(CostantNode<string>("L"));
        
        Node findall_node = FINDALL(f_term, f_goal, f_res);
        
        map<string, MemItem> mem;
        EvalVisitor visitor(kb, mem);
        bool res = any_cast<bool>(visit(visitor, findall_node));
        
        if(res) {
            cout << "    Findall SUCCESS" << endl;
            print_memory("Risultato FINDALL", mem);
        } else {
            cout << "    Findall FAILED" << endl;
        }
        
        auto time = benchmark([&](){
            map<string, MemItem> m;
            EvalVisitor v(kb, m);
            visit(v, findall_node);
        }, 100); // Meno iterazioni perché più pesante
        cout << "    Tempo medio FINDALL: " << time << " ms" << endl;
    }

    // --- 6. TEST NEGATION AS FAILURE (not colore(limone, rosso)) ---
    cout << "\n[5] TEST NOT (not colore(limone, rosso))" << endl;
    {
        auto inner = make_shared<Node>(Belief("colore", {Arg("limone", STRUCT), Arg("rosso", STRUCT)}));
        Node not_node = NOT(inner);
        
        map<string, MemItem> mem;
        EvalVisitor visitor(kb, mem);
        bool res = any_cast<bool>(visit(visitor, not_node));
        cout << "    not(colore(limone, rosso)) -> " << (res ? "SUCCESS (Corretto)" : "FAIL") << endl;
    }

    cout << "\n==========================================================" << endl;
    cout << "   FINE BENCHMARK" << endl;
    cout << "==========================================================" << endl;

    return 0;
}

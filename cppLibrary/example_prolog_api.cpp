#include <SWI-cpp2.h>
#include <iostream>
#include <string>

int main() {
    static int argc = 3;
    static const char* argv[] = {"libswipl.so", "-g", "true", nullptr};
    PlEngine engine(argc, (char**)argv);

    std::cout << "=== TEST MULTI-AGENTE (MODULI PROLOG) ===" << std::endl;

    try {
        // --- CONFIGURAZIONE AGENTE 1 ---
        // Carichiamo un belief p(val1) nel modulo 'agente1'
        PlCall("agente1:assertz(belief(1, p(val1)))");
        std::cout << "[Agente 1] Caricato: p(val1)" << std::endl;

        // --- CONFIGURAZIONE AGENTE 2 ---
        // Carichiamo un belief q(val2) nel modulo 'agente2'
        PlCall("agente2:assertz(belief(2, q(val2)))");
        std::cout << "[Agente 2] Caricato: q(val2)" << std::endl;

        // --- TEST DI ISOLAMENTO ---

        // 1. Agente 1 cerca il PROPRIO belief
        std::cout << "\nQuery: agente1 cerca p(val1)... ";
        if (PlCall("agente1:belief(_, p(val1))")) {
            std::cout << "SUCCESS" << std::endl;
        } else {
            std::cout << "FAIL" << std::endl;
        }

        // 2. Agente 2 cerca il belief dell'Agente 1 (p(val1))
        std::cout << "Query: agente2 cerca p(val1)... ";
        if (PlCall("agente2:belief(_, p(val1))")) {
            std::cout << "SUCCESS" << std::endl;
        } else {
            std::cout << "FAIL (Corretto: l'isolamento funziona)" << std::endl;
        }

        // 3. Agente 2 cerca il PROPRIO belief
        std::cout << "Query: agente2 cerca q(val2)... ";
        if (PlCall("agente2:belief(_, q(val2))")) {
            std::cout << "SUCCESS" << std::endl;
        } else {
            std::cout << "FAIL" << std::endl;
        }

    } catch (const PlException& e) {
        std::cerr << "Errore Prolog: " << e.as_string() << std::endl;
        return 1;
    }

    return 0;
}

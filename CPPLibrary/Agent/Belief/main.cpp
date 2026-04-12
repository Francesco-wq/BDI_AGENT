#include "Visitor.h"
#include "EvalVisitor.h"
#include <iostream>
#include <vector>

int main() {
    // --- 1. SETUP KNOWLEDGE BASE ---
    std::vector<Belief> kb;
    
    // Sam ha la chiave "K1"
    kb.push_back(Belief("ha_chiave", {Term("sam", INT), Term("K1", INT)}));

    // La porta "D1" richiede la chiave "K1"
    kb.push_back(Belief("richiede", {Term("D1", INT), Term("K1", INT)}));

    // --- 2. COSTRUZIONE DELLA REGOLA ---
    // Variabili: Persona, Porta, IdChiave
    Term varPersona("Persona", VARIABLE);
    Term varPorta("Porta", VARIABLE);
    Term varIdChiave("IdChiave", VARIABLE);

    // Definizione dei sotto-belief per la regola
    // ha_chiave(Persona, IdChiave)
    Belief* condChiave = new Belief("ha_chiave", {varPersona, varIdChiave});
    
    // richiede(Porta, IdChiave)
    Belief* condPorta = new Belief("richiede", {varPorta, varIdChiave});

    // La regola finale è l'AND dei due
    Node* regolaPuoAprire = new AND(condChiave, condPorta);

    // --- 3. TEST DI VALUTAZIONE ---
    std::map<std::string, std::string> memoria;
    memoria["Persona"] = "sam";
    memoria["Porta"] = "D1";

    std::cout << "=== TEST ESISTENZA CORRELATA ===" << std::endl;
    std::cout << "Verifica se '" << memoria["Persona"] << "' puo' aprire '" << memoria["Porta"] << "'..." << std::endl;

    EvalVisitor v(kb, memoria);

    try {
        bool risultato = std::any_cast<bool>(regolaPuoAprire->accept(v));

        std::cout << "\nEsito: " << (risultato ? "ACCESSO CONSENTITO" : "ACCESSO NEGATO") << std::endl;
    } catch (const std::exception& e) {
        std::cerr << "Errore: " << e.what() << std::endl;
    }

    return 0;
}

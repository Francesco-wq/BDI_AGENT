#include <iostream>
#include <cassert>
#include "../transpiler_python/cppLibrary/bdi_core.hpp"

using namespace bdi;

int main() {
    std::cout << "--- Avvio Unit Test Unificazione Union-Find ---" << std::endl;

    Substitution subst;

    // Test 1: Unificazione Semplice
    Term x("X", true);
    Term y("Y", true);
    Term val(42.0);

    std::cout << "1. Unifico X con Y..." << std::endl;
    assert(unify(x, y, subst));
    
    std::cout << "2. Unifico Y con 42..." << std::endl;
    assert(unify(y, val, subst));

    // Test 2: Path Compression
    std::cout << "3. Verifico Path Compression per X..." << std::endl;
    Term root = find_root(x, subst);
    assert(root.is_number() && root.as_double() == 42.0);
    // Dopo find_root, subst["X"] dovrebbe essere direttamente 42.0
    assert(subst["X"].is_number() && subst["X"].as_double() == 42.0);
    std::cout << "   [OK] X punta direttamente a 42." << std::endl;

    // Test 3: Unificazione Liste
    std::cout << "4. Test Unificazione Liste [X, 10] e [42, Z]..." << std::endl;
    Term list1({Term("X", true), Term(10.0)});
    Term list2({Term(42.0), Term("Z", true)});
    
    assert(unify(list1, list2, subst));
    assert(find_root(Term("Z", true), subst).as_double() == 10.0);
    std::cout << "   [OK] Liste unificate, Z = 10." << std::endl;

    // Test 4: Letterali
    std::cout << "5. Test Letterali nemico(X, A) e nemico(42, 'mario')..." << std::endl;
    Literal l1("nemico", {Term("X", true), Term("A", true)});
    Literal l2("nemico", {Term(42.0), Term("mario")});
    
    Substitution s2;
    assert(l1.unify_with(l2, s2));
    assert(s2["X"].as_double() == 42.0);
    assert(s2["A"].as_string() == "mario");
    std::cout << "   [OK] Letterali unificati correttamente." << std::endl;

    std::cout << "--- TUTTI I TEST PASSATI CON SUCCESSO ---" << std::endl;
    return 0;
}

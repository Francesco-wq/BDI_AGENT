#include <iostream>
#include <SWI-cpp2.h>

int main(int argc, char *argv[]) {
    PlEngine engine(argc, argv);

    try {
        // 1. Carica il file
        PlTermv pav_consult(1);
        (void)pav_consult[0].unify_term(PlTerm_atom("sistema.pl"));  // unify_term invece di =
        (void)PlQuery("consult", pav_consult).next_solution();

        // 2. Inserimento fatti
        PlCall("assertz(fact(belief, 1, mario, energia, [80], [], true)).");
        PlCall("assertz(fact(piano,  3, mario, cucina, [], [], true)).");
        PlCall("assertz(fact(piano,  5, mario, cucina, [], [], (fact(belief, _, mario, energia, [E], _, _), E > 50))).");

        // 3. findall tramite term_to_atom + call
        std::string findall_str = "findall(PlanID, match_fact(piano, PlanID, mario, cucina, [], []), Rows)";
        std::cout << "Eseguo: " << findall_str << std::endl;

        PlTermv pav(2);
        (void)pav[1].unify_term(PlTerm_atom(findall_str));
        (void)PlQuery("term_to_atom", pav).next_solution();

        PlTermv cav(1);
        (void)cav[0].unify_term(pav[0]);
        PlQuery q("call", cav);

        if (q.next_solution()) {
            // Rows = terzo argomento di findall(Template, Goal, Rows)
            PlTerm rows = pav[0][3];

            // Iterazione lista senza PlTail — usando nth1 via Prolog
            // prima leggiamo la lunghezza
            PlTermv lav(2);
            (void)lav[0].unify_term(rows);
            PlQuery len_q("length", lav);

            int len = 0;
            if (len_q.next_solution())
                len = lav[1].as_int();

            std::cout << "Piani trovati: " << len << "\n";

            // Leggi ogni elemento con nth1
            for (int i = 1; i <= len; i++) {
                PlTermv nav(3);
                (void)nav[0].unify_term(PlTerm_integer(i)); // Index (i)
                (void)nav[1].unify_term(rows); // Lista (rows)
                PlQuery eq("nth1", nav); // Estrae Elemento
                if (eq.next_solution()) {
                    PlTerm elem = nav[2];
                    std::cout << " -> Piano trovato: " << elem.as_string() << "\n";
                }
            }
            if (len == 0) std::cout << "Lista vuota — nessun piano matcha\n";
        } else { std::cout << "FALLIMENTO: la query non ha avuto successo\n"; }

    } catch (const PlException& ex) {
        std::cerr << "ERRORE PROLOG: " << ex.as_string() << std::endl;
    }

    return 0;
}
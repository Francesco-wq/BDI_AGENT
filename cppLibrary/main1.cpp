#include <iostream>
#include <SWI-cpp2.h>

#include "Agent/Agent.h"
#include "Agent/Action/Action.h"
#include "Agent/Fact/Fact.h"
#include "Agent/PrologUtils/PrologUtils.h"

int main(int argc, char *argv[]) {
    PlEngine engine(argc, argv);
    std::vector<Belief> beliefs = {
        Belief("energia", "80", "", "true"),
        Belief("posizione", "cucina", "", "true")
    };

    std::vector<Plan> plans = {
        Plan("cucina", "", "", "true"),
        Plan("cucina", "", "", "(fact(b, _, mario, energia, [E], _, _), E > 50)")
    };

    Agent* agent = new Agent("mario", plans, beliefs);
    try {
        PlTermv pav_consult(1);
        (void)pav_consult[0].unify_term(PlTerm_atom("sistema.pl")); 
        (void)PlQuery("consult", pav_consult).next_solution();

        std::cout << "AGENTE CREAETO :) \n";
        /*
        PlCall("assertz(fact(belief, 1, mario, energia, [80], [], true)).");
        PlCall("assertz(fact(piano,  3, mario, cucina, [], [], true)).");
        PlCall("assertz(fact(piano,  5, mario, cucina, [], [], (fact(belief, _, mario, energia, [E], _, _), E > 50))).");

        std::string findall_str = "findall(PlanID, match_fact(piano, PlanID, mario, cucina, [], []), Rows)";
        std::cout << "Eseguo: " << findall_str << std::endl;

        PlTermv pav(2);
        (void)pav[1].unify_term(PlTerm_atom(findall_str));
        (void)PlQuery("term_to_atom", pav).next_solution();

        PlTermv cav(1);
        (void)cav[0].unify_term(pav[0]);
        PlQuery q("call", cav);

        if (q.next_solution()) {
            PlTerm rows = pav[0][3];
            PlTermv lav(2);
            (void)lav[0].unify_term(rows);
            PlQuery len_q("length", lav);

            int len = 0;
            if (len_q.next_solution())
                len = lav[1].as_int();

            std::cout << "Piani trovati: " << len << "\n";
            for (int i = 1; i <= len; i++) {
                PlTermv nav(3);
                (void)nav[0].unify_term(PlTerm_integer(i));
                (void)nav[1].unify_term(rows);
                PlQuery eq("nth1", nav);
                if (eq.next_solution()) {
                    PlTerm elem = nav[2];
                    std::cout << " -> Piano trovato: " << elem.as_string() << "\n";
                }
            }
            if (len == 0) std::cout << "Lista vuota — nessun piano matcha\n";
        } else { std::cout << "FALLIMENTO: la query non ha avuto successo\n"; }
        */
    } catch (const PlException& ex) {
        std::cerr << "ERRORE PROLOG: " << ex.as_string() << std::endl;
    }

    return 0;
}
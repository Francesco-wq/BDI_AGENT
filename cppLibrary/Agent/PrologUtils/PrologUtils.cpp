#include "PrologUtils.h"
#include "../Fact/Fact.h"
#include <SWI-cpp2.h>
#include <vector>

std::vector<int> GetFactId(Fact* fact, std::string agentName, bool PlanBelief) {

    std::vector<int> result;
    std::string findAll =   "findall(" + std::to_string(fact->GetID()) + ", match_fact(" + ((PlanBelief)?"p":"b") + ", " + std::to_string(fact->GetID()) + 
                            ", " + agentName + ", " + fact->GetFunctor() + 
                            ", [" + fact->GetArgs() + "], [" + fact->GetAnnots() + "]), R)";

    std::cout << findAll << std::endl;
    try{
        PlTermv pav(2);
        (void)pav[1].unify_term(PlTerm_atom(findAll));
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
            if (len_q.next_solution()) len = lav[1].as_int();
            for (int i = 1; i <= len; i++) {
                PlTermv nav(3);
                (void)nav[0].unify_term(PlTerm_integer(i));
                (void)nav[1].unify_term(rows);
                PlQuery eq("nth1", nav);
                if (eq.next_solution()) {
                    PlTerm elem = nav[2];
                    result.push_back(elem.as_int());
                }
            }
        }
    } catch (const PlException& ex) {
        std::cerr << "ERRORE PROLOG: " << ex.as_string() << std::endl;
    }
    return result;
}
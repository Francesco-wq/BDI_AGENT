#ifndef BDI_RESOLUTION_HPP
#define BDI_RESOLUTION_HPP

#include "Types.hpp"
#include <vector>
#include <string>

namespace bdi {

// ============================================================================
// 1. CLASS DEFINITIONS (Interfaces)
// ============================================================================

/**
 * @struct Clause
 * @brief Rappresenta una regola o un fatto nel database di risoluzione Prolog.
 * 
 * Una clausola è la forma logica `Testa :- Corpo`. 
 * Se il corpo è vuoto (nessuna condizione), la clausola rappresenta un **fatto** sempre vero.
 * Se il corpo contiene dei letterali, rappresenta una **regola**: la Testa è vera se e solo se 
 * tutti i letterali nel Corpo possono essere dimostrati.
 */
struct Clause {
    Literal head;
    std::vector<Literal> body;

    Clause(Literal h, std::vector<Literal> b = {});
};

/**
 * @class ResolutionEngine
 * @brief Motore di risoluzione logica Prolog-style (Horn Clauses).
 * 
 * Implementa un sistema di dimostrazione automatica dei teoremi tramite DFS (Depth-First Search) 
 * e unificazione. È in grado di elaborare regole complesse per dedurre nuove informazioni 
 * a partire dalla `BeliefBase`. Utilizza il meccanismo di *Standardize Apart* per rinominare 
 * le variabili a ogni istanziazione di una regola, prevenendo collisioni.
 */
class ResolutionEngine {
private:
    std::vector<Clause> database;
    int variable_suffix_counter; // Contatore per generare variabili uniche

    Clause standardize_apart(const Clause& clause);
    bool resolve_dfs(std::vector<Literal> goals, Substitution& uf);

public:
    ResolutionEngine();

    /**
     * @brief Carica una nuova regola o un fatto nel database di risoluzione.
     * @param clause L'oggetto Clause da inserire (fatto o regola).
     */
    void add_clause(Clause clause);

    /**
     * @brief Interroga il sistema per dimostrare un goal logico iniziale.
     * 
     * Il motore cercherà nel database una clausola la cui testa unifica con la query.
     * Se la clausola è una regola, proverà ricorsivamente a risolvere tutti i subgoal
     * presenti nel corpo della regola (DFS). Gestisce il backtracking in caso di vicoli ciechi.
     * 
     * @param query Il letterale da dimostrare (es. `nonno(X, "andrea")`).
     * @param uf Struttura `UnionFind` passata per riferimento che conterrà i binding finali in caso di successo.
     * @return true se il goal può essere dimostrato, false altrimenti.
     */
    bool query(const Literal& query, Substitution& uf);
};

// ============================================================================
// 2. FREE FUNCTIONS DECLARATIONS
// ============================================================================

Term rename_term_vars(const Term& t, int suffix);
Literal rename_literal_vars(const Literal& lit, int suffix);

// ============================================================================
// 3. INLINE IMPLEMENTATIONS
// ============================================================================

// --- Clause Implementations ---

inline Clause::Clause(Literal h, std::vector<Literal> b) 
    : head(std::move(h)), body(std::move(b)) {}

// --- Free Functions Implementations ---

inline Term rename_term_vars(const Term& t, int suffix) {
    if (t.is_variable()) {
        return Term(t.get_name() + "_" + std::to_string(suffix), true);
    }
    if (t.is_list()) {
        std::vector<Term> new_list;
        new_list.reserve(t.get_list().size());
        for (const auto& item : t.get_list()) {
            new_list.push_back(rename_term_vars(item, suffix));
        }
        return Term(new_list);
    }
    if (t.is_compound()) {
        const auto& lit = t.get_literal();
        std::vector<Term> new_args;
        new_args.reserve(lit.args.size());
        for (const auto& arg : lit.args) {
            new_args.push_back(rename_term_vars(arg, suffix));
        }
        std::vector<Term> new_anns;
        new_anns.reserve(lit.annotations.size());
        for (const auto& ann : lit.annotations) {
            new_anns.push_back(rename_term_vars(ann, suffix));
        }
        return Term(Literal(lit.functor, new_args, new_anns));
    }
    return t; // Stringhe e Numeri rimangono invariati
}

inline Literal rename_literal_vars(const Literal& lit, int suffix) {
    std::vector<Term> new_args;
    new_args.reserve(lit.args.size());
    for (const auto& arg : lit.args) {
        new_args.push_back(rename_term_vars(arg, suffix));
    }
    std::vector<Term> new_anns;
    new_anns.reserve(lit.annotations.size());
    for (const auto& ann : lit.annotations) {
        new_anns.push_back(rename_term_vars(ann, suffix));
    }
    return Literal(lit.functor, new_args, new_anns);
}

// --- ResolutionEngine Implementations ---

inline ResolutionEngine::ResolutionEngine() : variable_suffix_counter(0) {}

inline Clause ResolutionEngine::standardize_apart(const Clause& clause) {
    int suffix = ++variable_suffix_counter;
    Literal new_head = rename_literal_vars(clause.head, suffix);
    std::vector<Literal> new_body;
    new_body.reserve(clause.body.size());
    for (const auto& body_lit : clause.body) {
        new_body.push_back(rename_literal_vars(body_lit, suffix));
    }
    return Clause(new_head, new_body);
}

inline bool ResolutionEngine::resolve_dfs(std::vector<Literal> goals, Substitution& uf) {
    if (goals.empty()) {
        return true; 
    }

    Literal current_goal = goals.front();
    std::vector<Literal> remaining_goals(goals.begin() + 1, goals.end());

    for (const auto& clause : database) {
        size_t checkpoint = uf.save_point();
        Clause fresh_clause = standardize_apart(clause);

        if (current_goal.unify_with(fresh_clause.head, uf)) {
            std::vector<Literal> next_goals = fresh_clause.body;
            next_goals.insert(next_goals.end(), remaining_goals.begin(), remaining_goals.end());

            if (resolve_dfs(next_goals, uf)) {
                return true;
            }
        }
        uf.rollback(checkpoint);
    }
    return false;
}

inline void ResolutionEngine::add_clause(Clause clause) {
    database.push_back(std::move(clause));
}

inline bool ResolutionEngine::query(const Literal& query_lit, Substitution& uf) {
    std::vector<Literal> goals = { query_lit };
    return resolve_dfs(goals, uf);
}

} // namespace bdi

#endif // BDI_RESOLUTION_HPP

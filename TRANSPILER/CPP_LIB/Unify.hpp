/**
 * @file Unify.hpp
 * @brief Algoritmo di unificazione per i termini logici del motore BDI.
 */

#ifndef BDI_UNIFY_HPP
#define BDI_UNIFY_HPP

#include <vector>
#include "UnionFind.hpp"
#include "Literal.hpp"

namespace bdi {

/**
 * @brief Dereferenzia completamente un termine rispetto alla sostituzione.
 *
 * Segue la catena di binding fino a un termine non-variabile o variabile libera.
 * @note find interno può fare path compression (side-effect sul trail).
 */
Term find_root(const Term& t, Substitution& uf);

/**
 * @brief Unifica due termini, modificando uf in caso di successo.
 *
 * Casi gestiti:
 *  - Uguali strutturalmente       → successo senza modifiche
 *  - Variabile vs termine         → bind (occur check non eseguito)
 *  - Due variabili                → unite nel Union-Find
 *  - [H|T] vs lista concreta      → unifica H con primo elemento, T con resto
 *  - Due liste                    → unificazione posizionale
 *  - Due COMPOUND                 → delega a Literal::unify_with
 *  - Tipi diversi (no variabile)  → fallimento
 *
 * @warning In caso di fallimento parziale alcune modifiche possono essere già
 *          applicate a uf. Usare save_point()+rollback() per atomicità.
 */
bool unify(Term t1, Term t2, Substitution& uf);

// =============================================================================
// Implementazioni inline
// =============================================================================

inline Term find_root(const Term& t, Substitution& uf) {
    return t.is_variable() ? uf.resolve(t.get_name()) : t;
}

/**
 * @brief Unifica un pattern [Head|Tail] con una lista concreta.
 * @note Non gestisce il caso other sia anch'esso LIST_CONS.
 */
inline bool unify_list_cons(Term pattern, Term other, Substitution& uf) {
    other = find_root(other, uf);
    if (!other.is_list()) return false;

    const auto& lst = other.get_list();
    if (lst.empty()) return false; // [H|T] non può matchare [].

    if (!unify(pattern.list_head(), lst[0], uf)) return false;

    std::vector<Term> rest(lst.begin() + 1, lst.end());
    return unify(pattern.list_tail(), Term(rest), uf);
}

inline bool unify(Term t1, Term t2, Substitution& uf) {
    t1 = find_root(t1, uf);
    t2 = find_root(t2, uf);

    if (t1 == t2) return true;

    if (t1.is_variable() && t2.is_variable()) {
        uf.unite(uf.get_or_create(t1.get_name()), uf.get_or_create(t2.get_name()));
        return true;
    }

    if (t1.is_variable()) { uf.bind(uf.get_or_create(t1.get_name()), t2); return true; }
    if (t2.is_variable()) { uf.bind(uf.get_or_create(t2.get_name()), t1); return true; }

    if (t1.is_list_cons() || t2.is_list_cons()) {
        Term pattern = t1.is_list_cons() ? t1 : t2;
        Term other   = t1.is_list_cons() ? t2 : t1;
        return unify_list_cons(pattern, other, uf);
    }

    if (t1.type != t2.type) return false;

    if (t1.type == Term::LIST) {
        const auto& l1 = t1.get_list();
        const auto& l2 = t2.get_list();
        if (l1.size() != l2.size()) return false;
        for (size_t i = 0; i < l1.size(); ++i)
            if (!unify(l1[i], l2[i], uf)) return false;
        return true;
    }

    if (t1.type == Term::COMPOUND)
        return t1.get_literal().unify_with(t2.get_literal(), uf);

    return t1.term_value == t2.term_value;
}

} // namespace bdi

#endif // BDI_UNIFY_HPP

/**
 * @file Literal.hpp
 * @brief Fatto o predicato logico con annotazioni opzionali.
 *
 * @note Catena include per rompere Term ↔ Literal:
 *   Term.hpp (fwd decl Literal) → UnionFind.hpp → Literal.hpp → Term_impl.hpp
 *   Literal.hpp usa una fwd decl di unify() per poterla chiamare nell'inline,
 *   la definizione completa arriva da Unify.hpp incluso in bdi_core.hpp.
 */

#ifndef BDI_LITERAL_HPP
#define BDI_LITERAL_HPP

#include <string>
#include <vector>

#include "Term.hpp"
#include "UnionFind.hpp"

namespace bdi {

// Forward declaration di unify: il corpo di unify_with la chiama inline,
// ma la definizione completa è in Unify.hpp (incluso dopo da bdi_core.hpp).
bool unify(Term t1, Term t2, Substitution& uf);

/**
 * @struct Literal
 * @brief Fatto o predicato logico con annotazioni opzionali.
 *
 * Rappresenta espressioni come `padre(giovanni, mario)[source(self)]`.
 *   - functor     : nome del predicato
 *   - args        : argomenti posizionali (possono contenere variabili)
 *   - annotations : meta-informazioni opzionali (non ordinate)
 *
 * @note L'unificazione delle annotazioni è non ordinata: ogni annotazione
 *       del pattern deve unificarsi con almeno una del fatto concreto.
 *       Questo rispecchia la semantica AgentSpeak.
 *
 * @warning Stesso funtore ma arietà diversa → non si unifica: f(1) ≠ f(1,2).
 */
struct Literal {
    std::string       functor;
    std::vector<Term> args;
    std::vector<Term> annotations;

    Literal(std::string f, std::vector<Term> a = {}, std::vector<Term> ann = {});

    /**
     * @brief Tenta l'unificazione con altro, modificando uf.
     *
     * Verifica funtore+arietà (fail veloce), unifica args posizionalmente,
     * poi verifica che ogni annotazione di *this unifichi con almeno una di other.
     * In caso di fallimento esegue rollback completo della sostituzione.
     *
     * @note Complessità O(n·m) sulle annotazioni. Accettabile per BB tipiche.
     */
    bool unify_with(const Literal& other, Substitution& uf) const;

    /// @return Stringa nella notazione "functor(arg1,...)[ann1,...]".
    std::string to_string() const;

    bool operator==(const Literal& other) const;
};

// =============================================================================
// Implementazioni inline
// =============================================================================

inline Literal::Literal(std::string f, std::vector<Term> a, std::vector<Term> ann)
    : functor(std::move(f)), args(std::move(a)), annotations(std::move(ann)) {}

inline bool Literal::unify_with(const Literal& other, Substitution& uf) const {
    if (functor != other.functor || args.size() != other.args.size())
        return false;

    size_t cp = uf.save_point();

    for (size_t i = 0; i < args.size(); ++i) {
        if (!unify(args[i], other.args[i], uf)) {
            uf.rollback(cp);
            return false;
        }
    }

    // Unificazione non ordinata delle annotazioni.
    for (const auto& our_ann : annotations) {
        bool found = false;
        for (const auto& their_ann : other.annotations) {
            size_t ann_cp = uf.save_point();
            if (unify(our_ann, their_ann, uf)) { found = true; break; }
            uf.rollback(ann_cp);
        }
        if (!found) { uf.rollback(cp); return false; }
    }

    return true;
}

inline std::string Literal::to_string() const {
    std::string s = functor;

    if (!args.empty()) {
        s += "(";
        for (size_t i = 0; i < args.size(); ++i)
            s += args[i].to_string() + (i + 1 < args.size() ? "," : "");
        s += ")";
    }

    if (!annotations.empty()) {
        s += "[";
        for (size_t i = 0; i < annotations.size(); ++i)
            s += annotations[i].to_string() + (i + 1 < annotations.size() ? "," : "");
        s += "]";
    }

    return s;
}

inline bool Literal::operator==(const Literal& other) const {
    return functor     == other.functor
        && args        == other.args
        && annotations == other.annotations;
}

} // namespace bdi

// Incluso QUI, dopo Literal completo, per i metodi di Term che toccano
// Literal e ListCons (to_string, operator==, costruttori Term(Literal) e Term(head,tail)).
#include "Term_impl.hpp"

#endif // BDI_LITERAL_HPP

/**
 * @file Term.hpp
 * @brief Unità atomica di informazione del motore logico BDI.
 *
 * @note Dipendenze cicliche gestite con forward declarations:
 *   - Term usa ListCons e Literal solo via shared_ptr → bastano fwd decl
 *   - I metodi che toccano ListCons/Literal completi sono in Term_impl.hpp,
 *     incluso da Literal.hpp dopo che Literal è completamente definita.
 */

#ifndef BDI_TERM_HPP
#define BDI_TERM_HPP

#include <memory>
#include <string>
#include <variant>
#include <vector>

namespace bdi {

// Forward declarations: shared_ptr non richiede definizione completa.
struct ListCons;
struct Literal;
struct UnionFind;

/**
 * @struct Term
 * @brief Mattoncino logico fondamentale dell'agente BDI.
 *
 * Un `Term` è la struttura dati centrale del motore di inferenza. Modella ogni
 * valore che può apparire come argomento di un letterale, in una belief, in un
 * goal o in un piano.
 *
 * I tipi supportati sono:
 *  - `STRING`    : costante stringa (es. `"mario"`, `"acceso"`)
 *  - `NUMBER`    : costante numerica a virgola mobile (es. `42.0`, `3.14`)
 *  - `VARIABLE`  : variabile non ancora assegnata (es. `X`, `Who`)
 *  - `LIST`      : lista ground o parzialmente istanziata (es. `[1, 2, 3]`)
 *  - `LIST_CONS` : pattern di destrutturazione Prolog [Head|Tail]
 *  - `COMPOUND`  : termine composto / funtore (wrappa un `Literal`)
 *
 * @note I tipi COMPOUND e LIST_CONS usano shared_ptr per rompere la dipendenza
 *       ciclica Term → Literal/ListCons → Term.
 *
 * @warning I getter (get_name, get_list, get_literal ecc.) non fanno type-check:
 *          usare sempre i predicati is_*() prima per evitare bad_variant_access.
 */
struct Term {
    enum Type { STRING, NUMBER, VARIABLE, LIST, LIST_CONS, COMPOUND };

    using Value = std::variant<
        std::string,                ///< STRING o VARIABLE
        double,                     ///< NUMBER
        std::vector<Term>,          ///< LIST
        std::shared_ptr<ListCons>,  ///< LIST_CONS — shared_ptr rompe il ciclo
        std::shared_ptr<Literal>    ///< COMPOUND  — shared_ptr rompe il ciclo
    >;

    Type  type;
    Value term_value;

    // ── Costruttori ───────────────────────────────────────────────────────────

    Term();
    Term(std::string s, bool is_var = false);
    Term(double n);
    Term(const char* s);
    Term(std::vector<Term> l);
    Term(Term head, Term tail);    ///< Crea pattern [Head|Tail]. Impl in Term_impl.hpp.
    Term(const Literal& lit);      ///< Wrappa Literal come COMPOUND. Impl in Term_impl.hpp.

    // ── Predicati di tipo ─────────────────────────────────────────────────────

    bool is_variable()  const;
    bool is_list()      const;
    bool is_list_cons() const;
    bool is_number()    const;
    bool is_compound()  const;

    // ── Accessori ─────────────────────────────────────────────────────────────

    /// @pre is_list_cons(). @warning bad_variant_access altrimenti. Impl in Term_impl.hpp.
    Term list_head() const;
    Term list_tail() const;

    /// @pre type == STRING || type == VARIABLE. @warning bad_variant_access altrimenti.
    std::string get_name() const;

    /// @pre is_list(). @return Riferimento zero-copy.
    const std::vector<Term>& get_list() const;

    /// @pre is_compound(). @return Riferimento zero-copy. Impl in Term_impl.hpp.
    const Literal& get_literal() const;

    /// @return double se is_number(), altrimenti 0.0 (silenzioso).
    double as_double() const;

    /// @return Stringa se STRING||VARIABLE, altrimenti "" (silenzioso).
    std::string as_string() const;

    /// Serializzazione human-readable. Impl in Term_impl.hpp (dipende da Literal).
    std::string to_string() const;

    /// Uguaglianza strutturale. Impl in Term_impl.hpp (dipende da Literal::operator==).
    bool operator==(const Term& other) const;
    bool operator!=(const Term& other) const;
};

// =============================================================================
// Implementazioni inline che NON richiedono Literal o ListCons completi
// =============================================================================

inline Term::Term() : type(STRING), term_value("") {}

inline Term::Term(std::string s, bool is_var)
    : type(is_var ? VARIABLE : STRING), term_value(std::move(s)) {}

inline Term::Term(double n) : type(NUMBER), term_value(n) {}

inline Term::Term(const char* s) : type(STRING), term_value(std::string(s)) {}

inline Term::Term(std::vector<Term> l) : type(LIST), term_value(std::move(l)) {}

inline bool Term::is_variable()  const { return type == VARIABLE;  }
inline bool Term::is_list()      const { return type == LIST;       }
inline bool Term::is_list_cons() const { return type == LIST_CONS;  }
inline bool Term::is_number()    const { return type == NUMBER;     }
inline bool Term::is_compound()  const { return type == COMPOUND;   }

inline std::string Term::get_name() const {
    return std::get<std::string>(term_value);
}

inline const std::vector<Term>& Term::get_list() const {
    return std::get<std::vector<Term>>(term_value);
}

inline double Term::as_double() const {
    return type == NUMBER ? std::get<double>(term_value) : 0.0;
}

inline std::string Term::as_string() const {
    return (type == STRING || type == VARIABLE)
        ? std::get<std::string>(term_value) : "";
}

inline bool Term::operator!=(const Term& other) const { return !(*this == other); }

} // namespace bdi

#endif // BDI_TERM_HPP

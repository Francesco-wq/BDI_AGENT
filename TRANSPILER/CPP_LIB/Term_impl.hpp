/**
 * @file Term_impl.hpp
 * @brief Implementazioni di Term che richiedono Literal e ListCons completi.
 *
 * Risolve la dipendenza ciclica Term ↔ Literal:
 *   - Term.hpp: definisce Term con fwd decl di Literal e ListCons
 *   - Literal.hpp: definisce Literal (include Term.hpp)
 *   - Term_impl.hpp: incluso da Literal.hpp in coda, dopo Literal completo
 *
 * @warning Non includere direttamente: includere Literal.hpp.
 */

#ifndef BDI_TERM_IMPL_HPP
#define BDI_TERM_IMPL_HPP

#include "ListCons.hpp"
// Literal.hpp è già incluso da chi include questo file

namespace bdi {

// ── Costruttori che toccano ListCons / Literal ────────────────────────────────

inline Term::Term(Term head, Term tail)
    : type(LIST_CONS),
      term_value(std::make_shared<ListCons>(ListCons{std::move(head), std::move(tail)})) {}

inline Term::Term(const Literal& lit)
    : type(COMPOUND), term_value(std::make_shared<Literal>(lit)) {}

// ── Accessori che dereferenziano shared_ptr ───────────────────────────────────

inline Term Term::list_head() const {
    return std::get<std::shared_ptr<ListCons>>(term_value)->head;
}

inline Term Term::list_tail() const {
    return std::get<std::shared_ptr<ListCons>>(term_value)->tail;
}

inline const Literal& Term::get_literal() const {
    return *std::get<std::shared_ptr<Literal>>(term_value);
}

// ── to_string e operator== richiedono Literal completo ───────────────────────

inline std::string Term::to_string() const {
    switch (type) {
        case STRING:
        case VARIABLE:
            return std::get<std::string>(term_value);

        case NUMBER: {
            // Rimuove zeri trailing: "42.000000" → "42", "3.140000" → "3.14"
            std::string s = std::to_string(std::get<double>(term_value));
            s.erase(s.find_last_not_of('0') + 1, std::string::npos);
            if (!s.empty() && s.back() == '.') s.pop_back();
            return s;
        }

        case LIST: {
            std::string s = "[";
            const auto& l = get_list();
            for (size_t i = 0; i < l.size(); ++i)
                s += l[i].to_string() + (i + 1 < l.size() ? "," : "");
            return s + "]";
        }

        case LIST_CONS:
            return "[" + list_head().to_string() + "|" + list_tail().to_string() + "]";

        case COMPOUND:
            return get_literal().to_string();

        default:
            return "";
    }
}

inline bool Term::operator==(const Term& other) const {
    if (type != other.type) return false;
    if (type == COMPOUND) return get_literal() == other.get_literal();
    return term_value == other.term_value;
}

} // namespace bdi

#endif // BDI_TERM_IMPL_HPP

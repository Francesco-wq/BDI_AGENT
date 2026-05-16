/**
 * @file Types.hpp
 * @brief Definizioni dei tipi base per la logica BDI.
 */

#ifndef BDI_TYPES_HPP
#define BDI_TYPES_HPP

#include <string>
#include <vector>
#include <map>
#include <variant>
#include <iostream>
#include <memory>

namespace bdi {

struct Literal; // Forward declaration

/**
 * @struct Term
 * @brief Rappresenta un termine logico nel sistema BDI.
 */
struct Term {
    enum Type { STRING, NUMBER, VARIABLE, LIST, COMPOUND } type;
    
    // Usiamo shared_ptr per Literal per evitare dipendenze circolari nel variant
    std::variant<std::string, double, std::vector<Term>, std::shared_ptr<Literal>> term_value;

    Term() : type(STRING), term_value("") {}
    Term(std::string s, bool is_var = false) : type(is_var ? VARIABLE : STRING), term_value(std::move(s)) {}
    Term(double n) : type(NUMBER), term_value(n) {}
    Term(const char* s) : type(STRING), term_value(std::string(s)) {}
    Term(std::vector<Term> l) : type(LIST), term_value(std::move(l)) {}
    Term(const Literal& lit); // Implementazione posticipata

    bool is_variable() const { return type == VARIABLE; }
    bool is_list() const { return type == LIST; }
    bool is_number() const { return type == NUMBER; }
    bool is_compound() const { return type == COMPOUND; }
    
    std::string get_name() const { return std::get<std::string>(term_value); }
    const std::vector<Term>& get_list() const { return std::get<std::vector<Term>>(term_value); }
    const Literal& get_literal() const { return *std::get<std::shared_ptr<Literal>>(term_value); }
    
    double as_double() const { return type == NUMBER ? std::get<double>(term_value) : 0.0; }
    std::string as_string() const { return (type == STRING || type == VARIABLE) ? std::get<std::string>(term_value) : ""; }

    std::string to_string() const; // Implementazione posticipata

    bool operator==(const Term& other) const; // Implementazione posticipata
    bool operator!=(const Term& other) const { return !(*this == other); }
};

/** @brief Tipo alias per rappresentare una mappa di sostituzione (Variable Name -> Value). */
using Substitution = std::map<std::string, Term>;

/**
 * @brief Trova il rappresentante finale (root) di un termine seguendo la catena di variabili.
 */
inline Term find_root(const Term& t, Substitution& subst) {
    if (!t.is_variable()) return t;
    auto it = subst.find(t.get_name());
    if (it == subst.end()) return t;
    Term root = find_root(it->second, subst);
    if (root != it->second) subst[t.get_name()] = root;
    return root;
}

/**
 * @brief Algoritmo di unificazione ottimizzato.
 */
inline bool unify(Term t1, Term t2, Substitution& subst);

/**
 * @struct Literal
 * @brief Rappresenta un letterale logico: funtore(argomenti)[annotazioni].
 */
struct Literal {
    std::string functor;
    std::vector<Term> args;
    std::vector<Term> annotations;

    Literal(std::string f, std::vector<Term> a = {}, std::vector<Term> ann = {}) 
        : functor(std::move(f)), args(std::move(a)), annotations(std::move(ann)) {}

    bool unify_with(const Literal& other, Substitution& subst) const {
        if (functor != other.functor || args.size() != other.args.size()) return false;
        Substitution temp_subst = subst;
        for (size_t i = 0; i < args.size(); ++i) {
            if (!unify(args[i], other.args[i], temp_subst)) return false;
        }
        for (const auto& our_annot : annotations) {
            bool found = false;
            for (const auto& their_annot : other.annotations) {
                Substitution annot_subst = temp_subst;
                if (unify(our_annot, their_annot, annot_subst)) {
                    temp_subst = std::move(annot_subst);
                    found = true;
                    break;
                }
            }
            if (!found) return false;
        }
        subst = std::move(temp_subst);
        return true;
    }

    std::string to_string() const {
        std::string s = functor;
        if (!args.empty()) {
            s += "(";
            for (size_t i = 0; i < args.size(); ++i) {
                s += args[i].to_string() + (i == args.size() - 1 ? "" : ",");
            }
            s += ")";
        }
        return s;
    }

    bool operator==(const Literal& other) const {
        return functor == other.functor && args == other.args && annotations == other.annotations;
    }
};

// --- IMPLEMENTAZIONI POSTICIPATE PER EVITARE DIPENDENZE CIRCOLARI ---

inline Term::Term(const Literal& lit) : type(COMPOUND), term_value(std::make_shared<Literal>(lit)) {}

inline std::string Term::to_string() const {
    if (type == STRING || type == VARIABLE) return std::get<std::string>(term_value);
    if (type == NUMBER) {
        std::string s = std::to_string(std::get<double>(term_value));
        s.erase(s.find_last_not_of('0') + 1, std::string::npos);
        if (!s.empty() && s.back() == '.') s.pop_back();
        return s;
    }
    if (type == LIST) {
        std::string s = "[";
        const auto& l = get_list();
        for (size_t i = 0; i < l.size(); ++i) {
            s += l[i].to_string() + (i == l.size() - 1 ? "" : ",");
        }
        return s + "]";
    }
    if (type == COMPOUND) return get_literal().to_string();
    return "";
}

inline bool Term::operator==(const Term& other) const {
    if (type != other.type) return false;
    if (type == COMPOUND) return get_literal() == other.get_literal();
    return term_value == other.term_value;
}

inline bool unify(Term t1, Term t2, Substitution& subst) {
    t1 = find_root(t1, subst);
    t2 = find_root(t2, subst);
    if (t1 == t2) return true;
    if (t1.is_variable()) { subst[t1.get_name()] = t2; return true; }
    if (t2.is_variable()) { subst[t2.get_name()] = t1; return true; }
    if (t1.type != t2.type) return false;
    if (t1.type == Term::LIST) {
        const auto& l1 = t1.get_list();
        const auto& l2 = t2.get_list();
        if (l1.size() != l2.size()) return false;
        for (size_t i = 0; i < l1.size(); ++i) {
            if (!unify(l1[i], l2[i], subst)) return false;
        }
        return true;
    }
    if (t1.type == Term::COMPOUND) {
        return t1.get_literal().unify_with(t2.get_literal(), subst);
    }
    return t1.term_value == t2.term_value;
}

} // namespace bdi

#endif

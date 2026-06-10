/**
 * @file Types.hpp
 * @brief Tipi base per il ragionamento logico dell'agente BDI.
 *
 * Dichiarazioni in testa, implementazioni inline in coda al file.
 */

#ifndef BDI_TYPES_HPP
#define BDI_TYPES_HPP

#include <algorithm>
#include <memory>
#include <string>
#include <tuple>
#include <unordered_map>
#include <variant>
#include <vector>

namespace bdi {

// ── Forward declarations ─────────────────────────────────────────────────────

struct Literal;
struct Term;
struct ListCons;
struct UnionFind;

using Substitution = UnionFind;

// ── Term ─────────────────────────────────────────────────────────────────────

/**
 * @struct Term
 * @brief Mattoncino logico fondamentale dell'agente BDI.
 * 
 * Un `Term` è l'unità base di informazione. Può rappresentare:
 * - Variabili non ancora assegnate (`X`, `Y`)
 * - Costanti stringa (`"ciao"`) o numeriche (`42.0`)
 * - Liste (`[1, 2, 3]`) e pattern di destrutturazione liste Prolog-style (`[Head|Tail]`)
 * - Composti/Funtori (rappresentati internamente come un `Literal`)
 */
struct Term {
    enum Type { STRING, NUMBER, VARIABLE, LIST, LIST_CONS, COMPOUND };

    using Value = std::variant<
        std::string,
        double,
        std::vector<Term>,
        std::shared_ptr<ListCons>,
        std::shared_ptr<Literal>
    >;

    Type  type;
    Value term_value;

    Term();
    Term(std::string s, bool is_var = false);
    Term(double n);
    Term(const char* s);
    Term(std::vector<Term> l);
    Term(Term head, Term tail);  // pattern [head|tail]
    Term(const Literal& lit);

    bool is_variable()  const;
    bool is_list()      const;
    bool is_list_cons() const;
    bool is_number()    const;
    bool is_compound()  const;

    Term        list_head() const;
    Term        list_tail() const;
    std::string get_name()  const;

    const std::vector<Term>& get_list()    const;
    const Literal&           get_literal() const;

    double      as_double() const;
    std::string as_string() const;
    std::string to_string() const;

    bool operator==(const Term& other) const;
    bool operator!=(const Term& other) const;
};

// ── ListCons ─────────────────────────────────────────────────────────────────

/** 
 * @struct ListCons
 * @brief Pattern lista Prolog-style: [Head|Tail]. 
 * 
 * Utilizzato per il pattern matching ricorsivo e iterazione sulle liste.
 */
struct ListCons {
    Term head;
    Term tail;
};

// ── Literal ──────────────────────────────────────────────────────────────────

/**
 * @struct Literal
 * @brief Fatto o predicato logico.
 * 
 * Rappresenta espressioni come `padre(giovanni, mario)[source(db)]`.
 * Si compone di un nome (functor), una lista di argomenti (`Term`) e una lista di
 * annotazioni opzionali (altri `Term`, comunemente per indicare la sorgente dell'informazione).
 */
struct Literal {
    std::string       functor;
    std::vector<Term> args;
    std::vector<Term> annotations;

    Literal(std::string f, std::vector<Term> a = {}, std::vector<Term> ann = {});

    bool unify_with(const Literal& other, Substitution& uf) const;
    std::string to_string() const;
    bool operator==(const Literal& other) const;
};

// ── UnionFind (Substitution) ─────────────────────────────────────────────────

/**
 * @struct UnionFind
 * @brief Struttura Union-Find con history per backtracking.
 * 
 * Noto anche come `Substitution`, gestisce il binding delle variabili logiche durante
 * l'unificazione (unify). Implementa la compressione dei cammini (path compression)
 * ma mantiene un "trail" (storico) per permettere l'annullamento delle modifiche (rollback)
 * essenziale per la risoluzione non deterministica tipica del Prolog.
 */
struct UnionFind {
    struct Node {
        int  parent;
        int  rank;
        Term value;

        Node(int id, Term t);
    };

    std::unordered_map<std::string, int> var_to_id;
    std::vector<Node>                    nodes;

    using TrailEntry = std::tuple<int, int, int, Term>;
    std::vector<TrailEntry> trail;

    int  get_or_create(const std::string& name);
    int  find(int x);
    void unite(int x, int y);
    void bind(int var_id, const Term& t);
    Term resolve(const std::string& name);
    size_t save_point() const;
    void rollback(size_t checkpoint);
};

// ── Funzioni libere ──────────────────────────────────────────────────────────

Term find_root(const Term& t, Substitution& uf);
bool unify(Term t1, Term t2, Substitution& uf);

// =============================================================================
// Implementazioni inline
// =============================================================================

// ── Term ─────────────────────────────────────────────────────────────────────

inline Term::Term() : type(STRING), term_value("") {}

inline Term::Term(std::string s, bool is_var)
    : type(is_var ? VARIABLE : STRING), term_value(std::move(s)) {}

inline Term::Term(double n) : type(NUMBER), term_value(n) {}

inline Term::Term(const char* s) : type(STRING), term_value(std::string(s)) {}

inline Term::Term(std::vector<Term> l) : type(LIST), term_value(std::move(l)) {}

inline Term::Term(Term head, Term tail)
    : type(LIST_CONS),
      term_value(std::make_shared<ListCons>(ListCons{std::move(head), std::move(tail)})) {}

inline Term::Term(const Literal& lit)
    : type(COMPOUND), term_value(std::make_shared<Literal>(lit)) {}

inline bool Term::is_variable()  const { return type == VARIABLE; }
inline bool Term::is_list()      const { return type == LIST; }
inline bool Term::is_list_cons() const { return type == LIST_CONS; }
inline bool Term::is_number()    const { return type == NUMBER; }
inline bool Term::is_compound()  const { return type == COMPOUND; }

inline Term Term::list_head() const {
    return std::get<std::shared_ptr<ListCons>>(term_value)->head;
}

inline Term Term::list_tail() const {
    return std::get<std::shared_ptr<ListCons>>(term_value)->tail;
}

inline std::string Term::get_name() const {
    return std::get<std::string>(term_value);
}

inline const std::vector<Term>& Term::get_list() const {
    return std::get<std::vector<Term>>(term_value);
}

inline const Literal& Term::get_literal() const {
    return *std::get<std::shared_ptr<Literal>>(term_value);
}

inline double Term::as_double() const {
    return type == NUMBER ? std::get<double>(term_value) : 0.0;
}

inline std::string Term::as_string() const {
    return (type == STRING || type == VARIABLE)
        ? std::get<std::string>(term_value) : "";
}

inline std::string Term::to_string() const {
    switch (type) {
        case STRING:
        case VARIABLE:
            return std::get<std::string>(term_value);

        case NUMBER: {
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

inline bool Term::operator!=(const Term& other) const {
    return !(*this == other);
}

// ── Literal ──────────────────────────────────────────────────────────────────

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

    for (const auto& our_ann : annotations) {
        bool found = false;
        for (const auto& their_ann : other.annotations) {
            size_t ann_cp = uf.save_point();
            if (unify(our_ann, their_ann, uf)) {
                found = true;
                break;
            }
            uf.rollback(ann_cp);
        }
        if (!found) {
            uf.rollback(cp);
            return false;
        }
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
    return functor == other.functor
        && args == other.args
        && annotations == other.annotations;
}

// ── UnionFind ────────────────────────────────────────────────────────────────

inline UnionFind::Node::Node(int id, Term t)
    : parent(id), rank(0), value(std::move(t)) {}

inline int UnionFind::get_or_create(const std::string& name) {
    auto it = var_to_id.find(name);
    if (it != var_to_id.end()) return it->second;

    int id = static_cast<int>(nodes.size());
    var_to_id[name] = id;
    nodes.emplace_back(id, Term(name, true));
    return id;
}

inline int UnionFind::find(int x) {
    if (nodes[x].parent == x) return x;
    int root = find(nodes[x].parent);
    if (nodes[x].parent != root) {
        trail.emplace_back(x, nodes[x].parent, nodes[x].rank, nodes[x].value);
        nodes[x].parent = root;
    }
    return root;
}

inline void UnionFind::unite(int x, int y) {
    int rx = find(x);
    int ry = find(y);
    if (rx == ry) return;

    if (nodes[rx].rank < nodes[ry].rank) std::swap(rx, ry);

    trail.emplace_back(ry, nodes[ry].parent, nodes[ry].rank, nodes[ry].value);
    nodes[ry].parent = rx;

    if (nodes[rx].rank == nodes[ry].rank) {
        trail.emplace_back(rx, nodes[rx].parent, nodes[rx].rank, nodes[rx].value);
        nodes[rx].rank++;
    }
}

inline void UnionFind::bind(int var_id, const Term& t) {
    int root = find(var_id);
    trail.emplace_back(root, nodes[root].parent, nodes[root].rank, nodes[root].value);
    nodes[root].value = t;
}

inline Term UnionFind::resolve(const std::string& name) {
    auto it = var_to_id.find(name);
    if (it == var_to_id.end()) return Term(name, true);
    return nodes[find(it->second)].value;
}

inline size_t UnionFind::save_point() const {
    return trail.size();
}

inline void UnionFind::rollback(size_t checkpoint) {
    while (trail.size() > checkpoint) {
        auto& [id, old_parent, old_rank, old_value] = trail.back();
        nodes[id].parent = old_parent;
        nodes[id].rank   = old_rank;
        nodes[id].value  = old_value;
        trail.pop_back();
    }
}

// ── Unificazione ─────────────────────────────────────────────────────────────

inline Term find_root(const Term& t, Substitution& uf) {
    return t.is_variable() ? uf.resolve(t.get_name()) : t;
}

inline bool unify_list_cons(Term pattern, Term other, Substitution& uf) {
    other = find_root(other, uf);
    if (!other.is_list()) return false;

    const auto& lst = other.get_list();
    if (lst.empty()) return false;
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

    if (t1.is_variable()) {
        uf.bind(uf.get_or_create(t1.get_name()), t2);
        return true;
    }

    if (t2.is_variable()) {
        uf.bind(uf.get_or_create(t2.get_name()), t1);
        return true;
    }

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

#endif

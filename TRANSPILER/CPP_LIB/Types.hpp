/**
 * @file Types.hpp
 * @brief Definizioni dei tipi base per la logica dell'agente (Il suo Vocabolario).
 *
 * Rispetto alla versione originale, l'unificazione è stata riscritta usando
 * una struttura Union-Find con:
 *   - path compression in find()
 *   - union by rank in unite()
 *   - unordered_map per lookup O(1) medio invece di O(log n)
 *   - trailing per il rollback (niente copie intere della mappa)
 *
 * Attenzione: l'occur check rimane volutamente assente per le stesse
 * ragioni di performance della versione originale.
 */

#ifndef BDI_TYPES_HPP
#define BDI_TYPES_HPP

#include <string>
#include <vector>
#include <unordered_map>
#include <variant>
#include <memory>
#include <algorithm>

namespace bdi {

struct Literal; // forward declaration

/**
 * @struct Term
 * @brief Il mattoncino base del ragionamento.
 */
struct Term {
    enum Type { STRING, NUMBER, VARIABLE, LIST, COMPOUND } type;

    std::variant<std::string, double, std::vector<Term>, std::shared_ptr<Literal>> term_value;

    Term() : type(STRING), term_value("") {}
    Term(std::string s, bool is_var = false) : type(is_var ? VARIABLE : STRING), term_value(std::move(s)) {}
    Term(double n) : type(NUMBER),   term_value(n) {}
    Term(const char* s) : type(STRING),   term_value(std::string(s)) {}
    Term(std::vector<Term> l) : type(LIST),  term_value(std::move(l)) {}
    Term(const Literal& lit);

    bool is_variable() const { return type == VARIABLE; }
    bool is_list()     const { return type == LIST; }
    bool is_number()   const { return type == NUMBER; }
    bool is_compound() const { return type == COMPOUND; }

    std::string              get_name()    const { return std::get<std::string>(term_value); }
    const std::vector<Term>& get_list()    const { return std::get<std::vector<Term>>(term_value); }
    const Literal&           get_literal() const { return *std::get<std::shared_ptr<Literal>>(term_value); }

    double      as_double() const { return type == NUMBER ? std::get<double>(term_value) : 0.0; }
    std::string as_string() const {
        return (type == STRING || type == VARIABLE) ? std::get<std::string>(term_value) : "";
    }

    std::string to_string() const;
    bool operator==(const Term& other) const;
    bool operator!=(const Term& other) const { return !(*this == other); }
};

/**
 * @struct UnionFind
 * @brief Struttura Union-Find per l'unificazione efficiente.
 *
 * Ogni variabile viene mappata a un intero (il suo "id").
 * I nodi sono organizzati in una foresta; ogni albero rappresenta
 * una classe di equivalenza (cioè un insieme di termini unificati).
 *
 * Operazioni:
 *   - get_or_create : recupera/crea l'id di una variabile   O(1) medio
 *   - find          : trova la radice della classe           O(α(n)) ammortizzato
 *   - unite         : unisce due classi                      O(α(n)) ammortizzato
 *   - resolve       : restituisce il termine legato (se c'è) O(α(n)) ammortizzato
 *   - trail/rollback: annulla le modifiche fatte da un certo punto
 */
struct UnionFind {
    struct Node {
        int  parent;   // indice del nodo padre (-1 = radice)
        int  rank;     // altezza stimata dell'albero (per union by rank)
        Term value;    // termine legato a questo nodo (variabile libera se ancora non legato)

        Node(int id, Term t) : parent(id), rank(0), value(std::move(t)) {}
    };

    std::unordered_map<std::string, int> var_to_id;  // nome variabile -> id nodo
    std::vector<Node> nodes;                          // tutti i nodi

    // Trail: registra (id_nodo, vecchio_parent, vecchio_rank, vecchio_value)
    using TrailEntry = std::tuple<int, int, int, Term>;
    std::vector<TrailEntry> trail;

    /**
     * Restituisce l'id del nodo per la variabile `name`,
     * creandolo se non esiste ancora.
     */
    int get_or_create(const std::string& name) {
        auto it = var_to_id.find(name);
        if (it != var_to_id.end()) return it->second;
        int id = static_cast<int>(nodes.size());
        var_to_id[name] = id;
        nodes.emplace_back(id, Term(name, true));
        return id;
    }

    /**
     * FIND con path compression.
     * Segue i puntatori parent fino alla radice, poi li accorcia tutti.
     */
    int find(int x) {
        if (nodes[x].parent == x) return x;
        int root = find(nodes[x].parent);
        if (nodes[x].parent != root) {
            trail.emplace_back(x, nodes[x].parent, nodes[x].rank, nodes[x].value);
            nodes[x].parent = root;
        }
        return root;
    }

    /**
     * UNITE con union by rank.
     * Unisce le classi di x e y; l'albero più basso diventa figlio di quello più alto.
     */
    void unite(int x, int y) {
        int rx = find(x);
        int ry = find(y);
        if (rx == ry) return; // già nella stessa classe

        // union by rank: l'albero di rango minore diventa figlio
        if (nodes[rx].rank < nodes[ry].rank) std::swap(rx, ry);

        // salva lo stato di ry sul trail prima di modificarlo
        trail.emplace_back(ry, nodes[ry].parent, nodes[ry].rank, nodes[ry].value);
        nodes[ry].parent = rx;

        if (nodes[rx].rank == nodes[ry].rank) {
            trail.emplace_back(rx, nodes[rx].parent, nodes[rx].rank, nodes[rx].value);
            nodes[rx].rank++;
        }
    }

    /**
     * Lega la radice della classe di `var_id` al termine `t`.
     * (Corrisponde all'ELIMINATE di Robinson/Martelli-Montanari)
     */
    void bind(int var_id, const Term& t) {
        int root = find(var_id);
        trail.emplace_back(root, nodes[root].parent, nodes[root].rank, nodes[root].value);
        nodes[root].value = t;
    }

    /**
     * Restituisce il termine al quale la variabile `name` è legata,
     * oppure la variabile stessa se è ancora libera.
     */
    Term resolve(const std::string& name) {
        auto it = var_to_id.find(name);
        if (it == var_to_id.end()) return Term(name, true);   // mai vista: libera
        int root = find(it->second);
        return nodes[root].value;
    }

    /**
     * Restituisce la posizione attuale nel trail.
     * Salvala prima di tentare un'unificazione; usala per rollback in caso di fallimento.
     */
    size_t save_point() const {
        return trail.size();
    }

    /**
     * Annulla tutte le modifiche fatte dopo `checkpoint`.
     * Molto più veloce di copiare l'intera mappa.
     */
    void rollback(size_t checkpoint) {
        while (trail.size() > checkpoint) {
            auto& [id, old_parent, old_rank, old_value] = trail.back();
            nodes[id].parent = old_parent;
            nodes[id].rank   = old_rank;
            nodes[id].value  = old_value;
            trail.pop_back();
        }
    }
};

// Substitution (compatibilità con il resto del sistema)
/**
 * @brief Substitution è ora un alias per UnionFind.
 *
 * Tutto il codice che usava `Substitution` (BeliefBase, Plan, ecc.)
 * continua a funzionare senza modifiche: basta aggiornare questo alias.
 */
using Substitution = UnionFind;

/**
 * @brief Segue il filo rosso delle variabili fino al valore finale.
 * Ora delega semplicemente alla struttura Union-Find.
 */
inline Term find_root(const Term& t, Substitution& uf) {
    if (!t.is_variable()) return t;
    return uf.resolve(t.get_name());
}

inline bool unify(Term t1, Term t2, Substitution& uf);  // forward declaration

/**
 * @struct Literal
 * @brief Rappresenta un'intera frase logica (es: macchina(x, guasta)[oggi]).
 * Invariato nella struttura; unify_with usa ora il trail per il rollback.
 */
struct Literal {
    std::string       functor;
    std::vector<Term> args;
    std::vector<Term> annotations;

    Literal(std::string f, std::vector<Term> a = {}, std::vector<Term> ann = {})
        : functor(std::move(f)), args(std::move(a)), annotations(std::move(ann)) {}

    /**
     * @brief Prova a unificare questo letterale con un altro.
     *
     * Usa il trail di UnionFind per il rollback:
     * niente copie dell'intera struttura, solo le entry modificate.
     */
    bool unify_with(const Literal& other, Substitution& uf) const {
        if (functor != other.functor || args.size() != other.args.size()) return false;

        // Salva il punto di checkpoint prima di qualsiasi modifica
        size_t cp = uf.save_point();

        // Prova a unificare gli argomenti uno ad uno
        for (size_t i = 0; i < args.size(); ++i) {
            if (!unify(args[i], other.args[i], uf)) {
                uf.rollback(cp);   // annulla tutto, nessuna copia necessaria
                return false;
            }
        }

        // Prova a unificare le annotazioni (semantica: ogni nostra annotazione
        // deve matchare almeno una annotazione dell'altro letterale)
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

    std::string to_string() const {
        std::string s = functor;
        if (!args.empty()) {
            s += "(";
            for (size_t i = 0; i < args.size(); ++i)
                s += args[i].to_string() + (i == args.size() - 1 ? "" : ",");
            s += ")";
        }
        if (!annotations.empty()) {
            s += "[";
            for (size_t i = 0; i < annotations.size(); ++i)
                s += annotations[i].to_string() + (i == annotations.size() - 1 ? "" : ",");
            s += "]";
        }
        return s;
    }

    bool operator==(const Literal& other) const {
        return functor == other.functor && args == other.args && annotations == other.annotations;
    }
};

// ─────────────────────────────────────────────────────────────────────────────
// Implementazioni inline di Term
// ─────────────────────────────────────────────────────────────────────────────

inline Term::Term(const Literal& lit)
    : type(COMPOUND), term_value(std::make_shared<Literal>(lit)) {}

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
        for (size_t i = 0; i < l.size(); ++i)
            s += l[i].to_string() + (i == l.size() - 1 ? "" : ",");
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

// ─────────────────────────────────────────────────────────────────────────────
// unify  ← CUORE DELL'ALGORITMO, riscritto con Union-Find
// ─────────────────────────────────────────────────────────────────────────────

/**
 * @brief Unificazione Union-Find tra due termini.
 *
 * Regole implementate (come Martelli-Montanari):
 *   DELETE    — t1 == t2                              → true
 *   ELIMINATE — t1 è variabile libera                 → lega t1 a t2
 *   ORIENT    — t2 è variabile libera                 → lega t2 a t1
 *   CONFLICT  — tipi o funtori diversi                → false
 *   DECOMPOSE — lista o composto                      → ricorsione sugli argomenti
 *
 * Occur check: assente (stessa scelta della versione originale).
 */
inline bool unify(Term t1, Term t2, Substitution& uf) {
    // Risolvi le variabili seguendo i puntatori Union-Find (con path compression)
    t1 = find_root(t1, uf);
    t2 = find_root(t2, uf);

    // Verifica che le i due termini siano uguali
    // In caso affermativo ritorna vero
    // In questo script il confronto si esegue in questo modo, se i due termini
    // sono uguali, significa che sono stati unificati con successo
    // e quindi possiamo passare al prossimo passo
    if (t1 == t2) return true;

    // Se t1 è una variabile libera, lega t1 a t2
    if (t1.is_variable()) {
        int id = uf.get_or_create(t1.get_name());
        uf.bind(id, t2); 
        return true;
    }

    // Se t2 è una variabile libera, lega t2 a t1
    if (t2.is_variable()) {
        int id = uf.get_or_create(t2.get_name());
        uf.bind(id, t1);
        return true;
    }

    // Se i due tipi dei termini sono diversi ritorna falso
    if (t1.type != t2.type) return false;

    // Se il tipo dei termini è una lista allora anche l'altro
    // termine deve essere una lista, sennò avrebbe già fatto 
    // return false. In questo caso se entrambi sono liste si verifica
    // che le due liste siano unificabili e per fare ciò si eseguono 
    // i seguenti passi:
    // 1. Si controlla che le dimensioni delle due liste siano uguali
    // 2. Si scorrono le liste elemento per elemento e si unificano i termini
    if (t1.type == Term::LIST) {
        const auto& l1 = t1.get_list();
        const auto& l2 = t2.get_list();
        if (l1.size() != l2.size()) return false;
        for (size_t i = 0; i < l1.size(); ++i)
            if (!unify(l1[i], l2[i], uf)) return false;
        return true;
    }

    // Se il tipo dei termini è un composto allora anche l'altro
    // termine deve essere un composto, sennò avrebbe già fatto 
    // return false. 
    // In questo caso se entrambi sono composti si verifica
    // che i due composti siano unificabili e per fare ciò si usa il metodo 
    // unify_with della classe Literal
    if (t1.type == Term::COMPOUND)
        return t1.get_literal().unify_with(t2.get_literal(), uf);

    return t1.term_value == t2.term_value;
}

} // namespace bdi

#endif
/**
 * @file UnionFind.hpp
 * @brief Sostituzione logica con backtracking per il motore di unificazione BDI.
 */

#ifndef BDI_UNION_FIND_HPP
#define BDI_UNION_FIND_HPP

#include <algorithm>
#include <string>
#include <tuple>
#include <unordered_map>
#include <vector>

#include "Term.hpp"  // Term è completo qui: UnionFind.hpp viene incluso dopo Term.hpp

namespace bdi {

/**
 * @struct UnionFind
 * @brief Sostituzione logica basata su Union-Find con trail per backtracking.
 *
 * Mappa ogni variabile logica a un nodo in una foresta Union-Find.
 * Ogni nodo può essere radice (variabile libera) o avere un termine bound.
 *
 * ### Perché Union-Find e non una semplice std::map?
 * La path compression garantisce find quasi-O(1) anche con catene lunghe di binding.
 *
 * ### Backtracking
 * Ogni modifica (unite, bind, path compression) registra una TrailEntry.
 * rollback(checkpoint) ripristina la struttura al punto salvato, permettendo
 * il backtracking tipico della risoluzione Prolog.
 *
 * @warning find() non è const: la path compression aggiorna il trail anche
 *          durante una "lettura". Questo può sorprendere chi si aspetta
 *          che leggere sia side-effect-free.
 *
 * @warning Il trail cresce senza bound in sessioni lunghe senza checkpoint.
 *          Valutare GC periodico su piani molto lunghi.
 */
struct UnionFind {

    /**
     * @struct Node
     * @brief Singolo nodo della foresta Union-Find.
     *  - parent == id → nodo radice (variabile libera o radice di un gruppo)
     *  - value.is_variable() iff variabile ancora libera (invariante)
     */
    struct Node {
        int  parent; ///< Indice del padre. parent == id → radice.
        int  rank;   ///< Upper bound dell'altezza (per union-by-rank).
        Term value;  ///< Termine bound, o la variabile stessa se libera.

        Node(int id, Term t);
    };

    /// Mappa lazy da nome variabile → indice in nodes.
    std::unordered_map<std::string, int> var_to_id;

    /// Pool lineare di nodi. Non rimuovere elementi: invaliderebbe tutti gli indici.
    std::vector<Node> nodes;

    /// (id, old_parent, old_rank, old_value) — registra ogni modifica per il rollback.
    using TrailEntry = std::tuple<int, int, int, Term>;

    /// Storico delle modifiche. Consumato da rollback().
    std::vector<TrailEntry> trail;

    // ── Operazioni ────────────────────────────────────────────────────────────

    /// Restituisce l'ID del nodo per name, creandolo lazy se necessario.
    int  get_or_create(const std::string& name);

    /**
     * @brief Trova la radice con path compression (registra nel trail).
     * @note Non idempotente rispetto al trail, anche se il risultato logico è invariante.
     */
    int  find(int x);

    /// Unisce i due insiemi (union-by-rank). No-op se già nello stesso insieme.
    void unite(int x, int y);

    /**
     * @brief Lega la variabile var_id al termine t (sul nodo radice).
     * @warning Occur check non eseguito: X = f(X) è teoricamente possibile.
     */
    void bind(int var_id, const Term& t);

    /**
     * @brief Risolve un passo solo. Per risoluzione completa usare find_root() in Unify.hpp.
     * @return Il termine bound, o la variabile stessa se libera/sconosciuta.
     */
    Term resolve(const std::string& name);

    /// Salva un checkpoint (O(1): è solo la dimensione del trail).
    size_t save_point() const;

    /// Annulla le modifiche in ordine LIFO fino al checkpoint.
    void rollback(size_t checkpoint);
};

/// Alias semantico: Substitution è la struttura Union-Find che mappa variabili ai binding.
using Substitution = UnionFind;

// =============================================================================
// Implementazioni inline
// =============================================================================

inline UnionFind::Node::Node(int id, Term t)
    : parent(id), rank(0), value(std::move(t)) {}

inline int UnionFind::get_or_create(const std::string& name) {
    auto it = var_to_id.find(name);
    if (it != var_to_id.end()) return it->second;

    int id = static_cast<int>(nodes.size());
    var_to_id[name] = id;
    nodes.emplace_back(id, Term(name, true)); // Variabile libera iniziale.
    return id;
}

inline int UnionFind::find(int x) {
    if (nodes[x].parent == x) return x;

    int root = find(nodes[x].parent);

    // Path compression: collega direttamente alla radice, registrando nel trail.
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

    // Union-by-rank: swap garantisce rx.rank >= ry.rank.
    if (nodes[rx].rank < nodes[ry].rank) std::swap(rx, ry);

    trail.emplace_back(ry, nodes[ry].parent, nodes[ry].rank, nodes[ry].value);
    nodes[ry].parent = rx;

    if (nodes[rx].rank == nodes[ry].rank) {
        trail.emplace_back(rx, nodes[rx].parent, nodes[rx].rank, nodes[rx].value);
        nodes[rx].rank++;
    }
}

inline void UnionFind::bind(int var_id, const Term& t) {
    int root = find(var_id); // Binding sempre sulla radice del gruppo.
    trail.emplace_back(root, nodes[root].parent, nodes[root].rank, nodes[root].value);
    nodes[root].value = t;
}

inline Term UnionFind::resolve(const std::string& name) {
    auto it = var_to_id.find(name);
    if (it == var_to_id.end()) return Term(name, true); // Mai vista → variabile libera.
    return nodes[find(it->second)].value;
}

inline size_t UnionFind::save_point() const { return trail.size(); }

inline void UnionFind::rollback(size_t checkpoint) {
    while (trail.size() > checkpoint) {
        auto& [id, old_parent, old_rank, old_value] = trail.back();
        nodes[id].parent = old_parent;
        nodes[id].rank   = old_rank;
        nodes[id].value  = old_value;
        trail.pop_back();
    }
}

} // namespace bdi

#endif // BDI_UNION_FIND_HPP

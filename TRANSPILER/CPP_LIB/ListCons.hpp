/**
 * @file ListCons.hpp
 * @brief Pattern lista Prolog-style [Head|Tail].
 *
 * @note Include Term.hpp perché head e tail sono Term per valore,
 *       quindi serve la definizione completa (non basta forward decl).
 */

#ifndef BDI_LIST_CONS_HPP
#define BDI_LIST_CONS_HPP

#include "Term.hpp"

namespace bdi {

/**
 * @struct ListCons
 * @brief Pattern di destrutturazione lista Prolog-style: [Head|Tail].
 *
 * Permette il pattern matching ricorsivo sulle liste, analogo a `[H|T]` in Prolog.
 *
 * @note Struct separata da Term per rompere il ciclo: Term contiene
 *       shared_ptr<ListCons> (forward decl sufficiente), mentre ListCons
 *       contiene Term per valore (richiede definizione completa).
 */
struct ListCons {
    Term head; ///< Primo elemento della lista.
    Term tail; ///< Resto della lista (variabile, lista concreta, o altra ListCons).
};

} // namespace bdi

#endif // BDI_LIST_CONS_HPP

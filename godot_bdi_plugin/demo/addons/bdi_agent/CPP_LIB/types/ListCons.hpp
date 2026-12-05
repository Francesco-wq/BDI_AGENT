/**
 * @file ListCons.hpp
 * @brief Helper data structure representing Prolog-style [Head | Tail] cons pairs.
 * 
 * In AgentSpeak and logic programming, lists can be recursively decomposed
 * into a head element (`Head`), which represents the first element, and a tail (`Tail`),
 * which represents the remainder of the list (another list or an unbound variable).
 */

#ifndef BDI_LIST_CONS_HPP
#define BDI_LIST_CONS_HPP

#include "Term.hpp"

namespace bdi {

/**
 * @struct ListCons
 * @brief Encapsulates a Prolog cons cell pair [Head | Tail].
 * 
 * Used during parsing and unification to support pattern matching
 * on lists of the form `[H|T]` or constructing concatenated lists dynamically at runtime.
 */
struct ListCons {
    /** 
     * @var head 
     * @brief The head of the list, corresponding to the first element (single `Term`).
     */
    Term head;

    /** 
     * @var tail 
     * @brief The tail of the list, corresponding to the remaining elements (list term or variable).
     */
    Term tail;

    /**
     * @brief Constructor for the ListCons structure.
     * @param h Head term.
     * @param t Tail term.
     */
    ListCons(Term h, Term t);

    /**
     * @brief Structural equality operator between two cons cell pairs.
     * @param other The other ListCons to compare against.
     * @return true if both head and tail are structurally identical, false otherwise.
     */
    bool operator==(const ListCons& other) const;
};

}

#endif // BDI_LIST_CONS_HPP

 

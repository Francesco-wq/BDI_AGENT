/**
 * @file TypesFwd.hpp
 * @brief Forward declarations for logical types in the BDI architecture.
 * 
 * This header defines forward declarations of the core structures used
 * across the unification engine and AgentSpeak terms (`Literal`, `Term`, `ListCons`, `UnionFind`),
 * breaking circular dependencies between logical library headers.
 */

#ifndef BDI_TYPES_FWD_HPP
#define BDI_TYPES_FWD_HPP

namespace bdi {

/**
 * @struct Literal
 * @brief Forward declaration for logical predicate literals with functor, arguments, and annotations.
 */
struct Literal;

/**
 * @struct Term
 * @brief Forward declaration for sum-type variant representing a logical term or primitive value.
 */
struct Term;

/**
 * @struct ListCons
 * @brief Forward declaration for Prolog-style [Head | Tail] cons cell pair.
 */
struct ListCons;

/**
 * @class UnionFind
 * @brief Forward declaration for disjoint-set data structure used in substitution management.
 */
class UnionFind;

/**
 * @typedef Substitution
 * @brief Alias mapping the substitution environment to UnionFind for near-linear O(alpha(N)) efficiency.
 */
using Substitution = UnionFind;

}

#endif // BDI_TYPES_FWD_HPP

 

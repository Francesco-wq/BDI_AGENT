/**
 * @file Type.hpp
 * @brief Definition of data types supported by a logical Term in AgentSpeak.
 * 
 * This file enumerates the semantic categories of expressions and values
 * handled by the BDI reasoning engine and the unification algorithm.
 */

#ifndef BDI_TYPE_HPP
#define BDI_TYPE_HPP

namespace bdi {

/**
 * @enum Type
 * @brief Data types and syntactic forms representable within a `Term` structure:
 * 
 * @var Type::STRING
 * Constant strings and zero-arity atomic functors (e.g., `"open_door"`, `"north"`).
 * 
 * @var Type::NUMBER
 * Double-precision floating-point scalar values (e.g., `42.0`, `-3.14`).
 * 
 * @var Type::VARIABLE
 * Logical variables identified by an alphanumeric identifier (e.g., `"X"`, `"Target"`), free or bound.
 * 
 * @var Type::LIST
 * Finite Prolog-style sequence of terms (e.g., `[1, 2, 3]`), stored in contiguous arrays.
 * 
 * @var Type::LIST_CONS
 * Head-tail cons cell pair used for partial list pattern matching (e.g., `[Head | Tail]`).
 * 
 * @var Type::COMPOUND
 * Compound predicates or functional terms (e.g., `temperature(kitchen, 21.5)` or `send(agent1, msg)`).
 */
enum Type { 
    STRING,    ///< Constant string or atomic functor
    NUMBER,    ///< Real number (double)
    VARIABLE,  ///< Logical variable
    LIST,      ///< Closed list of terms
    LIST_CONS, ///< Cons pair [Head|Tail]
    COMPOUND   ///< Compound term / literal predicate
};

}

#endif // BDI_TYPE_HPP

 

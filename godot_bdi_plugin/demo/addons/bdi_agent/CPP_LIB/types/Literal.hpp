/**
 * @file Literal.hpp
 * @brief Complex predicate/logical functor structure.
 * This class is composed 
 */

#ifndef BDI_LITERAL_HPP
#define BDI_LITERAL_HPP

#include "Term.hpp"
#include "TypesFwd.hpp"

#include <string>
#include <vector>

namespace bdi {

/**
 * @struct Literal
 * @brief Complex predicate/logical functor structure.
 * Represents a structured atom (e.g. `temperature(room, 22.5)`).
 * Contains a name (`functor`), an ordered list of arguments (`args`),
 * and an optional list of epistemic annotations (`annotations`).
 */
struct Literal {
    /** 
     * @var functor 
     * @brief Name of the functor or logical predicate
     */
    std::string functor;

    /** 
     * @var args 
     * @brief Argument list of the literal
     */
    std::vector<Term> args;

    /** 
     * @var annotations 
     * @brief Annotation list of the literal (e.g. [source(self)])
     */
    std::vector<Term> annotations;

    Literal() = default;

    /**
     * @brief Constructor for Literal.
     * @param f Functor name.
     * @param a Arguments.
     * @param ann Annotations.
     */
    Literal(std::string f, std::vector<Term> a, std::vector<Term> ann = {})
        : functor(std::move(f)), args(std::move(a)), annotations(std::move(ann)) {}

    /**
     * @brief Converts the literal into a readable string.
     * @return Formatted string representation.
     */
    std::string to_string() const {
        std::string s = functor;

        if (!args.empty()) {
            s += "(";
            for (size_t i = 0; i < args.size(); ++i) s += args[i].to_string() + (i + 1 == args.size() ? "" : ", ");
            s += ")";
        }

        if (!annotations.empty()) {
            s += "[";
            for (size_t i = 0; i < annotations.size(); ++i) s += annotations[i].to_string() + (i + 1 == annotations.size() ? "" : ", ");
            s += "]";
        }
        return s;
    }

    /**
     * @brief Compares two literals for equality.
     * @param other The literal to compare with.
     * @return true if equal, false otherwise.
     */
    bool operator==(const Literal& other) const {
        return functor == other.functor && args == other.args && annotations == other.annotations;
    }

    /**
     * @brief Attempts structural bidirectional logical unification with another literal.
     * @param other Target literal to match with.
     * @param uf UnionFind/Substitution structure to record variable bindings.
     * @return true if structurally unified, false otherwise.
     */
    bool unify_with(const Literal& other, Substitution& uf) const;
};

} 

#endif 

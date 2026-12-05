/**
 * @file TermImpl.hpp
 * @brief Inline implementations of Term and ListCons member methods.
 * 
 * Provides complete method definitions for constructors, list head/tail accessors,
 * string formatting, and logical equality comparisons requiring full type declarations
 * of Literal and ListCons.
 */

#ifndef BDI_TERM_IMPL_HPP
#define BDI_TERM_IMPL_HPP

#include "ListCons.hpp"
#include "Literal.hpp"
#include "Term.hpp"

#include <cmath>

namespace bdi {

/**
 * @brief Constructs a Prolog-style list cell pair [Head | Tail].
 * @param h Head term representing the first element.
 * @param t Tail term representing the remaining list.
 */
inline ListCons::ListCons(Term h, Term t) : head(std::move(h)), tail(std::move(t)) {}

/**
 * @brief Checks equality between two ListCons pairs.
 * @param other The other ListCons pair to compare against.
 * @return true if both heads and tails are logically identical; false otherwise.
 */
inline bool ListCons::operator==(const ListCons& other) const {
    return head == other.head && tail == other.tail;
}

/** @brief Default constructor initializing an empty string term. */
inline Term::Term() : type(STRING), value(std::string("")) {}

/**
 * @brief Constructs a logical variable Term.
 * @param var_name The variable identifier name (e.g., "X", "Target").
 * @param is_var Flag indicating variable type.
 */
inline Term::Term(std::string var_name, bool is_var) : type(VARIABLE), value(std::move(var_name)) {}

/**
 * @brief Constructs a string constant Term.
 * @param str The string value.
 */
inline Term::Term(std::string str)  : type(STRING), value(std::move(str)) {}

/**
 * @brief Constructs a numerical Term.
 * @param num Double-precision floating point value.
 */
inline Term::Term(double num)       : type(NUMBER), value(num) {}

/**
 * @brief Constructs a list Term from a contiguous vector of element Terms.
 * @param lst Vector of Terms representing list elements.
 */
inline Term::Term(std::vector<Term> lst) : type(LIST), value(std::move(lst)) {}

/**
 * @brief Constructs a list-cons pair Term for pattern matching [Head | Tail].
 * @param lc The ListCons cell pair.
 */
inline Term::Term(ListCons lc)      : type(LIST_CONS), value(std::make_shared<ListCons>(std::move(lc))) {}

/**
 * @brief Constructs a compound/literal predicate Term.
 * @param comp The structured Literal payload.
 */
inline Term::Term(Literal comp)     : type(COMPOUND), value(std::make_shared<Literal>(std::move(comp))) {}

/**
 * @brief Accesses the head element of a list-cons pair Term.
 * @return Constant reference to the head Term.
 */
inline const Term& Term::list_head() const { return std::get<std::shared_ptr<ListCons>>(value)->head; }

/**
 * @brief Accesses the tail element of a list-cons pair Term.
 * @return Constant reference to the tail Term.
 */
inline const Term& Term::list_tail() const { return std::get<std::shared_ptr<ListCons>>(value)->tail; }

/**
 * @brief Converts the Term into a human-readable string representation.
 * 
 * Inspects the dynamic variant type and formats the term appropriately:
 * integers without trailing decimals, lists in bracketed comma-separated syntax,
 * list-cons in [Head|Tail] format, and compound predicates with their arguments.
 * 
 * @return Formatted string representation.
 */
inline std::string Term::to_string() const {
    switch (type) {
        case STRING:    return std::get<std::string>(value);
        case NUMBER: {
            // Format whole numbers cleanly without trailing decimal zeros
            double v = std::get<double>(value);
            return (v == std::floor(v)) ? std::to_string(static_cast<long long>(v)) : std::to_string(v);
        }
        case VARIABLE:  return std::get<std::string>(value);
        case LIST: {
            // Format contiguous list elements as "[e1, e2, ...]"
            std::string s = "[";
            const auto& l = std::get<std::vector<Term>>(value);
            for (size_t i = 0; i < l.size(); ++i) {
                s += l[i].to_string() + (i + 1 == l.size() ? "" : ", ");
            }
            return s + "]";
        }
        case LIST_CONS: {
            // Format Prolog destructuring pair as "[Head|Tail]"
            auto lc = std::get<std::shared_ptr<ListCons>>(value);
            return "[" + lc->head.to_string() + "|" + lc->tail.to_string() + "]";
        }
        case COMPOUND:  return std::get<std::shared_ptr<Literal>>(value)->to_string();
    }
    return "unknown";
}

/**
 * @brief Checks logical equality between two Terms.
 * 
 * Compares both type discriminators and underlying variant payloads.
 * 
 * @param other The other Term to compare against.
 * @return true if types and values match identically; false otherwise.
 */
inline bool Term::operator==(const Term& other) const {
    if (type != other.type) return false;
    switch (type) {
        case STRING:    return std::get<std::string>(value) == std::get<std::string>(other.value);
        case NUMBER:    return std::get<double>(value) == std::get<double>(other.value);
        case VARIABLE:  return std::get<std::string>(value) == std::get<std::string>(other.value);
        case LIST:      return std::get<std::vector<Term>>(value) == std::get<std::vector<Term>>(other.value);
        case LIST_CONS: return *std::get<std::shared_ptr<ListCons>>(value) == *std::get<std::shared_ptr<ListCons>>(other.value);
        case COMPOUND:  return *std::get<std::shared_ptr<Literal>>(value) == *std::get<std::shared_ptr<Literal>>(other.value);
    }
    return false;
}

}

#endif // BDI_TERM_IMPL_HPP
 

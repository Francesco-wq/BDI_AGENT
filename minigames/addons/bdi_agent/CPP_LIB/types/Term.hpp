/**
 * @file Term.hpp
 * @brief Fundamental logical building block for the BDI agent.
 */

#ifndef BDI_TERM_HPP
#define BDI_TERM_HPP

#include "Type.hpp"
#include "TypesFwd.hpp"

#include <memory>
#include <string>
#include <variant>
#include <vector>

namespace bdi {

/**
 * @struct Term
 * @brief Serves as the primary type to represent various terms in AgentSpeak.
 * A `Term` is the basic unit of information. It can represent:
 * - Unbound/bound variables (`X`, `Y`)
 * - String constants (`"hello"`) or numbers (`42.0`)
 * - Complete lists (`[1, 2, 3]`) and Prolog-style destructuring patterns (`[Head|Tail]`)
 * - Compounds/functors (represented internally as a `Literal`)
 * -> For implementations of member methods, refer to TermImpl.hpp
 */
struct Term {
    /**
     * @brief Value stored in a `Term`:
     * @li std::string: For string constants and variable names
     * @li double: For numerical values (native real support)
     * @li std::vector<Term>: For complete lists (e.g. `[1, 2, 3]`)
     * @li std::shared_ptr<ListCons>: For Prolog lists built node-by-node (`[Head|Tail]`)
     * @li std::shared_ptr<Literal>: For structured predicates/functors
     */
    using Value = std::variant<
        std::string,
        double,
        std::vector<Term>,
        std::shared_ptr<ListCons>, 
        std::shared_ptr<Literal>
    >;

    /** 
     * @var type 
     * @brief Concrete type of the term (STRING, NUMBER, VARIABLE, LIST, LIST_CONS, COMPOUND)
     */
    Type type;

    /** 
     * @var value 
     * @brief Actual value of the term stored inside a std::variant
     */
    Value value;

    /**
     * @brief Default constructor used when creating an empty term
     */
    Term();

    /**
     * @brief Explicit constructor for variables
     * @param var_name Variable name.
     * @param is_var True if term is a variable.
     */
    explicit Term(std::string var_name, bool is_var);

    /**
     * @brief Explicit constructor for strings
     * @param str String to store
     */
    explicit Term(std::string str);

    /**
     * @brief Explicit constructor for numbers
     * @param num Number to store
     */
    explicit Term(double num);

    /**
     * @brief Explicit constructor for lists
     * @param lst List to store
     */
    explicit Term(std::vector<Term> lst);

    /**
     * @brief Explicit constructor for Prolog-style lists
     * @param lc Prolog list to store
     */
    explicit Term(ListCons lc);

    /**
     * @brief Explicit constructor for literals
     * @param comp Literal to store
     */
    explicit Term(Literal comp);

    bool is_string()    const { return type == STRING; }
    bool is_number()    const { return type == NUMBER; }
    bool is_variable()  const { return type == VARIABLE; }
    bool is_list()      const { return type == LIST; }
    bool is_list_cons() const { return type == LIST_CONS; }
    bool is_compound()  const { return type == COMPOUND; }
    bool is_literal()   const { return type == COMPOUND; }

    const std::string&       as_string()    const { return std::get<std::string>(value); }
    double                   as_double()    const { return std::get<double>(value); }
    const std::string&       get_name()     const { return std::get<std::string>(value); }
    const std::string&       as_variable()  const { return std::get<std::string>(value); }
    const std::vector<Term>& get_list()     const { return std::get<std::vector<Term>>(value); }
    const std::vector<Term>& as_list()      const { return std::get<std::vector<Term>>(value); }
    const ListCons&          as_list_cons() const { return *std::get<std::shared_ptr<ListCons>>(value); }
    const Literal&           as_compound()  const { return *std::get<std::shared_ptr<Literal>>(value); }
    const Literal&           as_literal()   const { return *std::get<std::shared_ptr<Literal>>(value); }

    /** @brief Returns head of Prolog-style list */
    const Term& list_head() const;

    /** @brief Returns tail of Prolog-style list */
    const Term& list_tail() const;

    static Term create_variable(std::string name) { return Term(std::move(name), true); }
    static Term create_string(std::string str)    { return Term(std::move(str)); }
    static Term create_number(double num)         { return Term(num); }
    static Term create_list(std::vector<Term> l)  { return Term(std::move(l)); }

    /** @brief Converts the term to readable string representation (for debug or .print). */
    std::string to_string() const;

    bool operator==(const Term& other) const;
};

} 

#endif 
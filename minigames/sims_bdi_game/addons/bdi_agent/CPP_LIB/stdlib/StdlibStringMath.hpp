/**
 * @file StdlibStringMath.hpp
 * @brief Standard library actions for string manipulation, arithmetic operations, and term reflection.
 * 
 * Provides built-in AgentSpeak standard actions for string concatenation, length calculation,
 * substring lookup, elementary arithmetic (addition, subtraction, multiplication, division, min, max),
 * term type inspection (.ground), string/term conversion, and epistemic annotation editing.
 */

#ifndef BDI_STDLIB_STRING_MATH_HPP
#define BDI_STDLIB_STRING_MATH_HPP

#include "StdlibHelper.hpp"
#include <algorithm>
#include <cmath>
#include <cstdlib>

namespace bdi {

/**
 * @brief AgentSpeak internal action: .concat(String1, String2, ResultString)
 * 
 * Concatenates two string representations and unifies the combined result with ResultString.
 * 
 * @param args Vector of terms: [String1, String2, ResultString].
 * @param subst The current variable substitution environment.
 * @return true if concatenation succeeds and unifies with ResultString; false otherwise.
 */
inline bool string_concat(const std::vector<Term>& args, Substitution& subst) {
    // Validate argument boundary constraints
    if (args.size() < 2) return false;

    // Resolve string values from root terms
    std::string s1 = find_root(args[0], subst).as_string();
    std::string s2 = find_root(args[1], subst).as_string();

    // Concatenate and unify with destination argument (args[2])
    return unify_result(args, 2, Term::create_string(s1 + s2), subst);
}

/**
 * @brief AgentSpeak internal action: .length(String, Length)
 * 
 * Computes the character length of the supplied string and unifies the count with Length.
 * 
 * @param args Vector of terms: [String, Length].
 * @param subst The current variable substitution environment.
 * @return true if computation succeeds and unifies with Length; false otherwise.
 */
inline bool string_length(const std::vector<Term>& args, Substitution& subst) {
    // Validate argument boundary constraints
    if (args.empty()) return false;

    // Resolve string value and determine character length
    std::string s = find_root(args[0], subst).as_string();

    // Unify numeric length with destination argument (args[1])
    return unify_result(args, 1, Term::create_number(static_cast<double>(s.length())), subst);
}

/**
 * @brief AgentSpeak internal action: Arithmetic addition (+)
 * 
 * Evaluates the sum of Number1 and Number2, unifying the result with ResultNumber.
 * 
 * @param args Vector of terms: [Number1, Number2, ResultNumber].
 * @param subst The current variable substitution environment.
 * @return true if addition succeeds and unifies; false otherwise.
 */
inline bool arith_add(const std::vector<Term>& args, Substitution& subst) {
    // Validate argument count
    if (args.size() < 2) return false;

    // Compute arithmetic sum and unify with destination (args[2])
    double res = resolve_num(args[0], subst) + resolve_num(args[1], subst);
    return unify_result(args, 2, Term::create_number(res), subst);
}

/**
 * @brief AgentSpeak internal action: Arithmetic subtraction (-)
 * 
 * Evaluates the difference (Number1 - Number2), unifying the result with ResultNumber.
 * 
 * @param args Vector of terms: [Number1, Number2, ResultNumber].
 * @param subst The current variable substitution environment.
 * @return true if subtraction succeeds and unifies; false otherwise.
 */
inline bool arith_sub(const std::vector<Term>& args, Substitution& subst) {
    // Validate argument count
    if (args.size() < 2) return false;

    // Compute arithmetic difference and unify with destination (args[2])
    double res = resolve_num(args[0], subst) - resolve_num(args[1], subst);
    return unify_result(args, 2, Term::create_number(res), subst);
}

/**
 * @brief AgentSpeak internal action: Arithmetic multiplication (*)
 * 
 * Evaluates the product (Number1 * Number2), unifying the result with ResultNumber.
 * 
 * @param args Vector of terms: [Number1, Number2, ResultNumber].
 * @param subst The current variable substitution environment.
 * @return true if multiplication succeeds and unifies; false otherwise.
 */
inline bool arith_mul(const std::vector<Term>& args, Substitution& subst) {
    // Validate argument count
    if (args.size() < 2) return false;

    // Compute arithmetic product and unify with destination (args[2])
    double res = resolve_num(args[0], subst) * resolve_num(args[1], subst);
    return unify_result(args, 2, Term::create_number(res), subst);
}

/**
 * @brief AgentSpeak internal action: Arithmetic division (/)
 * 
 * Evaluates the quotient (Number1 / Number2), guarding against division by zero.
 * 
 * @param args Vector of terms: [Number1, Number2, ResultNumber].
 * @param subst The current variable substitution environment.
 * @return true if division is valid and unifies with ResultNumber; false on division by zero.
 */
inline bool arith_div(const std::vector<Term>& args, Substitution& subst) {
    // Validate argument count
    if (args.size() < 2) return false;

    // Guard against division by zero (using epsilon comparison threshold)
    double denominator = resolve_num(args[1], subst);
    if (std::abs(denominator) < 1e-9) return false;

    // Compute quotient and unify with destination (args[2])
    double res = resolve_num(args[0], subst) / denominator;
    return unify_result(args, 2, Term::create_number(res), subst);
}

/**
 * @brief AgentSpeak internal action: .min(Number1, Number2, ResultNumber)
 * 
 * Computes the minimum of two numbers and unifies the result with ResultNumber.
 * 
 * @param args Vector of terms: [Number1, Number2, ResultNumber].
 * @param subst The current variable substitution environment.
 * @return true if calculation succeeds and unifies; false otherwise.
 */
inline bool arith_min(const std::vector<Term>& args, Substitution& subst) {
    if (args.size() < 2) return false;
    double n1 = resolve_num(args[0], subst);
    double n2 = resolve_num(args[1], subst);
    return unify_result(args, 2, Term::create_number(std::min(n1, n2)), subst);
}

/**
 * @brief AgentSpeak internal action: .max(Number1, Number2, ResultNumber)
 * 
 * Computes the maximum of two numbers and unifies the result with ResultNumber.
 * 
 * @param args Vector of terms: [Number1, Number2, ResultNumber].
 * @param subst The current variable substitution environment.
 * @return true if calculation succeeds and unifies; false otherwise.
 */
inline bool arith_max(const std::vector<Term>& args, Substitution& subst) {
    if (args.size() < 2) return false;
    double n1 = resolve_num(args[0], subst);
    double n2 = resolve_num(args[1], subst);
    return unify_result(args, 2, Term::create_number(std::max(n1, n2)), subst);
}

/**
 * @brief AgentSpeak internal action: .ground(Term)
 * 
 * Verification predicate that succeeds only if the target term is ground
 * (i.e., not an unbound logical variable).
 * 
 * @param args Vector of terms: [Term].
 * @param subst The current variable substitution environment.
 * @return true if the term is ground (constant, number, list, or compound); false if unbound variable.
 */
inline bool action_ground(const std::vector<Term>& args, Substitution& subst) {
    if (args.empty()) return false;
    Term r = find_root(args[0], subst);
    return !r.is_variable();
}

/**
 * @brief AgentSpeak internal action: .term2string(SourceTerm, ResultString)
 * 
 * Serializes any logical term into its string representation and unifies it with ResultString.
 * 
 * @param args Vector of terms: [SourceTerm, ResultString].
 * @param subst The current variable substitution environment.
 * @return true if serialization succeeds and unifies with ResultString; false otherwise.
 */
inline bool action_term2string(const std::vector<Term>& args, Substitution& subst) {
    if (args.size() < 2) return false;
    Term t = find_root(args[0], subst);
    return unify_result(args, 1, Term::create_string(t.to_string()), subst);
}

/**
 * @brief AgentSpeak internal action: .string2term(SourceString, ResultTerm)
 * 
 * Parses a string constant into a numerical or string term and unifies it with ResultTerm.
 * 
 * @param args Vector of terms: [SourceString, ResultTerm].
 * @param subst The current variable substitution environment.
 * @return true if conversion succeeds and unifies with ResultTerm; false otherwise.
 */
inline bool action_string2term(const std::vector<Term>& args, Substitution& subst) {
    if (args.size() < 2) return false;
    std::string s = find_root(args[0], subst).as_string();

    // Attempt to parse string as floating-point number
    char* end_ptr = nullptr;
    double num = std::strtod(s.c_str(), &end_ptr);

    // If entire string was consumed, unify as a numerical term
    if (end_ptr != s.c_str() && *end_ptr == '\0') {
        return unify_result(args, 1, Term::create_number(num), subst);
    }

    // Otherwise, unify as a string constant term
    return unify_result(args, 1, Term::create_string(s), subst);
}

/**
 * @brief AgentSpeak internal action: .substring(Substring, FullString, [ResultPosition])
 * 
 * Checks whether Substring is contained within FullString. Optionally unifies
 * the zero-based index of the first occurrence with ResultPosition.
 * 
 * @param args Vector of terms: [Substring, FullString, (optional) ResultPosition].
 * @param subst The current variable substitution environment.
 * @return true if Substring occurs within FullString (and position unifies if provided); false otherwise.
 */
inline bool action_substring(const std::vector<Term>& args, Substitution& subst) {
    if (args.size() < 2) return false;
    std::string sub_str = find_root(args[0], subst).as_string();
    std::string full_str = find_root(args[1], subst).as_string();
    
    // Find index of substring inside target string
    size_t pos = full_str.find(sub_str);
    if (pos == std::string::npos) return false;
    
    // If position parameter is provided, unify zero-based index
    if (args.size() >= 3) {
        return unify_result(args, 2, Term::create_number(static_cast<double>(pos)), subst);
    }
    return true;
}

/**
 * @brief AgentSpeak internal action: .add_annot(OriginalLiteral, AnnotationToAdd, ResultLiteral)
 * 
 * Appends an epistemic annotation term to a literal's annotation list, unifying
 * the modified literal with ResultLiteral.
 * 
 * @param args Vector of terms: [OriginalLiteral, AnnotationToAdd, ResultLiteral].
 * @param subst The current variable substitution environment.
 * @return true if annotation addition succeeds and unifies; false otherwise.
 */
inline bool action_add_annot(const std::vector<Term>& args, Substitution& subst) {
    if (args.size() < 3) return false;
    Term lit_term = find_root(args[0], subst);
    Term annot_term = find_root(args[1], subst);
    
    if (lit_term.is_literal()) {
        Literal lit = lit_term.as_literal();
        lit.annotations.push_back(annot_term);
        return unify_result(args, 2, Term(lit), subst);
    } else if (lit_term.is_string()) {
        Literal lit(lit_term.as_string(), {});
        lit.annotations.push_back(annot_term);
        return unify_result(args, 2, Term(lit), subst);
    }
    return false;
}

/**
 * @brief AgentSpeak internal action: .remove_annot(OriginalLiteral, AnnotationToRemove, ResultLiteral)
 * 
 * Removes all instances of a matching annotation from a literal's annotation list,
 * unifying the modified literal with ResultLiteral.
 * 
 * @param args Vector of terms: [OriginalLiteral, AnnotationToRemove, ResultLiteral].
 * @param subst The current variable substitution environment.
 * @return true if annotation removal succeeds and unifies; false otherwise.
 */
inline bool action_remove_annot(const std::vector<Term>& args, Substitution& subst) {
    if (args.size() < 3) return false;
    Term lit_term = find_root(args[0], subst);
    Term annot_term = find_root(args[1], subst);
    if (lit_term.is_literal()) {
        Literal lit = lit_term.as_literal();
        auto& annots = lit.annotations;
        annots.erase(std::remove(annots.begin(), annots.end(), annot_term), annots.end());
        return unify_result(args, 2, Term(lit), subst);
    } else if (lit_term.is_string()) {
        Literal lit(lit_term.as_string(), {});
        auto& annots = lit.annotations;
        annots.erase(std::remove(annots.begin(), annots.end(), annot_term), annots.end());
        return unify_result(args, 2, Term(lit), subst);
    }
    return false;
}

}

#endif // BDI_STDLIB_STRING_MATH_HPP

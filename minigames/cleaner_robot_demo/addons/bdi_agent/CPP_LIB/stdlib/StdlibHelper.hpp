/**
 * @file StdlibHelper.hpp
 * @brief Helper and utility functions for AgentSpeak standard library actions.
 *
 * Provides common normalization, unification dispatch, variable extraction,
 * and list construction routines shared across internal standard library
 * actions.
 */

#ifndef BDI_STDLIB_HELPER_HPP
#define BDI_STDLIB_HELPER_HPP

#include "../agent/AgentContext.hpp"
#include <string>
#include <vector>

namespace bdi {

/**
 * @brief Resolves a term through the substitution environment to its numerical
 * double value.
 *
 * @param t The logical term to resolve (expected to be a number or bound to
 * one).
 * @param subst Current substitution environment used to resolve variable
 * bindings.
 * @return Resolved double precision floating-point value.
 */
inline double resolve_num(const Term &t, Substitution &subst) {
  // Traverse substitution graph to retrieve the bound root value
  return find_root_ptr(&t, subst)->as_double();
}

/**
 * @brief Unifies a computed operation result with the destination target term
 * in the argument list.
 *
 * If the destination term at index `res_idx` is an unbound variable, this
 * function creates or updates the variable binding in the substitution
 * environment. If the destination term is already ground/bound, it checks for
 * logical equality with the computed value.
 *
 * @param args Vector of action arguments containing the target term at index
 * `res_idx`.
 * @param res_idx Zero-based index within `args` representing the destination
 * return argument.
 * @param res_val Computed Term value to unify with the target.
 * @param subst Current substitution environment to update upon variable
 * binding.
 * @return true if the result successfully unifies or equals the destination;
 * false on mismatch or out of bounds.
 */
inline bool unify_result(const std::vector<Term> &args, size_t res_idx,
                         const Term &res_val, Substitution &subst) {
  // Validate argument boundary constraints
  if (res_idx >= args.size() || args.empty())
    return false;

  // Find root value of destination term through current substitutions
  const Term *root_target = find_root_ptr(&args[res_idx], subst);

  // If the destination is an unbound variable, bind it to the computed value
  if (root_target->is_variable()) {
    int var_id = subst.get_or_create(root_target->as_variable());
    subst.bind(var_id, res_val);
    return true;
  }

  // Otherwise, require exact logical equality between the ground terms
  return *root_target == res_val;
}

/**
 * @brief Strips the leading dot prefix from an AgentSpeak action identifier if
 * present.
 *
 * In AgentSpeak syntax, internal actions begin with a period (e.g. `.print`,
 * `.send`). This utility standardizes the functor name (e.g. converting
 * `.print` to `print`).
 *
 * @param name Raw internal action name string.
 * @return Normalized action name without the leading dot.
 */
inline std::string normalize_op_name(const std::string &name) {
  if (name.empty())
    return name;
  return (name[0] == '.') ? name.substr(1) : name;
}

/**
 * @brief Safely extracts a read-only pointer to the elements of a list term
 * after resolving variable bindings.
 *
 * @param list_term The term representing the list.
 * @param subst Current substitution environment.
 * @return Pointer to the vector of Terms containing the list elements, or
 * nullptr if not a list.
 */
inline const std::vector<Term> *get_list_elements_ptr(const Term &list_term,
                                                      Substitution &subst) {
  const Term *root = find_root_ptr(&list_term, subst);
  if (root->is_list())
    return &root->as_list();
  return nullptr;
}

/**
 * @brief Safely extracts the elements of a list term after resolving variable
 * bindings.
 *
 * Resolves the given term to its root in the substitution environment. If the
 * resulting term is a native list, its vector of constituent elements is
 * returned.
 *
 * @param list_term The term representing the list.
 * @param subst Current substitution environment.
 * @return Vector of Terms containing the list elements, or an empty vector if
 * not a list.
 */
inline std::vector<Term> get_list_elements(const Term &list_term,
                                           Substitution &subst) {
  // Resolve root term across substitution bindings
  const auto *ptr = get_list_elements_ptr(list_term, subst);
  if (ptr)
    return *ptr;

  // Return empty vector for non-list terms
  return {};
}

/**
 * @brief Constructs a new list Term from a contiguous vector of element Terms.
 *
 * @param elements Vector of Terms to encapsulate into a list.
 * @return A new Term instance of type LIST.
 */
inline Term make_list_term(const std::vector<Term> &elements) {
  return Term::create_list(elements);
}

} // namespace bdi

#endif // BDI_STDLIB_HELPER_HPP

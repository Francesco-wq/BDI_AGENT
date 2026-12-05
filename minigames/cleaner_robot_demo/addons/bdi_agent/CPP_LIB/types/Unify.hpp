/**
 * @file Unify.hpp
 * @brief Logical unification algorithms (MGU) for Term and Literal.
 */

#ifndef BDI_UNIFY_HPP
#define BDI_UNIFY_HPP

#include "Literal.hpp"
#include "UnionFind.hpp"

namespace bdi {

/**
 * @brief Recursively traverses variable bindings until the concrete value or
 * free root variable is found.
 * @param t Pointer to the term to resolve
 * @param uf Reference to the Substitution tracking variable bindings
 * @return Pointer to the root term
 */
inline const Term *find_root_ptr(const Term *t, Substitution &uf) {
  while (t->is_variable()) {
    int id = uf.find_id(t->get_name());
    if (id < 0)
      break;
    const auto &val = uf.get_bound_value(id);
    if (!val)
      break;
    t = val.get();
  }
  return t;
}

/**
 * @brief Finds the free root of a term by value.
 * @param t Term to inspect
 * @param uf Reference to the Substitution
 * @return Resolved root Term
 */
inline Term find_root(Term t, Substitution &uf) {
  const Term *root = find_root_ptr(&t, uf);
  return *root;
}

bool unify(const Term &t1, const Term &t2, Substitution &uf);

/**
 * @brief Unifies a list (or equivalent structure) with a list or list-cons
 * pattern.
 * @param pattern Pattern to unify (list or list-cons)
 * @param other Target structure to match (must be a list)
 * @param uf Reference to the Substitution
 * @return true if unification succeeds, false otherwise
 */
inline bool unify_list_cons(const Term &pattern, const Term &other,
                            Substitution &uf) {
  if (other.is_list()) {
    const auto &lst = other.get_list();
    if (lst.empty())
      return false;

    // Unify head with first element
    if (!unify(pattern.list_head(), lst[0], uf))
      return false;

    // Construct tail as a regular list for recursive unification
    std::vector<Term> rest(lst.begin() + 1, lst.end());
    return unify(pattern.list_tail(), Term(rest), uf);
  }

  if (other.is_list_cons()) {
    return unify(pattern.list_head(), other.list_head(), uf) &&
           unify(pattern.list_tail(), other.list_tail(), uf);
  }
  return false;
}

/**
 * @brief Performs standard logical unification (MGU) between two terms,
 * updating substitutions.
 * @param t1 First term
 * @param t2 Second term
 * @param uf Reference to the Substitution
 * @return true if terms unify, false otherwise
 */
inline bool unify(const Term &t1, const Term &t2, Substitution &uf) {
  const Term *r1 = find_root_ptr(&t1, uf);
  const Term *r2 = find_root_ptr(&t2, uf);

  if (r1 == r2)
    return true;

  // Both are variables: unify in DSU
  if (r1->is_variable() && r2->is_variable()) {
    if (r1->as_variable() == r2->as_variable())
      return true;
    uf.unite(uf.get_or_create(r1->as_variable()),
             uf.get_or_create(r2->as_variable()));
    return true;
  }

  // Bind variable r1 to term r2
  if (r1->is_variable()) {
    uf.bind(uf.get_or_create(r1->as_variable()), *r2);
    return true;
  }

  // Bind variable r2 to term r1
  if (r2->is_variable()) {
    uf.bind(uf.get_or_create(r2->as_variable()), *r1);
    return true;
  }

  // Destructuring list cons
  if (r1->is_list_cons() || r2->is_list_cons()) {
    const Term &pattern = r1->is_list_cons() ? *r1 : *r2;
    const Term &other = r1->is_list_cons() ? *r2 : *r1;
    return unify_list_cons(pattern, other, uf);
  }

  if (r1->type != r2->type)
    return false;

  switch (r1->type) {
  case NUMBER:
    return r1->as_double() == r2->as_double();
  case STRING:
    return r1->as_string() == r2->as_string();
  case COMPOUND:
    return r1->as_compound().unify_with(r2->as_compound(), uf);
  case LIST: {
    const auto &l1 = r1->as_list();
    const auto &l2 = r2->as_list();
    if (l1.size() != l2.size())
      return false;
    for (size_t i = 0; i < l1.size(); ++i) {
      if (!unify(l1[i], l2[i], uf))
        return false;
    }
    return true;
  }
  default:
    return false;
  }
}

/**
 * @brief Unifies two literals, updating substitutions.
 * @param other Literal to match against
 * @param uf Reference to the Substitution
 * @return true if literals unify, false otherwise
 */
inline bool Literal::unify_with(const Literal &other, Substitution &uf) const {
  // Check functor and arity of positional arguments
  if (functor != other.functor || args.size() != other.args.size())
    return false;
  for (size_t i = 0; i < args.size(); ++i) {
    if (!unify(args[i], other.args[i], uf))
      return false;
  }

  // Subset matching for epistemic annotations (Jason compliant)
  for (const auto &req_ann : annotations) {
    bool matched = false;
    for (const auto &evt_ann : other.annotations) {
      Substitution temp_uf = uf;
      if (unify(req_ann, evt_ann, temp_uf)) {
        uf = temp_uf;
        matched = true;
        break;
      }
    }
    if (!matched)
      return false; // Required annotation was not matched
  }

  return true;
}

} // namespace bdi

#endif

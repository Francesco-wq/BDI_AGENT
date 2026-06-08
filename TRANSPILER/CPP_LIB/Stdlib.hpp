/**
 * @file Stdlib.hpp
 * @brief Azioni interne AgentSpeak: liste, stringhe, aritmetica, I/O.
 */

#ifndef BDI_STDLIB_HPP
#define BDI_STDLIB_HPP

#include "AgentContext.hpp"
#include <algorithm>
#include <cmath>
#include <functional>
#include <iostream>
#include <unistd.h>

namespace bdi {

// ── Helper ───────────────────────────────────────────────────────────────────

inline double resolve_num(const Term& t, Substitution& subst) {
    return find_root(t, subst).as_double();
}

inline bool unify_num_result(const std::vector<Term>& args, Substitution& subst, double value) {
    return unify(args[2], Term(value), subst);
}

inline bool arith_binary(
    const std::vector<Term>& args,
    Substitution& subst,
    const std::function<double(double, double)>& op,
    bool check_divisor = false)
{
    if (args.size() != 3) return false;
    double a = resolve_num(args[0], subst);
    double b = resolve_num(args[1], subst);
    if (check_divisor && b == 0.0) return false;
    return unify_num_result(args, subst, op(a, b));
}

inline std::string normalize_op_name(std::string name) {
    if (!name.empty() && name[0] == '.') name.erase(0, 1);
    return name;
}

// ── Liste ────────────────────────────────────────────────────────────────────

inline bool list_length(const std::vector<Term>& args, Substitution& subst) {
    if (args.size() != 2) return false;
    Term list = find_root(args[0], subst);
    if (!list.is_list()) return false;
    return unify(args[1], Term(static_cast<double>(list.get_list().size())), subst);
}

inline bool list_nth(const std::vector<Term>& args, Substitution& subst) {
    if (args.size() != 3) return false;
    Term idx  = find_root(args[0], subst);
    Term list = find_root(args[1], subst);
    if (!idx.is_number() || !list.is_list()) return false;

    int i = static_cast<int>(idx.as_double());
    const auto& elems = list.get_list();
    if (i < 0 || i >= static_cast<int>(elems.size())) return false;

    return unify(args[2], elems[static_cast<size_t>(i)], subst);
}

inline bool list_append(const std::vector<Term>& args, Substitution& subst) {
    if (args.size() != 3) return false;
    Term l1 = find_root(args[0], subst);
    Term l2 = find_root(args[1], subst);
    if (!l1.is_list() || !l2.is_list()) return false;

    std::vector<Term> result = l1.get_list();
    for (const auto& e : l2.get_list()) result.push_back(e);
    return unify(args[2], Term(result), subst);
}

inline bool list_member(const std::vector<Term>& args, Substitution& subst) {
    if (args.size() != 2) return false;
    Term elem = find_root(args[0], subst);
    Term list = find_root(args[1], subst);
    if (!list.is_list()) return false;

    for (const auto& e : list.get_list()) {
        Substitution trial = subst;
        if (unify(elem, e, trial)) return true;
    }
    return false;
}

inline bool list_delete(const std::vector<Term>& args, Substitution& subst) {
    if (args.size() != 3) return false;
    Term elem = find_root(args[0], subst);
    Term list = find_root(args[1], subst);
    if (!list.is_list()) return false;

    std::vector<Term> result;
    bool removed = false;

    for (const auto& e : list.get_list()) {
        if (!removed) {
            Substitution trial = subst;
            if (unify(elem, e, trial)) { removed = true; continue; }
        }
        result.push_back(e);
    }

    if (!removed) return false;
    return unify(args[2], Term(result), subst);
}

inline bool list_reverse(const std::vector<Term>& args, Substitution& subst) {
    if (args.size() != 2) return false;
    Term list = find_root(args[0], subst);
    if (!list.is_list()) return false;

    std::vector<Term> result = list.get_list();
    std::reverse(result.begin(), result.end());
    return unify(args[2], Term(result), subst);
}

inline bool list_empty(const std::vector<Term>& args, Substitution& subst) {
    if (args.size() != 1) return false;
    Term list = find_root(args[0], subst);
    return list.is_list() && list.get_list().empty();
}

// ── Stringhe ─────────────────────────────────────────────────────────────────

inline bool string_concat(const std::vector<Term>& args, Substitution& subst) {
    if (args.size() != 3) return false;
    std::string s1 = find_root(args[0], subst).as_string();
    std::string s2 = find_root(args[1], subst).as_string();
    return unify(args[2], Term(s1 + s2), subst);
}

inline bool string_length(const std::vector<Term>& args, Substitution& subst) {
    if (args.size() != 2) return false;
    std::string s = find_root(args[0], subst).as_string();
    return unify(args[1], Term(static_cast<double>(s.size())), subst);
}

// ── Aritmetica ───────────────────────────────────────────────────────────────

inline bool arith_add(const std::vector<Term>& args, Substitution& subst) {
    return arith_binary(args, subst, [](double a, double b) { return a + b; });
}

inline bool arith_sub(const std::vector<Term>& args, Substitution& subst) {
    return arith_binary(args, subst, [](double a, double b) { return a - b; });
}

inline bool arith_mul(const std::vector<Term>& args, Substitution& subst) {
    return arith_binary(args, subst, [](double a, double b) { return a * b; });
}

inline bool arith_div(const std::vector<Term>& args, Substitution& subst) {
    return arith_binary(args, subst, [](double a, double b) { return a / b; }, true);
}

inline bool arith_min(const std::vector<Term>& args, Substitution& subst) {
    return arith_binary(args, subst, [](double a, double b) { return std::min(a, b); });
}

inline bool arith_max(const std::vector<Term>& args, Substitution& subst) {
    return arith_binary(args, subst, [](double a, double b) { return std::max(a, b); });
}

// ── Query e I/O ──────────────────────────────────────────────────────────────

inline bool action_findall(AgentContext& ctx, const std::vector<Term>& args, Substitution& subst) {
    if (args.size() != 3 || !find_root(args[1], subst).is_compound()) return false;

    std::vector<Term> result;
    auto solutions = ctx.query_beliefs(find_root(args[1], subst).get_literal());
    for (auto& sol : solutions)
        result.push_back(find_root(args[0], sol));

    return unify(args[2], Term(result), subst);
}

inline bool action_print(AgentContext& ctx, const std::vector<Term>& args, Substitution& subst) {
    std::cout << "[" << ctx.get_agent_name() << "] ";
    for (const auto& a : args)
        std::cout << find_root(a, subst).to_string() << " ";
    std::cout << std::endl;
    return true;
}

inline bool action_wait(const std::vector<Term>& args, Substitution& subst) {
    if (args.empty() || !find_root(args[0], subst).is_number()) return false;
    usleep(static_cast<useconds_t>(resolve_num(args[0], subst) * 1000));
    return true;
}

// ── Dispatcher ───────────────────────────────────────────────────────────────

inline bool execute_internal_action(
    const std::string& name,
    const std::vector<Term>& args,
    Substitution& subst,
    AgentContext& ctx)
{
    const std::string op = normalize_op_name(name);

    // I/O e controllo
    if (op == "print")   return action_print(ctx, args, subst);
    if (op == "findall") return action_findall(ctx, args, subst);
    if (op == "wait")    return action_wait(args, subst);

    // Liste
    if (op == "length")  return list_length(args, subst);
    if (op == "nth")     return list_nth(args, subst);
    if (op == "append")  return list_append(args, subst);
    if (op == "member")  return list_member(args, subst);
    if (op == "delete")  return list_delete(args, subst);
    if (op == "reverse") return list_reverse(args, subst);
    if (op == "empty")   return list_empty(args, subst);

    // Stringhe
    if (op == "concat")   return string_concat(args, subst);
    if (op == "str_len")  return string_length(args, subst);

    // Aritmetica
    if (op == "add")              return arith_add(args, subst);
    if (op == "sub")              return arith_sub(args, subst);
    if (op == "mul" || op == "mult") return arith_mul(args, subst);
    if (op == "div")              return arith_div(args, subst);
    if (op == "min")              return arith_min(args, subst);
    if (op == "max")              return arith_max(args, subst);

    return ctx.execute_custom_action(name, args, subst);
}

} // namespace bdi

#endif

/**
 * @file Stdlib.hpp
 * @brief Central dispatcher and router for executing AgentSpeak internal actions.
 * 
 * This file serves as the unified entry point for the standard library (Stdlib)
 * of the C++ BDI agent runtime. It receives the internal action name invoked by
 * the AgentSpeak plan, normalizes it by removing leading '.' prefixes, and routes
 * execution to the corresponding specialized handler (I/O, BDI control, beliefs, lists, strings, math).
 */

#ifndef BDI_STDLIB_HPP
#define BDI_STDLIB_HPP

#include "StdlibHelper.hpp"
#include "StdlibBasic.hpp"
#include "StdlibBelief.hpp"
#include "StdlibList.hpp"
#include "StdlibStringMath.hpp"
#include "../agent/AgentActions.hpp"

namespace bdi {

/**
 * @brief Central router responsible for dispatching internal action calls to the appropriate handler.
 * 
 * Receives the operation name generated from the AST (e.g., ".print", "findall", ".length"),
 * normalizes the name to strip any leading '.', and forwards the parameters (args, subst, ctx)
 * to the corresponding C++ handler.
 * 
 * @param name Internal action name passed from the AST (e.g., ".print" or "print").
 * @param args Vector of terms passed as action arguments.
 * @param subst Current substitution/unification map of the Intention.
 * @param ctx Operating context (proxy interface to the Agent).
 * @return true if the action is supported and successfully executed; false on failure or error.
 */
inline bool execute_internal_action(
    const std::string& name,
    const std::vector<Term>& args,
    Substitution& subst,
    AgentContext& ctx)
{
    // Normalize operation name (strip optional leading '.')
    const std::string op = normalize_op_name(name);

    // Route to I/O, Utility, Time, and System actions
    if (op == "print")             return action_print(ctx, args, subst);
    if (op == "printf")            return action_printf(ctx, args, subst);
    if (op == "wait")              return action_wait(ctx, args, subst);
    if (op == "wait_legacy")       return action_wait_legacy(args, subst);
    if (op == "random")            return action_random(args, subst);
    if (op == "time")              return action_time(args, subst);
    if (op == "date")              return action_date(args, subst);
    if (op == "my_name")           return action_my_name(ctx, args, subst);

    // Route to Communication, Mental State, and BDI Lifecycle actions
    if (op == "send")              return action_send(ctx, args, subst);
    if (op == "broadcast")         return action_broadcast(ctx, args, subst);
    if (op == "drop_intention")    return action_drop_intention(ctx, args, subst);
    if (op == "drop_desire")       return action_drop_desire(ctx, args, subst);
    if (op == "drop_event")        return action_drop_event(ctx, args, subst);
    if (op == "suspend")           return action_suspend(ctx, args, subst);
    if (op == "resume")            return action_resume(ctx, args, subst);
    if (op == "current_intention") return action_current_intention(ctx, args, subst);
    if (op == "findall")           return action_findall(ctx, args, subst);
    if (op == "abolish")           return action_abolish(ctx, args, subst);
    if (op == "count")             return action_count(ctx, args, subst);

    // Route to term introspection, types, and annotations
    if (op == "ground")            return action_ground(args, subst);
    if (op == "term2string")       return action_term2string(args, subst);
    if (op == "string2term")       return action_string2term(args, subst);
    if (op == "substring")         return action_substring(args, subst);
    if (op == "add_annot")         return action_add_annot(args, subst);
    if (op == "remove_annot")      return action_remove_annot(args, subst);

    // Route to Prolog list manipulation operations
    if (op == "length")            return list_length(args, subst);
    if (op == "nth")               return list_nth(args, subst);
    if (op == "append")            return list_append(args, subst);
    if (op == "member")            return list_member(args, subst);
    if (op == "delete")            return list_delete(args, subst);
    if (op == "reverse" || op == "list_reverse") return list_reverse(args, subst);
    if (op == "empty")             return list_empty(args, subst);
    if (op == "sort")              return list_sort(args, subst);
    if (op == "union")             return list_union(args, subst);
    if (op == "intersection")      return list_intersection(args, subst);

    // Route to string operations
    if (op == "concat")            return string_concat(args, subst);
    if (op == "str_len")           return string_length(args, subst);

    // Route to arithmetic and math operations
    if (op == "add")                  return arith_add(args, subst);
    if (op == "sub")                  return arith_sub(args, subst);
    if (op == "mul" || op == "mult")  return arith_mul(args, subst);
    if (op == "div")                  return arith_div(args, subst);
    if (op == "min")                  return arith_min(args, subst);
    if (op == "max")                  return arith_max(args, subst);

    // Dispatch failure for unrecognized internal action
    std::cerr << "[Stdlib Error] Unknown internal action: ." << op << std::endl;
    return false;
}

}

#endif // BDI_STDLIB_HPP

 
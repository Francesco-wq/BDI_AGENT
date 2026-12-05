/**
 * @file StdlibBelief.hpp
 * @brief Standard library actions for belief base inspection and manipulation.
 * 
 * Provides built-in AgentSpeak standard actions for higher-order belief queries,
 * bulk retraction (.abolish), and cardinality counting (.count).
 */

#ifndef BDI_STDLIB_BELIEF_HPP
#define BDI_STDLIB_BELIEF_HPP

#include "StdlibHelper.hpp"

namespace bdi {

/**
 * @brief AgentSpeak internal action: .findall(Template, Query, List)
 * 
 * Evaluates the logical Query pattern against the agent's BeliefBase, finding all
 * possible unifications. For each matching solution, the Template term is instantiated
 * using the accumulated substitution bindings, and collected into a result list.
 * Finally, the resulting list of terms is unified with the third argument (List).
 * 
 * @param ctx The calling agent context providing access to the belief base.
 * @param args Vector of terms: [Template, Query, ResultList].
 * @param subst The current variable substitution environment of the intention.
 * @return true if the query executes and the result successfully unifies with List; false on error.
 */
inline bool action_findall(AgentContext& ctx, const std::vector<Term>& args, Substitution& subst) {
    // Validate minimum argument count: Template, Query, ResultList
    if (args.size() < 3) return false;
    Term template_term = args[0];
    
    // Resolve root term of Query pattern and verify it is a literal
    Term query_term = find_root(args[1], subst);
    if (!query_term.is_literal()) return false;

    // Query the agent's BeliefBase for all matching substitutions
    auto solutions = ctx.query_beliefs(query_term.as_literal());
    std::vector<Term> output_list;

    // For each solution substitution, instantiate the Template term
    for (auto& s : solutions) {
        Substitution combined = subst;
        for (auto& pair : s.get_bindings()) {
            int var_id = combined.get_or_create(pair.first);
            combined.bind(var_id, pair.second);
        }
        output_list.push_back(find_root(template_term, combined));
    }

    // Unify instantiated list of results with destination list variable
    return unify_result(args, 2, Term::create_list(output_list), subst);
}

/**
 * @brief AgentSpeak internal action: .abolish(Pattern)
 * 
 * Retracts and removes all beliefs from the agent's BeliefBase that match the 
 * functor and arguments specified by the pattern literal.
 * 
 * @param ctx The calling agent context providing access to belief modifications.
 * @param args Vector of terms: [Pattern].
 * @param subst The current variable substitution environment.
 * @return true if the pattern is a valid literal and deletion succeeds, false otherwise.
 */
inline bool action_abolish(AgentContext& ctx, const std::vector<Term>& args, Substitution& subst) {
    // Validate that a pattern argument is supplied
    if (args.empty()) return false;

    // Resolve root term of the pattern
    Term pattern = find_root(args[0], subst);

    // Verify literal type and remove matching facts from the BeliefBase
    if (pattern.is_literal()) {
        Literal lit = pattern.as_literal();
        ctx.remove_belief(lit.functor, lit.args);
        return true;
    }
    return false;
}

/**
 * @brief AgentSpeak internal action: .count(Pattern, Counter)
 * 
 * Counts the total number of facts in the BeliefBase that unify with the supplied
 * literal query pattern, and unifies the resulting count with the Counter variable.
 * 
 * @param ctx The calling agent context providing access to the belief base.
 * @param args Vector of terms: [Pattern, Counter].
 * @param subst The current variable substitution environment.
 * @return true if the count is computed and unifies with Counter; false otherwise.
 */
inline bool action_count(AgentContext& ctx, const std::vector<Term>& args, Substitution& subst) {
    // Validate argument count (requires Pattern and Counter)
    if (args.size() < 2) return false;

    // Resolve query pattern
    Term pattern = find_root(args[0], subst);
    double counter = 0;

    // Query the BeliefBase and count the number of matching instances
    if (pattern.is_literal()) {
        auto solutions = ctx.query_beliefs(pattern.as_literal());
        counter = static_cast<double>(solutions.size());
    }

    // Unify the numeric count with the destination term (args[1])
    return unify_result(args, 1, Term::create_number(counter), subst);
}

}

#endif // BDI_STDLIB_BELIEF_HPP

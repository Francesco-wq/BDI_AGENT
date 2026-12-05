/**
 * @file BeliefBase.hpp
 * @brief Manage the agent belief base
 * 
 * Implementation of an indexed memory to allow efficient 
 * fact retrieval through functor and unification.
 */

#ifndef BDI_BELIEF_BASE_HPP
#define BDI_BELIEF_BASE_HPP

#include "../types/Types.hpp"
#include "../resolution/Resolution.hpp"
#include <map>

namespace bdi {

/**
 * @class BeliefBase
 * @brief Indexed database of the agent's beliefs.
 * 
 * Represents the agent's memory or "knowledge of the world".
 * It uses a `std::multimap` indexed by the functor to speed up queries 
 * and avoid linear searches on the entire knowledge base.
 * 
 * Fundamental for BDI reasoning, supports multiple queries: a single 
 * query can return different `Substitution` (one for each possible way 
 * to match the query to the known facts), thus allowing logical backtracking.
 */
class BeliefBase {
private:
    /** 
     * @var facts 
     * @brief Indexed container of facts (functor -> Literal)
    */
    std::multimap<std::string, Literal> facts;

    /** 
     * @var resolution_engine_ptr 
     * @brief Optional pointer to the resolution engine for logical rules
    */
    ResolutionEngine* resolution_engine_ptr = nullptr;

public:
    /**
     * @brief Links the resolution engine to the BeliefBase.
     * 
     * @param re Pointer to the resolution engine to link.
     */
    void setResolutionEngine(ResolutionEngine* re) {
        resolution_engine_ptr = re;
    }
    /**
     * @brief Adds a new belief to the knowledge base.
     * 
     * @param functor The name of the fact.
     * @param args The arguments of the fact.
     * @param annots Optional annotations (e.g., source of the data).
     */
    void add(const std::string& functor, const std::vector<Term>& args, std::vector<Term> annots = {}) {
        bool has_source = false;
        for (const auto& a : annots) {
            if (a.is_literal() && a.as_literal().functor == "source") {
                has_source = true;
                break;
            }
        }
        if (!has_source) {
            annots.push_back(Term(Literal("source", { Term("self") })));
        }
        facts.emplace(functor, Literal(functor, args, annots));
    }

    /**
     * @brief Queries only the facts (ignoring the rules).
     * 
     * @param q The query to execute.
     * @param initial_subst Initial substitution map.
     * @return Vector of substitution maps.
     */
    std::vector<Substitution> query_facts(const Literal& q, const Substitution& initial_subst = {}) const {
        std::vector<Substitution> results;
        auto range = facts.equal_range(q.functor);
        for (auto it = range.first; it != range.second; ++it) {
            Substitution s = initial_subst;
            if (q.unify_with(it->second, s)) results.push_back(s);
        }
        return results;
    }

    /**
     * @brief Finds all possible substitutions that satisfy a query (facts + rules).
     * 
     * Implements the core of logical reasoning. First searches among explicit facts.
     * If nothing is found (or to search for further logical paths), it tries to solve
     * the query through the rules in the ResolutionEngine (if connected).
     * 
     * @param q The literal to search for (can contain variables).
     * @param initial_subst Any existing variable bindings.
     * @return std::vector<Substitution> List of all solutions found.
     */
    std::vector<Substitution> query(const Literal& q, const Substitution& initial_subst = {}) const {
        std::vector<Substitution> results = query_facts(q, initial_subst);
        
        // If there is a ResolutionEngine connected and the query did not find any facts,
        // or if we want to support logical rules as well, we attempt deduction.
        // NOTE: Currently, the ResolutionEngine returns the first useful solution (DFS) 
        // to optimize performance.
        if (results.empty() && resolution_engine_ptr) {
            Substitution s = initial_subst;
            if (resolution_engine_ptr->query(q, s)) {
                results.push_back(s);
            }
        }
        
        return results;
    }

    /**
     * @brief Checks if at least one fact exists that unifies with the query.
     * @param q The logical query.
     * @return True if at least one solution exists, False otherwise.
     */
    bool contains(const Literal& q) const { return !query(q).empty(); }

    /**
     * @brief Removes facts that exactly match the provided literal.
     * @param target_literal The literal to remove (specifies name and arguments).
     */
    void remove(const Literal& target_literal) {
        auto range = facts.equal_range(target_literal.functor);
        for (auto it = range.first; it != range.second; ) {

            // Create and use a temporary empty dictionary 
            // to allow unification with the given literal 
            // as input, thus keeping separate the previously 
            // unified literals 
            Substitution temp_subst;
            if (target_literal.unify_with(it->second, temp_subst)) it = facts.erase(it);
            else ++it;
        }
    }

    /**
     * @brief Returns all currently stored facts as formatted strings for debugging/inspection.
     * @return Vector of formatted fact strings.
     */
    std::vector<std::string> get_all_facts_strings() const {
        std::vector<std::string> out;
        out.reserve(facts.size());
        for (const auto& kv : facts) {
            out.push_back(kv.second.to_string());
        }
        return out;
    }
};

} 

#endif

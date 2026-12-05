#ifndef BDI_RESOLUTION_HPP
#define BDI_RESOLUTION_HPP

#include "../types/Types.hpp"
#include <vector>
#include <string>
#include <functional>

/**
 * @brief Namespace that encloses all the classes and structures of the BDI framework.
 */
namespace bdi {

/**
 * @struct Clause
 * @brief Represents a logical clause (fact or Horn rule) in the Prolog engine.
 * 
 * A clause expresses a logical relationship in the form: `Head :- Body`. 
 * If the body is empty (no antecedents), the clause represents a fact that is always true. 
 * If the body contains literals, it represents a rule: the Head is considered true 
 * only if all the literals in the Body are successfully proven.
 * head :- body
 */
struct Clause {
    
    /** 
     * @var head
     * @brief The head of the logical clause (e.g., "dirty(kitchen)" or "clean(X)")
     * It is composed of a literal with functor, arguments, and optional annotations
     */
    Literal head;   

    /** 
     * @var body
     * @brief The body of the clause, i.e., the list of literals connected by conjunction (AND) 
     * that must all be verified for the head to be considered valid
     */
    std::vector<Literal> body;    

    /**
     * @brief Constructor of the Clause structure.
     * @param h The head literal of the clause.
     * @param b The vector of literals forming the body (if omitted, the clause is a fact).
     */
    Clause(Literal h, std::vector<Literal> b = {});
};

/**
 * @class ResolutionEngine
 * @brief Prolog-style logical resolution engine based on the SLD algorithm with backtracking.
 * 
 * This class represents the agent's inferential engine. It receives clauses 
 * and Horn rules as input, and allows you to execute logical queries. 
 * It implements SLD resolution (Selective Linear Definite clause resolution) 
 * in an iterative manner to ensure high performance, managing backtracking 
 * through a stack of choice points (ChoicePoint) and renaming variables 
 * at each instantiation to isolate scopes (Standardize Apart).
 */
class ResolutionEngine {
public:
    /**
     * @struct ChoicePoint
     * @brief Stores an alternative choice state in the backtracking stack. 
     * 
     * When the engine finds multiple rules or facts that can unify with an 
     * objective, it chooses one and inserts a ChoicePoint into the stack 
     * to remember where to resume the search if the current branch fails.
     */
    struct ChoicePoint {
        /** 
         * @var next_clause_idx
         * @brief The index of the next clause in the database to examine if backtracking occurs
        */
        size_t next_clause_idx;    
        
        /** 
         * @var goals
         * @brief The list of goals remaining to be proven at this choice point
        */
        std::vector<Literal> goals; 
        
        /** 
         * @var subst
         * @brief The state of substitutions and variable bindings at this point
        */
        Substitution subst;        
    };

private:
    /**
     * @brief Applies the Standardize Apart transformation to a logical clause. 
     * 
     * To avoid name collisions between variables with the same name in different 
     * rules (e.g., variable 'X' in Rule 1 and variable 'X' in Rule 2), this function 
     * creates a copy of the clause by renaming all variables with a unique, 
     * progressive numerical suffix.
     * @param clause The original clause to normalize.
     * @return A new clause with refreshed variables connected to a unique scope.
     */
    Clause standardize_apart(const Clause& clause);

    /** 
     * @var database
     * @brief Stores the database of all clauses (rules and facts) loaded into the engine
    */
    std::vector<Clause> database;
    
    /**
     * @brief Iteratively resolves the list of current goals using backtracking. 
     * 
     * This is the algorithmic core of the inferential engine. It takes a list of 
     * goals and attempts to prove them one by one. If a goal fails, it retrieves 
     * the last ChoicePoint from the stack and resumes the search from an 
     * alternative rule (backtracking).
     * @param goals The vector of goals to prove.
     * @param uf The substitution environment (UnionFind) updated in case of success.
     * @return true if all goals have been proven, false otherwise.
     */
    bool resolve_dfs(std::vector<Literal> goals, Substitution& uf);

    /** 
     * @var variable_suffix_counter
     * @brief Progressive counter used to generate unique suffixes for variables
    */
    int variable_suffix_counter;

    /** 
     * @var fact_query_cb
     * @brief Optional callback used to directly query facts stored in the agent's BeliefBase
    */
    std::function<std::vector<Substitution>(const Literal&, const Substitution&)> fact_query_cb;

public:
    /**
     * @brief Default constructor of the ResolutionEngine class.
     * Initializes the variable counter to zero.
     */
    ResolutionEngine();

    /**
     * @brief Alternative constructor to initialize the engine with a pre-existing database of clauses.
     * @param base Vector of initial clauses to load into the database.
    */
    ResolutionEngine(std::vector<Clause> base): database(base) {}

    /**
     * @brief Adds a new rule or fact to the resolution database.
     * @param clause The clause to add.
     */
    void add_clause(Clause clause);

    /**
     * @brief Executes a logical query to prove an initial objective. 
     * 
     * Inserts the query literal as the first goal and starts the SLD resolution algorithm.
     * @param query The literal representing the hypothesis or objective to prove.
     * @param uf Reference structure that will contain the final variable substitutions.
     * @return true if the objective was successfully proven, false otherwise.
     */
    bool query(const Literal& query, Substitution& uf);

    /**
     * @brief Sets the callback for connecting with the BeliefBase for fact resolution.
     * @param cb The callback function to register.
     */
    void set_fact_query_cb(std::function<std::vector<Substitution>(const Literal&, const Substitution&)> cb) {
        fact_query_cb = std::move(cb);
    }
};

/**
 * @brief Renames the variables within a logical term by adding a suffix.
 * 
 * Navigates the term structure (whether simple, list, or compound) and replaces 
 * each variable found with a new variable having the modified name.
 * @param t The logical term to analyze.
 * @param suffix The unique numerical value to append to the variable names.
 * @return A new Term with renamed variables.
 */
Term rename_term_vars(const Term& t, int suffix);

/**
 * @brief Renames variables within the arguments and annotations of a literal. 
 * @param lit The starting literal.
 * @param suffix The unique numerical value to append to the variable names.
 * @return A new Literal with renamed variables.
 */
Literal rename_literal_vars(const Literal& lit, int suffix);

/**
 * @brief Inline implementation of the Clause structure constructor.
 * @param h The head of the clause.
 * @param b The body of the clause.
 */
inline Clause::Clause(Literal h, std::vector<Literal> b) 
    : head(std::move(h)), body(std::move(b)) {}

/**
 * @brief Inline implementation of the recursive rename_term_vars function.
 * @param t The term to rename.
 * @param suffix The suffix to append to the variable names.
 * @return The renamed term.
 */
inline Term rename_term_vars(const Term& t, int suffix) {
    
    // If the term t is a variable (e.g., "X"), a new variable is created 
    // whose name is the concatenation of the original name and the unique suffix (e.g., "X_1")
    if (t.is_variable()) {
        return Term::create_variable(t.get_name() + "_" + std::to_string(suffix));
    }
    
    // If the term t is a list, a new list is created and each of its elements 
    // is renamed by recursively calling the rename_term_vars function
    if (t.is_list()) {
        
        // Creates the container for the new list of terms
        std::vector<Term> new_list;
        
        // Reserves the necessary memory to avoid dynamic reallocations during insertion
        new_list.reserve(t.get_list().size());
        
        // Scans all elements of the original list and renames the contained variables
        for (const auto& item : t.get_list()) {
            new_list.push_back(rename_term_vars(item, suffix));
        }
        
        // Returns the new updated list term
        return Term::create_list(new_list);
    }
    
    // If the term t is a compound term (e.g., "functor(X, Y)"), 
    // both its arguments and any annotations are renamed
    if (t.is_compound()) {
        
        // Extracts the underlying literal from the compound term
        const auto& lit = t.as_literal();
        
        // Temporary vector to store the new arguments of the compound term
        std::vector<Term> new_args;
        new_args.reserve(lit.args.size());
        
        // Recursively renames each argument of the literal
        for (const auto& arg : lit.args) {
            new_args.push_back(rename_term_vars(arg, suffix));
        }
        
        // Temporary vector to store the new logical annotations
        std::vector<Term> new_anns;
        new_anns.reserve(lit.annotations.size());
        
        // Recursively renames each annotation of the literal
        for (const auto& ann : lit.annotations) {
            new_anns.push_back(rename_term_vars(ann, suffix));
        }
        
        // Reconstructs and returns the updated compound term with new arguments and annotations
        return Term(Literal(lit.functor, new_args, new_anns));
    }
    
    // If the term is an atomic constant value (like a string or a number), 
    // it does not contain variables and is returned unchanged
    return t; 
}

/**
 * @brief Inline implementation of the rename_literal_vars function for literals.
 * @param lit The literal to rename.
 * @param suffix The suffix to append to the variable names.
 * @return The renamed literal.
 */
inline Literal rename_literal_vars(const Literal& lit, int suffix) {
    
    // Vector to store the new arguments of the literal
    std::vector<Term> new_args;
    new_args.reserve(lit.args.size());
    
    // Iterates over all arguments of the literal and renames the variables present
    for (const auto& arg : lit.args) {
        new_args.push_back(rename_term_vars(arg, suffix));
    }
    
    // Vector to store the new annotations of the literal
    std::vector<Term> new_anns;
    new_anns.reserve(lit.annotations.size());
    
    // Iterates over all annotations of the literal and renames the variables present
    for (const auto& ann : lit.annotations) {
        new_anns.push_back(rename_term_vars(ann, suffix));
    }
    
    // Returns the updated Literal object with the same functor but with renamed arguments and annotations
    return Literal(lit.functor, new_args, new_anns);
}

/**
 * @brief Constructor of the ResolutionEngine class, resets the variable suffix counter.
 */
inline ResolutionEngine::ResolutionEngine() : variable_suffix_counter(0) {}

/**
 * @brief Inline implementation of standardize_apart for variable scope isolation.
 * @param clause Clause to standardize.
 * @return Standardized clause.
 */
inline Clause ResolutionEngine::standardize_apart(const Clause& clause) {
    
    // Increments the global counter to generate a unique ID for this resolution step
    int suffix = ++variable_suffix_counter;
    
    // Renames all variables present in the head of the clause
    Literal new_head = rename_literal_vars(clause.head, suffix);
    
    // Prepares the vector to store the new body of the clause
    std::vector<Literal> new_body;
    new_body.reserve(clause.body.size());
    
    // Renames the variables of each individual literal present in the body of the clause
    for (const auto& body_lit : clause.body) { 
        new_body.push_back(rename_literal_vars(body_lit, suffix)); 
    }
    
    // Returns the cloned clause with all variables uniquely renamed
    return Clause(new_head, new_body);
}

/**
 * @brief Iterative SLD resolution algorithm with backtracking stack management (ChoicePoints).
 * @param initial_goals Vector of initial goals to prove.
 * @param uf Substitution to update with the final variable bindings.
 * @return True if the goals are successfully proved, false otherwise.
 */
inline bool ResolutionEngine::resolve_dfs(std::vector<Literal> initial_goals, Substitution& uf) {
    
    // If the list of initial goals passed is empty, it means there is nothing to prove 
    // and the query succeeds immediately by returning true
    if (initial_goals.empty()) return true;

    // Explicit stack for choice points used to manage backtracking iteratively 
    // without risking stack overflow with deep recursion
    std::vector<ChoicePoint> choice_stack;
    choice_stack.reserve(64);

    // Initializes the list of current goals and sets the state of variable substitution
    std::vector<Literal> current_goals = std::move(initial_goals);
    Substitution current_subst = uf;
    size_t clause_start_idx = 0;

    // Main logical resolution loop
    while (true) {
        
        // If the list of goals to prove becomes empty, it means all subgoals 
        // have been successfully verified. The final variable substitutions are saved 
        // and the function returns true
        if (current_goals.empty()) {
            uf = std::move(current_subst);
            return true;
        }

        // Extracts the first goal from the list to prove (current_goal) 
        // and saves the remaining goals (remaining_goals) for subsequent steps
        Literal current_goal = current_goals.front();
        std::vector<Literal> remaining_goals(current_goals.begin() + 1, current_goals.end());

        // Special handling of Negation as Failure (NAF, represented internally as ~not~)
        if (current_goal.functor == "~not~" && !current_goal.args.empty()) {
            
            // Extracts the nested subgoal within the negation
            Literal inner_goal("", {});
            if (current_goal.args[0].is_compound()) {
                inner_goal = current_goal.args[0].as_literal();
            } else if (current_goal.args[0].is_string()) {
                inner_goal = Literal(current_goal.args[0].as_string(), {});
            }

            // Attempts to prove the nested subgoal recursively
            Substitution temp_uf = current_subst;
            std::vector<Literal> inner_goals = { inner_goal };
            bool inner_success = resolve_dfs(inner_goals, temp_uf);

            // If the nested subgoal was successful, then the logical NOT FAILS 
            // Backtracking is performed by restoring the last ChoicePoint from the stack
            if (inner_success) {

                // If the stack is empty, there is nothing to restore and thus the logical NOT fails 
                // as there are no more options to explore
                if (choice_stack.empty()) return false;

                // Restores the last saved choice point and continues the proof of the remaining goals
                ChoicePoint cp = std::move(choice_stack.back());
                choice_stack.pop_back();
                current_goals = std::move(cp.goals);
                current_subst = std::move(cp.subst);
                clause_start_idx = cp.next_clause_idx;
                continue;
            } else {

                // If the nested subgoal failed, then the logical NOT SUCCEEDS 
                // Remove the negation and continue the proof of the remaining goals
                current_goals = std::move(remaining_goals);
                clause_start_idx = 0;
                continue;
            }
        }

        // State variable to track if the current goal has found a unifiable rule
        bool matched = false;

        // First attempts to resolve the goal by querying the memory facts (BeliefBase) through the callback
        // which is mainly used for goals that depend on facts learned by the agent
        if (clause_start_idx == 0 && fact_query_cb) {
            std::vector<Substitution> fact_solutions = fact_query_cb(current_goal, current_subst);
            if (!fact_solutions.empty()) {
                
                // If the memory returns multiple valid solutions for the same fact, 
                // save the alternative solutions in the ChoicePoint stack for backtracking
                for (size_t k = 1; k < fact_solutions.size(); ++k) {
                    ChoicePoint cp;
                    cp.next_clause_idx = database.size();
                    cp.goals = current_goals;
                    cp.subst = fact_solutions[k];
                    choice_stack.push_back(std::move(cp));
                }
                
                // Applies the first solution found, updates the goals and moves to the next step
                current_subst = fact_solutions[0];
                current_goals = std::move(remaining_goals);
                clause_start_idx = 0;
                matched = true;
                continue;
            }
        }

        // If it's not a pure fact of the BeliefBase, it looks for a match between the rules of the database
        for (size_t i = clause_start_idx; i < database.size(); ++i) {
            Substitution uf_copy = current_subst;
            
            // Applies Standardize Apart to rename the rule variables and avoid collisions
            Clause fresh_clause = standardize_apart(database[i]);

            // Tries to unify the current goal with the head of the rule
            if (current_goal.unify_with(fresh_clause.head, uf_copy)) {
                
                // If there are other rules in the database after this one that could unify later, 
                // save a choice point in the stack to be able to backtrack if necessary
                if (i + 1 < database.size()) {
                    ChoicePoint cp;
                    cp.next_clause_idx = i + 1;
                    cp.goals = current_goals;
                    cp.subst = current_subst;
                    choice_stack.push_back(std::move(cp));
                }

                // Constructs the new list of goals by inserting the body of the rule before the remaining goals
                std::vector<Literal> next_goals;
                next_goals.reserve(fresh_clause.body.size() + remaining_goals.size());
                next_goals.insert(next_goals.end(), fresh_clause.body.begin(), fresh_clause.body.end());
                next_goals.insert(next_goals.end(), remaining_goals.begin(), remaining_goals.end());

                // Updates the current goals, the substitution and resets the starting index of the clauses
                current_goals = std::move(next_goals);
                current_subst = std::move(uf_copy);
                clause_start_idx = 0;
                matched = true;
                break;
            }
        }

        // If the current goal has not found any match and is not unifiable, BACKTRACKING is activated
        if (!matched) {
            
            // If the choice point stack is empty, it means all paths have been tried 
            // and the goal is not provable, so the query fails by returning false
            if (choice_stack.empty()) {
                return false; 
            }
            
            // Restores the last choice point saved in the stack to try an alternative path
            ChoicePoint cp = std::move(choice_stack.back());
            choice_stack.pop_back();

            // Updates current goals and substitution, resetting starting clause index
            // to retry unification with subsequent database clauses
            current_goals = std::move(cp.goals);
            current_subst = std::move(cp.subst);
            clause_start_idx = cp.next_clause_idx;
        }
    }
}

/**
 * @brief Inserts a new clause (fact or rule) into the resolution engine's database.
 * @param clause The clause to add to the end of the database vector.
 */
inline void ResolutionEngine::add_clause(Clause clause) {
    database.push_back(std::move(clause));
}

/**
 * @brief Initiates the logical proof for a single query literal.
 * @param query_lit The literal to prove.
 * @param uf The substitution structure to fill with results in case of success.
 * @return true if the literal was proven, false otherwise.
 */
inline bool ResolutionEngine::query(const Literal& query_lit, Substitution& uf) {
    
    // Converts the single query into a vector of starting goals containing only the literal
    std::vector<Literal> goals = { query_lit };
    
    // Exectue the SDL Resolution Algorithm
    return resolve_dfs(goals, uf);
}

} 

#endif 
/**
 * @file StdlibBasic.hpp
 * @brief Implementation of basic standard internal actions for the AgentSpeak C++ runtime.
 * 
 * This file defines fundamental built-in internal actions provided to BDI agents,
 * including I/O operations (plain and formatted console printing), intention timing
 * and suspension (.wait, .suspend, .resume), pseudo-random number generation (.random),
 * system date and time (.date, .time), agent introspection (.my_name, .current_intention),
 * and BDI lifecycle management (.drop_event, .drop_desire, .drop_intention).
 */

#ifndef BDI_STDLIB_BASIC_HPP
#define BDI_STDLIB_BASIC_HPP

#include "StdlibHelper.hpp"
#include <iostream>
#include <unistd.h>
#include <chrono>
#include <iomanip>
#include <sstream>
#include <random>

namespace bdi {

/**
 * @brief AgentSpeak internal action: .print(arg1, arg2, ..., argN).
 * 
 * Prints all terms passed as arguments to standard output, separated by spaces,
 * followed by a newline. Each term is dereferenced using the current substitution.
 * Thread-safe via global I/O mutex.
 * 
 * @param ctx Operating context of the calling agent.
 * @param args Vector of terms to print.
 * @param subst Current substitution for variable dereferencing.
 * @return true always, indicating success.
 */
inline bool action_print(AgentContext& ctx, const std::vector<Term>& args, Substitution& subst) {
    // Acquire global I/O mutex to prevent interleaved console prints
    std::lock_guard<std::mutex> lock(global_io_mutex);
    
    // Iterate over all provided arguments
    for (size_t i = 0; i < args.size(); ++i) {
        // Resolve root term by dereferencing bound variables
        Term r = find_root(args[i], subst);
        
        // Output term string representation with whitespace separator
        std::cout << r.to_string() << (i + 1 == args.size() ? "" : " ");
    }
    
    // Output trailing newline with stream flush
    std::cout << std::endl;
    return true;
}

/**
 * @brief AgentSpeak internal action: .printf("format", arg1, arg2, ..., argN).
 * 
 * Formatted print to standard output (printf-style).
 * The first argument must be a format string containing '%' placeholders.
 * Each '%' is replaced with the string representation of subsequent arguments.
 * 
 * @param ctx Operating context of the calling agent.
 * @param args Vector of terms (first is format string, subsequent are values).
 * @param subst Current substitution for variable dereferencing.
 * @return true if output succeeds; false if arguments are empty.
 */
inline bool action_printf(AgentContext& ctx, const std::vector<Term>& args, Substitution& subst) {
    // Validate argument list: format string must be present
    if (args.empty()) return false;
    
    // Acquire global I/O mutex
    std::lock_guard<std::mutex> lock(global_io_mutex);
    
    // Extract and dereference format string
    std::string fmt = find_root(args[0], subst).as_string();
    size_t arg_idx = 1;
    
    // Sequentially process format string characters
    for (size_t i = 0; i < fmt.length(); ++i) {
        // When encountering '%' and more arguments remain
        if (fmt[i] == '%' && i + 1 < fmt.length() && arg_idx < args.size()) {
            Term r = find_root(args[arg_idx++], subst);
            std::cout << r.to_string();
            i++; // Skip placeholder character
        } else {
            // Standard character output
            std::cout << fmt[i];
        }
    }
    
    // Output final newline
    std::cout << std::endl;
    return true;
}

/**
 * @brief AgentSpeak internal action: .wait(Time_or_Belief).
 * 
 * Temporarily suspends execution of the current plan.
 * If argument is a number, suspends the intention for that many milliseconds.
 * If argument is a belief literal, checks if the belief holds in the BeliefBase:
 * resumes if present, otherwise suspends briefly for polling.
 * 
 * @param ctx Operating context of the calling agent.
 * @param args Vector of terms containing millisecond delay or expected belief query.
 * @param subst Current substitution to dereference argument.
 * @return true if wait/condition is satisfied; false if intention must be retried.
 */
inline bool action_wait(AgentContext& ctx, const std::vector<Term>& args, Substitution& subst) {
    // Check argument presence
    if (args.empty()) return false;

    // Resolve argument root term
    Term t = find_root(args[0], subst);
    
    // Branch 1: Time-based millisecond suspension
    if (t.is_number()) {
        long long ms = static_cast<long long>(t.as_double());
        ctx.suspend_for(ms);
        return true;
    }

    // Branch 2: Belief-based logical guard check
    if (t.is_literal()) {
        Literal query = t.as_literal();
        // If belief is already present in BeliefBase, resume immediately
        if (ctx.check_belief(query)) {
            return true;
        } else {
            // Otherwise suspend briefly for 10ms polling before rechecking BDI cycle
            ctx.suspend_for(10); 
            return false;
        }
    }
    return false;
}

/**
 * @brief AgentSpeak internal action: .random(X).
 * 
 * Generates a pseudo-random floating-point number in the range [0.0, 1.0)
 * and unifies the result with the variable provided as argument.
 * Uses a thread-local Mersenne Twister engine (std::mt19937).
 * 
 * @param args Vector containing destination term (variable) for unification.
 * @param subst Current substitution to record binding.
 * @return true if unification succeeds; false otherwise.
 */
inline bool action_random(const std::vector<Term>& args, Substitution& subst) {
    // Check argument presence
    if (args.empty()) return false;
    
    // Thread-local Mersenne Twister RNG initialization
    thread_local std::mt19937 gen(std::random_device{}());
    std::uniform_real_distribution<double> dis(0.0, 1.0);
    
    // Generate random value and unify with first argument
    return unify_result(args, 0, Term::create_number(dis(gen)), subst);
}

/**
 * @brief AgentSpeak internal action: .time(X).
 * 
 * Retrieves current system time formatted as string "HH:MM:SS"
 * and unifies the resulting string with the argument term.
 * 
 * @param args Vector containing destination term.
 * @param subst Current substitution to record unification.
 * @return true if unification succeeds; false otherwise.
 */
inline bool action_time(const std::vector<Term>& args, Substitution& subst) {
    // Query current system clock timestamp
    auto now = std::chrono::system_clock::now();
    auto in_time_t = std::chrono::system_clock::to_time_t(now);
    
    // Format local time string as HH:MM:SS
    std::stringstream ss;
    ss << std::put_time(std::localtime(&in_time_t), "%H:%M:%S");
    
    // Unify formatted string with destination argument
    return unify_result(args, 0, Term::create_string(ss.str()), subst);
}

/**
 * @brief AgentSpeak internal action: .date(X).
 * 
 * Retrieves current system date formatted as string "YYYY/MM/DD"
 * and unifies the resulting string with the argument term.
 * 
 * @param args Vector containing destination term.
 * @param subst Current substitution to record unification.
 * @return true if unification succeeds; false otherwise.
 */
inline bool action_date(const std::vector<Term>& args, Substitution& subst) {
    // Query current system clock timestamp
    auto now = std::chrono::system_clock::now();
    auto in_time_t = std::chrono::system_clock::to_time_t(now);
    
    // Format local date string as YYYY/MM/DD
    std::stringstream ss;
    ss << std::put_time(std::localtime(&in_time_t), "%Y/%m/%d");
    
    // Unify formatted string with destination argument
    return unify_result(args, 0, Term::create_string(ss.str()), subst);
}

/**
 * @brief AgentSpeak internal action: .my_name(X).
 * 
 * Unifies the argument term with a string containing the unique identifier (name)
 * of the currently executing BDI agent.
 * 
 * @param ctx Calling agent execution context.
 * @param args Vector containing destination term (typically unbound variable).
 * @param subst Current substitution to record unification.
 * @return true if unification succeeds; false otherwise.
 */
inline bool action_my_name(AgentContext& ctx, const std::vector<Term>& args, Substitution& subst) {
    // Query agent name from context and perform unification
    return unify_result(args, 0, Term::create_string(ctx.get_agent_name()), subst);
}

/**
 * @brief Legacy AgentSpeak internal action: .wait_legacy(Seconds).
 * 
 * Blocks current agent thread for specified floating-point seconds.
 * Uses POSIX usleep().
 * 
 * @param args Vector containing sleep duration in seconds.
 * @param subst Current substitution to dereference numeric argument.
 * @return true if sleep completed; false if arguments are missing.
 */
inline bool action_wait_legacy(const std::vector<Term>& args, Substitution& subst) {
    // Check argument presence
    if (args.empty()) return false;
    
    // Resolve numeric delay value
    double seconds = resolve_num(args[0], subst);
    
    // Blocking POSIX sleep converted to microseconds
    usleep(static_cast<useconds_t>(seconds * 1000000.0));
    return true;
}

/**
 * @brief AgentSpeak internal action: .drop_intention().
 * 
 * Aborts and removes the current intention immediately from agent execution stack.
 * 
 * @param ctx Calling agent execution context.
 * @param args Argument vector (unused).
 * @param subst Current substitution.
 * @return false always, triggering controlled failure and terminating active plan.
 */
inline bool action_drop_intention(AgentContext& ctx, const std::vector<Term>& args, Substitution& subst) {
    // Log intention drop notification
    std::cout << "[BDI Core] .drop_intention executed for agent " << ctx.get_agent_name() << std::endl;
    // Return false to abort current plan execution and drop intention
    return false; 
}

/**
 * @brief AgentSpeak internal action: .drop_event(Event).
 * 
 * Removes all pending events matching the specified predicate/functor
 * from the agent's event queue.
 * 
 * @param ctx Calling agent execution context.
 * @param args Vector containing target event pattern to drop.
 * @param subst Current substitution to dereference event term.
 * @return true if drop request succeeded; false if arguments are missing.
 */
inline bool action_drop_event(AgentContext& ctx, const std::vector<Term>& args, Substitution& subst) {
    // Check argument presence
    if (args.empty()) return false;
    
    // Resolve root target term
    Term target = find_root(args[0], subst);
    
    // Extract event functor name
    std::string functor = target.is_literal() ? target.as_literal().functor : target.to_string();
    
    // Forward drop request to agent context
    return ctx.drop_event(functor);
}

/**
 * @brief AgentSpeak internal action: .drop_desire(Goal).
 * 
 * Drops an achievement goal / desire matching the specified functor from the agent.
 * 
 * @param ctx Calling agent execution context.
 * @param args Vector containing target desire/goal to drop.
 * @param subst Current substitution to dereference argument.
 * @return true if drop request succeeded; false if arguments are missing.
 */
inline bool action_drop_desire(AgentContext& ctx, const std::vector<Term>& args, Substitution& subst) {
    // Check argument presence
    if (args.empty()) return false;
    
    // Resolve root target term
    Term target = find_root(args[0], subst);
    
    // Extract goal functor name
    std::string functor = target.is_literal() ? target.as_literal().functor : target.to_string();
    
    // Forward desire drop request to agent context
    return ctx.drop_desire(functor);
}

/**
 * @brief AgentSpeak internal action: .suspend([Time]).
 * 
 * Temporarily suspends current intention. If millisecond duration is specified,
 * suspends for that duration; otherwise suspends indefinitely until resumed.
 * 
 * @param ctx Calling agent execution context.
 * @param args Optional vector containing suspension duration in milliseconds.
 * @param subst Current substitution.
 * @return true always, confirming intention suspension.
 */
inline bool action_suspend(AgentContext& ctx, const std::vector<Term>& args, Substitution& subst) {
    // If explicit millisecond timeout parameter is provided
    if (!args.empty()) {
        Term t = find_root(args[0], subst);
        if (t.is_number()) {
            long long ms = static_cast<long long>(t.as_double());
            ctx.suspend_for(ms);
            return true;
        }
    }
    // Indefinite suspension with high timeout value
    ctx.suspend_for(999999999);
    return true;
}

/**
 * @brief AgentSpeak internal action: .resume().
 * 
 * Resumes previously suspended intention immediately by resetting suspension timer to 0.
 * 
 * @param ctx Calling agent execution context.
 * @param args Argument vector (unused).
 * @param subst Current substitution.
 * @return true always, confirming intention resumption.
 */
inline bool action_resume(AgentContext& ctx, const std::vector<Term>& args, Substitution& subst) {
    // Reset suspension duration to 0 to resume intention immediately
    ctx.suspend_for(0);
    return true;
}

/**
 * @brief AgentSpeak internal action: .current_intention(Spec).
 * 
 * Unifies first argument with an identifier string describing current intention.
 * 
 * @param ctx Calling agent execution context.
 * @param args Vector containing destination variable for unification.
 * @param subst Current substitution to record binding.
 * @return true if unification succeeds; false if arguments are missing.
 */
inline bool action_current_intention(AgentContext& ctx, const std::vector<Term>& args, Substitution& subst) {
    // Validate destination argument presence
    if (args.empty()) return false;
    
    // Unify with current agent / intention identifier string
    return unify_result(args, 0, Term::create_string(ctx.get_agent_name()), subst);
}

}

#endif // BDI_STDLIB_BASIC_HPP


/**
 * @file AgentContext.hpp
 * @brief Execution interface for agent plans.
 *
 * Defines the communication protocol between plan execution (Intention)
 * and the internal agent state (Belief Base, Event Queue).
 */

#ifndef BDI_AGENT_CONTEXT_HPP
#define BDI_AGENT_CONTEXT_HPP

#include "../types/Types.hpp"
#include "Event.hpp"
#include <functional>
#include <mutex>

namespace bdi {

inline static std::mutex global_io_mutex;

/**
 * @enum ExecutionStatus Represent the execution status of an intention.
 * @details RUNNING: The plan is still executing its steps.
 *          SUCCESS: The plan terminated successfully.
 *          FAILED: The plan failed.
 *          SUSPENDED: The intention is suspended
 */
enum class ExecutionStatus {
  RUNNING,  // The plan is still executing its steps.
  SUCCESS,  // The plan terminated successfully.
  FAILED,   // The plan failed.
  SUSPENDED // The intention is suspended
};

class AgentContext;

/** @brief Definition of a custom function for the user. */
using CustomAction = std::function<bool(
    AgentContext &, const std::vector<Term> &, Substitution &)>;

/**
 * @class AgentContext
 * @brief Abstract interface that provides access to the agent's internal state
 * and the environment.
 */
class AgentContext {
public:
  virtual ~AgentContext() = default;

  /**
   * @brief Execute an action in the external environment.
   * @param action The name of the action to execute.
   * @param args The arguments of the action.
   */
  virtual void act_on_environment(const std::string &action,
                                  const std::vector<Term> &args) = 0;

  /**
   * @brief Checks if the current action has started.
   * @return True if the current action has started, False otherwise.
   */
  virtual bool is_action_started() const = 0;

  /**
   * @brief Checks if the current action has completed.
   * @return True if the current action has completed, False otherwise.
   */
  virtual bool is_action_completed() const = 0;

  /**
   * @brief Checks if the last action in the environment has failed.
   * @return True if the last action in the environment has failed, False
   * otherwise.
   */
  virtual bool environment_action_failed() const = 0;

  /**
   * @brief Reset the action status for the next step.
   */
  virtual void reset_action_status() = 0;

  /**
   * @brief Returns the agent's identifier name.
   * @return The agent's identifier name.
   */
  virtual std::string get_agent_name() const = 0;

  /**
   * @brief Inserts a new event into the agent's queue (e.g., sub-goals).
   * @param e Event to insert into the queue.
   */
  virtual void post_event(const Event &e) = 0;

  /**
   * @brief Checks if a belief exists in the Belief Base.
   * @param query Belief to check.
   * @return True if the belief exists, False otherwise.
   */
  virtual bool check_belief(const Literal &query) const = 0;

  /**
   * @brief Executes a complex query and returns all possible unifications.
   * @param query Query to execute.
   * @return Vector of substitution maps (one for each fact that unifies).
   */
  virtual std::vector<Substitution>
  query_beliefs(const Literal &query) const = 0;

  /**
   * @brief Internally adds a new belief.
   * @param functor Functor of the belief.
   * @param args Arguments of the belief.
   * @param annots Optional annotations of the belief.
   */
  virtual void add_belief(const std::string &functor,
                          const std::vector<Term> &args,
                          const std::vector<Term> &annots = {}) = 0;

  /**
   * @brief Internally removes an existing belief.
   * @param functor Functor of the belief.
   * @param args Arguments of the belief.
   * @param annots Optional annotations of the belief.
   */
  virtual void remove_belief(const std::string &functor,
                             const std::vector<Term> &args,
                             const std::vector<Term> &annots = {}) = 0;

  /**
   * @brief Executes a custom function registered by the programmer.
   * @param name Name of the custom function.
   * @param args Arguments of the custom function.
   * @param subst Substitution map.
   * @return True if the custom function was executed successfully, False
   * otherwise.
   */
  virtual bool execute_custom_action(const std::string &name,
                                     const std::vector<Term> &args,
                                     Substitution &subst) = 0;

  /**
   * @brief Suspends the current intention for a specified number of
   * milliseconds.
   * @param ms Number of milliseconds to suspend for.
   */
  virtual void suspend_for(long long ms) = 0;

  /**
   * @brief Removes a specific event from the event queue.
   * @param functor The functor name of the event to remove.
   */
  virtual bool drop_event(const std::string &functor) = 0;

  /**
   * @brief Removes a desire/goal from the queue and deletes the relative plans.
   * @param functor The functor name of the goal to delete.
   */
  virtual bool drop_desire(const std::string &functor) = 0;

  /**
   * @brief Checks if an active goal with the specified functor exists.
   * @param functor The functor name of the goal.
   * @return True if the goal is currently executing or in the queue.
   */
  virtual bool has_active_goal(const std::string &functor,
                               const void *self = nullptr) const = 0;

  /**
   * @brief Checks if the last attempt for the specified goal has failed.
   * @param functor The functor name of the goal.
   * @return True if the goal has failed.
   */
  virtual bool has_failed_goal(const std::string &functor) const = 0;
};

} // namespace bdi

#endif

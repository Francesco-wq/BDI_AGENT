#include <iostream>
#include "../CPP_LIB/bdi_core.hpp"

/**
 * @file Plan_template.j2
 * @brief Jinja2 template for generating the C++ class of an AgentSpeak plan (Plan_Static_<id>).
 * 
 * This template translates the structure of an AgentSpeak plan (+!trigger : context <- body)
 * into a native C++ class derived from `bdi::Plan`. It manages:
 * - Unification and trigger matching (method `match`).
 * - Logical evaluation of context conditions (method `check_context`).
 * - State machine sequential execution of the plan body (method `execute_step`).
 * - Dynamic instance cloning for active intentions (method `clone`).
 * 
 * @param plan_id Unique identifier generated for the plan.
 * @param data AgentSpeak AST data structure containing trigger, context, and body.
 */











/**
 * @brief Generated class representing a static plan translated from AgentSpeak.
 * Inherits from bdi::Plan and implements lifecycle methods:
 * unification (match), context evaluation (check_context), and execution (execute_step).
 */
class Plan_Static_r1_0 : public bdi::Plan {
private:
    /** @brief Index of the current step executing in the plan body. */
    int current_step = 0;
    bool subgoal_posted = false;

public:
    /**
     * @brief Checks if the current event activates this plan.
     * Performs unification between the plan trigger and the received event.
     * @param event The triggering event to check.
     * @param subst The current substitution, updated upon unification.
     * @return true if the plan is activable by the event, false otherwise.
     */
    bool match(const bdi::Event& event, bdi::Substitution& subst) override {
        if (event.trigger_type != "+!") return false;
        return bdi::Literal("check", {
            bdi::Term("slots"),
        }, {
        }).unify_with(event.literal, subst);
    }

    /**
     * @brief Evaluates the context condition of the plan.
     * Evaluates logical expressions against the belief base.
     * @param subst The current substitution to use and update.
     * @param bb The agent's belief base (BeliefBase).
     * @return true if the context is satisfied and the plan can proceed, false otherwise.
     */
    bool check_context(bdi::Substitution& subst, const bdi::BeliefBase& bb) override {
        bdi::Substitution current_subst = subst;
        {
        if ([&]() -> bool {
            bdi::Substitution local_subst = current_subst;
            bdi::Substitution& subst = local_subst;
            bdi::Substitution current_subst = local_subst;
            {
        bdi::Literal query_lit("garbage", {
            bdi::Term("r1"),
        }, {
        });
        for (auto& sol : bb.query(query_lit, current_subst)) {
            bdi::Substitution current_subst = sol;
            subst = current_subst; return true;
        }
}
            return false;
        }()) {
            // Negation failed (internal expression found a solution)
        } else {
            subst = current_subst; return true;
        }
}
        return false;
    }

    /**
     * @brief Executes sequentially the steps defined in the plan body.
     * Implements a state machine via switch-case based on current_step.
     * Supports internal actions, external actions, mental updates, and sub-goals.
     * @param subst The current substitution of the plan.
     * @param ctx The agent execution context (AgentContext).
     * @return RUNNING if more cycles are needed, FAILED on failure, SUCCESS when completed.
     */
    bdi::ExecutionStatus execute_step(bdi::Substitution& subst, bdi::AgentContext& ctx) override {
        switch (current_step) {
            case 0: {
                std::vector<bdi::Term> args;
                args.push_back(bdi::Term("slot"));
                if (!ctx.is_action_started()) {
                    ctx.act_on_environment("next", args);
                    return bdi::ExecutionStatus::RUNNING;
                }
                if (ctx.is_action_completed()) {
                    current_step = 1;
                    ctx.reset_action_status();
                    return bdi::ExecutionStatus::RUNNING;
                }
                return bdi::ExecutionStatus::RUNNING;
            }
            case 1: {
                std::vector<bdi::Term> args;
                args.push_back(bdi::Term("slots"));
                if (!subgoal_posted) {
                    ctx.post_event(bdi::Event("+!", "check", args));
                    subgoal_posted = true;
                    return bdi::ExecutionStatus::RUNNING;
                }
                if (ctx.has_active_goal("check")) {
                    return bdi::ExecutionStatus::RUNNING;
                }
                if (ctx.has_failed_goal("check")) {
                    subgoal_posted = false;
                    return bdi::ExecutionStatus::FAILED;
                }
                subgoal_posted = false;
                current_step = 2;
                return bdi::ExecutionStatus::RUNNING;
            }
            default: return bdi::ExecutionStatus::SUCCESS;
        }
    }

    /**
     * @brief Creates and returns an independent copy (clone) of this plan.
     * Necessary to instantiate new plans from the template stored in PlanLibrary.
     * @return A unique pointer (std::unique_ptr) to the new cloned plan instance.
     */
    std::unique_ptr<bdi::Plan> clone() const override {
        return std::make_unique<Plan_Static_r1_0>(*this);
    }
};

/**
 * @file Plan_template.j2
 * @brief Jinja2 template for generating the C++ class of an AgentSpeak plan (Plan_Static_<id>).
 * 
 * This template translates the structure of an AgentSpeak plan (+!trigger : context <- body)
 * into a native C++ class derived from `bdi::Plan`. It manages:
 * - Unification and trigger matching (method `match`).
 * - Logical evaluation of context conditions (method `check_context`).
 * - State machine sequential execution of the plan body (method `execute_step`).
 * - Dynamic instance cloning for active intentions (method `clone`).
 * 
 * @param plan_id Unique identifier generated for the plan.
 * @param data AgentSpeak AST data structure containing trigger, context, and body.
 */











/**
 * @brief Generated class representing a static plan translated from AgentSpeak.
 * Inherits from bdi::Plan and implements lifecycle methods:
 * unification (match), context evaluation (check_context), and execution (execute_step).
 */
class Plan_Static_r1_1 : public bdi::Plan {
private:
    /** @brief Index of the current step executing in the plan body. */
    int current_step = 0;
    bool subgoal_posted = false;

public:
    /**
     * @brief Checks if the current event activates this plan.
     * Performs unification between the plan trigger and the received event.
     * @param event The triggering event to check.
     * @param subst The current substitution, updated upon unification.
     * @return true if the plan is activable by the event, false otherwise.
     */
    bool match(const bdi::Event& event, bdi::Substitution& subst) override {
        if (event.trigger_type != "+") return false;
        return bdi::Literal("garbage", {
            bdi::Term("r1"),
        }, {
        }).unify_with(event.literal, subst);
    }

    /**
     * @brief Evaluates the context condition of the plan.
     * Evaluates logical expressions against the belief base.
     * @param subst The current substitution to use and update.
     * @param bb The agent's belief base (BeliefBase).
     * @return true if the context is satisfied and the plan can proceed, false otherwise.
     */
    bool check_context(bdi::Substitution& subst, const bdi::BeliefBase& bb) override {
        bdi::Substitution current_subst = subst;
        {
        if ([&]() -> bool {
            bdi::Substitution local_subst = current_subst;
            bdi::Substitution& subst = local_subst;
            bdi::Substitution current_subst = local_subst;
            {
}
            return false;
        }()) {
            // Negation failed (internal expression found a solution)
        } else {
            subst = current_subst; return true;
        }
}
        return false;
    }

    /**
     * @brief Executes sequentially the steps defined in the plan body.
     * Implements a state machine via switch-case based on current_step.
     * Supports internal actions, external actions, mental updates, and sub-goals.
     * @param subst The current substitution of the plan.
     * @param ctx The agent execution context (AgentContext).
     * @return RUNNING if more cycles are needed, FAILED on failure, SUCCESS when completed.
     */
    bdi::ExecutionStatus execute_step(bdi::Substitution& subst, bdi::AgentContext& ctx) override {
        switch (current_step) {
            case 0: {
                std::vector<bdi::Term> args;
                args.push_back(bdi::Term("r2"));
                if (!subgoal_posted) {
                    ctx.post_event(bdi::Event("+!", "carry_to", args));
                    subgoal_posted = true;
                    return bdi::ExecutionStatus::RUNNING;
                }
                if (ctx.has_active_goal("carry_to")) {
                    return bdi::ExecutionStatus::RUNNING;
                }
                if (ctx.has_failed_goal("carry_to")) {
                    subgoal_posted = false;
                    return bdi::ExecutionStatus::FAILED;
                }
                subgoal_posted = false;
                current_step = 1;
                return bdi::ExecutionStatus::RUNNING;
            }
            default: return bdi::ExecutionStatus::SUCCESS;
        }
    }

    /**
     * @brief Creates and returns an independent copy (clone) of this plan.
     * Necessary to instantiate new plans from the template stored in PlanLibrary.
     * @return A unique pointer (std::unique_ptr) to the new cloned plan instance.
     */
    std::unique_ptr<bdi::Plan> clone() const override {
        return std::make_unique<Plan_Static_r1_1>(*this);
    }
};

/**
 * @file Plan_template.j2
 * @brief Jinja2 template for generating the C++ class of an AgentSpeak plan (Plan_Static_<id>).
 * 
 * This template translates the structure of an AgentSpeak plan (+!trigger : context <- body)
 * into a native C++ class derived from `bdi::Plan`. It manages:
 * - Unification and trigger matching (method `match`).
 * - Logical evaluation of context conditions (method `check_context`).
 * - State machine sequential execution of the plan body (method `execute_step`).
 * - Dynamic instance cloning for active intentions (method `clone`).
 * 
 * @param plan_id Unique identifier generated for the plan.
 * @param data AgentSpeak AST data structure containing trigger, context, and body.
 */











/**
 * @brief Generated class representing a static plan translated from AgentSpeak.
 * Inherits from bdi::Plan and implements lifecycle methods:
 * unification (match), context evaluation (check_context), and execution (execute_step).
 */
class Plan_Static_r1_2 : public bdi::Plan {
private:
    /** @brief Index of the current step executing in the plan body. */
    int current_step = 0;
    bool subgoal_posted = false;

public:
    /**
     * @brief Checks if the current event activates this plan.
     * Performs unification between the plan trigger and the received event.
     * @param event The triggering event to check.
     * @param subst The current substitution, updated upon unification.
     * @return true if the plan is activable by the event, false otherwise.
     */
    bool match(const bdi::Event& event, bdi::Substitution& subst) override {
        if (event.trigger_type != "+!") return false;
        return bdi::Literal("carry_to", {
            bdi::Term("R", true),
        }, {
        }).unify_with(event.literal, subst);
    }

    /**
     * @brief Evaluates the context condition of the plan.
     * Evaluates logical expressions against the belief base.
     * @param subst The current substitution to use and update.
     * @param bb The agent's belief base (BeliefBase).
     * @return true if the context is satisfied and the plan can proceed, false otherwise.
     */
    bool check_context(bdi::Substitution& subst, const bdi::BeliefBase& bb) override {
        bdi::Substitution current_subst = subst;
        return true;
    }

    /**
     * @brief Executes sequentially the steps defined in the plan body.
     * Implements a state machine via switch-case based on current_step.
     * Supports internal actions, external actions, mental updates, and sub-goals.
     * @param subst The current substitution of the plan.
     * @param ctx The agent execution context (AgentContext).
     * @return RUNNING if more cycles are needed, FAILED on failure, SUCCESS when completed.
     */
    bdi::ExecutionStatus execute_step(bdi::Substitution& subst, bdi::AgentContext& ctx) override {
        switch (current_step) {
            case 0: {
                std::vector<bdi::Term> args;
                {
        std::vector<bdi::Term> lit_step_args;
        lit_step_args.push_back(bdi::Term("slots"));
        args.push_back(bdi::Term(bdi::Literal("check", lit_step_args)));
    }
                if (!bdi::execute_internal_action("drop_desire", args, subst, ctx))
                    return bdi::ExecutionStatus::FAILED;
                current_step = 1;
                return bdi::ExecutionStatus::RUNNING;
            }
            case 1: {
                std::vector<bdi::Term> args;
                args.push_back(bdi::Term("r1"));
                args.push_back(bdi::find_root(bdi::Term("X", true), subst));
                args.push_back(bdi::find_root(bdi::Term("Y", true), subst));
                if (!ctx.check_belief(bdi::Literal("pos", args)))
                    ctx.post_event(bdi::Event("+?", "pos", args));
                current_step = 2;
                return bdi::ExecutionStatus::RUNNING;
            }
            case 2: {
                std::vector<bdi::Term> args;
                args.push_back(bdi::Term("last"));
                args.push_back(bdi::find_root(bdi::Term("X", true), subst));
                args.push_back(bdi::find_root(bdi::Term("Y", true), subst));
                
                {
                    // Jason semantics: -+b(t1,...,tn) == -b(_,...,_); +b(t1,...,tn)
                    // (the old value is removed through a fully anonymous pattern, not through the new arguments).
                    std::vector<bdi::Term> del_args;
                    del_args.reserve(args.size());
                    for (size_t di = 0; di < args.size(); ++di)
                        del_args.push_back(bdi::Term("__anon_mu_" + std::to_string(di), true));
                    ctx.remove_belief("pos", del_args);
                }
                ctx.add_belief("pos", args);
                
                current_step = 3;
                return bdi::ExecutionStatus::RUNNING;
            }
            case 3: {
                std::vector<bdi::Term> args;
                args.push_back(bdi::Term("garb"));
                args.push_back(bdi::find_root(bdi::Term("R", true), subst));
                if (!subgoal_posted) {
                    ctx.post_event(bdi::Event("+!", "take", args));
                    subgoal_posted = true;
                    return bdi::ExecutionStatus::RUNNING;
                }
                if (ctx.has_active_goal("take")) {
                    return bdi::ExecutionStatus::RUNNING;
                }
                if (ctx.has_failed_goal("take")) {
                    subgoal_posted = false;
                    return bdi::ExecutionStatus::FAILED;
                }
                subgoal_posted = false;
                current_step = 4;
                return bdi::ExecutionStatus::RUNNING;
            }
            case 4: {
                std::vector<bdi::Term> args;
                args.push_back(bdi::Term("last"));
                if (!subgoal_posted) {
                    ctx.post_event(bdi::Event("+!", "at", args));
                    subgoal_posted = true;
                    return bdi::ExecutionStatus::RUNNING;
                }
                if (ctx.has_active_goal("at")) {
                    return bdi::ExecutionStatus::RUNNING;
                }
                if (ctx.has_failed_goal("at")) {
                    subgoal_posted = false;
                    return bdi::ExecutionStatus::FAILED;
                }
                subgoal_posted = false;
                current_step = 5;
                return bdi::ExecutionStatus::RUNNING;
            }
            case 5: {
                std::vector<bdi::Term> args;
                args.push_back(bdi::Term("slots"));
                ctx.post_event(bdi::Event("+!", "check", args));
                current_step = 6;
                return bdi::ExecutionStatus::RUNNING;
            }
            default: return bdi::ExecutionStatus::SUCCESS;
        }
    }

    /**
     * @brief Creates and returns an independent copy (clone) of this plan.
     * Necessary to instantiate new plans from the template stored in PlanLibrary.
     * @return A unique pointer (std::unique_ptr) to the new cloned plan instance.
     */
    std::unique_ptr<bdi::Plan> clone() const override {
        return std::make_unique<Plan_Static_r1_2>(*this);
    }
};

/**
 * @file Plan_template.j2
 * @brief Jinja2 template for generating the C++ class of an AgentSpeak plan (Plan_Static_<id>).
 * 
 * This template translates the structure of an AgentSpeak plan (+!trigger : context <- body)
 * into a native C++ class derived from `bdi::Plan`. It manages:
 * - Unification and trigger matching (method `match`).
 * - Logical evaluation of context conditions (method `check_context`).
 * - State machine sequential execution of the plan body (method `execute_step`).
 * - Dynamic instance cloning for active intentions (method `clone`).
 * 
 * @param plan_id Unique identifier generated for the plan.
 * @param data AgentSpeak AST data structure containing trigger, context, and body.
 */











/**
 * @brief Generated class representing a static plan translated from AgentSpeak.
 * Inherits from bdi::Plan and implements lifecycle methods:
 * unification (match), context evaluation (check_context), and execution (execute_step).
 */
class Plan_Static_r1_3 : public bdi::Plan {
private:
    /** @brief Index of the current step executing in the plan body. */
    int current_step = 0;
    bool subgoal_posted = false;

public:
    /**
     * @brief Checks if the current event activates this plan.
     * Performs unification between the plan trigger and the received event.
     * @param event The triggering event to check.
     * @param subst The current substitution, updated upon unification.
     * @return true if the plan is activable by the event, false otherwise.
     */
    bool match(const bdi::Event& event, bdi::Substitution& subst) override {
        if (event.trigger_type != "+!") return false;
        return bdi::Literal("take", {
            bdi::Term("S", true),
            bdi::Term("L", true),
        }, {
        }).unify_with(event.literal, subst);
    }

    /**
     * @brief Evaluates the context condition of the plan.
     * Evaluates logical expressions against the belief base.
     * @param subst The current substitution to use and update.
     * @param bb The agent's belief base (BeliefBase).
     * @return true if the context is satisfied and the plan can proceed, false otherwise.
     */
    bool check_context(bdi::Substitution& subst, const bdi::BeliefBase& bb) override {
        bdi::Substitution current_subst = subst;
        return true;
    }

    /**
     * @brief Executes sequentially the steps defined in the plan body.
     * Implements a state machine via switch-case based on current_step.
     * Supports internal actions, external actions, mental updates, and sub-goals.
     * @param subst The current substitution of the plan.
     * @param ctx The agent execution context (AgentContext).
     * @return RUNNING if more cycles are needed, FAILED on failure, SUCCESS when completed.
     */
    bdi::ExecutionStatus execute_step(bdi::Substitution& subst, bdi::AgentContext& ctx) override {
        switch (current_step) {
            case 0: {
                std::vector<bdi::Term> args;
                args.push_back(bdi::find_root(bdi::Term("S", true), subst));
                if (!subgoal_posted) {
                    ctx.post_event(bdi::Event("+!", "ensure_pick", args));
                    subgoal_posted = true;
                    return bdi::ExecutionStatus::RUNNING;
                }
                if (ctx.has_active_goal("ensure_pick")) {
                    return bdi::ExecutionStatus::RUNNING;
                }
                if (ctx.has_failed_goal("ensure_pick")) {
                    subgoal_posted = false;
                    return bdi::ExecutionStatus::FAILED;
                }
                subgoal_posted = false;
                current_step = 1;
                return bdi::ExecutionStatus::RUNNING;
            }
            case 1: {
                std::vector<bdi::Term> args;
                args.push_back(bdi::find_root(bdi::Term("L", true), subst));
                if (!subgoal_posted) {
                    ctx.post_event(bdi::Event("+!", "at", args));
                    subgoal_posted = true;
                    return bdi::ExecutionStatus::RUNNING;
                }
                if (ctx.has_active_goal("at")) {
                    return bdi::ExecutionStatus::RUNNING;
                }
                if (ctx.has_failed_goal("at")) {
                    subgoal_posted = false;
                    return bdi::ExecutionStatus::FAILED;
                }
                subgoal_posted = false;
                current_step = 2;
                return bdi::ExecutionStatus::RUNNING;
            }
            case 2: {
                std::vector<bdi::Term> args;
                args.push_back(bdi::find_root(bdi::Term("S", true), subst));
                if (!ctx.is_action_started()) {
                    ctx.act_on_environment("drop", args);
                    return bdi::ExecutionStatus::RUNNING;
                }
                if (ctx.is_action_completed()) {
                    current_step = 3;
                    ctx.reset_action_status();
                    return bdi::ExecutionStatus::RUNNING;
                }
                return bdi::ExecutionStatus::RUNNING;
            }
            default: return bdi::ExecutionStatus::SUCCESS;
        }
    }

    /**
     * @brief Creates and returns an independent copy (clone) of this plan.
     * Necessary to instantiate new plans from the template stored in PlanLibrary.
     * @return A unique pointer (std::unique_ptr) to the new cloned plan instance.
     */
    std::unique_ptr<bdi::Plan> clone() const override {
        return std::make_unique<Plan_Static_r1_3>(*this);
    }
};

/**
 * @file Plan_template.j2
 * @brief Jinja2 template for generating the C++ class of an AgentSpeak plan (Plan_Static_<id>).
 * 
 * This template translates the structure of an AgentSpeak plan (+!trigger : context <- body)
 * into a native C++ class derived from `bdi::Plan`. It manages:
 * - Unification and trigger matching (method `match`).
 * - Logical evaluation of context conditions (method `check_context`).
 * - State machine sequential execution of the plan body (method `execute_step`).
 * - Dynamic instance cloning for active intentions (method `clone`).
 * 
 * @param plan_id Unique identifier generated for the plan.
 * @param data AgentSpeak AST data structure containing trigger, context, and body.
 */











/**
 * @brief Generated class representing a static plan translated from AgentSpeak.
 * Inherits from bdi::Plan and implements lifecycle methods:
 * unification (match), context evaluation (check_context), and execution (execute_step).
 */
class Plan_Static_r1_4 : public bdi::Plan {
private:
    /** @brief Index of the current step executing in the plan body. */
    int current_step = 0;
    bool subgoal_posted = false;

public:
    /**
     * @brief Checks if the current event activates this plan.
     * Performs unification between the plan trigger and the received event.
     * @param event The triggering event to check.
     * @param subst The current substitution, updated upon unification.
     * @return true if the plan is activable by the event, false otherwise.
     */
    bool match(const bdi::Event& event, bdi::Substitution& subst) override {
        if (event.trigger_type != "+!") return false;
        return bdi::Literal("ensure_pick", {
            bdi::Term("S", true),
        }, {
        }).unify_with(event.literal, subst);
    }

    /**
     * @brief Evaluates the context condition of the plan.
     * Evaluates logical expressions against the belief base.
     * @param subst The current substitution to use and update.
     * @param bb The agent's belief base (BeliefBase).
     * @return true if the context is satisfied and the plan can proceed, false otherwise.
     */
    bool check_context(bdi::Substitution& subst, const bdi::BeliefBase& bb) override {
        bdi::Substitution current_subst = subst;
        {
        bdi::Literal query_lit("garbage", {
            bdi::Term("r1"),
        }, {
        });
        for (auto& sol : bb.query(query_lit, current_subst)) {
            bdi::Substitution current_subst = sol;
            subst = current_subst; return true;
        }
}
        return false;
    }

    /**
     * @brief Executes sequentially the steps defined in the plan body.
     * Implements a state machine via switch-case based on current_step.
     * Supports internal actions, external actions, mental updates, and sub-goals.
     * @param subst The current substitution of the plan.
     * @param ctx The agent execution context (AgentContext).
     * @return RUNNING if more cycles are needed, FAILED on failure, SUCCESS when completed.
     */
    bdi::ExecutionStatus execute_step(bdi::Substitution& subst, bdi::AgentContext& ctx) override {
        switch (current_step) {
            case 0: {
                std::vector<bdi::Term> args;
                args.push_back(bdi::Term("garb"));
                if (!ctx.is_action_started()) {
                    ctx.act_on_environment("pick", args);
                    return bdi::ExecutionStatus::RUNNING;
                }
                if (ctx.is_action_completed()) {
                    current_step = 1;
                    ctx.reset_action_status();
                    return bdi::ExecutionStatus::RUNNING;
                }
                return bdi::ExecutionStatus::RUNNING;
            }
            case 1: {
                std::vector<bdi::Term> args;
                args.push_back(bdi::find_root(bdi::Term("S", true), subst));
                if (!subgoal_posted) {
                    ctx.post_event(bdi::Event("+!", "ensure_pick", args));
                    subgoal_posted = true;
                    return bdi::ExecutionStatus::RUNNING;
                }
                if (ctx.has_active_goal("ensure_pick")) {
                    return bdi::ExecutionStatus::RUNNING;
                }
                if (ctx.has_failed_goal("ensure_pick")) {
                    subgoal_posted = false;
                    return bdi::ExecutionStatus::FAILED;
                }
                subgoal_posted = false;
                current_step = 2;
                return bdi::ExecutionStatus::RUNNING;
            }
            default: return bdi::ExecutionStatus::SUCCESS;
        }
    }

    /**
     * @brief Creates and returns an independent copy (clone) of this plan.
     * Necessary to instantiate new plans from the template stored in PlanLibrary.
     * @return A unique pointer (std::unique_ptr) to the new cloned plan instance.
     */
    std::unique_ptr<bdi::Plan> clone() const override {
        return std::make_unique<Plan_Static_r1_4>(*this);
    }
};

/**
 * @file Plan_template.j2
 * @brief Jinja2 template for generating the C++ class of an AgentSpeak plan (Plan_Static_<id>).
 * 
 * This template translates the structure of an AgentSpeak plan (+!trigger : context <- body)
 * into a native C++ class derived from `bdi::Plan`. It manages:
 * - Unification and trigger matching (method `match`).
 * - Logical evaluation of context conditions (method `check_context`).
 * - State machine sequential execution of the plan body (method `execute_step`).
 * - Dynamic instance cloning for active intentions (method `clone`).
 * 
 * @param plan_id Unique identifier generated for the plan.
 * @param data AgentSpeak AST data structure containing trigger, context, and body.
 */











/**
 * @brief Generated class representing a static plan translated from AgentSpeak.
 * Inherits from bdi::Plan and implements lifecycle methods:
 * unification (match), context evaluation (check_context), and execution (execute_step).
 */
class Plan_Static_r1_5 : public bdi::Plan {
private:
    /** @brief Index of the current step executing in the plan body. */
    int current_step = 0;
    bool subgoal_posted = false;

public:
    /**
     * @brief Checks if the current event activates this plan.
     * Performs unification between the plan trigger and the received event.
     * @param event The triggering event to check.
     * @param subst The current substitution, updated upon unification.
     * @return true if the plan is activable by the event, false otherwise.
     */
    bool match(const bdi::Event& event, bdi::Substitution& subst) override {
        if (event.trigger_type != "+!") return false;
        return bdi::Literal("ensure_pick", {
            bdi::Term("__anon_1", true),
        }, {
        }).unify_with(event.literal, subst);
    }

    /**
     * @brief Evaluates the context condition of the plan.
     * Evaluates logical expressions against the belief base.
     * @param subst The current substitution to use and update.
     * @param bb The agent's belief base (BeliefBase).
     * @return true if the context is satisfied and the plan can proceed, false otherwise.
     */
    bool check_context(bdi::Substitution& subst, const bdi::BeliefBase& bb) override {
        bdi::Substitution current_subst = subst;
        return true;
    }

    /**
     * @brief Executes sequentially the steps defined in the plan body.
     * Implements a state machine via switch-case based on current_step.
     * Supports internal actions, external actions, mental updates, and sub-goals.
     * @param subst The current substitution of the plan.
     * @param ctx The agent execution context (AgentContext).
     * @return RUNNING if more cycles are needed, FAILED on failure, SUCCESS when completed.
     */
    bdi::ExecutionStatus execute_step(bdi::Substitution& subst, bdi::AgentContext& ctx) override {
        switch (current_step) {
            default: return bdi::ExecutionStatus::SUCCESS;
        }
    }

    /**
     * @brief Creates and returns an independent copy (clone) of this plan.
     * Necessary to instantiate new plans from the template stored in PlanLibrary.
     * @return A unique pointer (std::unique_ptr) to the new cloned plan instance.
     */
    std::unique_ptr<bdi::Plan> clone() const override {
        return std::make_unique<Plan_Static_r1_5>(*this);
    }
};

/**
 * @file Plan_template.j2
 * @brief Jinja2 template for generating the C++ class of an AgentSpeak plan (Plan_Static_<id>).
 * 
 * This template translates the structure of an AgentSpeak plan (+!trigger : context <- body)
 * into a native C++ class derived from `bdi::Plan`. It manages:
 * - Unification and trigger matching (method `match`).
 * - Logical evaluation of context conditions (method `check_context`).
 * - State machine sequential execution of the plan body (method `execute_step`).
 * - Dynamic instance cloning for active intentions (method `clone`).
 * 
 * @param plan_id Unique identifier generated for the plan.
 * @param data AgentSpeak AST data structure containing trigger, context, and body.
 */











/**
 * @brief Generated class representing a static plan translated from AgentSpeak.
 * Inherits from bdi::Plan and implements lifecycle methods:
 * unification (match), context evaluation (check_context), and execution (execute_step).
 */
class Plan_Static_r1_6 : public bdi::Plan {
private:
    /** @brief Index of the current step executing in the plan body. */
    int current_step = 0;
    bool subgoal_posted = false;

public:
    /**
     * @brief Checks if the current event activates this plan.
     * Performs unification between the plan trigger and the received event.
     * @param event The triggering event to check.
     * @param subst The current substitution, updated upon unification.
     * @return true if the plan is activable by the event, false otherwise.
     */
    bool match(const bdi::Event& event, bdi::Substitution& subst) override {
        if (event.trigger_type != "+!") return false;
        return bdi::Literal("at", {
            bdi::Term("L", true),
        }, {
        }).unify_with(event.literal, subst);
    }

    /**
     * @brief Evaluates the context condition of the plan.
     * Evaluates logical expressions against the belief base.
     * @param subst The current substitution to use and update.
     * @param bb The agent's belief base (BeliefBase).
     * @return true if the context is satisfied and the plan can proceed, false otherwise.
     */
    bool check_context(bdi::Substitution& subst, const bdi::BeliefBase& bb) override {
        bdi::Substitution current_subst = subst;
        {
        bdi::Literal query_lit("at", {
            bdi::Term("L", true),
        }, {
        });
        for (auto& sol : bb.query(query_lit, current_subst)) {
            bdi::Substitution current_subst = sol;
            subst = current_subst; return true;
        }
}
        return false;
    }

    /**
     * @brief Executes sequentially the steps defined in the plan body.
     * Implements a state machine via switch-case based on current_step.
     * Supports internal actions, external actions, mental updates, and sub-goals.
     * @param subst The current substitution of the plan.
     * @param ctx The agent execution context (AgentContext).
     * @return RUNNING if more cycles are needed, FAILED on failure, SUCCESS when completed.
     */
    bdi::ExecutionStatus execute_step(bdi::Substitution& subst, bdi::AgentContext& ctx) override {
        switch (current_step) {
            default: return bdi::ExecutionStatus::SUCCESS;
        }
    }

    /**
     * @brief Creates and returns an independent copy (clone) of this plan.
     * Necessary to instantiate new plans from the template stored in PlanLibrary.
     * @return A unique pointer (std::unique_ptr) to the new cloned plan instance.
     */
    std::unique_ptr<bdi::Plan> clone() const override {
        return std::make_unique<Plan_Static_r1_6>(*this);
    }
};

/**
 * @file Plan_template.j2
 * @brief Jinja2 template for generating the C++ class of an AgentSpeak plan (Plan_Static_<id>).
 * 
 * This template translates the structure of an AgentSpeak plan (+!trigger : context <- body)
 * into a native C++ class derived from `bdi::Plan`. It manages:
 * - Unification and trigger matching (method `match`).
 * - Logical evaluation of context conditions (method `check_context`).
 * - State machine sequential execution of the plan body (method `execute_step`).
 * - Dynamic instance cloning for active intentions (method `clone`).
 * 
 * @param plan_id Unique identifier generated for the plan.
 * @param data AgentSpeak AST data structure containing trigger, context, and body.
 */











/**
 * @brief Generated class representing a static plan translated from AgentSpeak.
 * Inherits from bdi::Plan and implements lifecycle methods:
 * unification (match), context evaluation (check_context), and execution (execute_step).
 */
class Plan_Static_r1_7 : public bdi::Plan {
private:
    /** @brief Index of the current step executing in the plan body. */
    int current_step = 0;
    bool subgoal_posted = false;

public:
    /**
     * @brief Checks if the current event activates this plan.
     * Performs unification between the plan trigger and the received event.
     * @param event The triggering event to check.
     * @param subst The current substitution, updated upon unification.
     * @return true if the plan is activable by the event, false otherwise.
     */
    bool match(const bdi::Event& event, bdi::Substitution& subst) override {
        if (event.trigger_type != "+!") return false;
        return bdi::Literal("at", {
            bdi::Term("L", true),
        }, {
        }).unify_with(event.literal, subst);
    }

    /**
     * @brief Evaluates the context condition of the plan.
     * Evaluates logical expressions against the belief base.
     * @param subst The current substitution to use and update.
     * @param bb The agent's belief base (BeliefBase).
     * @return true if the context is satisfied and the plan can proceed, false otherwise.
     */
    bool check_context(bdi::Substitution& subst, const bdi::BeliefBase& bb) override {
        bdi::Substitution current_subst = subst;
        return true;
    }

    /**
     * @brief Executes sequentially the steps defined in the plan body.
     * Implements a state machine via switch-case based on current_step.
     * Supports internal actions, external actions, mental updates, and sub-goals.
     * @param subst The current substitution of the plan.
     * @param ctx The agent execution context (AgentContext).
     * @return RUNNING if more cycles are needed, FAILED on failure, SUCCESS when completed.
     */
    bdi::ExecutionStatus execute_step(bdi::Substitution& subst, bdi::AgentContext& ctx) override {
        switch (current_step) {
            case 0: {
                std::vector<bdi::Term> args;
                args.push_back(bdi::find_root(bdi::Term("L", true), subst));
                args.push_back(bdi::find_root(bdi::Term("X", true), subst));
                args.push_back(bdi::find_root(bdi::Term("Y", true), subst));
                if (!ctx.check_belief(bdi::Literal("pos", args)))
                    ctx.post_event(bdi::Event("+?", "pos", args));
                current_step = 1;
                return bdi::ExecutionStatus::RUNNING;
            }
            case 1: {
                std::vector<bdi::Term> args;
                args.push_back(bdi::find_root(bdi::Term("X", true), subst));
                args.push_back(bdi::find_root(bdi::Term("Y", true), subst));
                if (!ctx.is_action_started()) {
                    ctx.act_on_environment("move_towards", args);
                    return bdi::ExecutionStatus::RUNNING;
                }
                if (ctx.is_action_completed()) {
                    current_step = 2;
                    ctx.reset_action_status();
                    return bdi::ExecutionStatus::RUNNING;
                }
                return bdi::ExecutionStatus::RUNNING;
            }
            case 2: {
                std::vector<bdi::Term> args;
                args.push_back(bdi::find_root(bdi::Term("L", true), subst));
                if (!subgoal_posted) {
                    ctx.post_event(bdi::Event("+!", "at", args));
                    subgoal_posted = true;
                    return bdi::ExecutionStatus::RUNNING;
                }
                if (ctx.has_active_goal("at")) {
                    return bdi::ExecutionStatus::RUNNING;
                }
                if (ctx.has_failed_goal("at")) {
                    subgoal_posted = false;
                    return bdi::ExecutionStatus::FAILED;
                }
                subgoal_posted = false;
                current_step = 3;
                return bdi::ExecutionStatus::RUNNING;
            }
            default: return bdi::ExecutionStatus::SUCCESS;
        }
    }

    /**
     * @brief Creates and returns an independent copy (clone) of this plan.
     * Necessary to instantiate new plans from the template stored in PlanLibrary.
     * @return A unique pointer (std::unique_ptr) to the new cloned plan instance.
     */
    std::unique_ptr<bdi::Plan> clone() const override {
        return std::make_unique<Plan_Static_r1_7>(*this);
    }
};

/**
 * @file Plan_template.j2
 * @brief Jinja2 template for generating the C++ class of an AgentSpeak plan (Plan_Static_<id>).
 * 
 * This template translates the structure of an AgentSpeak plan (+!trigger : context <- body)
 * into a native C++ class derived from `bdi::Plan`. It manages:
 * - Unification and trigger matching (method `match`).
 * - Logical evaluation of context conditions (method `check_context`).
 * - State machine sequential execution of the plan body (method `execute_step`).
 * - Dynamic instance cloning for active intentions (method `clone`).
 * 
 * @param plan_id Unique identifier generated for the plan.
 * @param data AgentSpeak AST data structure containing trigger, context, and body.
 */











/**
 * @brief Generated class representing a static plan translated from AgentSpeak.
 * Inherits from bdi::Plan and implements lifecycle methods:
 * unification (match), context evaluation (check_context), and execution (execute_step).
 */
class Plan_Static_r2_0 : public bdi::Plan {
private:
    /** @brief Index of the current step executing in the plan body. */
    int current_step = 0;
    bool subgoal_posted = false;

public:
    /**
     * @brief Checks if the current event activates this plan.
     * Performs unification between the plan trigger and the received event.
     * @param event The triggering event to check.
     * @param subst The current substitution, updated upon unification.
     * @return true if the plan is activable by the event, false otherwise.
     */
    bool match(const bdi::Event& event, bdi::Substitution& subst) override {
        if (event.trigger_type != "+") return false;
        return bdi::Literal("garbage", {
            bdi::Term("r2"),
        }, {
        }).unify_with(event.literal, subst);
    }

    /**
     * @brief Evaluates the context condition of the plan.
     * Evaluates logical expressions against the belief base.
     * @param subst The current substitution to use and update.
     * @param bb The agent's belief base (BeliefBase).
     * @return true if the context is satisfied and the plan can proceed, false otherwise.
     */
    bool check_context(bdi::Substitution& subst, const bdi::BeliefBase& bb) override {
        bdi::Substitution current_subst = subst;
        return true;
    }

    /**
     * @brief Executes sequentially the steps defined in the plan body.
     * Implements a state machine via switch-case based on current_step.
     * Supports internal actions, external actions, mental updates, and sub-goals.
     * @param subst The current substitution of the plan.
     * @param ctx The agent execution context (AgentContext).
     * @return RUNNING if more cycles are needed, FAILED on failure, SUCCESS when completed.
     */
    bdi::ExecutionStatus execute_step(bdi::Substitution& subst, bdi::AgentContext& ctx) override {
        switch (current_step) {
            case 0: {
                std::vector<bdi::Term> args;
                args.push_back(bdi::Term("garb"));
                if (!ctx.is_action_started()) {
                    ctx.act_on_environment("burn", args);
                    return bdi::ExecutionStatus::RUNNING;
                }
                if (ctx.is_action_completed()) {
                    current_step = 1;
                    ctx.reset_action_status();
                    return bdi::ExecutionStatus::RUNNING;
                }
                return bdi::ExecutionStatus::RUNNING;
            }
            default: return bdi::ExecutionStatus::SUCCESS;
        }
    }

    /**
     * @brief Creates and returns an independent copy (clone) of this plan.
     * Necessary to instantiate new plans from the template stored in PlanLibrary.
     * @return A unique pointer (std::unique_ptr) to the new cloned plan instance.
     */
    std::unique_ptr<bdi::Plan> clone() const override {
        return std::make_unique<Plan_Static_r2_0>(*this);
    }
};


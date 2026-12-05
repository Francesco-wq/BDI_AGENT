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
class Plan_Static_owner_0 : public bdi::Plan {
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
        return bdi::Literal("get", {
            bdi::Term("beer"),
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
                args.push_back(bdi::Term("robot"));
                args.push_back(bdi::Term("achieve"));
                {
        std::vector<bdi::Term> lit_step_args;
        lit_step_args.push_back(bdi::Term("owner"));lit_step_args.push_back(bdi::Term("beer"));
        args.push_back(bdi::Term(bdi::Literal("has", lit_step_args)));
    }
                if (!bdi::execute_internal_action("send", args, subst, ctx))
                    return bdi::ExecutionStatus::FAILED;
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
        return std::make_unique<Plan_Static_owner_0>(*this);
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
class Plan_Static_owner_1 : public bdi::Plan {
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
        return bdi::Literal("has", {
            bdi::Term("owner"),
            bdi::Term("beer"),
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
                args.push_back(bdi::Term("beer"));
                if (!subgoal_posted) {
                    ctx.post_event(bdi::Event("+!", "drink", args));
                    subgoal_posted = true;
                    return bdi::ExecutionStatus::RUNNING;
                }
                if (ctx.has_active_goal("drink")) {
                    return bdi::ExecutionStatus::RUNNING;
                }
                if (ctx.has_failed_goal("drink")) {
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
        return std::make_unique<Plan_Static_owner_1>(*this);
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
class Plan_Static_owner_2 : public bdi::Plan {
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
        if (event.trigger_type != "-") return false;
        return bdi::Literal("has", {
            bdi::Term("owner"),
            bdi::Term("beer"),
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
                args.push_back(bdi::Term("beer"));
                if (!subgoal_posted) {
                    ctx.post_event(bdi::Event("+!", "get", args));
                    subgoal_posted = true;
                    return bdi::ExecutionStatus::RUNNING;
                }
                if (ctx.has_active_goal("get")) {
                    return bdi::ExecutionStatus::RUNNING;
                }
                if (ctx.has_failed_goal("get")) {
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
        return std::make_unique<Plan_Static_owner_2>(*this);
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
class Plan_Static_owner_3 : public bdi::Plan {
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
        return bdi::Literal("drink", {
            bdi::Term("beer"),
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
        bdi::Literal query_lit("has", {
            bdi::Term("owner"),
            bdi::Term("beer"),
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
                args.push_back(bdi::Term("beer"));
                if (!ctx.is_action_started()) {
                    ctx.act_on_environment("sip", args);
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
                args.push_back(bdi::Term("beer"));
                if (!subgoal_posted) {
                    ctx.post_event(bdi::Event("+!", "drink", args));
                    subgoal_posted = true;
                    return bdi::ExecutionStatus::RUNNING;
                }
                if (ctx.has_active_goal("drink")) {
                    return bdi::ExecutionStatus::RUNNING;
                }
                if (ctx.has_failed_goal("drink")) {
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
        return std::make_unique<Plan_Static_owner_3>(*this);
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
class Plan_Static_owner_4 : public bdi::Plan {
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
        return bdi::Literal("drink", {
            bdi::Term("beer"),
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
        bdi::Literal query_lit("has", {
            bdi::Term("owner"),
            bdi::Term("beer"),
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
                if (!ctx.is_action_started()) {
                    ctx.act_on_environment("true", args);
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
        return std::make_unique<Plan_Static_owner_4>(*this);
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
class Plan_Static_owner_5 : public bdi::Plan {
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
        return bdi::Literal("check_bored", {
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
                args.push_back(bdi::find_root(bdi::Term("X", true), subst));
                if (!bdi::execute_internal_action("random", args, subst, ctx))
                    return bdi::ExecutionStatus::FAILED;
                current_step = 1;
                return bdi::ExecutionStatus::RUNNING;
            }
            case 1: {
                std::vector<bdi::Term> args;
                args.push_back(bdi::Term((bdi::find_root((bdi::find_root(bdi::find_root(bdi::Term("X", true), subst), subst).as_double() * bdi::find_root(bdi::find_root(bdi::Term(5000.0), subst), subst).as_double()), subst).as_double() + bdi::find_root(bdi::find_root(bdi::Term(2000.0), subst), subst).as_double())));
                if (!bdi::execute_internal_action("wait", args, subst, ctx))
                    return bdi::ExecutionStatus::FAILED;
                current_step = 2;
                return bdi::ExecutionStatus::RUNNING;
            }
            case 2: {
                std::vector<bdi::Term> args;
                args.push_back(bdi::Term("robot"));
                args.push_back(bdi::Term("askOne"));
                {
        std::vector<bdi::Term> lit_step_args;
        lit_step_args.push_back(bdi::find_root(bdi::Term("__anon_1", true), subst));
        args.push_back(bdi::Term(bdi::Literal("time", lit_step_args)));
    }
                args.push_back(bdi::find_root(bdi::Term("R", true), subst));
                if (!bdi::execute_internal_action("send", args, subst, ctx))
                    return bdi::ExecutionStatus::FAILED;
                current_step = 3;
                return bdi::ExecutionStatus::RUNNING;
            }
            case 3: {
                std::vector<bdi::Term> args;
                args.push_back(bdi::find_root(bdi::Term("R", true), subst));
                if (!bdi::execute_internal_action("print", args, subst, ctx))
                    return bdi::ExecutionStatus::FAILED;
                current_step = 4;
                return bdi::ExecutionStatus::RUNNING;
            }
            case 4: {
                std::vector<bdi::Term> args;
                if (!subgoal_posted) {
                    ctx.post_event(bdi::Event("+!", "check_bored", args));
                    subgoal_posted = true;
                    return bdi::ExecutionStatus::RUNNING;
                }
                if (ctx.has_active_goal("check_bored")) {
                    return bdi::ExecutionStatus::RUNNING;
                }
                if (ctx.has_failed_goal("check_bored")) {
                    subgoal_posted = false;
                    return bdi::ExecutionStatus::FAILED;
                }
                subgoal_posted = false;
                current_step = 5;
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
        return std::make_unique<Plan_Static_owner_5>(*this);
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
class Plan_Static_owner_6 : public bdi::Plan {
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
        return bdi::Literal("msg", {
            bdi::Term("M", true),
        }, {
            bdi::Term(bdi::Literal("source", { bdi::Term("Ag", true) })),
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
                args.push_back(bdi::Term("Message from "));
                args.push_back(bdi::find_root(bdi::Term("Ag", true), subst));
                args.push_back(bdi::Term(": "));
                args.push_back(bdi::find_root(bdi::Term("M", true), subst));
                if (!bdi::execute_internal_action("print", args, subst, ctx))
                    return bdi::ExecutionStatus::FAILED;
                current_step = 1;
                return bdi::ExecutionStatus::RUNNING;
            }
            case 1: {
                std::vector<bdi::Term> args;
                args.push_back(bdi::find_root(bdi::Term("M", true), subst));
                
                ctx.remove_belief("msg", args);
                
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
        return std::make_unique<Plan_Static_owner_6>(*this);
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
class Plan_Static_robot_0 : public bdi::Plan {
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
        return bdi::Literal("has", {
            bdi::Term("owner"),
            bdi::Term("beer"),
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
        {
        bdi::Literal query_lit("available", {
            bdi::Term("beer"),
            bdi::Term("fridge"),
        }, {
        });
        for (auto& sol : bb.query(query_lit, current_subst)) {
            bdi::Substitution current_subst = sol;
            {
        if ([&]() -> bool {
            bdi::Substitution local_subst = current_subst;
            bdi::Substitution& subst = local_subst;
            bdi::Substitution current_subst = local_subst;
            {
        bdi::Literal query_lit("too_much", {
            bdi::Term("beer"),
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
        }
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
                args.push_back(bdi::Term("robot"));
                args.push_back(bdi::Term("fridge"));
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
                current_step = 1;
                return bdi::ExecutionStatus::RUNNING;
            }
            case 1: {
                std::vector<bdi::Term> args;
                args.push_back(bdi::Term("fridge"));
                if (!ctx.is_action_started()) {
                    ctx.act_on_environment("open", args);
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
                args.push_back(bdi::Term("beer"));
                if (!ctx.is_action_started()) {
                    ctx.act_on_environment("get", args);
                    return bdi::ExecutionStatus::RUNNING;
                }
                if (ctx.is_action_completed()) {
                    current_step = 3;
                    ctx.reset_action_status();
                    return bdi::ExecutionStatus::RUNNING;
                }
                return bdi::ExecutionStatus::RUNNING;
            }
            case 3: {
                std::vector<bdi::Term> args;
                args.push_back(bdi::Term("fridge"));
                if (!ctx.is_action_started()) {
                    ctx.act_on_environment("close", args);
                    return bdi::ExecutionStatus::RUNNING;
                }
                if (ctx.is_action_completed()) {
                    current_step = 4;
                    ctx.reset_action_status();
                    return bdi::ExecutionStatus::RUNNING;
                }
                return bdi::ExecutionStatus::RUNNING;
            }
            case 4: {
                std::vector<bdi::Term> args;
                args.push_back(bdi::Term("robot"));
                args.push_back(bdi::Term("owner"));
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
                args.push_back(bdi::Term("beer"));
                if (!ctx.is_action_started()) {
                    ctx.act_on_environment("hand_in", args);
                    return bdi::ExecutionStatus::RUNNING;
                }
                if (ctx.is_action_completed()) {
                    current_step = 6;
                    ctx.reset_action_status();
                    return bdi::ExecutionStatus::RUNNING;
                }
                return bdi::ExecutionStatus::RUNNING;
            }
            case 6: {
                std::vector<bdi::Term> args;
                args.push_back(bdi::Term("owner"));
                args.push_back(bdi::Term("beer"));
                if (!ctx.check_belief(bdi::Literal("has", args)))
                    ctx.post_event(bdi::Event("+?", "has", args));
                current_step = 7;
                return bdi::ExecutionStatus::RUNNING;
            }
            case 7: {
                std::vector<bdi::Term> args;
                args.push_back(bdi::find_root(bdi::Term("YY", true), subst));
                args.push_back(bdi::find_root(bdi::Term("MM", true), subst));
                args.push_back(bdi::find_root(bdi::Term("DD", true), subst));
                if (!bdi::execute_internal_action("date", args, subst, ctx))
                    return bdi::ExecutionStatus::FAILED;
                current_step = 8;
                return bdi::ExecutionStatus::RUNNING;
            }
            case 8: {
                std::vector<bdi::Term> args;
                args.push_back(bdi::find_root(bdi::Term("HH", true), subst));
                args.push_back(bdi::find_root(bdi::Term("NN", true), subst));
                args.push_back(bdi::find_root(bdi::Term("SS", true), subst));
                if (!bdi::execute_internal_action("time", args, subst, ctx))
                    return bdi::ExecutionStatus::FAILED;
                current_step = 9;
                return bdi::ExecutionStatus::RUNNING;
            }
            case 9: {
                std::vector<bdi::Term> args;
                args.push_back(bdi::find_root(bdi::Term("YY", true), subst));
                args.push_back(bdi::find_root(bdi::Term("MM", true), subst));
                args.push_back(bdi::find_root(bdi::Term("DD", true), subst));
                args.push_back(bdi::find_root(bdi::Term("HH", true), subst));
                args.push_back(bdi::find_root(bdi::Term("NN", true), subst));
                args.push_back(bdi::find_root(bdi::Term("SS", true), subst));
                args.push_back(bdi::Term("beer"));
                
                ctx.add_belief("consumed", args);
                
                current_step = 10;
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
        return std::make_unique<Plan_Static_robot_0>(*this);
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
class Plan_Static_robot_1 : public bdi::Plan {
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
        return bdi::Literal("has", {
            bdi::Term("owner"),
            bdi::Term("beer"),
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
        bdi::Literal query_lit("available", {
            bdi::Term("beer"),
            bdi::Term("fridge"),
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
                args.push_back(bdi::Term("supermarket"));
                args.push_back(bdi::Term("achieve"));
                {
        std::vector<bdi::Term> lit_step_args;
        lit_step_args.push_back(bdi::Term("beer"));lit_step_args.push_back(bdi::Term(5.0));
        args.push_back(bdi::Term(bdi::Literal("order", lit_step_args)));
    }
                if (!bdi::execute_internal_action("send", args, subst, ctx))
                    return bdi::ExecutionStatus::FAILED;
                current_step = 1;
                return bdi::ExecutionStatus::RUNNING;
            }
            case 1: {
                std::vector<bdi::Term> args;
                args.push_back(bdi::Term("robot"));
                args.push_back(bdi::Term("fridge"));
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
            default: return bdi::ExecutionStatus::SUCCESS;
        }
    }

    /**
     * @brief Creates and returns an independent copy (clone) of this plan.
     * Necessary to instantiate new plans from the template stored in PlanLibrary.
     * @return A unique pointer (std::unique_ptr) to the new cloned plan instance.
     */
    std::unique_ptr<bdi::Plan> clone() const override {
        return std::make_unique<Plan_Static_robot_1>(*this);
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
class Plan_Static_robot_2 : public bdi::Plan {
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
        return bdi::Literal("has", {
            bdi::Term("owner"),
            bdi::Term("beer"),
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
        {
        bdi::Literal query_lit("too_much", {
            bdi::Term("beer"),
        }, {
        });
        for (auto& sol : bb.query(query_lit, current_subst)) {
            bdi::Substitution current_subst = sol;
            {
        bdi::Literal query_lit("limit", {
            bdi::Term("beer"),
            bdi::Term("L", true),
        }, {
        });
        for (auto& sol : bb.query(query_lit, current_subst)) {
            bdi::Substitution current_subst = sol;
            subst = current_subst; return true;
        }
}
        }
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
                args.push_back(bdi::Term("The Department of Health does not allow me to give you more than "));
                args.push_back(bdi::find_root(bdi::Term("L", true), subst));
                args.push_back(bdi::Term(" beers a day! I am very sorry about that!"));
                args.push_back(bdi::find_root(bdi::Term("M", true), subst));
                if (!bdi::execute_internal_action("concat", args, subst, ctx))
                    return bdi::ExecutionStatus::FAILED;
                current_step = 1;
                return bdi::ExecutionStatus::RUNNING;
            }
            case 1: {
                std::vector<bdi::Term> args;
                args.push_back(bdi::Term("owner"));
                args.push_back(bdi::Term("tell"));
                {
        std::vector<bdi::Term> lit_step_args;
        lit_step_args.push_back(bdi::find_root(bdi::Term("M", true), subst));
        args.push_back(bdi::Term(bdi::Literal("msg", lit_step_args)));
    }
                if (!bdi::execute_internal_action("send", args, subst, ctx))
                    return bdi::ExecutionStatus::FAILED;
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
        return std::make_unique<Plan_Static_robot_2>(*this);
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
class Plan_Static_robot_3 : public bdi::Plan {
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
        if (event.trigger_type != "-!") return false;
        return bdi::Literal("has", {
            bdi::Term("__anon_5", true),
            bdi::Term("__anon_6", true),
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
                args.push_back(bdi::find_root(bdi::Term("I", true), subst));
                if (!bdi::execute_internal_action("current_intention", args, subst, ctx))
                    return bdi::ExecutionStatus::FAILED;
                current_step = 1;
                return bdi::ExecutionStatus::RUNNING;
            }
            case 1: {
                std::vector<bdi::Term> args;
                args.push_back(bdi::Term("Failed to achieve goal '!has(_,_)'. Current intention is: "));
                args.push_back(bdi::find_root(bdi::Term("I", true), subst));
                if (!bdi::execute_internal_action("print", args, subst, ctx))
                    return bdi::ExecutionStatus::FAILED;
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
        return std::make_unique<Plan_Static_robot_3>(*this);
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
class Plan_Static_robot_4 : public bdi::Plan {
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
            bdi::Term("robot"),
            bdi::Term("P", true),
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
            bdi::Term("robot"),
            bdi::Term("P", true),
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
                if (!ctx.is_action_started()) {
                    ctx.act_on_environment("true", args);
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
        return std::make_unique<Plan_Static_robot_4>(*this);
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
class Plan_Static_robot_5 : public bdi::Plan {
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
            bdi::Term("robot"),
            bdi::Term("P", true),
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
        bdi::Literal query_lit("at", {
            bdi::Term("robot"),
            bdi::Term("P", true),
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
                args.push_back(bdi::find_root(bdi::Term("P", true), subst));
                if (!ctx.is_action_started()) {
                    ctx.act_on_environment("move_towards", args);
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
                args.push_back(bdi::Term("robot"));
                args.push_back(bdi::find_root(bdi::Term("P", true), subst));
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
            default: return bdi::ExecutionStatus::SUCCESS;
        }
    }

    /**
     * @brief Creates and returns an independent copy (clone) of this plan.
     * Necessary to instantiate new plans from the template stored in PlanLibrary.
     * @return A unique pointer (std::unique_ptr) to the new cloned plan instance.
     */
    std::unique_ptr<bdi::Plan> clone() const override {
        return std::make_unique<Plan_Static_robot_5>(*this);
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
class Plan_Static_robot_6 : public bdi::Plan {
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
        return bdi::Literal("delivered", {
            bdi::Term("beer"),
            bdi::Term("_Qtd", true),
            bdi::Term("_OrderId", true),
        }, {
            bdi::Term(bdi::Literal("source", { bdi::Term("supermarket") })),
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
                args.push_back(bdi::Term("beer"));
                args.push_back(bdi::Term("fridge"));
                
                ctx.add_belief("available", args);
                
                current_step = 1;
                return bdi::ExecutionStatus::RUNNING;
            }
            case 1: {
                std::vector<bdi::Term> args;
                args.push_back(bdi::Term("owner"));
                args.push_back(bdi::Term("beer"));
                if (!subgoal_posted) {
                    ctx.post_event(bdi::Event("+!", "has", args));
                    subgoal_posted = true;
                    return bdi::ExecutionStatus::RUNNING;
                }
                if (ctx.has_active_goal("has")) {
                    return bdi::ExecutionStatus::RUNNING;
                }
                if (ctx.has_failed_goal("has")) {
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
        return std::make_unique<Plan_Static_robot_6>(*this);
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
class Plan_Static_robot_7 : public bdi::Plan {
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
        return bdi::Literal("stock", {
            bdi::Term("beer"),
            bdi::Term(0.0),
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
        bdi::Literal query_lit("available", {
            bdi::Term("beer"),
            bdi::Term("fridge"),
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
                args.push_back(bdi::Term("beer"));
                args.push_back(bdi::Term("fridge"));
                
                ctx.remove_belief("available", args);
                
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
        return std::make_unique<Plan_Static_robot_7>(*this);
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
class Plan_Static_robot_8 : public bdi::Plan {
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
        return bdi::Literal("stock", {
            bdi::Term("beer"),
            bdi::Term("N", true),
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
        {
        {
            bdi::Term left  = bdi::find_root(bdi::Term("N", true), current_subst);
            bdi::Term right = bdi::find_root(bdi::Term(0.0), current_subst);
            bool ok = false; ok = left.as_double() > right.as_double();
            if (ok) { {
        if ([&]() -> bool {
            bdi::Substitution local_subst = current_subst;
            bdi::Substitution& subst = local_subst;
            bdi::Substitution current_subst = local_subst;
            {
        bdi::Literal query_lit("available", {
            bdi::Term("beer"),
            bdi::Term("fridge"),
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
} }
        }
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
                args.push_back(bdi::Term("beer"));
                args.push_back(bdi::Term("fridge"));
                
                {
                    // Jason semantics: -+b(t1,...,tn) == -b(_,...,_); +b(t1,...,tn)
                    // (the old value is removed through a fully anonymous pattern, not through the new arguments).
                    std::vector<bdi::Term> del_args;
                    del_args.reserve(args.size());
                    for (size_t di = 0; di < args.size(); ++di)
                        del_args.push_back(bdi::Term("__anon_mu_" + std::to_string(di), true));
                    ctx.remove_belief("available", del_args);
                }
                ctx.add_belief("available", args);
                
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
        return std::make_unique<Plan_Static_robot_8>(*this);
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
class Plan_Static_robot_9 : public bdi::Plan {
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
        if (event.trigger_type != "+?") return false;
        return bdi::Literal("time", {
            bdi::Term("T", true),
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
                if (!ctx.is_action_started()) {
                    ctx.act_on_environment("time", args);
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
        return std::make_unique<Plan_Static_robot_9>(*this);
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
class Plan_Static_supermarket_0 : public bdi::Plan {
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
        return bdi::Literal("order", {
            bdi::Term("Product", true),
            bdi::Term("Qtd", true),
        }, {
            bdi::Term(bdi::Literal("source", { bdi::Term("Ag", true) })),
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
                args.push_back(bdi::find_root(bdi::Term("N", true), subst));
                if (!ctx.check_belief(bdi::Literal("last_order_id", args)))
                    ctx.post_event(bdi::Event("+?", "last_order_id", args));
                current_step = 1;
                return bdi::ExecutionStatus::RUNNING;
            }
            case 1: {
                std::vector<bdi::Term> args;
            }
            case 2: {
                std::vector<bdi::Term> args;
                args.push_back(bdi::find_root(bdi::Term("OrderId", true), subst));
                
                {
                    // Jason semantics: -+b(t1,...,tn) == -b(_,...,_); +b(t1,...,tn)
                    // (the old value is removed through a fully anonymous pattern, not through the new arguments).
                    std::vector<bdi::Term> del_args;
                    del_args.reserve(args.size());
                    for (size_t di = 0; di < args.size(); ++di)
                        del_args.push_back(bdi::Term("__anon_mu_" + std::to_string(di), true));
                    ctx.remove_belief("last_order_id", del_args);
                }
                ctx.add_belief("last_order_id", args);
                
                current_step = 3;
                return bdi::ExecutionStatus::RUNNING;
            }
            case 3: {
                std::vector<bdi::Term> args;
                args.push_back(bdi::find_root(bdi::Term("Product", true), subst));
                args.push_back(bdi::find_root(bdi::Term("Qtd", true), subst));
                if (!ctx.is_action_started()) {
                    ctx.act_on_environment("deliver", args);
                    return bdi::ExecutionStatus::RUNNING;
                }
                if (ctx.is_action_completed()) {
                    current_step = 4;
                    ctx.reset_action_status();
                    return bdi::ExecutionStatus::RUNNING;
                }
                return bdi::ExecutionStatus::RUNNING;
            }
            case 4: {
                std::vector<bdi::Term> args;
                args.push_back(bdi::find_root(bdi::Term("Ag", true), subst));
                args.push_back(bdi::Term("tell"));
                {
        std::vector<bdi::Term> lit_step_args;
        lit_step_args.push_back(bdi::find_root(bdi::Term("Product", true), subst));lit_step_args.push_back(bdi::find_root(bdi::Term("Qtd", true), subst));lit_step_args.push_back(bdi::find_root(bdi::Term("OrderId", true), subst));
        args.push_back(bdi::Term(bdi::Literal("delivered", lit_step_args)));
    }
                if (!bdi::execute_internal_action("send", args, subst, ctx))
                    return bdi::ExecutionStatus::FAILED;
                current_step = 5;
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
        return std::make_unique<Plan_Static_supermarket_0>(*this);
    }
};


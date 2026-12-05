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
class Plan_Static_pn_0 : public bdi::Plan {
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
        return bdi::Literal("register", {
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
                args.push_back(bdi::Term("participant"));
                if (!bdi::execute_internal_action("df_register", args, subst, ctx))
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
        return std::make_unique<Plan_Static_pn_0>(*this);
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
class Plan_Static_pr_0 : public bdi::Plan {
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
        return bdi::Literal("register", {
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
                args.push_back(bdi::Term("participant"));
                if (!bdi::execute_internal_action("df_register", args, subst, ctx))
                    return bdi::ExecutionStatus::FAILED;
                current_step = 1;
                return bdi::ExecutionStatus::RUNNING;
            }
            case 1: {
                std::vector<bdi::Term> args;
                args.push_back(bdi::Term("initiator"));
                if (!bdi::execute_internal_action("df_subscribe", args, subst, ctx))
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
        return std::make_unique<Plan_Static_pr_0>(*this);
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
class Plan_Static_pr_1 : public bdi::Plan {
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
        return bdi::Literal("cfp", {
            bdi::Term("CNPId", true),
            bdi::Term("_Service", true),
        }, {
            bdi::Term(bdi::Literal("source", { bdi::Term("A", true) })),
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
        bdi::Literal query_lit("provider", {
            bdi::Term("A", true),
            bdi::Term("initiator"),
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
                args.push_back(bdi::find_root(bdi::Term("A", true), subst));
                args.push_back(bdi::Term("tell"));
                {
        std::vector<bdi::Term> lit_step_args;
        lit_step_args.push_back(bdi::find_root(bdi::Term("CNPId", true), subst));
        args.push_back(bdi::Term(bdi::Literal("refuse", lit_step_args)));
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
        return std::make_unique<Plan_Static_pr_1>(*this);
    }
};


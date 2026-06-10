/**
 * @file generated_agent_plans.cpp
 * @brief Piani degli agenti generati automaticamente dal transpiler.
 * 
 * Questo file è generato automaticamente. Modificarlo manualmente
 * potrebbe comportare la perdita delle modifiche.
 */
#include <iostream>
#include "../CPP_LIB/bdi_core.hpp"

class Plan_Static_list_test_0 : public bdi::Plan {
private:
    int current_step = 0;

public:
    bool match(const bdi::Event& event, bdi::Substitution& subst) override {
        if (event.trigger_type != "+!") return false;
        return bdi::Literal("start", {
        }, {
        }).unify_with(event.literal, subst);
    }

    bool check_context(bdi::Substitution& subst, const bdi::BeliefBase& bb) override {
        bdi::Substitution current_subst = subst;
        return true;
    }

    bdi::ExecutionStatus execute_step(bdi::Substitution& subst, bdi::AgentContext& ctx) override {
        switch (current_step) {
            case 0: {
                std::vector<bdi::Term> args;
                {
    std::vector<bdi::Term> _list_elems;
    _list_elems.push_back(bdi::Term(1.0));
    _list_elems.push_back(bdi::Term(2.0));
    _list_elems.push_back(bdi::Term(3.0));
    _list_elems.push_back(bdi::Term(4.0));
    args.push_back(bdi::Term(_list_elems));
}
                args.push_back(bdi::find_root(bdi::Term("Len", true), subst));
                if (!bdi::execute_internal_action("length", args, subst, ctx))
                    return bdi::ExecutionStatus::FAILED;
                current_step = 1;
                return bdi::ExecutionStatus::RUNNING;
            }
            case 1: {
                std::vector<bdi::Term> args;
                args.push_back(bdi::Term("Lunghezza:"));
                args.push_back(bdi::find_root(bdi::Term("Len", true), subst));
                if (!bdi::execute_internal_action("print", args, subst, ctx))
                    return bdi::ExecutionStatus::FAILED;
                current_step = 2;
                return bdi::ExecutionStatus::RUNNING;
            }
            case 2: {
                std::vector<bdi::Term> args;
                args.push_back(bdi::Term(2.0));
                {
    std::vector<bdi::Term> _list_elems;
    _list_elems.push_back(bdi::Term("a"));
    _list_elems.push_back(bdi::Term("b"));
    _list_elems.push_back(bdi::Term("c"));
    _list_elems.push_back(bdi::Term("d"));
    args.push_back(bdi::Term(_list_elems));
}
                args.push_back(bdi::find_root(bdi::Term("Elem", true), subst));
                if (!bdi::execute_internal_action("nth", args, subst, ctx))
                    return bdi::ExecutionStatus::FAILED;
                current_step = 3;
                return bdi::ExecutionStatus::RUNNING;
            }
            case 3: {
                std::vector<bdi::Term> args;
                args.push_back(bdi::Term("Elemento 2:"));
                args.push_back(bdi::find_root(bdi::Term("Elem", true), subst));
                if (!bdi::execute_internal_action("print", args, subst, ctx))
                    return bdi::ExecutionStatus::FAILED;
                current_step = 4;
                return bdi::ExecutionStatus::RUNNING;
            }
            case 4: {
                std::vector<bdi::Term> args;
                {
    std::vector<bdi::Term> _list_elems;
    _list_elems.push_back(bdi::Term(1.0));
    _list_elems.push_back(bdi::Term(2.0));
    args.push_back(bdi::Term(_list_elems));
}
                {
    std::vector<bdi::Term> _list_elems;
    _list_elems.push_back(bdi::Term(3.0));
    _list_elems.push_back(bdi::Term(4.0));
    args.push_back(bdi::Term(_list_elems));
}
                args.push_back(bdi::find_root(bdi::Term("App", true), subst));
                if (!bdi::execute_internal_action("append", args, subst, ctx))
                    return bdi::ExecutionStatus::FAILED;
                current_step = 5;
                return bdi::ExecutionStatus::RUNNING;
            }
            case 5: {
                std::vector<bdi::Term> args;
                args.push_back(bdi::Term("Append:"));
                args.push_back(bdi::find_root(bdi::Term("App", true), subst));
                if (!bdi::execute_internal_action("print", args, subst, ctx))
                    return bdi::ExecutionStatus::FAILED;
                current_step = 6;
                return bdi::ExecutionStatus::RUNNING;
            }
            case 6: {
                std::vector<bdi::Term> args;
                {
    std::vector<bdi::Term> _list_elems;
    _list_elems.push_back(bdi::Term(1.0));
    _list_elems.push_back(bdi::Term(2.0));
    _list_elems.push_back(bdi::Term(3.0));
    args.push_back(bdi::Term(_list_elems));
}
                args.push_back(bdi::find_root(bdi::Term("Rev", true), subst));
                if (!bdi::execute_internal_action("reverse", args, subst, ctx))
                    return bdi::ExecutionStatus::FAILED;
                current_step = 7;
                return bdi::ExecutionStatus::RUNNING;
            }
            case 7: {
                std::vector<bdi::Term> args;
                args.push_back(bdi::Term("Reverse:"));
                args.push_back(bdi::find_root(bdi::Term("Rev", true), subst));
                if (!bdi::execute_internal_action("print", args, subst, ctx))
                    return bdi::ExecutionStatus::FAILED;
                current_step = 8;
                return bdi::ExecutionStatus::RUNNING;
            }
            default: return bdi::ExecutionStatus::SUCCESS;
        }
    }

    std::unique_ptr<bdi::Plan> clone() const override {
        return std::make_unique<Plan_Static_list_test_0>(*this);
    }
};


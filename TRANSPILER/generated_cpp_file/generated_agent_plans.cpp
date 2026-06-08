#include <iostream>
#include "../CPP_LIB/bdi_core.hpp"

class Plan_Static_cleaner_robot_0 : public bdi::Plan {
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
                args.push_back(bdi::Term("Robot pronto per le pulizie"));
                if (!bdi::execute_internal_action("print", args, subst, ctx))
                    return bdi::ExecutionStatus::FAILED;
                current_step = 1;
                return bdi::ExecutionStatus::RUNNING;
            }
            case 1: {
                std::vector<bdi::Term> args;
                ctx.post_event(bdi::Event("+!", "ispeziona", args));
                current_step = 2;
                return bdi::ExecutionStatus::RUNNING;
            }
            default: return bdi::ExecutionStatus::SUCCESS;
        }
    }

    std::unique_ptr<bdi::Plan> clone() const override {
        return std::make_unique<Plan_Static_cleaner_robot_0>(*this);
    }
};

class Plan_Static_cleaner_robot_1 : public bdi::Plan {
private:
    int current_step = 0;

public:
    bool match(const bdi::Event& event, bdi::Substitution& subst) override {
        if (event.trigger_type != "+!") return false;
        return bdi::Literal("ispeziona", {
        }, {
        }).unify_with(event.literal, subst);
    }

    bool check_context(bdi::Substitution& subst, const bdi::BeliefBase& bb) override {
        bdi::Substitution current_subst = subst;
        {
    {
    bdi::Literal query_lit("batteria", {
        bdi::Term("B", true),
    });
    for (auto& sol : bb.query(query_lit, current_subst)) {
        bdi::Substitution current_subst = sol;
        {
    {
        bdi::Term left  = bdi::find_root(bdi::Term("B", true), current_subst);
        bdi::Term right = bdi::find_root(bdi::Term(30.0), current_subst);
        bool ok = false; ok = left.as_double() > right.as_double();
        if (ok) { subst = current_subst; return true; }
    }
}
    }
}
}
        return false;
    }

    bdi::ExecutionStatus execute_step(bdi::Substitution& subst, bdi::AgentContext& ctx) override {
        switch (current_step) {
            case 0: {
                std::vector<bdi::Term> args;
                args.push_back(bdi::Term("Batteria sufficiente ("));
                args.push_back(bdi::find_root(bdi::Term("B", true), subst));
                args.push_back(bdi::Term("%). Inizio ispezione..."));
                if (!bdi::execute_internal_action("print", args, subst, ctx))
                    return bdi::ExecutionStatus::FAILED;
                current_step = 1;
                return bdi::ExecutionStatus::RUNNING;
            }
            case 1: {
                std::vector<bdi::Term> args;
                ctx.post_event(bdi::Event("+!", "pulisci_se_sporco", args));
                current_step = 2;
                return bdi::ExecutionStatus::RUNNING;
            }
            default: return bdi::ExecutionStatus::SUCCESS;
        }
    }

    std::unique_ptr<bdi::Plan> clone() const override {
        return std::make_unique<Plan_Static_cleaner_robot_1>(*this);
    }
};

class Plan_Static_cleaner_robot_2 : public bdi::Plan {
private:
    int current_step = 0;

public:
    bool match(const bdi::Event& event, bdi::Substitution& subst) override {
        if (event.trigger_type != "+!") return false;
        return bdi::Literal("ispeziona", {
        }, {
        }).unify_with(event.literal, subst);
    }

    bool check_context(bdi::Substitution& subst, const bdi::BeliefBase& bb) override {
        bdi::Substitution current_subst = subst;
        {
    {
    bdi::Literal query_lit("batteria", {
        bdi::Term("B", true),
    });
    for (auto& sol : bb.query(query_lit, current_subst)) {
        bdi::Substitution current_subst = sol;
        {
    {
        bdi::Term left  = bdi::find_root(bdi::Term("B", true), current_subst);
        bdi::Term right = bdi::find_root(bdi::Term(30.0), current_subst);
        bool ok = false; ok = left.as_double() <= right.as_double();
        if (ok) { subst = current_subst; return true; }
    }
}
    }
}
}
        return false;
    }

    bdi::ExecutionStatus execute_step(bdi::Substitution& subst, bdi::AgentContext& ctx) override {
        switch (current_step) {
            case 0: {
                std::vector<bdi::Term> args;
                args.push_back(bdi::Term("Batteria bassa ("));
                args.push_back(bdi::find_root(bdi::Term("B", true), subst));
                args.push_back(bdi::Term("%). Vado a ricaricare."));
                if (!bdi::execute_internal_action("print", args, subst, ctx))
                    return bdi::ExecutionStatus::FAILED;
                current_step = 1;
                return bdi::ExecutionStatus::RUNNING;
            }
            case 1: {
                std::vector<bdi::Term> args;
                ctx.post_event(bdi::Event("+!", "ricarica", args));
                current_step = 2;
                return bdi::ExecutionStatus::RUNNING;
            }
            default: return bdi::ExecutionStatus::SUCCESS;
        }
    }

    std::unique_ptr<bdi::Plan> clone() const override {
        return std::make_unique<Plan_Static_cleaner_robot_2>(*this);
    }
};

class Plan_Static_cleaner_robot_3 : public bdi::Plan {
private:
    int current_step = 0;

public:
    bool match(const bdi::Event& event, bdi::Substitution& subst) override {
        if (event.trigger_type != "+!") return false;
        return bdi::Literal("pulisci_se_sporco", {
        }, {
        }).unify_with(event.literal, subst);
    }

    bool check_context(bdi::Substitution& subst, const bdi::BeliefBase& bb) override {
        bdi::Substitution current_subst = subst;
        {
    bdi::Literal query_lit("sporco", {
        bdi::Term("S", true),
    });
    for (auto& sol : bb.query(query_lit, current_subst)) {
        bdi::Substitution current_subst = sol;
        subst = current_subst; return true;
    }
}
        return false;
    }

    bdi::ExecutionStatus execute_step(bdi::Substitution& subst, bdi::AgentContext& ctx) override {
        switch (current_step) {
            case 0: {
                std::vector<bdi::Term> args;
                args.push_back(bdi::Term("Trovato sporco in: "));
                args.push_back(bdi::find_root(bdi::Term("S", true), subst));
                if (!bdi::execute_internal_action("print", args, subst, ctx))
                    return bdi::ExecutionStatus::FAILED;
                current_step = 1;
                return bdi::ExecutionStatus::RUNNING;
            }
            case 1: {
                std::vector<bdi::Term> args;
                args.push_back(bdi::find_root(bdi::Term("S", true), subst));
                if (!ctx.is_action_started()) {
                    ctx.act_on_environment("muoviti", args);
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
                args.push_back(bdi::Term("caricabatterie"));
                if ("-" == "+") ctx.add_belief("posizione", args);
                else ctx.remove_belief("posizione", args);
                current_step = 3;
                return bdi::ExecutionStatus::RUNNING;
            }
            case 3: {
                std::vector<bdi::Term> args;
                args.push_back(bdi::find_root(bdi::Term("S", true), subst));
                if ("+" == "+") ctx.add_belief("posizione", args);
                else ctx.remove_belief("posizione", args);
                current_step = 4;
                return bdi::ExecutionStatus::RUNNING;
            }
            case 4: {
                std::vector<bdi::Term> args;
                args.push_back(bdi::find_root(bdi::Term("S", true), subst));
                if (!ctx.is_action_started()) {
                    ctx.act_on_environment("pulisci", args);
                    return bdi::ExecutionStatus::RUNNING;
                }
                if (ctx.is_action_completed()) {
                    current_step = 5;
                    ctx.reset_action_status();
                    return bdi::ExecutionStatus::RUNNING;
                }
                return bdi::ExecutionStatus::RUNNING;
            }
            case 5: {
                std::vector<bdi::Term> args;
                args.push_back(bdi::find_root(bdi::Term("S", true), subst));
                if ("-" == "+") ctx.add_belief("sporco", args);
                else ctx.remove_belief("sporco", args);
                current_step = 6;
                return bdi::ExecutionStatus::RUNNING;
            }
            case 6: {
                std::vector<bdi::Term> args;
                args.push_back(bdi::Term("Stanza "));
                args.push_back(bdi::find_root(bdi::Term("S", true), subst));
                args.push_back(bdi::Term(" pulita!"));
                if (!bdi::execute_internal_action("print", args, subst, ctx))
                    return bdi::ExecutionStatus::FAILED;
                current_step = 7;
                return bdi::ExecutionStatus::RUNNING;
            }
            case 7: {
                std::vector<bdi::Term> args;
                ctx.post_event(bdi::Event("+!", "ispeziona", args));
                current_step = 8;
                return bdi::ExecutionStatus::RUNNING;
            }
            default: return bdi::ExecutionStatus::SUCCESS;
        }
    }

    std::unique_ptr<bdi::Plan> clone() const override {
        return std::make_unique<Plan_Static_cleaner_robot_3>(*this);
    }
};

class Plan_Static_cleaner_robot_4 : public bdi::Plan {
private:
    int current_step = 0;

public:
    bool match(const bdi::Event& event, bdi::Substitution& subst) override {
        if (event.trigger_type != "+!") return false;
        return bdi::Literal("pulisci_se_sporco", {
        }, {
        }).unify_with(event.literal, subst);
    }

    bool check_context(bdi::Substitution& subst, const bdi::BeliefBase& bb) override {
        bdi::Substitution current_subst = subst;
        {
    if (bb.query(bdi::Literal("sporco", {
        bdi::Term("_", true),
    }), current_subst).empty()) {
        subst = current_subst; return true;
    }
}
        return false;
    }

    bdi::ExecutionStatus execute_step(bdi::Substitution& subst, bdi::AgentContext& ctx) override {
        switch (current_step) {
            case 0: {
                std::vector<bdi::Term> args;
                args.push_back(bdi::Term("Tutte le stanze sono pulite. Riposo."));
                if (!bdi::execute_internal_action("print", args, subst, ctx))
                    return bdi::ExecutionStatus::FAILED;
                current_step = 1;
                return bdi::ExecutionStatus::RUNNING;
            }
            case 1: {
                std::vector<bdi::Term> args;
                args.push_back(bdi::Term("caricabatterie"));
                if (!ctx.is_action_started()) {
                    ctx.act_on_environment("muoviti", args);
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
                args.push_back(bdi::Term("soggiorno"));
                if ("-" == "+") ctx.add_belief("posizione", args);
                else ctx.remove_belief("posizione", args);
                current_step = 3;
                return bdi::ExecutionStatus::RUNNING;
            }
            case 3: {
                std::vector<bdi::Term> args;
                args.push_back(bdi::Term("cucina"));
                if ("-" == "+") ctx.add_belief("posizione", args);
                else ctx.remove_belief("posizione", args);
                current_step = 4;
                return bdi::ExecutionStatus::RUNNING;
            }
            case 4: {
                std::vector<bdi::Term> args;
                args.push_back(bdi::Term("caricabatterie"));
                if ("+" == "+") ctx.add_belief("posizione", args);
                else ctx.remove_belief("posizione", args);
                current_step = 5;
                return bdi::ExecutionStatus::RUNNING;
            }
            default: return bdi::ExecutionStatus::SUCCESS;
        }
    }

    std::unique_ptr<bdi::Plan> clone() const override {
        return std::make_unique<Plan_Static_cleaner_robot_4>(*this);
    }
};

class Plan_Static_cleaner_robot_5 : public bdi::Plan {
private:
    int current_step = 0;

public:
    bool match(const bdi::Event& event, bdi::Substitution& subst) override {
        if (event.trigger_type != "+!") return false;
        return bdi::Literal("ricarica", {
        }, {
        }).unify_with(event.literal, subst);
    }

    bool check_context(bdi::Substitution& subst, const bdi::BeliefBase& bb) override {
        bdi::Substitution current_subst = subst;
        {
    bdi::Literal query_lit("posizione", {
        bdi::Term("caricabatterie"),
    });
    for (auto& sol : bb.query(query_lit, current_subst)) {
        bdi::Substitution current_subst = sol;
        subst = current_subst; return true;
    }
}
        return false;
    }

    bdi::ExecutionStatus execute_step(bdi::Substitution& subst, bdi::AgentContext& ctx) override {
        switch (current_step) {
            case 0: {
                std::vector<bdi::Term> args;
                args.push_back(bdi::Term("In carica..."));
                if (!bdi::execute_internal_action("print", args, subst, ctx))
                    return bdi::ExecutionStatus::FAILED;
                current_step = 1;
                return bdi::ExecutionStatus::RUNNING;
            }
            case 1: {
                std::vector<bdi::Term> args;
                args.push_back(bdi::find_root(bdi::Term("_", true), subst));
                if ("-" == "+") ctx.add_belief("batteria", args);
                else ctx.remove_belief("batteria", args);
                current_step = 2;
                return bdi::ExecutionStatus::RUNNING;
            }
            case 2: {
                std::vector<bdi::Term> args;
                args.push_back(bdi::Term(100.0));
                if ("+" == "+") ctx.add_belief("batteria", args);
                else ctx.remove_belief("batteria", args);
                current_step = 3;
                return bdi::ExecutionStatus::RUNNING;
            }
            case 3: {
                std::vector<bdi::Term> args;
                args.push_back(bdi::Term("Ricarica completata."));
                if (!bdi::execute_internal_action("print", args, subst, ctx))
                    return bdi::ExecutionStatus::FAILED;
                current_step = 4;
                return bdi::ExecutionStatus::RUNNING;
            }
            case 4: {
                std::vector<bdi::Term> args;
                ctx.post_event(bdi::Event("+!", "ispeziona", args));
                current_step = 5;
                return bdi::ExecutionStatus::RUNNING;
            }
            default: return bdi::ExecutionStatus::SUCCESS;
        }
    }

    std::unique_ptr<bdi::Plan> clone() const override {
        return std::make_unique<Plan_Static_cleaner_robot_5>(*this);
    }
};

class Plan_Static_cleaner_robot_6 : public bdi::Plan {
private:
    int current_step = 0;

public:
    bool match(const bdi::Event& event, bdi::Substitution& subst) override {
        if (event.trigger_type != "+!") return false;
        return bdi::Literal("ricarica", {
        }, {
        }).unify_with(event.literal, subst);
    }

    bool check_context(bdi::Substitution& subst, const bdi::BeliefBase& bb) override {
        bdi::Substitution current_subst = subst;
        {
    if (bb.query(bdi::Literal("posizione", {
        bdi::Term("caricabatterie"),
    }), current_subst).empty()) {
        subst = current_subst; return true;
    }
}
        return false;
    }

    bdi::ExecutionStatus execute_step(bdi::Substitution& subst, bdi::AgentContext& ctx) override {
        switch (current_step) {
            case 0: {
                std::vector<bdi::Term> args;
                args.push_back(bdi::Term("caricabatterie"));
                if (!ctx.is_action_started()) {
                    ctx.act_on_environment("muoviti", args);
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
                args.push_back(bdi::find_root(bdi::Term("_", true), subst));
                if ("-" == "+") ctx.add_belief("posizione", args);
                else ctx.remove_belief("posizione", args);
                current_step = 2;
                return bdi::ExecutionStatus::RUNNING;
            }
            case 2: {
                std::vector<bdi::Term> args;
                args.push_back(bdi::Term("caricabatterie"));
                if ("+" == "+") ctx.add_belief("posizione", args);
                else ctx.remove_belief("posizione", args);
                current_step = 3;
                return bdi::ExecutionStatus::RUNNING;
            }
            case 3: {
                std::vector<bdi::Term> args;
                ctx.post_event(bdi::Event("+!", "ricarica", args));
                current_step = 4;
                return bdi::ExecutionStatus::RUNNING;
            }
            default: return bdi::ExecutionStatus::SUCCESS;
        }
    }

    std::unique_ptr<bdi::Plan> clone() const override {
        return std::make_unique<Plan_Static_cleaner_robot_6>(*this);
    }
};

class Plan_Static_factory_manager_0 : public bdi::Plan {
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
                args.push_back(bdi::Term("Factory Manager avviato. Inizio monitoraggio..."));
                if (!bdi::execute_internal_action("print", args, subst, ctx))
                    return bdi::ExecutionStatus::FAILED;
                current_step = 1;
                return bdi::ExecutionStatus::RUNNING;
            }
            case 1: {
                std::vector<bdi::Term> args;
                ctx.post_event(bdi::Event("+!", "monitora_macchine", args));
                current_step = 2;
                return bdi::ExecutionStatus::RUNNING;
            }
            default: return bdi::ExecutionStatus::SUCCESS;
        }
    }

    std::unique_ptr<bdi::Plan> clone() const override {
        return std::make_unique<Plan_Static_factory_manager_0>(*this);
    }
};

class Plan_Static_factory_manager_1 : public bdi::Plan {
private:
    int current_step = 0;

public:
    bool match(const bdi::Event& event, bdi::Substitution& subst) override {
        if (event.trigger_type != "+!") return false;
        return bdi::Literal("monitora_macchine", {
        }, {
        }).unify_with(event.literal, subst);
    }

    bool check_context(bdi::Substitution& subst, const bdi::BeliefBase& bb) override {
        bdi::Substitution current_subst = subst;
        {
    bdi::Literal query_lit("produzione", {
        bdi::Term("attiva"),
    });
    for (auto& sol : bb.query(query_lit, current_subst)) {
        bdi::Substitution current_subst = sol;
        subst = current_subst; return true;
    }
}
        return false;
    }

    bdi::ExecutionStatus execute_step(bdi::Substitution& subst, bdi::AgentContext& ctx) override {
        switch (current_step) {
            case 0: {
                std::vector<bdi::Term> args;
                args.push_back(bdi::Term("Controllo integrità sistema..."));
                if (!bdi::execute_internal_action("print", args, subst, ctx))
                    return bdi::ExecutionStatus::FAILED;
                current_step = 1;
                return bdi::ExecutionStatus::RUNNING;
            }
            case 1: {
                std::vector<bdi::Term> args;
                if (!ctx.check_belief(bdi::Literal("controllo_guasti", args)))
                    ctx.post_event(bdi::Event("+?", "controllo_guasti", args));
                current_step = 2;
                return bdi::ExecutionStatus::RUNNING;
            }
            case 2: {
                std::vector<bdi::Term> args;
                args.push_back(bdi::Term(5000.0));
                if (!bdi::execute_internal_action("wait", args, subst, ctx))
                    return bdi::ExecutionStatus::FAILED;
                current_step = 3;
                return bdi::ExecutionStatus::RUNNING;
            }
            case 3: {
                std::vector<bdi::Term> args;
                ctx.post_event(bdi::Event("+!", "monitora_macchine", args));
                current_step = 4;
                return bdi::ExecutionStatus::RUNNING;
            }
            default: return bdi::ExecutionStatus::SUCCESS;
        }
    }

    std::unique_ptr<bdi::Plan> clone() const override {
        return std::make_unique<Plan_Static_factory_manager_1>(*this);
    }
};

class Plan_Static_factory_manager_2 : public bdi::Plan {
private:
    int current_step = 0;

public:
    bool match(const bdi::Event& event, bdi::Substitution& subst) override {
        if (event.trigger_type != "+!") return false;
        return bdi::Literal("controllo_guasti", {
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
                args.push_back(bdi::find_root(bdi::Term("M", true), subst));
                {
    std::vector<bdi::Term> lit_step_args;
    lit_step_args.push_back(bdi::find_root(bdi::Term("M", true), subst));lit_step_args.push_back(bdi::Term("guasta"));
    args.push_back(bdi::Term(bdi::Literal("macchina", lit_step_args)));
}
                args.push_back(bdi::find_root(bdi::Term("ListaGuasti", true), subst));
                if (!bdi::execute_internal_action("findall", args, subst, ctx))
                    return bdi::ExecutionStatus::FAILED;
                current_step = 1;
                return bdi::ExecutionStatus::RUNNING;
            }
            case 1: {
                std::vector<bdi::Term> args;
                args.push_back(bdi::find_root(bdi::Term("ListaGuasti", true), subst));
                ctx.post_event(bdi::Event("+!", "gestisci_guasti", args));
                current_step = 2;
                return bdi::ExecutionStatus::RUNNING;
            }
            default: return bdi::ExecutionStatus::SUCCESS;
        }
    }

    std::unique_ptr<bdi::Plan> clone() const override {
        return std::make_unique<Plan_Static_factory_manager_2>(*this);
    }
};

class Plan_Static_factory_manager_3 : public bdi::Plan {
private:
    int current_step = 0;

public:
    bool match(const bdi::Event& event, bdi::Substitution& subst) override {
        if (event.trigger_type != "+!") return false;
        return bdi::Literal("gestisci_guasti", {
            bdi::Term(std::vector<bdi::Term>{  }),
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
                args.push_back(bdi::Term("Nessun guasto rilevato. Tutto procede regolarmente."));
                if (!bdi::execute_internal_action("print", args, subst, ctx))
                    return bdi::ExecutionStatus::FAILED;
                current_step = 1;
                return bdi::ExecutionStatus::RUNNING;
            }
            default: return bdi::ExecutionStatus::SUCCESS;
        }
    }

    std::unique_ptr<bdi::Plan> clone() const override {
        return std::make_unique<Plan_Static_factory_manager_3>(*this);
    }
};

class Plan_Static_factory_manager_4 : public bdi::Plan {
private:
    int current_step = 0;

public:
    bool match(const bdi::Event& event, bdi::Substitution& subst) override {
        if (event.trigger_type != "+!") return false;
        return bdi::Literal("gestisci_guasti", {
            bdi::Term(std::vector<bdi::Term>{ bdi::Term(bdi::Term("H", true), bdi::Term("T", true)) }),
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
                args.push_back(bdi::Term("ATTENZIONE: Rilevato guasto su macchina: "));
                args.push_back(bdi::find_root(bdi::Term("H", true), subst));
                if (!bdi::execute_internal_action("print", args, subst, ctx))
                    return bdi::ExecutionStatus::FAILED;
                current_step = 1;
                return bdi::ExecutionStatus::RUNNING;
            }
            case 1: {
                std::vector<bdi::Term> args;
                args.push_back(bdi::find_root(bdi::Term("H", true), subst));
                ctx.post_event(bdi::Event("+!", "ripara", args));
                current_step = 2;
                return bdi::ExecutionStatus::RUNNING;
            }
            case 2: {
                std::vector<bdi::Term> args;
                args.push_back(bdi::find_root(bdi::Term("T", true), subst));
                ctx.post_event(bdi::Event("+!", "gestisci_guasti", args));
                current_step = 3;
                return bdi::ExecutionStatus::RUNNING;
            }
            default: return bdi::ExecutionStatus::SUCCESS;
        }
    }

    std::unique_ptr<bdi::Plan> clone() const override {
        return std::make_unique<Plan_Static_factory_manager_4>(*this);
    }
};

class Plan_Static_factory_manager_5 : public bdi::Plan {
private:
    int current_step = 0;

public:
    bool match(const bdi::Event& event, bdi::Substitution& subst) override {
        if (event.trigger_type != "+!") return false;
        return bdi::Literal("ripara", {
            bdi::Term("pressa"),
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
                args.push_back(bdi::Term("EMERGENZA: La pressa è critica! Fermo la produzione."));
                if (!bdi::execute_internal_action("print", args, subst, ctx))
                    return bdi::ExecutionStatus::FAILED;
                current_step = 1;
                return bdi::ExecutionStatus::RUNNING;
            }
            case 1: {
                std::vector<bdi::Term> args;
                args.push_back(bdi::Term("attiva"));
                if ("-" == "+") ctx.add_belief("produzione", args);
                else ctx.remove_belief("produzione", args);
                current_step = 2;
                return bdi::ExecutionStatus::RUNNING;
            }
            case 2: {
                std::vector<bdi::Term> args;
                args.push_back(bdi::Term("ferma"));
                if ("+" == "+") ctx.add_belief("produzione", args);
                else ctx.remove_belief("produzione", args);
                current_step = 3;
                return bdi::ExecutionStatus::RUNNING;
            }
            case 3: {
                std::vector<bdi::Term> args;
                args.push_back(bdi::Term("pressa"));
                if (!ctx.is_action_started()) {
                    ctx.act_on_environment("chiama_tecnico", args);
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
                args.push_back(bdi::Term("pressa"));
                ctx.post_event(bdi::Event("+!", "aspetta_riparazione", args));
                current_step = 5;
                return bdi::ExecutionStatus::RUNNING;
            }
            default: return bdi::ExecutionStatus::SUCCESS;
        }
    }

    std::unique_ptr<bdi::Plan> clone() const override {
        return std::make_unique<Plan_Static_factory_manager_5>(*this);
    }
};

class Plan_Static_factory_manager_6 : public bdi::Plan {
private:
    int current_step = 0;

public:
    bool match(const bdi::Event& event, bdi::Substitution& subst) override {
        if (event.trigger_type != "+!") return false;
        return bdi::Literal("ripara", {
            bdi::Term("M", true),
        }, {
        }).unify_with(event.literal, subst);
    }

    bool check_context(bdi::Substitution& subst, const bdi::BeliefBase& bb) override {
        bdi::Substitution current_subst = subst;
        {
    {
        bdi::Term left  = bdi::find_root(bdi::Term("M", true), current_subst);
        bdi::Term right = bdi::find_root(bdi::Term("pressa"), current_subst);
        bool ok = false; ok = left != right;
        if (ok) { subst = current_subst; return true; }
    }
}
        return false;
    }

    bdi::ExecutionStatus execute_step(bdi::Substitution& subst, bdi::AgentContext& ctx) override {
        switch (current_step) {
            case 0: {
                std::vector<bdi::Term> args;
                args.push_back(bdi::Term("Segnalazione riparazione per macchina: "));
                args.push_back(bdi::find_root(bdi::Term("M", true), subst));
                if (!bdi::execute_internal_action("print", args, subst, ctx))
                    return bdi::ExecutionStatus::FAILED;
                current_step = 1;
                return bdi::ExecutionStatus::RUNNING;
            }
            case 1: {
                std::vector<bdi::Term> args;
                args.push_back(bdi::find_root(bdi::Term("M", true), subst));
                if (!ctx.is_action_started()) {
                    ctx.act_on_environment("invia_robot", args);
                    return bdi::ExecutionStatus::RUNNING;
                }
                if (ctx.is_action_completed()) {
                    current_step = 2;
                    ctx.reset_action_status();
                    return bdi::ExecutionStatus::RUNNING;
                }
                return bdi::ExecutionStatus::RUNNING;
            }
            default: return bdi::ExecutionStatus::SUCCESS;
        }
    }

    std::unique_ptr<bdi::Plan> clone() const override {
        return std::make_unique<Plan_Static_factory_manager_6>(*this);
    }
};

class Plan_Static_factory_manager_7 : public bdi::Plan {
private:
    int current_step = 0;

public:
    bool match(const bdi::Event& event, bdi::Substitution& subst) override {
        if (event.trigger_type != "+") return false;
        return bdi::Literal("guasto", {
            bdi::Term("M", true),
        }, {
            bdi::Term(bdi::Literal("source", { bdi::Term("S", true) })),
        }).unify_with(event.literal, subst);
    }

    bool check_context(bdi::Substitution& subst, const bdi::BeliefBase& bb) override {
        bdi::Substitution current_subst = subst;
        {
    if (bb.query(bdi::Literal("macchina", {
        bdi::Term("M", true),
        bdi::Term("guasta"),
    }), current_subst).empty()) {
        subst = current_subst; return true;
    }
}
        return false;
    }

    bdi::ExecutionStatus execute_step(bdi::Substitution& subst, bdi::AgentContext& ctx) override {
        switch (current_step) {
            case 0: {
                std::vector<bdi::Term> args;
                args.push_back(bdi::Term("Ricevuta segnalazione guasto da "));
                args.push_back(bdi::find_root(bdi::Term("S", true), subst));
                args.push_back(bdi::Term(" per la macchina "));
                args.push_back(bdi::find_root(bdi::Term("M", true), subst));
                if (!bdi::execute_internal_action("print", args, subst, ctx))
                    return bdi::ExecutionStatus::FAILED;
                current_step = 1;
                return bdi::ExecutionStatus::RUNNING;
            }
            case 1: {
                std::vector<bdi::Term> args;
                args.push_back(bdi::find_root(bdi::Term("M", true), subst));
                args.push_back(bdi::Term("operativa"));
                if ("-" == "+") ctx.add_belief("macchina", args);
                else ctx.remove_belief("macchina", args);
                current_step = 2;
                return bdi::ExecutionStatus::RUNNING;
            }
            case 2: {
                std::vector<bdi::Term> args;
                args.push_back(bdi::find_root(bdi::Term("M", true), subst));
                args.push_back(bdi::Term("guasta"));
                if ("+" == "+") ctx.add_belief("macchina", args);
                else ctx.remove_belief("macchina", args);
                current_step = 3;
                return bdi::ExecutionStatus::RUNNING;
            }
            case 3: {
                std::vector<bdi::Term> args;
                ctx.post_event(bdi::Event("+!", "controllo_guasti", args));
                current_step = 4;
                return bdi::ExecutionStatus::RUNNING;
            }
            default: return bdi::ExecutionStatus::SUCCESS;
        }
    }

    std::unique_ptr<bdi::Plan> clone() const override {
        return std::make_unique<Plan_Static_factory_manager_7>(*this);
    }
};

class Plan_Static_factory_manager_8 : public bdi::Plan {
private:
    int current_step = 0;

public:
    bool match(const bdi::Event& event, bdi::Substitution& subst) override {
        if (event.trigger_type != "+!") return false;
        return bdi::Literal("aspetta_riparazione", {
            bdi::Term("M", true),
        }, {
        }).unify_with(event.literal, subst);
    }

    bool check_context(bdi::Substitution& subst, const bdi::BeliefBase& bb) override {
        bdi::Substitution current_subst = subst;
        {
    bdi::Literal query_lit("riparata", {
        bdi::Term("M", true),
    });
    for (auto& sol : bb.query(query_lit, current_subst)) {
        bdi::Substitution current_subst = sol;
        subst = current_subst; return true;
    }
}
        return false;
    }

    bdi::ExecutionStatus execute_step(bdi::Substitution& subst, bdi::AgentContext& ctx) override {
        switch (current_step) {
            case 0: {
                std::vector<bdi::Term> args;
                args.push_back(bdi::Term("Macchina "));
                args.push_back(bdi::find_root(bdi::Term("M", true), subst));
                args.push_back(bdi::Term(" riparata. Ripristino produzione."));
                if (!bdi::execute_internal_action("print", args, subst, ctx))
                    return bdi::ExecutionStatus::FAILED;
                current_step = 1;
                return bdi::ExecutionStatus::RUNNING;
            }
            case 1: {
                std::vector<bdi::Term> args;
                args.push_back(bdi::Term("ferma"));
                if ("-" == "+") ctx.add_belief("produzione", args);
                else ctx.remove_belief("produzione", args);
                current_step = 2;
                return bdi::ExecutionStatus::RUNNING;
            }
            case 2: {
                std::vector<bdi::Term> args;
                args.push_back(bdi::Term("attiva"));
                if ("+" == "+") ctx.add_belief("produzione", args);
                else ctx.remove_belief("produzione", args);
                current_step = 3;
                return bdi::ExecutionStatus::RUNNING;
            }
            case 3: {
                std::vector<bdi::Term> args;
                args.push_back(bdi::find_root(bdi::Term("M", true), subst));
                args.push_back(bdi::Term("guasta"));
                if ("-" == "+") ctx.add_belief("macchina", args);
                else ctx.remove_belief("macchina", args);
                current_step = 4;
                return bdi::ExecutionStatus::RUNNING;
            }
            case 4: {
                std::vector<bdi::Term> args;
                args.push_back(bdi::find_root(bdi::Term("M", true), subst));
                args.push_back(bdi::Term("operativa"));
                if ("+" == "+") ctx.add_belief("macchina", args);
                else ctx.remove_belief("macchina", args);
                current_step = 5;
                return bdi::ExecutionStatus::RUNNING;
            }
            case 5: {
                std::vector<bdi::Term> args;
                ctx.post_event(bdi::Event("+!", "monitora_macchine", args));
                current_step = 6;
                return bdi::ExecutionStatus::RUNNING;
            }
            default: return bdi::ExecutionStatus::SUCCESS;
        }
    }

    std::unique_ptr<bdi::Plan> clone() const override {
        return std::make_unique<Plan_Static_factory_manager_8>(*this);
    }
};


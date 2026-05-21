#include <iostream>
#include "../CPP_LIB/bdi_core.hpp"

























class Plan_Static_cleaner_robot_0 : public bdi::Plan {
private:
    int current_step = 0;
public:
    bool match(const bdi::Event& event, bdi::Substitution& subst) override {
        if (event.trigger_type != "+!") return false;
        
        bdi::Literal trigger_lit("start", {
            
        }, {
            
        });

        return trigger_lit.unify_with(event.literal, subst);
    }

    bool check_context(bdi::Substitution& subst, const bdi::BeliefBase& bb) override {
        bdi::Substitution current_subst = subst;
        
        
        return true;
        
        
        return false;
    }

    bdi::ExecutionStatus execute_step(bdi::Substitution& subst, bdi::AgentContext& ctx) override {
        switch (current_step) {
            
            case 0:
            {
                std::vector<bdi::Term> args;
                
                
     args.push_back(bdi::Term("Robot pronto per le pulizie"));
    

                

                
                    if ("print" == "print" || "print" == ".print") {
                        std::cout << "[" << ctx.get_agent_name() << "] ";
                        for (auto& a : args) std::cout << a.to_string() << " ";
                        std::cout << std::endl;
                    } else if ("print" == "findall" || "print" == ".findall") {
                        if (args.size() == 3 && args[1].is_compound()) {
                            std::vector<bdi::Term> result_list;
                            auto solutions = ctx.query_beliefs(args[1].get_literal());
                            for (auto& sol : solutions) {
                                bdi::Term extracted = bdi::find_root(args[0], sol);
                                result_list.push_back(extracted);
                            }
                            bdi::unify(args[2], bdi::Term(result_list), subst);
                        }
                    } else {
                        if (!ctx.execute_custom_action("print", args, subst)) {
                            return bdi::ExecutionStatus::FAILED;
                        }                    
                    }
                    current_step = 1;
                    return bdi::ExecutionStatus::RUNNING;

                
            }
            
            case 1:
            {
                std::vector<bdi::Term> args;
                

                
                    ctx.post_event(bdi::Event("+!", "ispeziona", args));
                    current_step = 2;
                    return bdi::ExecutionStatus::RUNNING;

                
            }
            
            case 2: return bdi::ExecutionStatus::SUCCESS;
        }
        return bdi::ExecutionStatus::SUCCESS;
    }

    std::unique_ptr<bdi::Plan> clone() const override { return std::make_unique<Plan_Static_cleaner_robot_0>(*this); }
};

























class Plan_Static_cleaner_robot_1 : public bdi::Plan {
private:
    int current_step = 0;
public:
    bool match(const bdi::Event& event, bdi::Substitution& subst) override {
        if (event.trigger_type != "+!") return false;
        
        bdi::Literal trigger_lit("ispeziona", {
            
        }, {
            
        });

        return trigger_lit.unify_with(event.literal, subst);
    }

    bool check_context(bdi::Substitution& subst, const bdi::BeliefBase& bb) override {
        bdi::Substitution current_subst = subst;
        
        
        
{
    
    
{
    
}

    
}

        
        
        return false;
    }

    bdi::ExecutionStatus execute_step(bdi::Substitution& subst, bdi::AgentContext& ctx) override {
        switch (current_step) {
            
            case 0:
            {
                std::vector<bdi::Term> args;
                
                
     args.push_back(bdi::Term("Batteria sufficiente ("));
    

                
                
     args.push_back(bdi::find_root(bdi::Term("B", true), subst));
    

                
                
     args.push_back(bdi::Term("%). Inizio ispezione..."));
    

                

                
                    if ("print" == "print" || "print" == ".print") {
                        std::cout << "[" << ctx.get_agent_name() << "] ";
                        for (auto& a : args) std::cout << a.to_string() << " ";
                        std::cout << std::endl;
                    } else if ("print" == "findall" || "print" == ".findall") {
                        if (args.size() == 3 && args[1].is_compound()) {
                            std::vector<bdi::Term> result_list;
                            auto solutions = ctx.query_beliefs(args[1].get_literal());
                            for (auto& sol : solutions) {
                                bdi::Term extracted = bdi::find_root(args[0], sol);
                                result_list.push_back(extracted);
                            }
                            bdi::unify(args[2], bdi::Term(result_list), subst);
                        }
                    } else {
                        if (!ctx.execute_custom_action("print", args, subst)) {
                            return bdi::ExecutionStatus::FAILED;
                        }                    
                    }
                    current_step = 1;
                    return bdi::ExecutionStatus::RUNNING;

                
            }
            
            case 1:
            {
                std::vector<bdi::Term> args;
                

                
                    ctx.post_event(bdi::Event("+!", "pulisci_se_sporco", args));
                    current_step = 2;
                    return bdi::ExecutionStatus::RUNNING;

                
            }
            
            case 2: return bdi::ExecutionStatus::SUCCESS;
        }
        return bdi::ExecutionStatus::SUCCESS;
    }

    std::unique_ptr<bdi::Plan> clone() const override { return std::make_unique<Plan_Static_cleaner_robot_1>(*this); }
};

























class Plan_Static_cleaner_robot_2 : public bdi::Plan {
private:
    int current_step = 0;
public:
    bool match(const bdi::Event& event, bdi::Substitution& subst) override {
        if (event.trigger_type != "+!") return false;
        
        bdi::Literal trigger_lit("ispeziona", {
            
        }, {
            
        });

        return trigger_lit.unify_with(event.literal, subst);
    }

    bool check_context(bdi::Substitution& subst, const bdi::BeliefBase& bb) override {
        bdi::Substitution current_subst = subst;
        
        
        
{
    
    
{
    
}

    
}

        
        
        return false;
    }

    bdi::ExecutionStatus execute_step(bdi::Substitution& subst, bdi::AgentContext& ctx) override {
        switch (current_step) {
            
            case 0:
            {
                std::vector<bdi::Term> args;
                
                
     args.push_back(bdi::Term("Batteria bassa ("));
    

                
                
     args.push_back(bdi::find_root(bdi::Term("B", true), subst));
    

                
                
     args.push_back(bdi::Term("%). Vado a ricaricare."));
    

                

                
                    if ("print" == "print" || "print" == ".print") {
                        std::cout << "[" << ctx.get_agent_name() << "] ";
                        for (auto& a : args) std::cout << a.to_string() << " ";
                        std::cout << std::endl;
                    } else if ("print" == "findall" || "print" == ".findall") {
                        if (args.size() == 3 && args[1].is_compound()) {
                            std::vector<bdi::Term> result_list;
                            auto solutions = ctx.query_beliefs(args[1].get_literal());
                            for (auto& sol : solutions) {
                                bdi::Term extracted = bdi::find_root(args[0], sol);
                                result_list.push_back(extracted);
                            }
                            bdi::unify(args[2], bdi::Term(result_list), subst);
                        }
                    } else {
                        if (!ctx.execute_custom_action("print", args, subst)) {
                            return bdi::ExecutionStatus::FAILED;
                        }                    
                    }
                    current_step = 1;
                    return bdi::ExecutionStatus::RUNNING;

                
            }
            
            case 1:
            {
                std::vector<bdi::Term> args;
                

                
                    ctx.post_event(bdi::Event("+!", "ricarica", args));
                    current_step = 2;
                    return bdi::ExecutionStatus::RUNNING;

                
            }
            
            case 2: return bdi::ExecutionStatus::SUCCESS;
        }
        return bdi::ExecutionStatus::SUCCESS;
    }

    std::unique_ptr<bdi::Plan> clone() const override { return std::make_unique<Plan_Static_cleaner_robot_2>(*this); }
};

























class Plan_Static_cleaner_robot_3 : public bdi::Plan {
private:
    int current_step = 0;
public:
    bool match(const bdi::Event& event, bdi::Substitution& subst) override {
        if (event.trigger_type != "+!") return false;
        
        bdi::Literal trigger_lit("pulisci_se_sporco", {
            
        }, {
            
        });

        return trigger_lit.unify_with(event.literal, subst);
    }

    bool check_context(bdi::Substitution& subst, const bdi::BeliefBase& bb) override {
        bdi::Substitution current_subst = subst;
        
        
        
{
    
}

        
        
        return false;
    }

    bdi::ExecutionStatus execute_step(bdi::Substitution& subst, bdi::AgentContext& ctx) override {
        switch (current_step) {
            
            case 0:
            {
                std::vector<bdi::Term> args;
                
                
     args.push_back(bdi::Term("Trovato sporco in: "));
    

                
                
     args.push_back(bdi::find_root(bdi::Term("S", true), subst));
    

                

                
                    if ("print" == "print" || "print" == ".print") {
                        std::cout << "[" << ctx.get_agent_name() << "] ";
                        for (auto& a : args) std::cout << a.to_string() << " ";
                        std::cout << std::endl;
                    } else if ("print" == "findall" || "print" == ".findall") {
                        if (args.size() == 3 && args[1].is_compound()) {
                            std::vector<bdi::Term> result_list;
                            auto solutions = ctx.query_beliefs(args[1].get_literal());
                            for (auto& sol : solutions) {
                                bdi::Term extracted = bdi::find_root(args[0], sol);
                                result_list.push_back(extracted);
                            }
                            bdi::unify(args[2], bdi::Term(result_list), subst);
                        }
                    } else {
                        if (!ctx.execute_custom_action("print", args, subst)) {
                            return bdi::ExecutionStatus::FAILED;
                        }                    
                    }
                    current_step = 1;
                    return bdi::ExecutionStatus::RUNNING;

                
            }
            
            case 1:
            {
                std::vector<bdi::Term> args;
                
                
     args.push_back(bdi::find_root(bdi::Term("S", true), subst));
    

                

                
                    if (!ctx.is_action_started()) {
                        ctx.act_on_environment("muoviti", args);
                        return bdi::ExecutionStatus::RUNNING;
                    } else if (ctx.is_action_completed()) {
                        current_step = 2;
                        ctx.reset_action_status();
                        return bdi::ExecutionStatus::RUNNING;
                    }
                    return bdi::ExecutionStatus::RUNNING;
                
            }
            
            case 2:
            {
                std::vector<bdi::Term> args;
                
                
    
        
            args.push_back(bdi::Term("caricabatterie"));
        
    

                

                
                    if ("-" == "+") ctx.add_belief("posizione", args);
                    else ctx.remove_belief("posizione", args);
                    current_step = 3;
                    return bdi::ExecutionStatus::RUNNING;

                
            }
            
            case 3:
            {
                std::vector<bdi::Term> args;
                
                
     args.push_back(bdi::find_root(bdi::Term("S", true), subst));
    

                

                
                    if ("+" == "+") ctx.add_belief("posizione", args);
                    else ctx.remove_belief("posizione", args);
                    current_step = 4;
                    return bdi::ExecutionStatus::RUNNING;

                
            }
            
            case 4:
            {
                std::vector<bdi::Term> args;
                
                
     args.push_back(bdi::find_root(bdi::Term("S", true), subst));
    

                

                
                    if (!ctx.is_action_started()) {
                        ctx.act_on_environment("pulisci", args);
                        return bdi::ExecutionStatus::RUNNING;
                    } else if (ctx.is_action_completed()) {
                        current_step = 5;
                        ctx.reset_action_status();
                        return bdi::ExecutionStatus::RUNNING;
                    }
                    return bdi::ExecutionStatus::RUNNING;
                
            }
            
            case 5:
            {
                std::vector<bdi::Term> args;
                
                
     args.push_back(bdi::find_root(bdi::Term("S", true), subst));
    

                

                
                    if ("-" == "+") ctx.add_belief("sporco", args);
                    else ctx.remove_belief("sporco", args);
                    current_step = 6;
                    return bdi::ExecutionStatus::RUNNING;

                
            }
            
            case 6:
            {
                std::vector<bdi::Term> args;
                
                
     args.push_back(bdi::Term("Stanza "));
    

                
                
     args.push_back(bdi::find_root(bdi::Term("S", true), subst));
    

                
                
     args.push_back(bdi::Term(" pulita!"));
    

                

                
                    if ("print" == "print" || "print" == ".print") {
                        std::cout << "[" << ctx.get_agent_name() << "] ";
                        for (auto& a : args) std::cout << a.to_string() << " ";
                        std::cout << std::endl;
                    } else if ("print" == "findall" || "print" == ".findall") {
                        if (args.size() == 3 && args[1].is_compound()) {
                            std::vector<bdi::Term> result_list;
                            auto solutions = ctx.query_beliefs(args[1].get_literal());
                            for (auto& sol : solutions) {
                                bdi::Term extracted = bdi::find_root(args[0], sol);
                                result_list.push_back(extracted);
                            }
                            bdi::unify(args[2], bdi::Term(result_list), subst);
                        }
                    } else {
                        if (!ctx.execute_custom_action("print", args, subst)) {
                            return bdi::ExecutionStatus::FAILED;
                        }                    
                    }
                    current_step = 7;
                    return bdi::ExecutionStatus::RUNNING;

                
            }
            
            case 7:
            {
                std::vector<bdi::Term> args;
                

                
                    ctx.post_event(bdi::Event("+!", "ispeziona", args));
                    current_step = 8;
                    return bdi::ExecutionStatus::RUNNING;

                
            }
            
            case 8: return bdi::ExecutionStatus::SUCCESS;
        }
        return bdi::ExecutionStatus::SUCCESS;
    }

    std::unique_ptr<bdi::Plan> clone() const override { return std::make_unique<Plan_Static_cleaner_robot_3>(*this); }
};

























class Plan_Static_cleaner_robot_4 : public bdi::Plan {
private:
    int current_step = 0;
public:
    bool match(const bdi::Event& event, bdi::Substitution& subst) override {
        if (event.trigger_type != "+!") return false;
        
        bdi::Literal trigger_lit("pulisci_se_sporco", {
            
        }, {
            
        });

        return trigger_lit.unify_with(event.literal, subst);
    }

    bool check_context(bdi::Substitution& subst, const bdi::BeliefBase& bb) override {
        bdi::Substitution current_subst = subst;
        
        
        
{
    
    bdi::Literal query_lit("sporco", {
        
        
     bdi::Term("_", true) 
    
,
        
    });
    if (bb.query(query_lit, current_subst).empty()) {
        
    
        subst = current_subst; return true;
    

    }
    
}

        
        
        return false;
    }

    bdi::ExecutionStatus execute_step(bdi::Substitution& subst, bdi::AgentContext& ctx) override {
        switch (current_step) {
            
            case 0:
            {
                std::vector<bdi::Term> args;
                
                
     args.push_back(bdi::Term("Tutte le stanze sono pulite. Riposo."));
    

                

                
                    if ("print" == "print" || "print" == ".print") {
                        std::cout << "[" << ctx.get_agent_name() << "] ";
                        for (auto& a : args) std::cout << a.to_string() << " ";
                        std::cout << std::endl;
                    } else if ("print" == "findall" || "print" == ".findall") {
                        if (args.size() == 3 && args[1].is_compound()) {
                            std::vector<bdi::Term> result_list;
                            auto solutions = ctx.query_beliefs(args[1].get_literal());
                            for (auto& sol : solutions) {
                                bdi::Term extracted = bdi::find_root(args[0], sol);
                                result_list.push_back(extracted);
                            }
                            bdi::unify(args[2], bdi::Term(result_list), subst);
                        }
                    } else {
                        if (!ctx.execute_custom_action("print", args, subst)) {
                            return bdi::ExecutionStatus::FAILED;
                        }                    
                    }
                    current_step = 1;
                    return bdi::ExecutionStatus::RUNNING;

                
            }
            
            case 1:
            {
                std::vector<bdi::Term> args;
                
                
    
        
            args.push_back(bdi::Term("caricabatterie"));
        
    

                

                
                    if (!ctx.is_action_started()) {
                        ctx.act_on_environment("muoviti", args);
                        return bdi::ExecutionStatus::RUNNING;
                    } else if (ctx.is_action_completed()) {
                        current_step = 2;
                        ctx.reset_action_status();
                        return bdi::ExecutionStatus::RUNNING;
                    }
                    return bdi::ExecutionStatus::RUNNING;
                
            }
            
            case 2:
            {
                std::vector<bdi::Term> args;
                
                
    
        
            args.push_back(bdi::Term("soggiorno"));
        
    

                

                
                    if ("-" == "+") ctx.add_belief("posizione", args);
                    else ctx.remove_belief("posizione", args);
                    current_step = 3;
                    return bdi::ExecutionStatus::RUNNING;

                
            }
            
            case 3:
            {
                std::vector<bdi::Term> args;
                
                
    
        
            args.push_back(bdi::Term("cucina"));
        
    

                

                
                    if ("-" == "+") ctx.add_belief("posizione", args);
                    else ctx.remove_belief("posizione", args);
                    current_step = 4;
                    return bdi::ExecutionStatus::RUNNING;

                
            }
            
            case 4:
            {
                std::vector<bdi::Term> args;
                
                
    
        
            args.push_back(bdi::Term("caricabatterie"));
        
    

                

                
                    if ("+" == "+") ctx.add_belief("posizione", args);
                    else ctx.remove_belief("posizione", args);
                    current_step = 5;
                    return bdi::ExecutionStatus::RUNNING;

                
            }
            
            case 5: return bdi::ExecutionStatus::SUCCESS;
        }
        return bdi::ExecutionStatus::SUCCESS;
    }

    std::unique_ptr<bdi::Plan> clone() const override { return std::make_unique<Plan_Static_cleaner_robot_4>(*this); }
};

























class Plan_Static_cleaner_robot_5 : public bdi::Plan {
private:
    int current_step = 0;
public:
    bool match(const bdi::Event& event, bdi::Substitution& subst) override {
        if (event.trigger_type != "+!") return false;
        
        bdi::Literal trigger_lit("ricarica", {
            
        }, {
            
        });

        return trigger_lit.unify_with(event.literal, subst);
    }

    bool check_context(bdi::Substitution& subst, const bdi::BeliefBase& bb) override {
        bdi::Substitution current_subst = subst;
        
        
        
{
    
}

        
        
        return false;
    }

    bdi::ExecutionStatus execute_step(bdi::Substitution& subst, bdi::AgentContext& ctx) override {
        switch (current_step) {
            
            case 0:
            {
                std::vector<bdi::Term> args;
                
                
     args.push_back(bdi::Term("In carica..."));
    

                

                
                    if ("print" == "print" || "print" == ".print") {
                        std::cout << "[" << ctx.get_agent_name() << "] ";
                        for (auto& a : args) std::cout << a.to_string() << " ";
                        std::cout << std::endl;
                    } else if ("print" == "findall" || "print" == ".findall") {
                        if (args.size() == 3 && args[1].is_compound()) {
                            std::vector<bdi::Term> result_list;
                            auto solutions = ctx.query_beliefs(args[1].get_literal());
                            for (auto& sol : solutions) {
                                bdi::Term extracted = bdi::find_root(args[0], sol);
                                result_list.push_back(extracted);
                            }
                            bdi::unify(args[2], bdi::Term(result_list), subst);
                        }
                    } else {
                        if (!ctx.execute_custom_action("print", args, subst)) {
                            return bdi::ExecutionStatus::FAILED;
                        }                    
                    }
                    current_step = 1;
                    return bdi::ExecutionStatus::RUNNING;

                
            }
            
            case 1:
            {
                std::vector<bdi::Term> args;
                
                
     args.push_back(bdi::find_root(bdi::Term("_", true), subst));
    

                

                
                    if ("-" == "+") ctx.add_belief("batteria", args);
                    else ctx.remove_belief("batteria", args);
                    current_step = 2;
                    return bdi::ExecutionStatus::RUNNING;

                
            }
            
            case 2:
            {
                std::vector<bdi::Term> args;
                
                
     args.push_back(bdi::Term(100.0));
    

                

                
                    if ("+" == "+") ctx.add_belief("batteria", args);
                    else ctx.remove_belief("batteria", args);
                    current_step = 3;
                    return bdi::ExecutionStatus::RUNNING;

                
            }
            
            case 3:
            {
                std::vector<bdi::Term> args;
                
                
     args.push_back(bdi::Term("Ricarica completata."));
    

                

                
                    if ("print" == "print" || "print" == ".print") {
                        std::cout << "[" << ctx.get_agent_name() << "] ";
                        for (auto& a : args) std::cout << a.to_string() << " ";
                        std::cout << std::endl;
                    } else if ("print" == "findall" || "print" == ".findall") {
                        if (args.size() == 3 && args[1].is_compound()) {
                            std::vector<bdi::Term> result_list;
                            auto solutions = ctx.query_beliefs(args[1].get_literal());
                            for (auto& sol : solutions) {
                                bdi::Term extracted = bdi::find_root(args[0], sol);
                                result_list.push_back(extracted);
                            }
                            bdi::unify(args[2], bdi::Term(result_list), subst);
                        }
                    } else {
                        if (!ctx.execute_custom_action("print", args, subst)) {
                            return bdi::ExecutionStatus::FAILED;
                        }                    
                    }
                    current_step = 4;
                    return bdi::ExecutionStatus::RUNNING;

                
            }
            
            case 4:
            {
                std::vector<bdi::Term> args;
                

                
                    ctx.post_event(bdi::Event("+!", "ispeziona", args));
                    current_step = 5;
                    return bdi::ExecutionStatus::RUNNING;

                
            }
            
            case 5: return bdi::ExecutionStatus::SUCCESS;
        }
        return bdi::ExecutionStatus::SUCCESS;
    }

    std::unique_ptr<bdi::Plan> clone() const override { return std::make_unique<Plan_Static_cleaner_robot_5>(*this); }
};

























class Plan_Static_cleaner_robot_6 : public bdi::Plan {
private:
    int current_step = 0;
public:
    bool match(const bdi::Event& event, bdi::Substitution& subst) override {
        if (event.trigger_type != "+!") return false;
        
        bdi::Literal trigger_lit("ricarica", {
            
        }, {
            
        });

        return trigger_lit.unify_with(event.literal, subst);
    }

    bool check_context(bdi::Substitution& subst, const bdi::BeliefBase& bb) override {
        bdi::Substitution current_subst = subst;
        
        
        
{
    
    bdi::Literal query_lit("posizione", {
        
        
     bdi::Term("caricabatterie") 
    
,
        
    });
    if (bb.query(query_lit, current_subst).empty()) {
        
    
        subst = current_subst; return true;
    

    }
    
}

        
        
        return false;
    }

    bdi::ExecutionStatus execute_step(bdi::Substitution& subst, bdi::AgentContext& ctx) override {
        switch (current_step) {
            
            case 0:
            {
                std::vector<bdi::Term> args;
                
                
    
        
            args.push_back(bdi::Term("caricabatterie"));
        
    

                

                
                    if (!ctx.is_action_started()) {
                        ctx.act_on_environment("muoviti", args);
                        return bdi::ExecutionStatus::RUNNING;
                    } else if (ctx.is_action_completed()) {
                        current_step = 1;
                        ctx.reset_action_status();
                        return bdi::ExecutionStatus::RUNNING;
                    }
                    return bdi::ExecutionStatus::RUNNING;
                
            }
            
            case 1:
            {
                std::vector<bdi::Term> args;
                
                
     args.push_back(bdi::find_root(bdi::Term("_", true), subst));
    

                

                
                    if ("-" == "+") ctx.add_belief("posizione", args);
                    else ctx.remove_belief("posizione", args);
                    current_step = 2;
                    return bdi::ExecutionStatus::RUNNING;

                
            }
            
            case 2:
            {
                std::vector<bdi::Term> args;
                
                
    
        
            args.push_back(bdi::Term("caricabatterie"));
        
    

                

                
                    if ("+" == "+") ctx.add_belief("posizione", args);
                    else ctx.remove_belief("posizione", args);
                    current_step = 3;
                    return bdi::ExecutionStatus::RUNNING;

                
            }
            
            case 3:
            {
                std::vector<bdi::Term> args;
                

                
                    ctx.post_event(bdi::Event("+!", "ricarica", args));
                    current_step = 4;
                    return bdi::ExecutionStatus::RUNNING;

                
            }
            
            case 4: return bdi::ExecutionStatus::SUCCESS;
        }
        return bdi::ExecutionStatus::SUCCESS;
    }

    std::unique_ptr<bdi::Plan> clone() const override { return std::make_unique<Plan_Static_cleaner_robot_6>(*this); }
};


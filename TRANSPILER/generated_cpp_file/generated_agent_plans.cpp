// --- CODICE GENERATO AUTOMATICAMENTE ---
#include <iostream>
#include "../cppLibrary/bdi_core.hpp"













class Plan_Static_robot_0 : public bdi::Plan {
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
                
                
     args.push_back(bdi::Term("Robot di base pronto."));
    

                

                
                    if ("print" == "print" || "print" == ".print") {
                        std::cout << "[" << ctx.get_agent_name() << "] ";
                        for (auto& a : args) std::cout << a.to_string() << " ";
                        std::cout << std::endl;
                    } else if ("print" == "findall") {
                        // findall logic...
                    }
                    current_step = 1;
                    return bdi::ExecutionStatus::RUNNING;

                
            }
            
            case 1: return bdi::ExecutionStatus::SUCCESS;
        }
        return bdi::ExecutionStatus::SUCCESS;
    }

    std::unique_ptr<bdi::Plan> clone() const override { return std::make_unique<Plan_Static_robot_0>(*this); }
};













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
                    } else if ("print" == "findall") {
                        // findall logic...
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
    

                
                
     if (subst.count("B")) args.push_back(subst.at("B")); else args.push_back(bdi::Term("B", true));
    

                
                
     args.push_back(bdi::Term("%). Inizio ispezione..."));
    

                

                
                    if ("print" == "print" || "print" == ".print") {
                        std::cout << "[" << ctx.get_agent_name() << "] ";
                        for (auto& a : args) std::cout << a.to_string() << " ";
                        std::cout << std::endl;
                    } else if ("print" == "findall") {
                        // findall logic...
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
    

                
                
     if (subst.count("B")) args.push_back(subst.at("B")); else args.push_back(bdi::Term("B", true));
    

                
                
     args.push_back(bdi::Term("%). Vado a ricaricare."));
    

                

                
                    if ("print" == "print" || "print" == ".print") {
                        std::cout << "[" << ctx.get_agent_name() << "] ";
                        for (auto& a : args) std::cout << a.to_string() << " ";
                        std::cout << std::endl;
                    } else if ("print" == "findall") {
                        // findall logic...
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
    

                
                
     if (subst.count("S")) args.push_back(subst.at("S")); else args.push_back(bdi::Term("S", true));
    

                

                
                    if ("print" == "print" || "print" == ".print") {
                        std::cout << "[" << ctx.get_agent_name() << "] ";
                        for (auto& a : args) std::cout << a.to_string() << " ";
                        std::cout << std::endl;
                    } else if ("print" == "findall") {
                        // findall logic...
                    }
                    current_step = 1;
                    return bdi::ExecutionStatus::RUNNING;

                
            }
            
            case 1:
            {
                std::vector<bdi::Term> args;
                
                
     if (subst.count("S")) args.push_back(subst.at("S")); else args.push_back(bdi::Term("S", true));
    

                

                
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
                
                
     if (subst.count("S")) args.push_back(subst.at("S")); else args.push_back(bdi::Term("S", true));
    

                

                
                    if ("+" == "+") ctx.add_belief("posizione", args);
                    else ctx.remove_belief("posizione", args);
                    current_step = 4;
                    return bdi::ExecutionStatus::RUNNING;

                
            }
            
            case 4:
            {
                std::vector<bdi::Term> args;
                
                
     if (subst.count("S")) args.push_back(subst.at("S")); else args.push_back(bdi::Term("S", true));
    

                

                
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
                
                
     if (subst.count("S")) args.push_back(subst.at("S")); else args.push_back(bdi::Term("S", true));
    

                

                
                    if ("-" == "+") ctx.add_belief("sporco", args);
                    else ctx.remove_belief("sporco", args);
                    current_step = 6;
                    return bdi::ExecutionStatus::RUNNING;

                
            }
            
            case 6:
            {
                std::vector<bdi::Term> args;
                
                
     args.push_back(bdi::Term("Stanza "));
    

                
                
     if (subst.count("S")) args.push_back(subst.at("S")); else args.push_back(bdi::Term("S", true));
    

                
                
     args.push_back(bdi::Term(" pulita!"));
    

                

                
                    if ("print" == "print" || "print" == ".print") {
                        std::cout << "[" << ctx.get_agent_name() << "] ";
                        for (auto& a : args) std::cout << a.to_string() << " ";
                        std::cout << std::endl;
                    } else if ("print" == "findall") {
                        // findall logic...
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
                    } else if ("print" == "findall") {
                        // findall logic...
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
                    } else if ("print" == "findall") {
                        // findall logic...
                    }
                    current_step = 1;
                    return bdi::ExecutionStatus::RUNNING;

                
            }
            
            case 1:
            {
                std::vector<bdi::Term> args;
                
                
     if (subst.count("_")) args.push_back(subst.at("_")); else args.push_back(bdi::Term("_", true));
    

                

                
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
                    } else if ("print" == "findall") {
                        // findall logic...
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
                
                
     if (subst.count("_")) args.push_back(subst.at("_")); else args.push_back(bdi::Term("_", true));
    

                

                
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













class Plan_Static_factory_manager_0 : public bdi::Plan {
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
                
                
     args.push_back(bdi::Term("Factory Manager avviato. Inizio monitoraggio..."));
    

                

                
                    if ("print" == "print" || "print" == ".print") {
                        std::cout << "[" << ctx.get_agent_name() << "] ";
                        for (auto& a : args) std::cout << a.to_string() << " ";
                        std::cout << std::endl;
                    } else if ("print" == "findall") {
                        // findall logic...
                    }
                    current_step = 1;
                    return bdi::ExecutionStatus::RUNNING;

                
            }
            
            case 1:
            {
                std::vector<bdi::Term> args;
                

                
                    ctx.post_event(bdi::Event("+!", "monitora_macchine", args));
                    current_step = 2;
                    return bdi::ExecutionStatus::RUNNING;

                
            }
            
            case 2: return bdi::ExecutionStatus::SUCCESS;
        }
        return bdi::ExecutionStatus::SUCCESS;
    }

    std::unique_ptr<bdi::Plan> clone() const override { return std::make_unique<Plan_Static_factory_manager_0>(*this); }
};













class Plan_Static_factory_manager_1 : public bdi::Plan {
private:
    int current_step = 0;
public:
    bool match(const bdi::Event& event, bdi::Substitution& subst) override {
        if (event.trigger_type != "+!") return false;
        
        bdi::Literal trigger_lit("monitora_macchine", {
            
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
                
                
     args.push_back(bdi::Term("Controllo integrità sistema..."));
    

                

                
                    if ("print" == "print" || "print" == ".print") {
                        std::cout << "[" << ctx.get_agent_name() << "] ";
                        for (auto& a : args) std::cout << a.to_string() << " ";
                        std::cout << std::endl;
                    } else if ("print" == "findall") {
                        // findall logic...
                    }
                    current_step = 1;
                    return bdi::ExecutionStatus::RUNNING;

                
            }
            
            case 1:
            {
                std::vector<bdi::Term> args;
                

                
                    if (!ctx.check_belief(bdi::Literal("controllo_guasti", args))) {
                        ctx.post_event(bdi::Event("+?", "controllo_guasti", args));
                    }
                    current_step = 2;
                    return bdi::ExecutionStatus::RUNNING;

                
            }
            
            case 2:
            {
                std::vector<bdi::Term> args;
                
                
     args.push_back(bdi::Term(5000.0));
    

                

                
                    if ("wait" == "print" || "wait" == ".print") {
                        std::cout << "[" << ctx.get_agent_name() << "] ";
                        for (auto& a : args) std::cout << a.to_string() << " ";
                        std::cout << std::endl;
                    } else if ("wait" == "findall") {
                        // findall logic...
                    }
                    current_step = 3;
                    return bdi::ExecutionStatus::RUNNING;

                
            }
            
            case 3:
            {
                std::vector<bdi::Term> args;
                

                
                    ctx.post_event(bdi::Event("+!", "monitora_macchine", args));
                    current_step = 4;
                    return bdi::ExecutionStatus::RUNNING;

                
            }
            
            case 4: return bdi::ExecutionStatus::SUCCESS;
        }
        return bdi::ExecutionStatus::SUCCESS;
    }

    std::unique_ptr<bdi::Plan> clone() const override { return std::make_unique<Plan_Static_factory_manager_1>(*this); }
};













class Plan_Static_factory_manager_2 : public bdi::Plan {
private:
    int current_step = 0;
public:
    bool match(const bdi::Event& event, bdi::Substitution& subst) override {
        if (event.trigger_type != "+!") return false;
        
        bdi::Literal trigger_lit("controllo_guasti", {
            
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
                
                
     if (subst.count("M")) args.push_back(subst.at("M")); else args.push_back(bdi::Term("M", true));
    

                
                
    
        
            {
                
        std::vector<bdi::Term> lit_step_args;
        
            
            
                if (subst.count("M")) lit_step_args.push_back(subst.at("M"));
                else lit_step_args.push_back(bdi::Term("M", true));
            
        
            
            
                
                    lit_step_args.push_back(bdi::Term("guasta"));
                
            
        

                args.push_back(bdi::Term(bdi::Literal("macchina", lit_step_args)));
            }
        
    

                
                
     if (subst.count("ListaGuasti")) args.push_back(subst.at("ListaGuasti")); else args.push_back(bdi::Term("ListaGuasti", true));
    

                

                
                    if ("findall" == "print" || "findall" == ".print") {
                        std::cout << "[" << ctx.get_agent_name() << "] ";
                        for (auto& a : args) std::cout << a.to_string() << " ";
                        std::cout << std::endl;
                    } else if ("findall" == "findall") {
                        // findall logic...
                    }
                    current_step = 1;
                    return bdi::ExecutionStatus::RUNNING;

                
            }
            
            case 1:
            {
                std::vector<bdi::Term> args;
                
                
     if (subst.count("ListaGuasti")) args.push_back(subst.at("ListaGuasti")); else args.push_back(bdi::Term("ListaGuasti", true));
    

                

                
                    ctx.post_event(bdi::Event("+!", "gestisci_guasti", args));
                    current_step = 2;
                    return bdi::ExecutionStatus::RUNNING;

                
            }
            
            case 2: return bdi::ExecutionStatus::SUCCESS;
        }
        return bdi::ExecutionStatus::SUCCESS;
    }

    std::unique_ptr<bdi::Plan> clone() const override { return std::make_unique<Plan_Static_factory_manager_2>(*this); }
};













class Plan_Static_factory_manager_3 : public bdi::Plan {
private:
    int current_step = 0;
public:
    bool match(const bdi::Event& event, bdi::Substitution& subst) override {
        if (event.trigger_type != "+!") return false;
        
        bdi::Literal trigger_lit("gestisci_guasti", {
            
            
 bdi::Term(bdi::Literal("", {})) 
,
            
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
                
                
     args.push_back(bdi::Term("Nessun guasto rilevato. Tutto procede regolarmente."));
    

                

                
                    if ("print" == "print" || "print" == ".print") {
                        std::cout << "[" << ctx.get_agent_name() << "] ";
                        for (auto& a : args) std::cout << a.to_string() << " ";
                        std::cout << std::endl;
                    } else if ("print" == "findall") {
                        // findall logic...
                    }
                    current_step = 1;
                    return bdi::ExecutionStatus::RUNNING;

                
            }
            
            case 1: return bdi::ExecutionStatus::SUCCESS;
        }
        return bdi::ExecutionStatus::SUCCESS;
    }

    std::unique_ptr<bdi::Plan> clone() const override { return std::make_unique<Plan_Static_factory_manager_3>(*this); }
};













class Plan_Static_factory_manager_4 : public bdi::Plan {
private:
    int current_step = 0;
public:
    bool match(const bdi::Event& event, bdi::Substitution& subst) override {
        if (event.trigger_type != "+!") return false;
        
        bdi::Literal trigger_lit("gestisci_guasti", {
            
            
 bdi::Term(bdi::Literal("", {})) 
,
            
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
                
                
     args.push_back(bdi::Term("ATTENZIONE: Rilevato guasto su macchina: "));
    

                
                
     if (subst.count("H")) args.push_back(subst.at("H")); else args.push_back(bdi::Term("H", true));
    

                

                
                    if ("print" == "print" || "print" == ".print") {
                        std::cout << "[" << ctx.get_agent_name() << "] ";
                        for (auto& a : args) std::cout << a.to_string() << " ";
                        std::cout << std::endl;
                    } else if ("print" == "findall") {
                        // findall logic...
                    }
                    current_step = 1;
                    return bdi::ExecutionStatus::RUNNING;

                
            }
            
            case 1:
            {
                std::vector<bdi::Term> args;
                
                
     if (subst.count("H")) args.push_back(subst.at("H")); else args.push_back(bdi::Term("H", true));
    

                

                
                    ctx.post_event(bdi::Event("+!", "ripara", args));
                    current_step = 2;
                    return bdi::ExecutionStatus::RUNNING;

                
            }
            
            case 2:
            {
                std::vector<bdi::Term> args;
                
                
     if (subst.count("T")) args.push_back(subst.at("T")); else args.push_back(bdi::Term("T", true));
    

                

                
                    ctx.post_event(bdi::Event("+!", "gestisci_guasti", args));
                    current_step = 3;
                    return bdi::ExecutionStatus::RUNNING;

                
            }
            
            case 3: return bdi::ExecutionStatus::SUCCESS;
        }
        return bdi::ExecutionStatus::SUCCESS;
    }

    std::unique_ptr<bdi::Plan> clone() const override { return std::make_unique<Plan_Static_factory_manager_4>(*this); }
};













class Plan_Static_factory_manager_5 : public bdi::Plan {
private:
    int current_step = 0;
public:
    bool match(const bdi::Event& event, bdi::Substitution& subst) override {
        if (event.trigger_type != "+!") return false;
        
        bdi::Literal trigger_lit("ripara", {
            
            
 bdi::Term("pressa") 
,
            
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
                
                
     args.push_back(bdi::Term("EMERGENZA: La pressa è critica! Fermo la produzione."));
    

                

                
                    if ("print" == "print" || "print" == ".print") {
                        std::cout << "[" << ctx.get_agent_name() << "] ";
                        for (auto& a : args) std::cout << a.to_string() << " ";
                        std::cout << std::endl;
                    } else if ("print" == "findall") {
                        // findall logic...
                    }
                    current_step = 1;
                    return bdi::ExecutionStatus::RUNNING;

                
            }
            
            case 1:
            {
                std::vector<bdi::Term> args;
                
                
    
        
            args.push_back(bdi::Term("attiva"));
        
    

                

                
                    if ("-" == "+") ctx.add_belief("produzione", args);
                    else ctx.remove_belief("produzione", args);
                    current_step = 2;
                    return bdi::ExecutionStatus::RUNNING;

                
            }
            
            case 2:
            {
                std::vector<bdi::Term> args;
                
                
    
        
            args.push_back(bdi::Term("ferma"));
        
    

                

                
                    if ("+" == "+") ctx.add_belief("produzione", args);
                    else ctx.remove_belief("produzione", args);
                    current_step = 3;
                    return bdi::ExecutionStatus::RUNNING;

                
            }
            
            case 3:
            {
                std::vector<bdi::Term> args;
                
                
    
        
            args.push_back(bdi::Term("pressa"));
        
    

                

                
                    if (!ctx.is_action_started()) {
                        ctx.act_on_environment("chiama_tecnico", args);
                        return bdi::ExecutionStatus::RUNNING;
                    } else if (ctx.is_action_completed()) {
                        current_step = 4;
                        ctx.reset_action_status();
                        return bdi::ExecutionStatus::RUNNING;
                    }
                    return bdi::ExecutionStatus::RUNNING;
                
            }
            
            case 4:
            {
                std::vector<bdi::Term> args;
                
                
    
        
            args.push_back(bdi::Term("pressa"));
        
    

                

                
                    ctx.post_event(bdi::Event("+!", "aspetta_riparazione", args));
                    current_step = 5;
                    return bdi::ExecutionStatus::RUNNING;

                
            }
            
            case 5: return bdi::ExecutionStatus::SUCCESS;
        }
        return bdi::ExecutionStatus::SUCCESS;
    }

    std::unique_ptr<bdi::Plan> clone() const override { return std::make_unique<Plan_Static_factory_manager_5>(*this); }
};













class Plan_Static_factory_manager_6 : public bdi::Plan {
private:
    int current_step = 0;
public:
    bool match(const bdi::Event& event, bdi::Substitution& subst) override {
        if (event.trigger_type != "+!") return false;
        
        bdi::Literal trigger_lit("ripara", {
            
            
 bdi::Term("M", true) 
,
            
        }, {
            
        });

        return trigger_lit.unify_with(event.literal, subst);
    }

    bool check_context(bdi::Substitution& subst, const bdi::BeliefBase& bb) override {
        bdi::Substitution current_subst = subst;
        
        
        
{
    
    auto get_val = [&](bdi::Term t) -> bdi::Term {
        if (t.is_variable() && current_subst.count(t.get_name())) return current_subst.at(t.get_name());
        return t;
    };
    bdi::Term left = get_val(
 bdi::Term("M", true) 
);
    bdi::Term right = get_val(
 bdi::Term("pressa") 
);
    bool ok = false;
     ok = (left != right);
    
    if (ok) {
        
    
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
                
                
     args.push_back(bdi::Term("Segnalazione riparazione per macchina: "));
    

                
                
     if (subst.count("M")) args.push_back(subst.at("M")); else args.push_back(bdi::Term("M", true));
    

                

                
                    if ("print" == "print" || "print" == ".print") {
                        std::cout << "[" << ctx.get_agent_name() << "] ";
                        for (auto& a : args) std::cout << a.to_string() << " ";
                        std::cout << std::endl;
                    } else if ("print" == "findall") {
                        // findall logic...
                    }
                    current_step = 1;
                    return bdi::ExecutionStatus::RUNNING;

                
            }
            
            case 1:
            {
                std::vector<bdi::Term> args;
                
                
     if (subst.count("M")) args.push_back(subst.at("M")); else args.push_back(bdi::Term("M", true));
    

                

                
                    if (!ctx.is_action_started()) {
                        ctx.act_on_environment("invia_robot", args);
                        return bdi::ExecutionStatus::RUNNING;
                    } else if (ctx.is_action_completed()) {
                        current_step = 2;
                        ctx.reset_action_status();
                        return bdi::ExecutionStatus::RUNNING;
                    }
                    return bdi::ExecutionStatus::RUNNING;
                
            }
            
            case 2: return bdi::ExecutionStatus::SUCCESS;
        }
        return bdi::ExecutionStatus::SUCCESS;
    }

    std::unique_ptr<bdi::Plan> clone() const override { return std::make_unique<Plan_Static_factory_manager_6>(*this); }
};













class Plan_Static_factory_manager_7 : public bdi::Plan {
private:
    int current_step = 0;
public:
    bool match(const bdi::Event& event, bdi::Substitution& subst) override {
        if (event.trigger_type != "+") return false;
        
        bdi::Literal trigger_lit("guasto", {
            
            
 bdi::Term("M", true) 
,
            
        }, {
            
            
 bdi::Term(bdi::Literal("source", { 
 bdi::Term("S", true) 
 })) 
,
            
        });

        return trigger_lit.unify_with(event.literal, subst);
    }

    bool check_context(bdi::Substitution& subst, const bdi::BeliefBase& bb) override {
        bdi::Substitution current_subst = subst;
        
        
        
{
    
    bdi::Literal query_lit("macchina", {
        
        
 bdi::Term("M", true) 
,
        
        
 bdi::Term("guasta") 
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
                
                
     args.push_back(bdi::Term("Ricevuta segnalazione guasto da "));
    

                
                
     if (subst.count("S")) args.push_back(subst.at("S")); else args.push_back(bdi::Term("S", true));
    

                
                
     args.push_back(bdi::Term(" per la macchina "));
    

                
                
     if (subst.count("M")) args.push_back(subst.at("M")); else args.push_back(bdi::Term("M", true));
    

                

                
                    if ("print" == "print" || "print" == ".print") {
                        std::cout << "[" << ctx.get_agent_name() << "] ";
                        for (auto& a : args) std::cout << a.to_string() << " ";
                        std::cout << std::endl;
                    } else if ("print" == "findall") {
                        // findall logic...
                    }
                    current_step = 1;
                    return bdi::ExecutionStatus::RUNNING;

                
            }
            
            case 1:
            {
                std::vector<bdi::Term> args;
                
                
     if (subst.count("M")) args.push_back(subst.at("M")); else args.push_back(bdi::Term("M", true));
    

                
                
    
        
            args.push_back(bdi::Term("operativa"));
        
    

                

                
                    if ("-" == "+") ctx.add_belief("macchina", args);
                    else ctx.remove_belief("macchina", args);
                    current_step = 2;
                    return bdi::ExecutionStatus::RUNNING;

                
            }
            
            case 2:
            {
                std::vector<bdi::Term> args;
                
                
     if (subst.count("M")) args.push_back(subst.at("M")); else args.push_back(bdi::Term("M", true));
    

                
                
    
        
            args.push_back(bdi::Term("guasta"));
        
    

                

                
                    if ("+" == "+") ctx.add_belief("macchina", args);
                    else ctx.remove_belief("macchina", args);
                    current_step = 3;
                    return bdi::ExecutionStatus::RUNNING;

                
            }
            
            case 3:
            {
                std::vector<bdi::Term> args;
                

                
                    ctx.post_event(bdi::Event("+!", "controllo_guasti", args));
                    current_step = 4;
                    return bdi::ExecutionStatus::RUNNING;

                
            }
            
            case 4: return bdi::ExecutionStatus::SUCCESS;
        }
        return bdi::ExecutionStatus::SUCCESS;
    }

    std::unique_ptr<bdi::Plan> clone() const override { return std::make_unique<Plan_Static_factory_manager_7>(*this); }
};













class Plan_Static_factory_manager_8 : public bdi::Plan {
private:
    int current_step = 0;
public:
    bool match(const bdi::Event& event, bdi::Substitution& subst) override {
        if (event.trigger_type != "+!") return false;
        
        bdi::Literal trigger_lit("aspetta_riparazione", {
            
            
 bdi::Term("M", true) 
,
            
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
                
                
     args.push_back(bdi::Term("Macchina "));
    

                
                
     if (subst.count("M")) args.push_back(subst.at("M")); else args.push_back(bdi::Term("M", true));
    

                
                
     args.push_back(bdi::Term(" riparata. Ripristino produzione."));
    

                

                
                    if ("print" == "print" || "print" == ".print") {
                        std::cout << "[" << ctx.get_agent_name() << "] ";
                        for (auto& a : args) std::cout << a.to_string() << " ";
                        std::cout << std::endl;
                    } else if ("print" == "findall") {
                        // findall logic...
                    }
                    current_step = 1;
                    return bdi::ExecutionStatus::RUNNING;

                
            }
            
            case 1:
            {
                std::vector<bdi::Term> args;
                
                
    
        
            args.push_back(bdi::Term("ferma"));
        
    

                

                
                    if ("-" == "+") ctx.add_belief("produzione", args);
                    else ctx.remove_belief("produzione", args);
                    current_step = 2;
                    return bdi::ExecutionStatus::RUNNING;

                
            }
            
            case 2:
            {
                std::vector<bdi::Term> args;
                
                
    
        
            args.push_back(bdi::Term("attiva"));
        
    

                

                
                    if ("+" == "+") ctx.add_belief("produzione", args);
                    else ctx.remove_belief("produzione", args);
                    current_step = 3;
                    return bdi::ExecutionStatus::RUNNING;

                
            }
            
            case 3:
            {
                std::vector<bdi::Term> args;
                
                
     if (subst.count("M")) args.push_back(subst.at("M")); else args.push_back(bdi::Term("M", true));
    

                
                
    
        
            args.push_back(bdi::Term("guasta"));
        
    

                

                
                    if ("-" == "+") ctx.add_belief("macchina", args);
                    else ctx.remove_belief("macchina", args);
                    current_step = 4;
                    return bdi::ExecutionStatus::RUNNING;

                
            }
            
            case 4:
            {
                std::vector<bdi::Term> args;
                
                
     if (subst.count("M")) args.push_back(subst.at("M")); else args.push_back(bdi::Term("M", true));
    

                
                
    
        
            args.push_back(bdi::Term("operativa"));
        
    

                

                
                    if ("+" == "+") ctx.add_belief("macchina", args);
                    else ctx.remove_belief("macchina", args);
                    current_step = 5;
                    return bdi::ExecutionStatus::RUNNING;

                
            }
            
            case 5:
            {
                std::vector<bdi::Term> args;
                

                
                    ctx.post_event(bdi::Event("+!", "monitora_macchine", args));
                    current_step = 6;
                    return bdi::ExecutionStatus::RUNNING;

                
            }
            
            case 6: return bdi::ExecutionStatus::SUCCESS;
        }
        return bdi::ExecutionStatus::SUCCESS;
    }

    std::unique_ptr<bdi::Plan> clone() const override { return std::make_unique<Plan_Static_factory_manager_8>(*this); }
};


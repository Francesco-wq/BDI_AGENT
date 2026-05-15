
// --- CODICE GENERATO AUTOMATICAMENTE ---
#include <iostream>
#include "include/bdi_core.hpp"

class Plan_Static_Plan_0 : public bdi::Plan {
private:
    int current_step = 0;
public:
    bool match(const bdi::Event& event, bdi::Substitution& subst) override {
        if (event.trigger_type != "+!" || 
            event.functor != "allarme" || 
            event.args.size() != 2) return false;
        
        
        subst["X"] = event.args[0];
        
        
        
        if (std::get<std::string>(event.args[1]) != "stanza1") return false;
        
        
        return true;
    }

    bool check_context(const bdi::Substitution& subst, const bdi::BeliefBase& bb) override {
        
        std::vector<bdi::Term> target_args;
        
         target_args.push_back(subst.at("X"));
        
        
        return bb.contains("alleato", target_args);
        
    }

    bdi::ExecutionStatus execute_step(bdi::Substitution& subst, bdi::AgentContext& ctx) override {
        switch (current_step) {
            
            case 0:
                
                std::cout << "[" << ctx.get_agent_name() << "] " << "Pericolo" << std::endl;
                current_step = 1;
                return bdi::ExecutionStatus::RUNNING;
                
            
            case 1:
                
                if (!ctx.is_action_started()) {
                    ctx.act_on_environment("muovi_braccio", {});
                    return bdi::ExecutionStatus::RUNNING;
                } else if (ctx.is_action_completed()) {
                    current_step = 2;
                    ctx.reset_action_status();
                    return bdi::ExecutionStatus::RUNNING;
                }
                return bdi::ExecutionStatus::RUNNING;
                
            
            case 2: return bdi::ExecutionStatus::SUCCESS;
        }
        return bdi::ExecutionStatus::SUCCESS;
    }
    bdi::Plan* clone() const override { return new Plan_Static_Plan_0(*this); }
};


cpp_plan_template = """
// --- CODICE GENERATO AUTOMATICAMENTE ---
#include <iostream>
#include "include/bdi_core.hpp"

class Plan_Static_{{ plan_id }} : public bdi::Plan {
private:
    int current_step = 0;
public:
    bool match(const bdi::Event& event, bdi::Substitution& subst) override {
        if (event.trigger_type != "{{ data.trigger.type }}" || 
            event.functor != "{{ data.trigger.functor }}" || 
            event.args.size() != {{ data.trigger.args|length }}) return false;
        {% for arg in data.trigger.args %}
        {% if arg.type == 'string' %}
        if (std::get<std::string>(event.args[{{ loop.index0 }}]) != "{{ arg.value }}") return false;
        {% elif arg.type == 'variable' %}
        subst["{{ arg.name }}"] = event.args[{{ loop.index0 }}];
        {% endif %}
        {% endfor %}
        return true;
    }

    bool check_context(const bdi::Substitution& subst, const bdi::BeliefBase& bb) override {
        {% if data.context.type == 'true' %} return true;
        {% elif data.context.type == 'belief_check' %}
        std::vector<bdi::Term> target_args;
        {% for arg in data.context.args %}
        {% if arg.type == 'variable' %} target_args.push_back(subst.at("{{ arg.name }}"));
        {% elif arg.type == 'string' %} target_args.push_back("{{ arg.value }}");
        {% endif %}
        {% endfor %}
        return bb.contains("{{ data.context.functor }}", target_args);
        {% endif %}
    }

    bdi::ExecutionStatus execute_step(bdi::Substitution& subst, bdi::AgentContext& ctx) override {
        switch (current_step) {
            {% for step in data.body %}
            case {{ loop.index0 }}:
                {% if step.type == 'internal_action' and step.functor == 'print' %}
                std::cout << "[" << ctx.get_agent_name() << "] " << "{{ step.args[0].value }}" << std::endl;
                current_step = {{ loop.index }};
                return bdi::ExecutionStatus::RUNNING;
                {% elif step.type == 'external_action' %}
                if (!ctx.is_action_started()) {
                    ctx.act_on_environment("{{ step.functor }}", {});
                    return bdi::ExecutionStatus::RUNNING;
                } else if (ctx.is_action_completed()) {
                    current_step = {{ loop.index }};
                    ctx.reset_action_status();
                    return bdi::ExecutionStatus::RUNNING;
                }
                return bdi::ExecutionStatus::RUNNING;
                {% endif %}
            {% endfor %}
            case {{ data.body|length }}: return bdi::ExecutionStatus::SUCCESS;
        }
        return bdi::ExecutionStatus::SUCCESS;
    }
    bdi::Plan* clone() const override { return new Plan_Static_{{ plan_id }}(*this); }
};
"""

# 4. TEMPLATE C++ PER IL MAIN MAS
cpp_main_template = """
#include <iostream>
#include <vector>
#include <unistd.h>
#include "include/bdi_core.hpp"
#include "generated_agent_plans.cpp"

int main() {
    std::cout << "--- Avvio Sistema Multi-Agente BDI ---" << std::endl;

    std::vector<bdi::Agent*> agents;
    {% for name in agent_names %}
    agents.push_back(new bdi::Agent("{{ name }}"));
    {% endfor %}

    for (auto agent : agents) {
        std::cout << "[SYSTEM] Inizializzazione: " << agent->getName() << std::endl;
        {% for i in range(plan_count) %}
        agent->registerPlan(new Plan_Static_Plan_{{ i }}());
        {% endfor %}
        agent->getBeliefBase().add("alleato", {"mario"});
    }

    if (!agents.empty()) {
        agents[0]->postEvent(bdi::Event("+!", "allarme", {"mario", "stanza1"}));
    }

    for (int cycle = 1; cycle <= 6; ++cycle) {
        std::cout << "\\n--- Ciclo MAS " << cycle << " ---" << std::endl;
        for (auto agent : agents) {
            agent->reasoningCycle();
        }
        usleep(50000);
    }

    for (auto agent : agents) delete agent;
    return 0;
}
"""


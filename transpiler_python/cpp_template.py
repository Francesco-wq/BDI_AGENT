"""
@file cpp_template.py
@brief Template Jinja2 per la generazione del codice C++.

Questo modulo contiene i template utilizzati per generare:
1. Le classi dei piani C++ (con logica di matching e backtracking).
2. Il file main.cpp per l'inizializzazione del Sistema Multi-Agente (MAS).
"""

cpp_plan_template_logic = """

class Plan_Static_{{ plan_id }} : public bdi::Plan {
private:
    int current_step = 0;
public:
    bool match(const bdi::Event& event, bdi::Substitution& subst) override {
        if (event.trigger_type != "{{ data.trigger.type }}") return false;
        
        // Costruiamo il letterale del trigger del piano per l'unificazione
        bdi::Literal trigger_lit("{{ data.trigger.functor }}", {
            {% for arg in data.trigger.args %}
            {% if arg.type == 'variable' %} bdi::Term("{{ arg.name }}", true), {% elif arg.type == 'string' %} bdi::Term("{{ arg.value }}"), {% elif arg.type == 'number' %} bdi::Term({{ arg.value }}), {% endif %}
            {% endfor %}
        }, {
            {% for ann in data.trigger.annotations %}
            {% if ann.type == 'variable' %} bdi::Term("{{ ann.name }}", true), {% elif ann.type == 'string' %} bdi::Term("{{ ann.value }}"), {% endif %}
            {% endfor %}
        });

        return trigger_lit.unify_with(event.literal, subst);
    }

    bool check_context(bdi::Substitution& subst, const bdi::BeliefBase& bb) override {
        bdi::Substitution current_subst = subst;
        
        // --- Inizio Valutazione Logica ---
        {% if data.context.type == 'true' %}
        return true;
        {% else %}
        {{ render_logic(data.context) }}
        {% endif %}
        
        return false;
    }

    // Helper per la valutazione (generato dal transpiler)
    {% macro render_logic(expr, indent="") %}
    {
        {% if expr.type == 'belief_check' %}
        bdi::Literal query_lit("{{ expr.functor }}", {
            {% for arg in expr.args %}
            {% if arg.type == 'variable' %} bdi::Term("{{ arg.name }}", true), {% elif arg.type == 'string' %} bdi::Term("{{ arg.value }}"), {% elif arg.type == 'number' %} bdi::Term({{ arg.value }}), {% endif %}
            {% endfor %}
        });
        auto solutions = bb.query(query_lit, current_subst);
        for (auto& sol : solutions) {
            bdi::Substitution next_subst = sol;
            {
                bdi::Substitution current_subst = next_subst; // Ombreggia per il prossimo livello
                // Successo di questo ramo, prosegui...
                {{ render_logic_next(expr, indent) }}
            }
        }
        {% elif expr.type == 'logical_and' %}
        {{ render_logic(expr.left, indent) }}
        {% elif expr.type == 'comparison' %}
        auto get_val = [&](bdi::Term t) -> bdi::Term {
            if (t.is_variable() && current_subst.count(t.get_name())) return current_subst.at(t.get_name());
            return t;
        };
        bdi::Term left = get_val({% if expr.left.type == 'variable' %} bdi::Term("{{ expr.left.name }}", true) {% elif expr.left.type == 'string' %} bdi::Term("{{ expr.left.value }}") {% else %} bdi::Term({{ expr.left.value }}) {% endif %});
        bdi::Term right = get_val({% if expr.right.type == 'variable' %} bdi::Term("{{ expr.right.name }}", true) {% elif expr.right.type == 'string' %} bdi::Term("{{ expr.right.value }}") {% else %} bdi::Term({{ expr.right.value }}) {% endif %});
        bool ok = false;
        {% if expr.op == '>' %} ok = (left.as_double() > right.as_double());
        {% elif expr.op == '<' %} ok = (left.as_double() < right.as_double());
        {% elif expr.op == '>=' %} ok = (left.as_double() >= right.as_double());
        {% elif expr.op == '<=' %} ok = (left.as_double() <= right.as_double());
        {% elif expr.op == '==' %} ok = (left == right);
        {% elif expr.op == '\\=' %} ok = (left != right);
        {% endif %}
        if (ok) {
            {{ render_logic_next(expr, indent) }}
        }
        {% elif expr.type == 'logical_not' %}
        bdi::Literal query_lit("{{ expr.expr.functor }}", {
            {% for arg in expr.expr.args %}
            {% if arg.type == 'variable' %} bdi::Term("{{ arg.name }}", true), {% elif arg.type == 'string' %} bdi::Term("{{ arg.value }}"), {% elif arg.type == 'number' %} bdi::Term({{ arg.value }}), {% endif %}
            {% endfor %}
        });
        if (bb.query(query_lit, current_subst).empty()) {
            {{ render_logic_next(expr, indent) }}
        }
        {% endif %}
    }
    {% endmacro %}

    {% macro render_logic_next(expr, indent) %}
        {% if expr._parent_and %}
            {{ render_logic(expr._parent_and.right, indent) }}
        {% else %}
            subst = current_subst; return true;
        {% endif %}
    {% endmacro %}



    bdi::ExecutionStatus execute_step(bdi::Substitution& subst, bdi::AgentContext& ctx) override {
        switch (current_step) {
            {% for step in data.body %}
            case {{ loop.index0 }}:
                {% if step.type == 'internal_action' and step.functor == 'print' %}
                std::cout << "[" << ctx.get_agent_name() << "] " << "{{ step.args[0].value }}" << std::endl;
                current_step = {{ loop.index }};
                return bdi::ExecutionStatus::RUNNING;

                {% elif step.type == 'internal_action' and step.functor == 'findall' %}
                {
                    // .findall(VarToCollect, GoalLiteral, ResultListVar)
                    std::string var_name = "{{ step.args[0].name }}";
                    bdi::Literal query_lit("{{ step.args[1].functor }}", {
                        {% for arg in step.args[1].args %}
                        {% if arg.type == 'variable' %} bdi::Term("{{ arg.name }}", true), {% elif arg.type == 'string' %} bdi::Term("{{ arg.value }}"), {% elif arg.type == 'number' %} bdi::Term({{ arg.value }}), {% endif %}
                        {% endfor %}
                    });
                    
                    auto solutions = ctx.query_beliefs(query_lit);
                    std::vector<bdi::Term> results;
                    for (const auto& sol : solutions) {
                        if (sol.count(var_name)) results.push_back(sol.at(var_name));
                    }
                    subst["{{ step.args[2].name }}"] = bdi::Term(results);
                }
                current_step = {{ loop.index }};
                return bdi::ExecutionStatus::RUNNING;

                {% elif step.type == 'achievement_goal' %}

                {
                    std::vector<bdi::Term> args;
                    {% for arg in step.args %}
                    {% if arg.type == 'variable' %} args.push_back(subst.at("{{ arg.name }}"));
                    {% elif arg.type == 'string' %} args.push_back(bdi::Term("{{ arg.value }}"));
                    {% elif arg.type == 'number' %} args.push_back(bdi::Term({{ arg.value }}));
                    {% endif %}
                    {% endfor %}
                    ctx.post_event(bdi::Event("+!", "{{ step.functor }}", args));
                }
                current_step = {{ loop.index }};
                return bdi::ExecutionStatus::RUNNING;

                {% elif step.type == 'test_goal' %}
                {
                    std::vector<bdi::Term> args;
                    {% for arg in step.args %}
                    {% if arg.type == 'variable' %} args.push_back(subst.at("{{ arg.name }}"));
                    {% elif arg.type == 'string' %} args.push_back(bdi::Term("{{ arg.value }}"));
                    {% elif arg.type == 'number' %} args.push_back(bdi::Term({{ arg.value }}));
                    {% endif %}
                    {% endfor %}
                    bdi::Literal query("{{ step.functor }}", args);
                    if (!ctx.check_belief(query)) {
                        ctx.post_event(bdi::Event("+?", "{{ step.functor }}", args));
                    }
                }
                current_step = {{ loop.index }};
                return bdi::ExecutionStatus::RUNNING;

                {% elif step.type == 'mental_update' %}
                {
                    std::vector<bdi::Term> args;
                    {% for arg in step.args %}
                    {% if arg.type == 'variable' %} args.push_back(subst.at("{{ arg.name }}"));
                    {% elif arg.type == 'string' %} args.push_back(bdi::Term("{{ arg.value }}"));
                    {% elif arg.type == 'number' %} args.push_back(bdi::Term({{ arg.value }}));
                    {% endif %}
                    {% endfor %}
                    if ("{{ step.op }}" == "+") {
                        ctx.add_belief("{{ step.functor }}", args);
                        ctx.post_event(bdi::Event("+", "{{ step.functor }}", args));
                    } else {
                        ctx.remove_belief("{{ step.functor }}", args);
                        ctx.post_event(bdi::Event("-", "{{ step.functor }}", args));
                    }
                }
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

    std::unique_ptr<bdi::Plan> clone() const override { return std::make_unique<Plan_Static_{{ plan_id }}>(*this); }
};
"""

# 4. TEMPLATE C++ PER IL MAIN MAS
cpp_main_template = """
#include <iostream>
#include <vector>
#include <unistd.h>
#include "cppLibrary/bdi_core.hpp"
#include "generated_agent_plans.cpp"

int main() {
    std::cout << "--- Avvio Sistema Multi-Agente BDI ---" << std::endl;

    std::vector<bdi::Agent*> agents;
    
    {% for agent in agents %}
    {
        bdi::Agent* a = new bdi::Agent("{{ agent.name }}");
        agents.push_back(a);
        
        // Registrazione piani per {{ agent.name }}
        {% for i in range(agent.plans|length) %}
        a->registerPlan(new Plan_Static_{{ agent.name }}_{{ i }}());
        {% endfor %}

        // Beliefs iniziali
        {% for b in agent.beliefs %}
        a->getBeliefBase().add("{{ b.functor }}", 
            { {% for arg in b.args %} "{{ arg.value }}" {{ "," if not loop.last }} {% endfor %} },
            { {% for ann in b.annotations %} "{{ ann.functor }}" {{ "," if not loop.last }} {% endfor %} }
        );
        {% endfor %}
    }
    {% endfor %}

    // Evento iniziale di esempio per il primo agente
    if (!agents.empty()) {
        agents[0]->postEvent(bdi::Event("+!", "allarme", {"mario", "stanza1"}));
    }

    for (int cycle = 1; cycle <= 10; ++cycle) {
        std::cout << "\\n--- Ciclo MAS " << cycle << " ---" << std::endl;
        for (auto agent : agents) {
            agent->reasoningCycle();
        }
        usleep(100000);
    }

    for (auto agent : agents) delete agent;
    return 0;
}
"""



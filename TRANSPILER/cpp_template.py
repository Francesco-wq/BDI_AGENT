"""
@file cpp_template.py
@brief Template Jinja2 per la generazione del codice C++.

Questo modulo contiene i template utilizzati per generare:
1. Le classi dei piani C++ (con logica di matching e backtracking).
2. Il file main.cpp per l'inizializzazione del Sistema Multi-Agente (MAS).
"""

cpp_plan_template_logic = """
{# render_literal_internal: renderizza la creazione di un termine, atomico o composto, in modo ricorsivo #}
{# argomenti passati: lit_var nome della variabile che conterrà il termine, arg termine da renderizzare #}
{% macro render_literal_internal(lit_var, arg) %}
        std::vector<bdi::Term> {{ lit_var }}_args;
        {% for sub_arg in arg.args %}
            {% set sub_var = lit_var + "_" + loop.index|string %}
            {% if sub_arg.type == 'variable' %}
                {{ lit_var }}_args.push_back(bdi::find_root(bdi::Term("{{ sub_arg.name }}", true), subst));
            {% elif sub_arg.type == 'string' %}
                {{ lit_var }}_args.push_back(bdi::Term("{{ sub_arg.value }}"));
            {% elif sub_arg.type == 'number' %}
                {{ lit_var }}_args.push_back(bdi::Term({{ sub_arg.value }}));
            {% elif sub_arg.type == 'literal' %}
                {% if sub_arg.args|length == 0 %}
                    {{ lit_var }}_args.push_back(bdi::Term("{{ sub_arg.functor }}"));
                {% else %}
                    {{ render_literal_internal(sub_var, sub_arg) }}
                    {{ lit_var }}_args.push_back(bdi::Term(bdi::Literal("{{ sub_arg.functor }}", {{ sub_var }}_args)));
                {% endif %}
            {% endif %}
        {% endfor %}
{% endmacro %}

{# render_term: renderizza la creazione di un termine, atomico o composto, in modo ricorsivo #}
{# argomenti passati: arg termine da renderizzare #}
{# nota bene: questa macro NON crea una nuova variabile, ma aggiunge il termine alla lista degli argomenti #}
{% macro render_term(arg) %}
    {% if arg.type == 'variable' %} args.push_back(bdi::find_root(bdi::Term("{{ arg.name }}", true), subst));
    {% elif arg.type == 'string' %} args.push_back(bdi::Term("{{ arg.value }}"));
    {% elif arg.type == 'number' %} args.push_back(bdi::Term({{ arg.value }}));
    {% elif arg.type == 'literal' %}
        {% if arg.args|length == 0 %}
            args.push_back(bdi::Term("{{ arg.functor }}"));
        {% else %}
            {
                {{ render_literal_internal("lit_step", arg) }}
                args.push_back(bdi::Term(bdi::Literal("{{ arg.functor }}", lit_step_args)));
            }
        {% endif %}
    {% endif %}
{% endmacro %}

{# render_term_inline: Genera il codice C++ per istanziare un termine direttamente "in riga". #}
{# Usato per creare letterali complessi dentro le chiamate, senza dichiarare variabili intermedie. #}
{% macro render_term_inline(arg) %}
    {% if arg.type == 'variable' %} bdi::Term("{{ arg.name }}", true) 
    {% elif arg.type == 'string' %} bdi::Term("{{ arg.value }}") 
    {% elif arg.type == 'number' %} bdi::Term({{ arg.value }}) 
    {% elif arg.type == 'literal' and arg.args|length == 0 %} bdi::Term("{{ arg.functor }}") 
    {% elif arg.type == 'literal' %} bdi::Term(bdi::Literal("{{ arg.functor }}", { {% for sub in arg.args %}{{ render_term_inline(sub) }}{{ "," if not loop.last }}{% endfor %} })) 
    {% else %} bdi::Term(bdi::Literal("{{ arg.functor }}", {})) 
    {% endif %}
{% endmacro %}

{# render_logic_next: Gestisce l'avanzamento nella valutazione logica (Backtracking e concatenazione). #}
{# Se siamo all'interno di un operazione AND (es. A & B), passa alla valutazione di B. #}
{# Se abbiamo finito, salva i legami delle variabili trovati e restituisce true (contesto soddisfatto). #}
{% macro render_logic_next(expr, indent) %}
    {% if expr._parent_and %}
        {{ render_logic(expr._parent_and.right, indent) }}
    {% else %}
        subst = current_subst; return true;
    {% endif %}
{% endmacro %}

{# render_logic: Il motore di valutazione del contesto (Pre-condizioni del piano). #}
{# Traduce in C++ le espressioni AgentSpeak: query alla memoria (belief_check), AND, NOT, e comparazioni (>, <, ==). #}
{# Crea cicli annidati per esplorare tutte le possibili combinazioni di variabili (Backtracking logico). #}
{% macro render_logic(expr, indent="") %}
{
    {% if expr.type == 'belief_check' %}
    bdi::Literal query_lit("{{ expr.functor }}", {
        {% for arg in expr.args %}
        {{ render_term_inline(arg) }},
        {% endfor %}
    });
    auto solutions = bb.query(query_lit, current_subst);
    for (auto& sol : solutions) {
        bdi::Substitution next_subst = sol;
        {
            bdi::Substitution current_subst = next_subst;
            {{ render_logic_next(expr, indent) }}
        }
    }
    {% elif expr.type == 'logical_and' %}
    {{ render_logic(expr.left, indent) }}
    {% elif expr.type == 'comparison' %}
    auto get_val = [&](bdi::Term t) -> bdi::Term {
        return bdi::find_root(t, current_subst);
    };
    bdi::Term left = get_val({{ render_term_inline(expr.left) }});
    bdi::Term right = get_val({{ render_term_inline(expr.right) }});
    bool ok = false;
    {% if expr.op == '>' %} ok = (left.as_double() > right.as_double());
    {% elif expr.op == '<' %} ok = (left.as_double() < right.as_double());
    {% elif expr.op == '>=' %} ok = (left.as_double() >= right.as_double());
    {% elif expr.op == '<=' %} ok = (left.as_double() <= right.as_double());
    {% elif expr.op == '==' %} ok = (left == right);
    {% elif expr.op == '\\=' or expr.op == '\\==' %} ok = (left != right);
    {% endif %}
    if (ok) {
        {{ render_logic_next(expr, indent) }}
    }
    {% elif expr.type == 'logical_not' %}
    bdi::Literal query_lit("{{ expr.expr.functor }}", {
        {% for arg in expr.expr.args %}
        {{ render_term_inline(arg) }},
        {% endfor %}
    });
    if (bb.query(query_lit, current_subst).empty()) {
        {{ render_logic_next(expr, indent) }}
    }
    {% endif %}
}
{% endmacro %}

class Plan_Static_{{ plan_id }} : public bdi::Plan {
private:
    int current_step = 0;
public:
    bool match(const bdi::Event& event, bdi::Substitution& subst) override {
        if (event.trigger_type != "{{ data.trigger.trigger_type }}") return false;
        
        bdi::Literal trigger_lit("{{ data.trigger.functor }}", {
            {% for arg in data.trigger.args %}
            {{ render_term_inline(arg) }},
            {% endfor %}
        }, {
            {% for ann in data.trigger.annotations %}
            {{ render_term_inline(ann) }},
            {% endfor %}
        });

        return trigger_lit.unify_with(event.literal, subst);
    }

    bool check_context(bdi::Substitution& subst, const bdi::BeliefBase& bb) override {
        bdi::Substitution current_subst = subst;
        
        {% if data.context.type == 'true' %}
        return true;
        {% else %}
        {{ render_logic(data.context) }}
        {% endif %}
        
        return false;
    }

    bdi::ExecutionStatus execute_step(bdi::Substitution& subst, bdi::AgentContext& ctx) override {
        switch (current_step) {
            {% for step in data.body %}
            case {{ loop.index0 }}:
            {
                std::vector<bdi::Term> args;
                {% for arg in step.args %}
                {{ render_term(arg) }}
                {% endfor %}

                {% if step.type == 'internal_action' %}
                    if ("{{ step.functor }}" == "print" || "{{ step.functor }}" == ".print") {
                        std::cout << "[" << ctx.get_agent_name() << "] ";
                        for (auto& a : args) std::cout << a.to_string() << " ";
                        std::cout << std::endl;
                    } else if ("{{ step.functor }}" == "findall" || "{{ step.functor }}" == ".findall") {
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
                        if (!ctx.execute_custom_action("{{ step.functor }}", args, subst)) {
                            return bdi::ExecutionStatus::FAILED;
                        }                    
                    }
                    current_step = {{ loop.index }};
                    return bdi::ExecutionStatus::RUNNING;

                {% elif step.type == 'achievement_goal' or step.type == 'parallel_goal' %}
                    ctx.post_event(bdi::Event("+!", "{{ step.functor }}", args));
                    current_step = {{ loop.index }};
                    return bdi::ExecutionStatus::RUNNING;

                {% elif step.type == 'test_goal' %}
                    if (!ctx.check_belief(bdi::Literal("{{ step.functor }}", args))) {
                        ctx.post_event(bdi::Event("+?", "{{ step.functor }}", args));
                    }
                    current_step = {{ loop.index }};
                    return bdi::ExecutionStatus::RUNNING;

                {% elif step.type == 'mental_update' %}
                    if ("{{ step.op }}" == "+") ctx.add_belief("{{ step.functor }}", args);
                    else ctx.remove_belief("{{ step.functor }}", args);
                    current_step = {{ loop.index }};
                    return bdi::ExecutionStatus::RUNNING;

                {% elif step.type == 'external_action' %}
                    if (!ctx.is_action_started()) {
                        ctx.act_on_environment("{{ step.functor }}", args);
                        return bdi::ExecutionStatus::RUNNING;
                    } else if (ctx.is_action_completed()) {
                        current_step = {{ loop.index }};
                        ctx.reset_action_status();
                        return bdi::ExecutionStatus::RUNNING;
                    }
                    return bdi::ExecutionStatus::RUNNING;
                {% endif %}
            }
            {% endfor %}
            case {{ data.body|length }}: return bdi::ExecutionStatus::SUCCESS;
        }
        return bdi::ExecutionStatus::SUCCESS;
    }

    std::unique_ptr<bdi::Plan> clone() const override { return std::make_unique<Plan_Static_{{ plan_id }}>(*this); }
};
"""

cpp_main_template = """
#include <iostream>
#include <vector>
#include <unistd.h>
#include "../CPP_LIB/bdi_core.hpp"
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
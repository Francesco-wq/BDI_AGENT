"""
@file cpp_template.py
@brief Template Jinja2 per la generazione di piani C++ e main.cpp.
"""

# ── Template piano ─────────────────────────────────────────────────────────────

_MACROS = r"""{%- macro render_term_inline(arg) -%}
{%- if arg.type == 'variable' -%}
bdi::Term("{{ arg.name }}", true)
{%- elif arg.type == 'string' -%}
bdi::Term("{{ arg.value }}")
{%- elif arg.type == 'number' -%}
bdi::Term({{ arg.value }})
{%- elif arg.type == 'list' -%}
bdi::Term(std::vector<bdi::Term>{ {% for e in arg.elements %}{{ render_term_inline(e) }}{{ "," if not loop.last }}{% endfor %} })
{%- elif arg.type == 'list_head_tail' -%}
bdi::Term({{ render_term_inline(arg.head) }}, {{ render_term_inline(arg.tail) }})
{%- elif arg.type == 'literal' and arg.args|length == 0 -%}
bdi::Term("{{ arg.functor }}")
{%- elif arg.type == 'literal' -%}
bdi::Term(bdi::Literal("{{ arg.functor }}", { {% for sub in arg.args %}{{ render_term_inline(sub) }}{{ "," if not loop.last }}{% endfor %} }))
{%- else -%}
bdi::Term("")
{%- endif -%}
{%- endmacro %}
{%- macro render_term_inline_eval(arg, s='subst') -%}
{%- if arg.type == 'arith_add' -%}
(bdi::find_root({{ render_term_inline_eval(arg.left, s) }}, {{ s }}).as_double() + bdi::find_root({{ render_term_inline_eval(arg.right, s) }}, {{ s }}).as_double())
{%- elif arg.type == 'arith_sub' -%}
(bdi::find_root({{ render_term_inline_eval(arg.left, s) }}, {{ s }}).as_double() - bdi::find_root({{ render_term_inline_eval(arg.right, s) }}, {{ s }}).as_double())
{%- elif arg.type == 'arith_mul' -%}
(bdi::find_root({{ render_term_inline_eval(arg.left, s) }}, {{ s }}).as_double() * bdi::find_root({{ render_term_inline_eval(arg.right, s) }}, {{ s }}).as_double())
{%- elif arg.type == 'arith_div' -%}
(bdi::find_root({{ render_term_inline_eval(arg.left, s) }}, {{ s }}).as_double() / bdi::find_root({{ render_term_inline_eval(arg.right, s) }}, {{ s }}).as_double())
{%- elif arg.type == 'arith_neg' -%}
(-bdi::find_root({{ render_term_inline_eval(arg.operand, s) }}, {{ s }}).as_double())
{%- else -%}
bdi::find_root({{ render_term_inline(arg) }}, {{ s }})
{%- endif -%}
{%- endmacro %}
{%- macro render_literal_internal(lit_var, arg) -%}
{%- if arg.type == 'list' -%}
{%- set elems_var = lit_var ~ "_elems" -%}
std::vector<bdi::Term> {{ elems_var }};
{%- for e in arg.elements -%}
{{ elems_var }}.push_back({{ render_term_inline(e) }});
{%- endfor -%}
{{ lit_var }}_args.push_back(bdi::Term({{ elems_var }}));
{%- elif arg.type == 'list_head_tail' -%}
{{ lit_var }}_args.push_back(bdi::Term({{ render_term_inline(arg.head) }}, {{ render_term_inline(arg.tail) }}));
{%- elif arg.type in ('arith_add', 'arith_sub', 'arith_mul', 'arith_div', 'arith_neg') -%}
{{ lit_var }}_args.push_back(bdi::Term({{ render_term_inline_eval(arg) }}));
{%- else -%}
{%- for sub_arg in arg.args -%}
{%- set sub_var = lit_var ~ "_" ~ loop.index -%}
{%- if sub_arg.type == 'variable' -%}
{{ lit_var }}_args.push_back(bdi::find_root(bdi::Term("{{ sub_arg.name }}", true), subst));
{%- elif sub_arg.type == 'string' -%}
{{ lit_var }}_args.push_back(bdi::Term("{{ sub_arg.value }}"));
{%- elif sub_arg.type == 'number' -%}
{{ lit_var }}_args.push_back(bdi::Term({{ sub_arg.value }}));
{%- elif sub_arg.type == 'list' -%}
{
    std::vector<bdi::Term> {{ sub_var }}_elems;
    {%- for e in sub_arg.elements %}
    {{ sub_var }}_elems.push_back({{ render_term_inline(e) }});
    {%- endfor %}
    {{ lit_var }}_args.push_back(bdi::Term({{ sub_var }}_elems));
}
{%- elif sub_arg.type == 'list_head_tail' -%}
{{ lit_var }}_args.push_back(bdi::Term({{ render_term_inline(sub_arg.head) }}, {{ render_term_inline(sub_arg.tail) }}));
{%- elif sub_arg.type == 'literal' -%}
{%- if sub_arg.args|length == 0 -%}
{{ lit_var }}_args.push_back(bdi::Term("{{ sub_arg.functor }}"));
{%- else -%}
{
    std::vector<bdi::Term> {{ sub_var }}_args;
    {{ render_literal_internal(sub_var, sub_arg) }}
    {{ lit_var }}_args.push_back(bdi::Term(bdi::Literal("{{ sub_arg.functor }}", {{ sub_var }}_args)));
}
{%- endif -%}
{%- endif -%}
{%- endfor -%}
{%- endif -%}
{%- endmacro %}
{%- macro render_term(arg) -%}
{%- if arg.type == 'variable' -%}
args.push_back(bdi::find_root(bdi::Term("{{ arg.name }}", true), subst));
{%- elif arg.type == 'string' -%}
args.push_back(bdi::Term("{{ arg.value }}"));
{%- elif arg.type == 'number' -%}
args.push_back(bdi::Term({{ arg.value }}));
{%- elif arg.type == 'list' -%}
{
    std::vector<bdi::Term> _list_elems;
    {%- for e in arg.elements %}
    _list_elems.push_back({{ render_term_inline(e) }});
    {%- endfor %}
    args.push_back(bdi::Term(_list_elems));
}
{%- elif arg.type == 'list_head_tail' -%}
args.push_back(bdi::Term({{ render_term_inline(arg.head) }}, {{ render_term_inline(arg.tail) }}));
{%- elif arg.type in ('arith_add', 'arith_sub', 'arith_mul', 'arith_div', 'arith_neg') -%}
args.push_back(bdi::Term({{ render_term_inline_eval(arg) }}));
{%- elif arg.type == 'literal' -%}
{%- if arg.args|length == 0 -%}
args.push_back(bdi::Term("{{ arg.functor }}"));
{%- else -%}
{
    std::vector<bdi::Term> lit_step_args;
    {{ render_literal_internal("lit_step", arg) }}
    args.push_back(bdi::Term(bdi::Literal("{{ arg.functor }}", lit_step_args)));
}
{%- endif -%}
{%- endif -%}
{%- endmacro %}
{%- macro render_logic_next(expr) -%}
{%- if expr._parent_and -%}
{{ render_logic(expr._parent_and.right) }}
{%- else -%}
subst = current_subst; return true;
{%- endif -%}
{%- endmacro %}

{%- macro render_logic(expr) -%}
{
{%- if expr.type == 'belief_check' %}
    bdi::Literal query_lit("{{ expr.functor }}", {
        {%- for arg in expr.args %}
        {{ render_term_inline(arg) }},
        {%- endfor %}
    });
    for (auto& sol : bb.query(query_lit, current_subst)) {
        bdi::Substitution current_subst = sol;
        {{ render_logic_next(expr) }}
    }
{%- elif expr.type == 'logical_and' %}
    {{ render_logic(expr.left) }}
{%- elif expr.type == 'logical_or' %}
    {
        bdi::Substitution or_base = current_subst;
        { bdi::Substitution current_subst = or_base; {{ render_logic(expr.left) }} }
        { bdi::Substitution current_subst = or_base; {{ render_logic(expr.right) }} }
    }
{%- elif expr.type == 'comparison' %}
    {
        bdi::Term left  = {{ render_term_inline_eval(expr.left, 'current_subst') }};
        bdi::Term right = {{ render_term_inline_eval(expr.right, 'current_subst') }};
        bool ok = false;
        {%- if expr.op == '>' %} ok = left.as_double() > right.as_double();
        {%- elif expr.op == '<' %} ok = left.as_double() < right.as_double();
        {%- elif expr.op == '>=' %} ok = left.as_double() >= right.as_double();
        {%- elif expr.op == '<=' %} ok = left.as_double() <= right.as_double();
        {%- elif expr.op == '==' %} ok = left == right;
        {%- elif expr.op == '\\=' or expr.op == '\\==' %} ok = left != right;
        {%- endif %}
        if (ok) { {{ render_logic_next(expr) }} }
    }
{%- elif expr.type == 'logical_not' %}
    if (bb.query(bdi::Literal("{{ expr.expr.functor }}", {
        {%- for arg in expr.expr.args %}
        {{ render_term_inline(arg) }},
        {%- endfor %}
    }), current_subst).empty()) {
        {{ render_logic_next(expr) }}
    }
{%- endif %}
}
{%- endmacro -%}"""

cpp_plan_template_logic = _MACROS + r"""
class Plan_Static_{{ plan_id }} : public bdi::Plan {
private:
    int current_step = 0;

public:
    bool match(const bdi::Event& event, bdi::Substitution& subst) override {
        if (event.trigger_type != "{{ data.trigger.trigger_type }}") return false;
        return bdi::Literal("{{ data.trigger.functor }}", {
            {%- for arg in data.trigger.args %}
            {{ render_term_inline(arg) }},
            {%- endfor %}
        }, {
            {%- for ann in data.trigger.annotations %}
            {{ render_term_inline(ann) }},
            {%- endfor %}
        }).unify_with(event.literal, subst);
    }

    bool check_context(bdi::Substitution& subst, const bdi::BeliefBase& bb) override {
        bdi::Substitution current_subst = subst;
        {%- if data.context.type == 'true' %}
        return true;
        {%- else %}
        {{ render_logic(data.context) }}
        return false;
        {%- endif %}
    }

    bdi::ExecutionStatus execute_step(bdi::Substitution& subst, bdi::AgentContext& ctx) override {
        switch (current_step) {
        {%- for step in data.body %}
            case {{ loop.index0 }}: {
                std::vector<bdi::Term> args;
                {%- for arg in step.args %}
                {{ render_term(arg) }}
                {%- endfor %}

                {%- if step.type == 'internal_action' %}
                if (!bdi::execute_internal_action("{{ step.functor }}", args, subst, ctx))
                    return bdi::ExecutionStatus::FAILED;
                current_step = {{ loop.index }};
                return bdi::ExecutionStatus::RUNNING;

                {%- elif step.type == 'achievement_goal' or step.type == 'parallel_goal' %}
                ctx.post_event(bdi::Event("+!", "{{ step.functor }}", args));
                current_step = {{ loop.index }};
                return bdi::ExecutionStatus::RUNNING;

                {%- elif step.type == 'test_goal' %}
                if (!ctx.check_belief(bdi::Literal("{{ step.functor }}", args)))
                    ctx.post_event(bdi::Event("+?", "{{ step.functor }}", args));
                current_step = {{ loop.index }};
                return bdi::ExecutionStatus::RUNNING;

                {%- elif step.type == 'mental_update' %}
                if ("{{ step.op }}" == "+") ctx.add_belief("{{ step.functor }}", args);
                else ctx.remove_belief("{{ step.functor }}", args);
                current_step = {{ loop.index }};
                return bdi::ExecutionStatus::RUNNING;

                {%- elif step.type == 'external_action' %}
                if (!ctx.is_action_started()) {
                    ctx.act_on_environment("{{ step.functor }}", args);
                    return bdi::ExecutionStatus::RUNNING;
                }
                if (ctx.is_action_completed()) {
                    current_step = {{ loop.index }};
                    ctx.reset_action_status();
                    return bdi::ExecutionStatus::RUNNING;
                }
                return bdi::ExecutionStatus::RUNNING;
                {%- endif %}
            }
        {%- endfor %}
            default: return bdi::ExecutionStatus::SUCCESS;
        }
    }

    std::unique_ptr<bdi::Plan> clone() const override {
        return std::make_unique<Plan_Static_{{ plan_id }}>(*this);
    }
};
"""

# ── Template main ──────────────────────────────────────────────────────────────

cpp_main_template = r"""
#include <iostream>
#include <vector>
#include <unistd.h>
#include "../CPP_LIB/bdi_core.hpp"
#include "generated_agent_plans.cpp"

{%- macro render_belief_arg(arg) -%}
{%- if arg.type == 'variable' -%}
bdi::Term("{{ arg.name }}", true)
{%- elif arg.type == 'string' -%}
bdi::Term("{{ arg.value }}")
{%- elif arg.type == 'number' -%}
bdi::Term({{ arg.value }})
{%- elif arg.type == 'list' -%}
bdi::Term(std::vector<bdi::Term>{ {% for e in arg.elements %}{{ render_belief_arg(e) }}{{ "," if not loop.last }}{% endfor %} })
{%- elif arg.type == 'literal' and arg.args|length == 0 -%}
bdi::Term("{{ arg.functor }}")
{%- elif arg.type == 'literal' -%}
bdi::Term(bdi::Literal("{{ arg.functor }}", { {% for sub in arg.args %}{{ render_belief_arg(sub) }}{{ "," if not loop.last }}{% endfor %} }))
{%- else -%}
bdi::Term("{{ arg.functor if arg.functor is defined else '' }}")
{%- endif -%}
{%- endmacro %}

int main() {
    std::cout << "--- Avvio Sistema Multi-Agente BDI ---" << std::endl;
    std::vector<bdi::Agent*> agents;

    {%- for agent in agents %}
    {
        bdi::Agent* a = new bdi::Agent("{{ agent.name }}");
        agents.push_back(a);

        {%- for i in range(agent.plans|length) %}
        a->registerPlan(new Plan_Static_{{ agent.name }}_{{ i }}());
        {%- endfor %}

        {%- for b in agent.beliefs %}
        a->getBeliefBase().add(
            "{{ b.functor }}",
            { {% for arg in b.args %}{{ render_belief_arg(arg) }}{{ "," if not loop.last }}{% endfor %} },
            { {% for ann in b.annotations %}{{ render_belief_arg(ann) }}{{ "," if not loop.last }}{% endfor %} }
        );
        {%- endfor %}
    }
    {%- endfor %}

    if (!agents.empty())
        agents[0]->postEvent(bdi::Event("+!", "start", {}));

    for (int cycle = 1; cycle <= 50; ++cycle) {
        std::cout << "\n--- Ciclo MAS " << cycle << " ---" << std::endl;
        for (auto* agent : agents)
            agent->reasoningCycle();
        usleep(100000);
    }

    for (auto* agent : agents) delete agent;
    return 0;
}
"""

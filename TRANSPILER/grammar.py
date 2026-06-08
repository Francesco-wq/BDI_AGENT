"""
@file grammar.py
@brief Grammatica EBNF AgentSpeak per il parser Lark.
"""

agentspeak_grammar = r"""
    ?start: source

    // ── Top-level ────────────────────────────────────────────────────────────
    source: (plan | belief)*

    belief: literal "."

    plan: trigger ":" context _LARROW body "."
    _LARROW.2: "<-"

    // ── Trigger e letterali ──────────────────────────────────────────────────
    trigger: TRIGGER_TYPE literal
    TRIGGER_TYPE: "+!" | "-!" | "+?" | "-?" | "+" | "-"

    literal: functor ["(" argument ("," argument)* ")"] [annotations]
    annotations: "[" literal ("," literal)* "]"
    functor: CNAME

    // ── Contesto (precondizioni) ─────────────────────────────────────────────
    context: logical_expr
           | "vero" -> true_context
           | "true" -> true_context

    ?logical_expr: logical_conjunction
                 | logical_expr "|" logical_conjunction -> logical_or

    ?logical_conjunction: logical_negation
                        | logical_conjunction "&" logical_negation -> logical_and

    ?logical_negation: "not" logical_negation -> logical_not
                     | primary_expr

    ?primary_expr: literal -> belief_check
                 | comparison
                 | "(" logical_expr ")"

    comparison: context_term COMPARE_OP context_term
    COMPARE_OP: ">=" | "<=" | "==" | "\\==" | "\\=" | ">" | "<"

    ?context_term: VARIABLE -> var
                 | literal
                 | list_expr
                 | NUMBER -> num_const

    // ── Corpo del piano ───────────────────────────────────────────────────────
    body: step (";" step)*

    ?step: parallel_goal
         | achievement_goal
         | test_goal
         | mental_update
         | internal_action
         | external_action

    parallel_goal:    "!!" functor ["(" argument ("," argument)* ")"]
    achievement_goal: "!"  functor ["(" argument ("," argument)* ")"]
    test_goal:        "?"  functor ["(" argument ("," argument)* ")"]
    mental_update:    MENTAL_OP functor ["(" argument ("," argument)* ")"]
    MENTAL_OP: "+" | "-"

    internal_action: "." functor ["(" argument ("," argument)* ")"]
    external_action:      functor ["(" argument ("," argument)* ")"]

    // ── Termini e espressioni ─────────────────────────────────────────────────
    ?argument: arith_expr

    ?arith_expr: arith_term
               | arith_expr "+" arith_term -> arith_add
               | arith_expr "-" arith_term -> arith_sub

    ?arith_term: arith_factor
               | arith_term "*" arith_factor -> arith_mul
               | arith_term "/" arith_factor -> arith_div

    ?arith_factor: "-" arith_factor -> arith_neg
                 | arith_atom

    ?arith_atom: VARIABLE -> var
               | literal
               | list_expr
               | ESCAPED_STRING -> string_const
               | NUMBER -> num_const

    list_expr: "[" [list_contents] "]"
    ?list_contents: argument ("," argument)*
                  | argument "|" argument -> list_head_tail

    // ── Token ────────────────────────────────────────────────────────────────
    VARIABLE.2: /[A-Z_][a-zA-Z0-9_]*/

    %import common.CNAME
    %import common.ESCAPED_STRING
    %import common.NUMBER
    %import common.WS
    %import common.CPP_COMMENT
    %ignore WS
    %ignore CPP_COMMENT
"""

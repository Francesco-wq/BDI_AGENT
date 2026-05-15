"""
@file grammar.py
@brief Definizione della grammatica AgentSpeak (EBNF).

Questo modulo definisce la sintassi formale del linguaggio AgentSpeak utilizzato
per programmare gli agenti. La grammatica è scritta in formato EBNF per essere
elaborata dalla libreria Lark.

Caratteristiche supportate:
- Piani con trigger (+!, +?, +, -, ecc.)
- Contesti logici complessi (AND, OR, NOT, confronti)
- Azioni interne (.print, .findall) e azioni esterne verso l'ambiente.
- Gestione delle annotazioni nei letterali.
"""

agentspeak_grammar = """

    ?start: source
    source: (plan | belief)*
    
    belief: literal "."
    
    plan: trigger ":" context "<-" body "."
    
    trigger: TRIGGER_TYPE literal
    TRIGGER_TYPE: "+" | "-" | "+!" | "-!" | "+?" | "-?"
    
    literal: functor ["(" argument ("," argument)* ")"] [annotations]
    annotations: "[" literal ("," literal)* "]"
    
    context: logical_expr | "vero" -> true_context
    ?logical_expr: logical_conjunction
                | logical_expr "|" logical_conjunction -> logical_or
    
    ?logical_conjunction: logical_negation
                       | logical_conjunction "&" logical_negation -> logical_and
    
    ?logical_negation: "not" logical_negation -> logical_not
                    | primary_expr
    
    ?primary_expr: literal -> belief_check
                | comparison
                | "(" logical_expr ")"
    
    comparison: argument COMPARE_OP argument
    COMPARE_OP: ">" | "<" | ">=" | "<=" | "==" | "\\="

              
    body: step (";" step)*
    ?step: achievement_goal | test_goal | mental_update | internal_action | external_action
    
    achievement_goal: "!" functor ["(" argument ("," argument)* ")"]
    test_goal: "?" functor ["(" argument ("," argument)* ")"]
    mental_update: MENTAL_OP functor ["(" argument ("," argument)* ")"]
    MENTAL_OP: "+" | "-"
    
    internal_action: "." functor ["(" argument ("," argument)* ")"]
    external_action: functor ["(" argument ("," argument)* ")"]
    
    functor: CNAME
    ?argument: literal
             | VARIABLE -> var
             | ESCAPED_STRING -> string_const
             | NUMBER        -> num_const
             
    VARIABLE: /[A-Z_][a-zA-Z0-9_]*/
    
    %import common.CNAME
    %import common.ESCAPED_STRING
    %import common.NUMBER
    %import common.WS
    %ignore WS
"""




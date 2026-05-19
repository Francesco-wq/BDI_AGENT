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
    
    plan: trigger ":" context _LARROW body "."
    _LARROW.2: "<-"
    
    trigger: TRIGGER_TYPE literal
    TRIGGER_TYPE: "+!" | "-!" | "+?" | "-?" | "+" | "-"
    
    literal: functor ["(" argument ("," argument)* ")"] [annotations]
    annotations: "[" literal ("," literal)* "]"
    
    context: logical_expr | "vero" -> true_context | "true" -> true_context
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
    COMPARE_OP: ">=" | "<=" | "==" | "\\==" | "\\=" | ">" | "<"

              
    body: step (";" step)*
    ?step: parallel_goal | achievement_goal | test_goal | mental_update | internal_action | external_action
    
    parallel_goal: "!!" functor ["(" argument ("," argument)* ")"]
    achievement_goal: "!" functor ["(" argument ("," argument)* ")"]
    test_goal: "?" functor ["(" argument ("," argument)* ")"]
    mental_update: MENTAL_OP functor ["(" argument ("," argument)* ")"]
    MENTAL_OP: "+" | "-"
    
    internal_action: "." functor ["(" argument ("," argument)* ")"]
    external_action: functor ["(" argument ("," argument)* ")"]
    
    functor: CNAME
    ?argument: VARIABLE -> var
             | literal
             | list_expr
             | ESCAPED_STRING -> string_const
             | NUMBER        -> num_const

    list_expr: "[" [list_contents] "]"
    ?list_contents: argument ("," argument)*
                  | argument "|" argument -> list_head_tail
             
    VARIABLE.2: /[A-Z_][a-zA-Z0-9_]*/
    
    %import common.CNAME
    %import common.ESCAPED_STRING
    %import common.NUMBER
    %import common.WS
    %import common.CPP_COMMENT
    %ignore WS
    %ignore CPP_COMMENT
"""

# common.CNAME: insegna al sistema a definire cos'è un nome comune in Informatica
# common.ESCAPED_STRING: insegna al sistema a definire cos'è una stringa in Informatica
# common.NUMBER: insegna al sistema a definire cos'è un numero in Informatica
# common.WS: insegna al sistema a definire cos'è uno spazio bianco in Informatica
# common.CPP_COMMENT: insegna al sistema a definire cos'è un commento in Informatica
# ignore WS: dice al sistema di ignorare gli spazi bianchi
# ignore CPP_COMMENT: dice al sistema di ignorare i commenti
agentspeak_grammar = """
    ?start: source
    source: (plan | belief)*
    belief: functor ["(" argument ("," argument)* ")"] "."
    plan: trigger ":" context "<-" body "."
    trigger: TRIGGER_TYPE functor "(" argument ("," argument)* ")"
    TRIGGER_TYPE: "+" | "-" | "+!" | "-!"
    context: expression
    ?expression: functor ["(" argument ("," argument)* ")"]  -> belief_check
              | "vero"                                   -> true_context
    body: step (";" step)*
    ?step: internal_action | external_action
    internal_action: "." functor ["(" argument ("," argument)* ")"]
    external_action: functor ["(" argument ("," argument)* ")"]
    functor: CNAME
    ?argument: VARIABLE -> var
             | ESCAPED_STRING -> string_const
             | NUMBER        -> num_const
    VARIABLE: /[A-Z_][a-zA-Z0-9_]*/
    %import common.CNAME
    %import common.ESCAPED_STRING
    %import common.NUMBER
    %import common.WS
    %ignore WS
"""

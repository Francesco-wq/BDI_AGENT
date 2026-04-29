match_fact(Tipo, ID, Agente, Nome, Args, AnnCercate) :-
    fact(Tipo, ID, Agente, Nome, Args, AnnReali, Rule),
    subset(AnnCercate, AnnReali),
    call(Rule).
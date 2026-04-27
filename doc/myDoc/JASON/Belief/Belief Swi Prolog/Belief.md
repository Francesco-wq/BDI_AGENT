
Ogni belief da c++ -> prolog verrà tradotto nel seguente modo.

belief(id, predicato(termini))
ann(id, nomeannotazione)
ann(id, nomeannotazione)

così facendo poi si andrà a verificare se il beleif è presente o meno in questo modo.
beleif(ID, nomedelbeleif(termini)), ann(annotazioni)

Come lo posso valutare????
Faccio parsare prima al compilatore e poi lo passo a PlQuery per vedere il risultato che si ottiene (può essere un buona idea penso)
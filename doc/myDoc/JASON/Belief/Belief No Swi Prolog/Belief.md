I belief sono le credenze che ha un'agente e sulle quali esso compie le varie decisione e scelte in quanto piano e in quanto anche alla validazione di altri belief.
I belief si definiscono nel seguente modo

---

+beliefProva(x, y)[A, V]

---

Più precisamente un belief è strutturato nel seguente modo:

---

predicato(termini)[annotazione1, annotazione2].

---

Il belief presentato ha sia la parte riguardante i termini che la parte riguardante le annotazioni.

---
### Termini

---

Un belief può avere un numero indefinito di termini e questi possono essere di questi tipi:
+ Strutture: beliefProva(a(X, Y))
+ Liste: beliefProva([X, Y])
+ Variabil: beliefProva(X, Y)
+ Numeri: beliefProva(12, 23)
+ Stringhe: beliefProva("12", "12")
+ Double o numeri a virgola mobile: beliefProva(12.23, 12.1)

#### Match Dei Termini
Questa parte serve sopratutto per definire il comportamento del match del belief nel caso di criteri di vari piani o di validazione di altri belief presenti all'interno dell'agente, che come si vedrà di seguito, potrebbero contenere una lista di regole.
Il match dei Termini dei belief è molto rigido: 

beliefProva("aa", "bb")

Matcha con i seguenti belief
+ beliefProva(X, Y)
+ beliefProva(X, "bb")
+ beliefProva(_, _)
+ beliefProva("aa", Y)
Come si sarà notato dall'elenco qui presente i belief machano solo se hanno variabili al posto del valore, wildcard (o termini anonimi) o se hanno il valore che corrisponde esattamente a un dei belief presenti all'interno dell'agente

---
### Annotazioni

---

Le annotazioni presentano strutture simili a quelle dei termini.
Le due grandi differenze sono: 
+ La struttura sintattica, difatti le annotazioni sono scritte dopo le parentesi quadre dei termini
+ Il modo in cui vengono valutati e machati
Difatti le annotazioni sono contate come un insieme di metadati aggiuntivo presenti per il belief.
Questo vuol dire che possibili ripetizioni della stessa annotazione in un belief viene comunque contata come una e una sola e che inoltre per far si che il mach vada a buon fine non è necessario che le annotazioni di due belief siano nello stesso ordine, l'importante è che siano compatibili.
Inoltre un belief con meno annotazioni di altri può machare comunque con belief con lo stesso predicato ma con più annotazioni l'importatne e che presenti le annotazioni del belief che si sta controllando.
ES:
Per il seguente belief: prova()[1, 2, "A"] i seguenti belief machan:
+ prova()[1, 1, 2, ,2, 2, "A"]
+ prova()[2, "A", 1]
+ prova()[1, 2, 3, 4, 5, 6, 7 ,8, "A", "B", "C"]

---
### RULE

---

Quest'ulima sezione rappresenta uno dei punti più difficili da implementare dei belief.
Difatti essi possono dipendere logicalmente da altri belief presenti nell'agente.
ES:
+ beliefProva :- a(X) & X < 10
+ beliefProva(X, Y) :- b(X) & c(Y, Y) &  Y = 20

In questi casi beliefProva dipende da altri belief o da altre condizioni che devono essere valutati per poter stabilirne la validità.

---
[Implementazione Belief]
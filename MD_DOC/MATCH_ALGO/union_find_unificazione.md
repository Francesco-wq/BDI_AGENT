# Unificazione con Union-Find (struttura Union-Find / Disjoint Set)

## Idea di base

Invece di costruire esplicitamente una sostituzione `{ X → t }`,
si raggruppano i termini **equivalenti** in classi di equivalenza
usando una struttura **Union-Find** (detta anche Disjoint Set Union, DSU).

Ogni nodo della struttura rappresenta un termine (o sottotimine).
L'unificazione di `s` e `t` diventa: **unisci la classe di s con quella di t**,
controllando la coerenza strutturale.

---

## Strutture dati

```
Nodo ::= {
    id       : intero unico per ogni termine/sottotimine
    simbolo  : funzione/costante/variabile
    figli    : lista di Nodo          // vuota per variabili e costanti
    parent   : Nodo                   // punta al rappresentante della classe (Union-Find)
    rank     : intero                 // usato per union by rank
}

UnionFind ::= insieme di Nodi con operazioni FIND e UNION
```

---

## Operazioni Union-Find

### `FIND(n)` — trova il rappresentante della classe (con path compression)

```
funzione FIND(n):
    se n.parent ≠ n allora
        n.parent ← FIND(n.parent)    // path compression: appiattisce il cammino
    restituisce n.parent
```

### `UNION(n1, n2)` — unisce le due classi (union by rank)

```
funzione UNION(n1, n2):
    r1 ← FIND(n1)
    r2 ← FIND(n2)

    se r1 == r2 allora
        restituisce    // già nella stessa classe

    // unione per rango: l'albero più basso diventa figlio di quello più alto
    se r1.rank < r2.rank allora
        r1.parent ← r2
    altrimenti se r1.rank > r2.rank allora
        r2.parent ← r1
    altrimenti
        r2.parent ← r1
        r1.rank   ← r1.rank + 1
```

---

## Funzione principale: `UNIFY(s, t)`

```
funzione UNIFY(s, t):
    // costruisce i nodi per s e t (se non esistono già)
    ns ← CREA_NODO(s)
    nt ← CREA_NODO(t)

    ritorna UNIFICA_NODI(ns, nt)
```

---

## Funzione `UNIFICA_NODI(n1, n2)`

```
funzione UNIFICA_NODI(n1, n2):
    r1 ← FIND(n1)     // rappresentante della classe di n1
    r2 ← FIND(n2)     // rappresentante della classe di n2

    // ── già nella stessa classe ───────────────────────────────────
    se r1 == r2 allora
        restituisce SUCCESSO       // DELETE: nulla da fare

    // ── uno dei due è variabile ───────────────────────────────────
    se r1 è Variabile allora
        UNION(r1, r2)              // ELIMINATE: lega la variabile alla classe
        restituisce SUCCESSO

    se r2 è Variabile allora
        UNION(r2, r1)              // ORIENT + ELIMINATE
        restituisce SUCCESSO

    // ── entrambi sono termini composti o costanti ─────────────────
    se r1.simbolo ≠ r2.simbolo  oppure
       |r1.figli| ≠ |r2.figli|  allora
        restituisce FAIL           // CONFLICT: simboli/arità diversi

    // ── DECOMPOSE: unifica i figli ricorsivamente ─────────────────
    UNION(r1, r2)                  // unisci prima le classi...

    per i da 0 a |r1.figli| - 1:
        risultato ← UNIFICA_NODI(r1.figli[i], r2.figli[i])
        se risultato == FAIL allora
            restituisce FAIL

    restituisce SUCCESSO
```

> **Nota:** la `UNION` viene eseguita *prima* della ricorsione sui figli.
> Questo è essenziale per gestire correttamente i **termini ciclici**
> (es. strutture infinite): se durante la ricorsione si incontra di nuovo
> la stessa coppia, `FIND` restituirà lo stesso rappresentante e si uscirà
> subito (caso `r1 == r2`), evitando il loop infinito.

---

## Occur Check (versione esplicita, se richiesta)

La struttura Union-Find di per sé **non esegue** l'occur check
(e unifica anche termini ciclici/infiniti, come fa Prolog senza occur check).

Per aggiungere l'occur check esplicito:

```
funzione OCCUR_CHECK(X, t):
    // visita tutti i nodi raggiungibili da t
    visitati ← insieme vuoto
    coda     ← [ FIND(t) ]

    mentre coda non è vuota:
        n ← estrai da coda
        se n ∈ visitati allora continua
        aggiungi n a visitati

        se FIND(n) == FIND(X) allora
            restituisce VERO       // X occorre in t: FAIL

        per ogni figlio c di n:
            aggiungi FIND(c) a coda

    restituisce FALSO

// Da chiamare nella UNIFICA_NODI prima di UNION(r1, r2),
// nel caso in cui r1 sia Variabile:

    se r1 è Variabile allora
        se OCCUR_CHECK(r1, r2) allora
            restituisce FAIL
        UNION(r1, r2)
        restituisce SUCCESSO
```

---

## Lettura del MGU dopo l'unificazione

Una volta completata l'unificazione, per leggere la sostituzione si
percorre la struttura Union-Find:

```
funzione LEGGI_MGU(variabili):
    σ ← {}
    per ogni variabile X in variabili:
        r ← FIND(X)
        se r ≠ X allora            // X è legata a qualcosa
            σ ← σ ∪ { X → RICOSTRUISCI(r) }
    restituisce σ

funzione RICOSTRUISCI(n):
    r ← FIND(n)
    se r è Variabile allora
        restituisce r
    se r è Costante allora
        restituisce r.simbolo
    // termine composto
    figli_ricostruiti ← [ RICOSTRUISCI(c) per ogni c in r.figli ]
    restituisce r.simbolo( figli_ricostruiti )
```

---

## Esempio di esecuzione

Unificare `f(X, g(Y))` con `f(a, g(b))`:

```
Nodi creati:
  n1 = f(n3, n5)    n2 = f(n4, n6)
  n3 = X            n4 = a
  n5 = g(n7)        n6 = g(n8)
  n7 = Y            n8 = b

UNIFICA_NODI(n1, n2):
  FIND(n1)=n1, FIND(n2)=n2
  stesso simbolo f, arità 2
  UNION(n1, n2)  →  classe {n1, n2}

  i=0: UNIFICA_NODI(n3, n4)   →   X ≐ a
    FIND(n3)=n3 (Variabile X)
    UNION(n3, n4)  →  classe {n3=X, n4=a}
    SUCCESSO

  i=1: UNIFICA_NODI(n5, n6)   →   g(Y) ≐ g(b)
    stesso simbolo g, arità 1
    UNION(n5, n6)  →  classe {n5, n6}

    i=0: UNIFICA_NODI(n7, n8)   →   Y ≐ b
      FIND(n7)=n7 (Variabile Y)
      UNION(n7, n8)  →  classe {n7=Y, n8=b}
      SUCCESSO

LEGGI_MGU({X, Y}):
  FIND(X) = FIND(n3) = n4 = a  →  X → a
  FIND(Y) = FIND(n7) = n8 = b  →  Y → b

Risultato: σ = { X → a, Y → b }   ✓
```

---

## Complessità

| Aspetto | Complessità |
|---------|-------------|
| `FIND` con path compression | **O(α(n))** ammortizzato |
| `UNION` con union by rank | **O(α(n))** ammortizzato |
| Unificazione di due termini di taglia n | **O(n · α(n))** |
| Spazio | **O(n)** |

> `α(n)` = inversa di Ackermann: costante nella pratica.
> Questa è la stessa complessità di Martelli-Montanari, ma con
> **costanti più piccole** in pratica, grazie all'assenza di ricopiatura
> dei termini e alla condivisione strutturale dei nodi.

---

## Confronto con gli altri algoritmi

| | Robinson | Martelli-Montanari | Union-Find |
|--|--|--|--|
| **Struttura centrale** | Sostituzione + ricorsione | Insieme di equazioni | Foresta di classi equivalenti |
| **Complessità tempo** | O(2ⁿ) worst case | O(n · α(n)) | O(n · α(n)) |
| **Occur check** | Esplicito ad ogni passo | Regola CHECK | Opzionale / separato |
| **Termini ciclici** | Non gestiti | Non gestiti | Gestibili nativamente |
| **Condivisione strutturale** | No | No | **Sì** (DAG / grafi) |
| **Uso tipico** | Didattico | Theorem prover, Prolog | Type inference (ML, Haskell) |

> L'approccio Union-Find è alla base degli algoritmi di **type inference**
> di linguaggi come OCaml e Haskell, dove l'unificazione di tipi avviene
> su grafi con nodi condivisi (DAG), non su alberi puri.

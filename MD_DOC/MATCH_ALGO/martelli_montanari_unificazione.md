# Algoritmo di Martelli-Montanari (1982)

## Unificazione basata su riscrittura di insiemi

### Strutture dati

```
Termine ::= Variabile
          | Costante
          | f(Termine_1, ..., Termine_n)   // termine composto

Equazione  ::= s ≐ t                        // coppia di termini da unificare
Problema   ::= insieme di Equazioni { e_1, e_2, ..., e_k }
Sostituzione ::= { X_1 → t_1, ..., X_n → t_n }
```

---

## Funzione principale: `UNIFY(s, t)`

```
funzione UNIFY(s, t):
    P ← { s ≐ t }       // problema iniziale: un'unica equazione
    σ ← {}               // sostituzione accumulata (MGU)

    ritorna RISOLVI(P, σ)
```

---

## Funzione `RISOLVI(P, σ)`

```
funzione RISOLVI(P, σ):
    mentre P non è vuoto:
        scegli un'equazione (s ≐ t) da P
        rimuovi (s ≐ t) da P

        // ── REGOLA 1: DELETE ──────────────────────────────────────
        se s == t allora
            continua    // equazione banale, scarta

        // ── REGOLA 2: DECOMPOSE ───────────────────────────────────
        altrimenti se s = f(s_1,...,s_n)
                  e t = f(t_1,...,t_n)  // stesso simbolo, stessa arità
        allora
            P ← P ∪ { s_1 ≐ t_1, s_2 ≐ t_2, ..., s_n ≐ t_n }

        // ── REGOLA 3: CONFLICT ────────────────────────────────────
        altrimenti se s = f(s_1,...,s_n)
                  e t = g(t_1,...,t_m)
                  con f ≠ g oppure n ≠ m
        allora
            restituisce FAIL

        // ── REGOLA 4: ORIENT ──────────────────────────────────────
        altrimenti se s non è una Variabile
                  e t è una Variabile
        allora
            P ← P ∪ { t ≐ s }    // metti la variabile a sinistra

        // ── REGOLA 5: CHECK ───────────────────────────────────────
        altrimenti se s è una Variabile X
                  e X occorre in t  (con s ≠ t)
        allora
            restituisce FAIL       // occur check: struttura ciclica

        // ── REGOLA 6: ELIMINATE ───────────────────────────────────
        altrimenti   // s = X (variabile), X non occorre in t
            σ  ← σ ∪ { X → t }
            P  ← SOSTITUISCI(X, t, P)   // propaga in tutto il problema
            // (σ già costruito, non riscrive i termini già legati)

    restituisce σ   // MGU trovato
```

---

## Funzioni ausiliarie

### `SOSTITUISCI(X, t, P)` — applica `{X→t}` a ogni equazione in P

```
funzione SOSTITUISCI(X, t, P):
    P' ← {}
    per ogni (s ≐ u) in P:
        s' ← RIMPIAZZA(X, t, s)
        u' ← RIMPIAZZA(X, t, u)
        P' ← P' ∪ { s' ≐ u' }
    restituisce P'
```

### `RIMPIAZZA(X, t, termine)` — sostituisce X con t in un termine

```
funzione RIMPIAZZA(X, t, termine):
    se termine == X allora
        restituisce t

    altrimenti se termine è Costante o altra Variabile allora
        restituisce termine

    altrimenti  // termine = f(a_1, ..., a_n)
        restituisce f( RIMPIAZZA(X, t, a_1),
                       ...,
                       RIMPIAZZA(X, t, a_n) )
```

### `OCCORRE(X, t)` — occur check

```
funzione OCCORRE(X, t):
    se t == X allora
        restituisce VERO
    altrimenti se t è Costante o altra Variabile allora
        restituisce FALSO
    altrimenti  // t = f(t_1, ..., t_n)
        per ogni t_i in t:
            se OCCORRE(X, t_i) allora
                restituisce VERO
        restituisce FALSO
```

---

## Esempio di esecuzione

Unificare `f(X, g(X))` con `f(Y, Y)`:

```
P = { f(X, g(X)) ≐ f(Y, Y) },  σ = {}

Passo 1 — DECOMPOSE  f/2 = f/2:
  P = { X ≐ Y,  g(X) ≐ Y }

Passo 2 — scegli (X ≐ Y):
  ELIMINATE  X → Y
  σ = { X → Y }
  P = SOSTITUISCI(X, Y, { g(X) ≐ Y })
    = { g(Y) ≐ Y }

Passo 3 — scegli (g(Y) ≐ Y):
  g(Y) non è variabile, Y è variabile  →  ORIENT
  P = { Y ≐ g(Y) }

Passo 4 — scegli (Y ≐ g(Y)):
  Y è variabile, OCCORRE(Y, g(Y)) = VERO  →  CHECK
  restituisce FAIL   ✗  (struttura ciclica)
```

Unificare `f(X, b)` con `f(a, Y)`:

```
P = { f(X, b) ≐ f(a, Y) },  σ = {}

Passo 1 — DECOMPOSE:
  P = { X ≐ a,  b ≐ Y }

Passo 2 — scegli (X ≐ a):
  ELIMINATE  X → a
  σ = { X → a },  P = { b ≐ Y }

Passo 3 — scegli (b ≐ Y):
  b non è variabile, Y è variabile  →  ORIENT
  P = { Y ≐ b }

Passo 4 — scegli (Y ≐ b):
  ELIMINATE  Y → b
  σ = { X → a, Y → b },  P = {}

P vuoto  →  restituisce σ = { X → a, Y → b }   ✓
```

---

## Complessità

| | Robinson | Martelli-Montanari |
|--|--|--|
| **Tempo (worst case)** | O(2ⁿ) | **O(n · α(n))** quasi-lineare |
| **Spazio** | O(n²) | O(n) |
| **MGU prodotto** | Sì | Sì |

> `α(n)` è la funzione inversa di Ackermann: cresce talmente lentamente
> da essere costante per qualsiasi input pratico.
>
> Il guadagno rispetto a Robinson si ottiene lavorando su un **insieme
> di equazioni** anziché applicare e ricopiare le sostituzioni a ogni
> passo ricorsivo.

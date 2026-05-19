# Algoritmo di Robinson (1965)

## Unificazione classica

### Strutture dati

```
Termine ::= Variabile
          | Costante
          | f(Termine_1, ..., Termine_n)   // termine composto

Sostituzione ::= { X_1 → t_1, X_2 → t_2, ..., X_n → t_n }
                 // mappa da variabili a termini
```

---

## Funzione principale: `UNIFY(s, t)`

```
funzione UNIFY(s, t):
    restituisce UNIFY_REC(s, t, {})   // parte con sostituzione vuota


funzione UNIFY_REC(s, t, σ):
    s' ← APPLICA(σ, s)    // applica la sostituzione corrente a s
    t' ← APPLICA(σ, t)    // applica la sostituzione corrente a t

    se s' == t' allora
        restituisce σ                          // [DELETE] termini già identici

    altrimenti se s' è una Variabile allora
        se OCCORRE(s', t') allora
            restituisce FAIL               // [CHECK] occur check fallito
        altrimenti
            restituisce σ ∪ { s' → t' }   // [ELIMINATE] lega la variabile

    altrimenti se t' è una Variabile allora
        se OCCORRE(t', s') allora
            restituisce FAIL               // [CHECK] occur check fallito
        altrimenti
            restituisce σ ∪ { t' → s' }   // [ORIENT + ELIMINATE]

    altrimenti se s' = f(s_1,...,s_n)
              e t' = g(t_1,...,t_m) allora
        se f ≠ g oppure n ≠ m allora
            restituisce FAIL               // [CONFLICT] simboli/arità diversi
        altrimenti
            per i da 1 a n:
                σ ← UNIFY_REC(s_i, t_i, σ)
                se σ == FAIL allora
                    restituisce FAIL       // propagazione del fallimento
            restituisce σ                 // [DECOMPOSE] unificazione componente per componente

    altrimenti
        restituisce FAIL
```

---

## Funzioni ausiliarie

### `APPLICA(σ, t)` — applica una sostituzione a un termine

```
funzione APPLICA(σ, t):
    se t è una Variabile allora
        se t ∈ dominio(σ) allora
            restituisce APPLICA(σ, σ(t))  // segue la catena di sostituzioni
        altrimenti
            restituisce t

    altrimenti se t è una Costante allora
        restituisce t

    altrimenti  // t = f(t_1, ..., t_n)
        restituisce f(APPLICA(σ, t_1), ..., APPLICA(σ, t_n))
```

### `OCCORRE(X, t)` — occur check: X appare in t?

```
funzione OCCORRE(X, t):
    se t == X allora
        restituisce VERO

    altrimenti se t è una Costante allora
        restituisce FALSO

    altrimenti  // t = f(t_1, ..., t_n)
        per ogni t_i in t:
            se OCCORRE(X, t_i) allora
                restituisce VERO
        restituisce FALSO
```

---

## Esempio di esecuzione

Unificare `f(X, g(Y))` con `f(a, g(b))`:

```
UNIFY_REC( f(X, g(Y)), f(a, g(b)), {} )
  → s' = f(X, g(Y)),  t' = f(a, g(b))
  → stesso simbolo f, arità 2  →  DECOMPOSE

    i=1: UNIFY_REC(X, a, {})
         → X è variabile, non occorre in a
         → σ = { X → a }

    i=2: UNIFY_REC(g(Y), g(b), { X → a })
         → APPLICA: g(Y) e g(b)  →  DECOMPOSE

         i=1: UNIFY_REC(Y, b, { X → a })
              → Y è variabile, non occorre in b
              → σ = { X → a, Y → b }

Risultato: σ = { X → a, Y → b }   ✓
```

---

## Complessità

| Caso | Complessità |
|------|-------------|
| Tempo (worst case) | **O(2ⁿ)** — esplosione esponenziale per copiatura delle sostituzioni |
| Spazio | **O(n²)** |

> Il problema è che `APPLICA(σ, t)` viene chiamata ad ogni passo,
> ricopiando e riscrivendo l'intero termine ogni volta.

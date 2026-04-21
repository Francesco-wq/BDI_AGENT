
```markdown
# Gestione Match Annotazioni: AgentSpeak JSON ↔ Prolog

Nel passaggio da un sistema BDI basato su AgentSpeak (come Jason) a un motore Prolog tramite JSON, la sfida principale è la **semantica delle annotazioni**. In AgentSpeak sono **insiemi**, mentre in Prolog sono **liste ordinate**.

## 1. Rappresentazione dei Dati (JSON)

Un belief di AgentSpeak viene solitamente serializzato in JSON separando il funtore, i termini e le annotazioni.

**Esempio di Belief:** `likes(john, pizza)[source(percept), trust(high)]`

```json
{
  "type": "belief",
  "functor": "likes",
  "args": ["john", "pizza"],
  "annotations": [
    "source(percept)",
    "trust(high)"
  ]
}
```

---

## 2. Strategie di Match in Prolog

Poiché in Prolog `[a, b]` non è uguale a `[b, a]`, e non unifica con `[a]`, il "ponte" JSON-Prolog deve adottare una di queste tecniche:

### A. Semantica del Sottoinsieme (Subset Match)
È la tecnica più fedele allo standard Jason. La query generata dal JSON non cerca un'uguaglianza esatta, ma verifica che la query sia un sottoinsieme del belief nel database.

**Struttura nel DB Prolog:**
```prolog
% belief(Contenuto, Annotazioni)
belief(likes(john, pizza), [source(percept), trust(high)]).
```

**Query generata per `likes(john, pizza)[source(percept)]`:**
```prolog
?- belief(likes(john, pizza), Annots), subset_match([source(percept)], Annots).
```

### B. Ordinamento Canonico (Canonical Sorting)
Il sistema ordina alfabeticamente le annotazioni prima di inviarle a Prolog.
1. `[source(percept), trust(high)]` → `[source(percept), trust(high)]`
2. Una query per `[trust(high), source(percept)]` viene ordinata nello stesso modo.
*Nota: Questa tecnica risolve il problema dell'ordine, ma non quello del sottoinsieme.*

---

## 3. Implementazione del Predicato di Supporto

Per gestire correttamente il match delle annotazioni nel tuo motore Prolog (es. SWI-Prolog), è necessario definire un predicato di utilità:

```prolog
% subset_match(QueryAnnots, BeliefAnnots)
% Verifica che tutti gli elementi in QueryAnnots siano presenti in BeliefAnnots

subset_match([], _).
subset_match([H|T], List) :-
    member(H, List),
    subset_match(T, List).
```

---

## 4. Flusso di Esecuzione (C++ ↔ Prolog)

1. **Parser ASL**: Legge `p[a]`.
2. **Generatore JSON**: Crea `{ "functor": "p", "annots": ["a"] }`.
3. **Bridge Prolog**:
   - Trasforma la richiesta in una query Prolog.
   - Se è una **percezione**, usa `assert/1` per aggiungere il fatto con la lista di annotazioni.
   - Se è una **query**, usa `subset_match/2` per trovare i risultati validi.

## Tabella Comparativa

| Caratteristica | AgentSpeak (ASL) | JSON Bridge | Prolog Standard |
| :--- | :--- | :--- | :--- |
| **Struttura** | `p[a,b]` | Array `["a","b"]` | Lista `[a,b]` |
| **Ordine** | Irrilevante | Preservato (array) | **Rilevante** |
| **Match** | Sottoinsieme | N/A | **Uguaglianza Esatta** |
| **Variabili** | Supportate `p[X]` | Oggetti `{"var": "X"}` | Supportate `_X` |
```
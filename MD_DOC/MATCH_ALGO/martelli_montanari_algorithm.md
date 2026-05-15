# Approfondimento: L'Algoritmo di Martelli-Montanari (Union-Find)

L'algoritmo di Martelli-Montanari, presentato nell'articolo *"An Efficient Unification Algorithm"* (1982), rivoluziona l'unificazione trattandola come un processo di **riduzione di un sistema di equazioni**.

## 1. Visione d'Insieme
A differenza di Robinson, che lavora per tentativi e riscritture, Martelli-Montanari vede l'unificazione come la ricerca di una soluzione a un insieme di uguaglianze del tipo $\{s_1 = t_1, s_2 = t_2, ..., s_n = t_n\}$.

## 2. Le Regole di Trasformazione
L'algoritmo consiste nell'applicare ripetutamente sei regole fondamentali finché non si ottiene una forma risolta o un fallimento:

1.  **Delete**: $\{s = s\} \cup E \Rightarrow E$ (Rimuovi identità).
2.  **Decompose**: $\{f(s_1,..,s_n) = f(t_1,..,t_n)\} \cup E \Rightarrow \{s_1=t_1, .., s_n=t_n\} \cup E$ (Scomponi i termini).
3.  **Conflict**: $\{f(...) = g(...)\} \cup E \Rightarrow$ **Fallimento** (Funtori diversi).
4.  **Swap**: $\{t = x\} \cup E \Rightarrow \{x = t\} \cup E$ (Porta la variabile a sinistra).
5.  **Eliminate**: $\{x = t\} \cup E \Rightarrow \{x = t\} \cup E[x/t]$ (Sostituisci $x$ con $t$ in tutto il sistema).
6.  **Occur Check**: $\{x = t\}$ dove $x$ compare in $t \Rightarrow$ **Fallimento**.

---

## 3. Ottimizzazione tramite Union-Find
La vera potenza di questo algoritmo emerge quando viene implementato con la struttura dati **Union-Find (Disjoint Set Union)**, proprio come abbiamo fatto nel codice C++.

### Concetti chiave dell'implementazione:
*   **Rappresentanti**: Ogni variabile appartiene a un insieme. Unificare due variabili significa "unire" i loro insiemi.
*   **Path Compression**: Quando cerchiamo il valore di una variabile, colleghiamo direttamente la variabile alla radice del suo insieme, rendendo le ricerche successive quasi istantanee.
*   **Condivisione di Struttura**: Invece di copiare i termini (come faceva Robinson), Martelli-Montanari usa puntatori o riferimenti ai nodi del grafo, evitando l'esplosione esponenziale della memoria.

---

## 4. Pseudocodice (Versione basata su Union-Find)

```python
function Unify(term1, term2, subst):
    # Trova i rappresentanti (root) tramite Path Compression
    root1 = find_root(term1, subst)
    root2 = find_root(term2, subst)
    
    if root1 == root2:
        return SUCCESS
        
    if root1 is VARIABLE:
        subst.bind(root1, root2)
        return SUCCESS
        
    if root2 is VARIABLE:
        subst.bind(root2, root1)
        return SUCCESS
        
    if root1.functor == root2.functor:
        for each arg1, arg2 in zip(root1.args, root2.args):
            if not Unify(arg1, arg2, subst):
                return FAILURE
        return SUCCESS
        
    return FAILURE
```

---

## 5. Analisi della Complessità
Grazie all'uso di Union-Find con Path Compression, la complessità dell'algoritmo è **quasi-lineare**:
$$O(n \cdot \alpha(n))$$
Dove $\alpha(n)$ è la funzione inversa di Ackermann, che per ogni valore pratico di $n$ è inferiore a 5. Questo lo rende immensamente più veloce dell'algoritmo di Robinson.

---

## 6. Perché è ideale per i Sistemi BDI?
Nei sistemi multi-agente, gli agenti devono prendere decisioni in tempo reale. L'uso di Martelli-Montanari garantisce che:
1.  Le query sulla **Belief Base** siano veloci.
2.  Il consumo di memoria non esploda durante ragionamenti complessi.
3.  Il sistema sia scalabile anche con migliaia di credenze.

---
*Documentazione prodotta per l'approfondimento tecnico della tesi sul sistema BDI Agent.*

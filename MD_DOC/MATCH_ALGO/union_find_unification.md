# Unificazione Efficiente tramite Union-Find

L'unificazione è l'operazione fondamentale dei sistemi BDI (Belief-Desire-Intention). Per garantire prestazioni elevate in scenari multi-agente, questo progetto implementa l'algoritmo di unificazione basato sul paradigma **Union-Find con Path Compression**.

## 1. Motivazione
In un sistema BDI, le variabili logiche vengono continuamente unificate con fatti della Belief Base o con parametri di eventi. Un approccio ingenuo porterebbe a una crescita esponenziale dei tempi di calcolo. L'approccio Union-Find permette di gestire i legami tra variabili in tempo quasi-costante.

## 2. Architettura dell'Algoritmo

### Rappresentazione come Foresta
Ogni variabile è considerata un nodo in una foresta. L'unificazione di due variabili equivale all'unione (`Union`) di due alberi. 

### Path Compression (Compressione dei Cammini)
La tecnica principale utilizzata è la compressione dei cammini nella funzione `find_root`. Quando il sistema cerca il valore reale di una variabile in una catena di riferimenti, aggiorna immediatamente i nodi intermedi affinché puntino direttamente alla radice (il valore costante).

```cpp
// Implementazione nel kernel BDI
inline Term find_root(const Term& t, Substitution& subst) {
    if (!t.is_variable()) return t;
    auto it = subst.find(t.get_name());
    if (it == subst.end()) return t; // Variabile libera
    
    Term root = find_root(it->second, subst);
    if (root != it->second) subst[t.get_name()] = root; // Path Compression
    return root;
}
```

## 3. Analisi della Complessità
Grazie alla combinazione di Union-Find e Path Compression, la complessità dell'unificazione per $n$ operazioni è di:

$$O(n \alpha(n))$$

Dove $\alpha(n)$ è la funzione inversa di Ackermann, che per ogni valore pratico di $n$ è inferiore a 5. Questo rende l'algoritmo **praticamente lineare**.

## 4. Integrazione nel Core C++
L'algoritmo è integrato direttamente nella struct `bdi::Term` e viene utilizzato dal motore di ragionamento per:
- Il matching dei piani (+!goal).
- La verifica delle precondizioni logiche.
- L'estrazione di dati tramite query alla Belief Base.

---
*Parte della documentazione tecnica per il sistema BDI Agent.*

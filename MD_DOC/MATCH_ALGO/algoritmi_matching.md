# Algoritmi di Unificazione e Pattern Matching nei Sistemi BDI

Questo documento descrive i principali algoritmi utilizzati per il matching logico tra eventi, credenze e piani in un sistema basato su AgentSpeak o Prolog.

## 1. Cos'è l'Unificazione?
L'unificazione è il processo mediante il quale si tenta di rendere uguali due termini logici trovando una **Sostituzione** (una mappa di legami tra variabili e valori). 
Esempio: unificare `nemico(X, lontano)` con `nemico(mario, Y)` produce la sostituzione `{X -> mario, Y -> lontano}`.

---

## 2. Algoritmo Naive (Ricorsivo)
È l'approccio più semplice, basato sulla scomposizione ricorsiva dei termini.

- **Funzionamento**: Confronta i termini uno ad uno. Se trova una variabile, la lega al valore corrispondente.
- **Vantaggi**: Facile da implementare e debuggare.
- **Svantaggi**: Può avere una complessità esponenziale nel tempo e nello spazio in casi patologici (es: termini molto profondi con variabili ripetute), poiché non tiene traccia in modo efficiente delle catene di legami.

---

## 3. Algoritmo di Robinson (1965)
Il primo algoritmo formale di unificazione, alla base del linguaggio Prolog originale.

- **Caratteristica**: Utilizza uno stack per gestire i termini da confrontare.
- **Occur Check**: Introduce il controllo di occorrenza per evitare cicli infiniti (es: tentare di unificare `X` con `f(X)`).
- **Limiti**: Senza ottimizzazioni, può ancora presentare inefficienze su termini molto larghi.

---

## 4. Algoritmo di Martelli-Montanari (Union-Find)
È l'algoritmo che abbiamo implementato nel nostro Core BDI. Rappresenta lo stato dell'arte per l'unificazione in sistemi performanti.

### Caratteristiche Principali:
- **Disjoint Set Union (DSU)**: Le variabili sono trattate come nodi di un grafo. Le variabili unificate tra loro formano dei set.
- **Path Compression**: Quando si cerca il valore di una variabile, il percorso viene "appiattito", rendendo le ricerche successive istantanee ($O(\alpha(n))$).
- **Efficienza**: È quasi-lineare. È l'ideale per sistemi multi-agente dove molti agenti eseguono query logiche simultaneamente.

---

## 5. Algoritmo Rete
Sebbene non sia un algoritmo di unificazione pura, è fondamentale nei motori a regole (come Drools o CLIPS).

- **Funzionamento**: Costruisce una rete di nodi che rappresentano i pattern. I fatti "fluiscono" attraverso la rete e vengono memorizzati nei nodi, evitando di ricalcolare i match già fatti nei cicli precedenti.
- **Applicazione**: Molto efficiente quando si hanno migliaia di regole e fatti che cambiano lentamente.

---

## 6. Scelte Progettuali nel nostro Progetto
Per il tuo motore BDI abbiamo scelto l'approccio **Union-Find con Path Compression** per i seguenti motivi:

1. **Performance Multi-Agente**: In un sistema con molti agenti, il tempo speso nell'unificazione deve essere minimo.
2. **Backtracking**: L'algoritmo gestisce bene la creazione di soluzioni multiple durante la ricerca nella Belief Base.
3. **Rigore Scientifico**: L'uso di Union-Find sposta il progetto da un semplice prototipo a un motore logico di livello professionale.

---
*Documentazione generata per la tesi di laurea sul sistema BDI Agent.*

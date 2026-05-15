# Risoluzione SLD e Unificazione

Nella programmazione logica e nei sistemi BDI come Jason, la **Risoluzione SLD** (Selective Linear Definite resolution) è il meccanismo fondamentale per determinare se un obiettivo può essere soddisfatto o se un piano è applicabile.

## Cos'è la Risoluzione SLD?
È una procedura di prova per contraddizione applicata a clausole di Horn (fatti e regole).
- **S**elective: Viene selezionato un letterale dall'obiettivo.
- **L**inear: La risoluzione procede in modo lineare partendo dall'obiettivo corrente.
- **D**efinite: Si applica a clausole definite (un solo letterale positivo in testa).

### Funzionamento in un Agente BDI
Quando un agente deve verificare il **contesto** di un piano:
1. L'agente prende il contesto (es. `credenza(X), X > 10`).
2. Tenta di unificare il primo letterale con la sua **Belief Base**.
3. Se l'unificazione ha successo, applica la sostituzione e passa al letterale successivo.
4. Se fallisce, effettua il **backtracking** per cercare un'altra unificazione possibile.

---

## L'Occurs Check
L'algoritmo di unificazione standard (come quello di Robinson) dovrebbe idealmente includere l'**Occurs Check**.

### Il Problema
Si verifica quando si tenta di unificare una variabile `X` con un termine che contiene `X` stessa (es. `X = f(X)`).
- **Senza Occurs Check**: L'algoritmo crea una struttura circolare infinita, portando al crash o a loop infiniti.
- **Con Occurs Check**: L'algoritmo controlla prima se `X` è presente nel termine. Se sì, l'unificazione fallisce.

> [!NOTE]
> Molti sistemi Prolog (e Jason stesso) disabilitano l'occurs check per default per motivi di performance ($O(n)$ invece di $O(n^2)$), assumendo che il programmatore eviti cicli logici.

---

## Unificazione in C++
Nel tuo progetto, l'implementazione degli algoritmi di **Robinson** e **Martelli-Montanari** serve proprio a gestire questi passaggi durante la fase di selezione dei piani (Selection of Options - $S_o$).

### Confronto tra Algoritmi di Unificazione

| Caratteristica | Robinson | Martelli-Montanari |
| :--- | :--- | :--- |
| **Approccio** | Ricorsivo (Depth-First) | Trasformazione di Insiemi (Equational) |
| **Efficienza** | Potenzialmente esponenziale nel caso peggiore | Più efficiente (lineare/quasi-lineare) |
| **Complessità** | Facile da implementare | Richiede gestione di insiemi di equazioni |
| **Cicli** | Rilevabili solo con Occurs Check | Gestiti naturalmente dalle regole di trasformazione |

#### Regole di Martelli-Montanari (Esempi):
1.  **Delete**: $t = t \rightarrow$ rimuovi l'equazione.
2.  **Decompose**: $f(t_1, ..., t_n) = f(s_1, ..., s_n) \rightarrow$ sostituisci con $t_1 = s_1, ..., t_n = s_n$.
3.  **Eliminate**: $x = t \rightarrow$ se $x$ non è in $t$, sostituisci $x$ con $t$ in tutte le altre equazioni.

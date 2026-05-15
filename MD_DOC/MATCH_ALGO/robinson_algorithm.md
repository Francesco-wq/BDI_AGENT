# Approfondimento: L'Algoritmo di Unificazione di Robinson (1965)

L'algoritmo di Robinson, presentato nell'articolo *"A Machine-Oriented Logic Based on the Resolution Principle"*, rappresenta il fondamento storico della logica computazionale e del linguaggio Prolog.

## 1. Obiettivo dell'Algoritmo
L'obiettivo è trovare il **Most General Unifier (MGU)** tra due espressioni logiche. L'MGU è la sostituzione più "astratta" possibile che rende identiche le due espressioni, senza aggiungere vincoli non necessari.

## 2. Concetti Chiave

### Il Set di Disaccordo (Disagreement Set)
Dati due termini $S$ e $T$, l'algoritmo cerca la prima posizione (partendo da sinistra) in cui i due termini differiscono. I due sotto-termini che iniziano in quella posizione formano il *disagreement set*.

### Sostituzione e Composizione
Una sostituzione $\sigma$ è un insieme di legami $\{x_1 \to t_1, ..., x_n \to t_n\}$. Robinson definisce rigorosamente come applicare queste sostituzioni in modo iterativo.

---

## 3. I Passi dell'Algoritmo

1. **Inizializzazione**: Imposta la sostituzione corrente $\sigma$ come vuota ($\emptyset$).
2. **Ciclo di Matching**:
    - Se $S\sigma = T\sigma$ (le espressioni sono identiche), l'algoritmo termina con successo restituendo $\sigma$.
    - Trova il *disagreement set* $D = \{d_1, d_2\}$ di $S\sigma$ e $T\sigma$.
    - **Verifica delle Variabili**:
        - Se uno dei due elementi in $D$ è una variabile $x$ e l'altro è un termine $t$:
            - **Occur Check**: Se $x$ non compare all'interno di $t$, allora aggiorna la sostituzione: $\sigma = \sigma \circ \{x \to t\}$ e ricomincia il ciclo.
            - Se $x$ compare in $t$, l'algoritmo fallisce (evita cicli infiniti come $x = f(x)$).
        - Se nessuno dei due è una variabile o se sono due costanti diverse, l'algoritmo fallisce.

---

## 3.5 Pseudocodice dell'Algoritmo di Robinson

Di seguito è riportata una versione formale in pseudocodice dell'algoritmo:

```python
function Unify(Term S, Term T):
    sigma = {}  # Sostituzione vuota
    
    while S * sigma != T * sigma:
        # Trova il set di disaccordo tra le espressioni correnti
        D = DisagreementSet(S * sigma, T * sigma)
        
        # Estrai due elementi distinti d1, d2 dal set di disaccordo
        d1 = D.first()
        d2 = D.second()
        
        # Tenta di trovare un legame variabile -> termine
        if d1 is VARIABLE and NOT occurs(d1, d2):
            # Componi la sostituzione: sigma = sigma o {d1 -> d2}
            new_binding = {d1: d2}
            sigma = compose(sigma, new_binding)
        elif d2 is VARIABLE and NOT occurs(d2, d1):
            # Componi la sostituzione: sigma = sigma o {d2 -> d1}
            new_binding = {d2: d1}
            sigma = compose(sigma, new_binding)
        else:
            # Fallimento: non ci sono variabili o l'Occur Check è fallito
            return FAILURE
            
    return sigma
```

### Note sullo pseudocodice:
*   **`S * sigma`**: Rappresenta l'applicazione della sostituzione all'espressione.
*   **`compose(sigma, binding)`**: Questa operazione è il motivo della complessità esponenziale, poiché richiede la riscrittura di tutti i termini già presenti nella mappa.
*   **`occurs(var, term)`**: Funzione che scansiona il termine per verificare se la variabile è presente.

---

## 4. L'importanza dell'Occur Check
L'**Occur Check** è la parte più onerosa ma fondamentale dell'algoritmo di Robinson. Impedisce che una variabile venga unificata con un termine che la contiene già.
- Senza questo controllo, il sistema potrebbe generare termini infiniti, portando a instabilità nel motore logico.
- Molti interpreti Prolog moderni permettono di disabilitarlo per performance, ma Robinson lo considerava essenziale per la correttezza logica.

---

## 5. Analisi della Complessità
L'algoritmo originale di Robinson ha una **complessità esponenziale** ($O(2^n)$) rispetto alla dimensione dei termini.
Questo accade perché ad ogni passo le sostituzioni vengono applicate globalmente a tutta l'espressione, duplicando potenzialmente la dimensione dei termini ad ogni iterazione.

---

## 6. Esempio Pratico
Unifichiamo $P(x, g(x))$ con $P(y, y)$:

1. $\sigma = \emptyset$. Disagreement set: $\{x, y\}$. Entrambe variabili. Scegliamo $\{x \to y\}$.
2. $\sigma = \{x \to y\}$. Applichiamo: $P(y, g(y))$ e $P(y, y)$.
3. Disagreement set: $\{g(y), y\}$. Una variabile ($y$) e un termine ($g(y)$).
4. **Occur Check**: $y$ compare in $g(y)$? **Sì**.
5. **Esito**: L'unificazione fallisce.

---

## 7. Eredità e Evoluzione
Sebbene l'algoritmo di Robinson sia concettualmente perfetto, la sua inefficienza computazionale ha portato allo sviluppo di algoritmi basati su grafi e **Union-Find** (come quello di Martelli-Montanari), che evitano la riscrittura continua dei termini e raggiungono una complessità quasi-lineare.

---
*Documentazione prodotta per l'approfondimento teorico della tesi.*

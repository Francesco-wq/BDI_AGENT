# Unificazione Avanzata e Warren Abstract Machine (WAM)

Per ottimizzare il processo di matching dei piani, esistono algoritmi più avanzati di Robinson e Martelli-Montanari, oltre a macchine astratte dedicate.

## 1. Algoritmo di Paterson-Wegman
È l'ottimo teorico per l'unificazione del primo ordine, con complessità **lineare $O(n)$**.
- **Idea chiave**: Rappresentare i termini come **DAG (Directed Acyclic Graphs)** invece che come alberi.
- **Vantaggio**: Evita la duplicazione fisica dei termini. I nodi equivalenti vengono identificati senza mai copiare i dati, abbattendo il tempo di esecuzione.

## 2. Union-Find e Path Compression
L'unificazione richiede di tenere traccia dei legami tra variabili. L'uso della struttura dati **Union-Find** permette di:
- **Unire** due variabili in un unico insieme di binding.
- **Trovare** il valore rappresentativo di una variabile.
- **Path Compression**: Ottimizzazione che "appiattisce" le catene di puntatori, rendendo le operazioni quasi istantanee.

---

## 3. La Warren Abstract Machine (WAM)
La WAM è l'architettura standard per l'esecuzione del Prolog. È rilevante per un motore BDI perché ottimizza l'unificazione e il backtracking.

### Aree di Memoria della WAM:
*   **Heap (Global Stack)**: Contiene i termini e le strutture create durante l'esecuzione.
*   **Local Stack**: Contiene i frame degli ambienti (variabili locali e continuation).
*   **Trail**: Una lista di variabili che devono essere "slegate" (unbound) durante il backtracking.
*   **PDL (Push Down List)**: Uno stack usato temporaneamente dall'algoritmo di unificazione.

### Perché è importante per il tuo progetto?
Anche se non implementi una WAM completa, i concetti di **Heap** e **Trail** sono fondamentali per gestire in modo efficiente il ciclo di vita delle variabili durante la valutazione del contesto dei piani in C++.

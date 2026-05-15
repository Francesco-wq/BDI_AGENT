# Architettura di Jason e AgentSpeak

**Jason** è un interprete per un'estensione del linguaggio **AgentSpeak(L)**. È uno dei framework più utilizzati per lo sviluppo di sistemi multi-agente basati sul modello BDI.

## Elementi del Linguaggio AgentSpeak

In AgentSpeak, il comportamento di un agente è definito da tre componenti principali:

1.  **Belief Base (Base delle Credenze)**: Un insieme di letterali (fatti) che rappresentano ciò che l'agente sa del mondo.
2.  **Plan Library (Libreria dei Piani)**: Un insieme di piani che l'agente può utilizzare per rispondere a eventi o raggiungere obiettivi.
3.  **Event Queue (Coda degli Eventi)**: Eventi generati da cambiamenti nelle credenze o nuovi obiettivi.

### Struttura di un Piano
Un piano in Jason ha la seguente forma:
`evento_scatenante : contesto <- corpo.`

*   **Evento Scatenante**: Definisce *cosa* fa scattare il piano (es. `+!goal` per l'aggiunta di un obiettivo).
*   **Contesto**: Una condizione logica sulle credenze attuali che deve essere vera affinché il piano sia **applicabile**.
*   **Corpo**: Una sequenza di azioni, sotto-obiettivi o aggiornamenti di credenze.

### Annotazioni (Annotations)
In Jason, ogni credenza o evento può avere delle annotazioni racchiuse tra parentesi quadre:
- `credenza[source(agente1)]`: Indica la fonte della credenza.
- `credenza[percept]`: Indica che la credenza deriva da una percezione diretta del mondo.
- Queste annotazioni possono essere usate nel **contesto** dei piani per filtrare informazioni basate sulla loro affidabilità.

### Azioni Interne (Internal Actions)
Sono funzioni scritte in Java (o C++ nel tuo caso) che l'agente può invocare ma che non hanno effetti diretti sul mondo esterno, servono per computazioni locali:
- `.print("Messaggio")`: Stampa sulla console.
- `.broadcast(tell, p)`: Invia una credenza `p` a tutti gli altri agenti.
- `.wait(1000)`: Mette in pausa l'esecuzione dell'intenzione.

---

## L'Architettura Interna di un Agente Jason

L'architettura di un agente Jason è composta da diverse strutture dati e funzioni di selezione:

### Strutture Dati:
*   **Coda degli Eventi (E)**: Contiene gli eventi non ancora processati.
*   **Insieme delle Intenzioni (I)**: Ogni intenzione è uno stack di piani in corso di esecuzione.
*   **Base delle Credenze (B)**: Fatti correnti.
*   **Libreria dei Piani (P)**: Piani definiti dal programmatore.

### Funzioni di Selezione (Il cuore del ragionamento):
Jason utilizza tre funzioni critiche per decidere cosa fare:
1.  **$S_e$ (Selection of Event)**: Sceglie un evento dalla coda degli eventi da processare.
2.  **$S_o$ (Selection of Option)**: Tra tutti i piani **applicabili** per un evento, sceglie quello da trasformare in intenzione.
3.  **$S_i$ (Selection of Intention)**: Sceglie quale intenzione far avanzare (eseguire il prossimo passo) nel ciclo corrente.

---

## Il Ciclo di Ragionamento di Jason

Il ciclo è suddiviso in passi sequenziali:

```mermaid
graph TD
    A[Percezione & Aggiornamento B] --> B[Generazione Eventi]
    B --> C[S_e: Selezione Evento]
    C --> D[Recupero Piani Rilevanti]
    D --> E[Verifica Contesto: Piani Applicabili]
    E --> F[S_o: Selezione Piano]
    F --> G[Aggiornamento Intenzioni]
    G --> H[S_i: Selezione Intenzione]
    H --> I[Esecuzione Passo del Piano]
    I --> A
```

1.  **Percezione**: L'agente riceve messaggi e percezioni, aggiornando la **Belief Base**.
2.  **Generazione Eventi**: Ogni cambiamento in B o ogni nuovo obiettivo genera un evento in **E**.
3.  **Selezione Evento ($S_e$)**: Viene scelto un evento da gestire.
4.  **Recupero Piani**: Vengono cercati nella libreria i piani il cui *evento scatenante* unifica con l'evento scelto.
5.  **Applicabilità**: Tra i piani rilevanti, vengono tenuti solo quelli il cui *contesto* è vero rispetto a B.
6.  **Selezione Piano ($S_o$)**: Se ci sono più piani applicabili, se ne sceglie uno.
7.  **Gestione Intenzioni**: Il piano scelto viene aggiunto a un'intenzione esistente o ne crea una nuova.
8.  **Selezione Intenzione ($S_i$)**: Viene scelta un'intenzione da eseguire tra quelle attive.
9.  **Esecuzione**: Viene eseguita la prima formula del corpo del piano in cima allo stack dell'intenzione scelta.

---

## Tipi di Obiettivi in Jason

*   **Achievement Goal (`!g`)**: L'agente vuole che `g` diventi vero o vuole eseguire le azioni per realizzarlo.
*   **Test Goal (`?g`)**: L'agente vuole verificare se `g` è attualmente una sua credenza.
*   **Maintenance Goal**: (Gestito solitamente tramite piani che reagiscono alla rimozione di credenze desiderate).

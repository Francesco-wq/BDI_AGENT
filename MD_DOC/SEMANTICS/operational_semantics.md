# Semantica Operazionale di AgentSpeak

La semantica operazionale definisce formalmente come l'interprete di un agente BDI deve comportarsi. Essa descrive come lo **stato** dell'agente evolve nel tempo.

## Lo Stato dell'Agente
Uno stato di un agente AgentSpeak è solitamente rappresentato dalla quadrupla $\langle ag, C, M, T \rangle$:
- **ag**: La base di conoscenza (Beliefs + Plans).
- **C**: La configurazione corrente (Circostanze), che include:
    - **E**: Coda degli eventi.
    - **I**: Insieme delle intenzioni.
- **M**: Messaggi in arrivo/uscita.
- **T**: Informazioni temporanee.

---

## Le Regole di Transizione
La semantica viene definita tramite regole del tipo:
$$\frac{\text{Condizioni sullo stato attuale}}{\text{Stato attuale} \rightarrow \text{Nuovo stato}}$$

### Esempio: Selezione di un Piano (Event Selection)
Quando un evento $e$ viene scelto da $E$:
1. Si cercano i piani rilevanti ($Relevant Pians$).
2. Si filtrano quelli applicabili ($Applicable Plans$) verificando il contesto.
3. Se un piano $p$ viene selezionato, lo stato evolve aggiungendo $p$ come nuova intenzione o mettendolo in cima a un'intenzione esistente.

---

## Il Ciclo in 10 Passi (Dettaglio Jason)
Per un'implementazione accurata, il ciclo di Jason segue questi 10 step:
1.  **Percieving**: Acquisisce percezioni dall'ambiente.
2.  **Updating beliefs**: Aggiorna la base delle credenze e genera eventi di conseguenza.
3.  **Receiving messages**: Controlla la coda dei messaggi in arrivo.
4.  **Selecting an event**: Utilizza $S_e$ per scegliere l'evento da processare.
5.  **Retrieving relevant plans**: Trova i piani che matchano l'evento.
6.  **Finding applicable plans**: Filtra i piani il cui contesto è soddisfatto.
7.  **Selecting a plan**: Utilizza $S_o$ per scegliere il piano migliore.
8.  **Adding to intentions**: Aggiunge il piano a una nuova o vecchia intenzione.
9.  **Selecting an intention**: Utilizza $S_i$ per scegliere l'intenzione da eseguire.
10. **Executing one step**: Esegue un'azione, un sotto-obiettivo o un update interno.

---

## Importanza Formale
Definire la semantica permette di:
- **Verificare il software**: Dimostrare matematicamente che l'agente non entrerà mai in stati incoerenti.
- **Model Checking**: Utilizzare strumenti come SPIN o PRISM per verificare proprietà dell'agente.
- **Interoperabilità**: Garantire che diversi motori di ragionamento (es. il tuo in C++ e Jason in Java) si comportino allo stesso modo a parità di codice AgentSpeak.

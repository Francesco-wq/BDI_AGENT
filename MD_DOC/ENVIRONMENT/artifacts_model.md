# Modello A&A: Agents and Artifacts

Nel paradigma MAS, non tutto deve essere modellato come un agente. Il modello **Agents and Artifacts (A&A)** introduce una distinzione fondamentale tra chi agisce e gli strumenti che vengono utilizzati.

## Agenti vs Artefatti

| Caratteristica | Agente | Artefatto |
| :--- | :--- | :--- |
| **Natura** | Attiva (Autonoma) | Passiva (Reattiva) |
| **Ruolo** | Persegue obiettivi | Fornisce servizi/funzioni |
| **Interazione** | Comunicazione (ACL) | Operazioni (Funzioni) |
| **Esempio** | Robot magazziniere | Sensore, carrello, database |

---

## Il Framework CArtAgO
**CArtAgO** è l'implementazione più famosa del modello A&A per Jason.
- **Operations**: Le azioni che un agente può eseguire sull'artefatto. Cambiano lo stato interno dell'artefatto.
- **Observable Properties**: Variabili dell'artefatto che l'agente può "vedere". Quando cambiano, generano automaticamente dei segnali (percezioni) per l'agente.
- **Observable Events (Signals)**: Eventi discreti emessi dall'artefatto che non lasciano una traccia persistente ma scatenano reazioni immediate nell'agente.

### Esempio Pratico: Un Artefatto "Termostato"
*   **Property**: `current_temp(22)`. L'agente la vede come una credenza.
*   **Operation**: `set_threshold(25)`. L'agente invoca questa azione per configurare il termostato.
*   **Signal**: `alarm("temp_high")`. Inviato solo se la temperatura supera la soglia.

## Ciclo d'uso:
1. **Focus**: L'agente decide di osservare un artefatto.
2. **Perception**: L'agente riceve le proprietà osservabili come credenze (`beliefs`).
3. **Action**: L'agente esegue un'operazione sull'artefatto (es. `sposta_carrello`).
4. **Effect**: L'artefatto cambia stato e notifica l'agente dei risultati.

---

## Perché usarlo?
L'uso di artefatti riduce il carico computazionale. Invece di avere 100 agenti che parlano tra loro per coordinarsi su una risorsa condivisa, si usa un **Artefatto di Coordinazione** (es. una Blackboard o un Semaforo) che gestisce l'accesso in modo efficiente.

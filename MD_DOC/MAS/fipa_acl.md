# Comunicazione tra Agenti: FIPA-ACL

Nei Sistemi Multi-Agente (MAS), l'interazione è basata sulla teoria degli **Atti Linguistici** (Speech Acts). Lo standard più diffuso è il **FIPA-ACL** (Agent Communication Language).

## Struttura di un Messaggio FIPA
Un messaggio non è solo "dati", ma contiene metadati che indicano l'intenzione del mittente.

```lisp
(inform
  :sender agent_A
  :receiver agent_B
  :content (temperatura 25)
  :ontology meteo-ontology
  :language agentspeak
)
```

### Le Performative (Atti Comunicativi) principali:
*   **inform**: Il mittente crede che il contenuto sia vero e vuole che anche il destinatario lo sappia.
*   **request**: Il mittente chiede al destinatario di eseguire un'azione.
*   **cfp (Call for Proposal)**: Il mittente chiede preventivi/offerte per un compito.
*   **propose/refuse**: Risposte a un CFP.
*   **accept-proposal/reject-proposal**: Decisione del mittente dopo aver ricevuto le proposte.

---

## Esempio di Coordinazione: Contract Net Protocol (CNP)
Il CNP è usato per l'allocazione distribuita di compiti:
1.  **Agente Iniziatore**: Invia un `cfp` a tutti i potenziali collaboratori.
2.  **Collaboratori**: Valutano le proprie risorse e rispondono con un `propose` (es. "Posso farlo per 10€") o un `refuse`.
3.  **Iniziatore**: Sceglie la proposta migliore e invia un `accept-proposal` al vincitore e `reject-proposal` agli altri.
4.  **Vincitore**: Esegue il compito e invia un `inform` del risultato.

---

## Integrazione in AgentSpeak (Jason)
In Jason, la ricezione di un messaggio genera automaticamente degli **eventi**:
- Se ricevo un `inform(p)`, viene generato un evento di aggiunta credenza `+p[source(sender)]`.
- Se ricevo un `request(g)`, viene generato un evento di nuovo obiettivo `+!g[source(sender)]`.

### Vantaggi del Social Reasoning
L'architettura BDI permette all'agente di decidere **se** fidarsi di un messaggio. L'agente non è obbligato a credere a un `inform` o eseguire una `request`; può filtrare i messaggi in base alle proprie intenzioni e credenze correnti.

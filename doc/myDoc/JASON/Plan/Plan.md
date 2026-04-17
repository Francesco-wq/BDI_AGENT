I piani in agentspeak sono delle "funzioni" se così le posso chiamare, che vengono utilizzate dall'agente per arrivare ad un'obbiettivo specifico.
La sintassi base del piano è 

---
+!piano(o): context <- body_del_piano.

---
Il piano, in sintesi esegue delle istruzioni che possono andare da: aggiungere belief, rimuoverli fare check o altre operazioni.

#### Goal (Initial Plan)
Un'agente quando inzia, o quando viene inizializzato può avere dei goals iniziali che sono dei piani che vengono eseguiti appena l'agente viene inizializzato.

#### Trigger
In questo caso non si sta parlando propriamente di piani.
Cioè sono dei piani ma si attivano solo nel momento in cui vengono aggiunti dei belief specifichi all'agent.
In sintesi funzionano durante il runtime

Ecco la tabella tradotta in formato Markdown (MD):

### Tabella Istruzioni di un Plan, il suo PlanBody 

| BodyType           | Simbolo AgentSpeak | Descrizione                                        | Esempio            |
| :----------------- | :----------------: | :------------------------------------------------- | :----------------- |
| **action**         |     (nessuno)      | Azione esterna (esegue nell'ambiente)              | `move(pos)`        |
| **internalAction** |        `.`         | Azione interna (eseguita dall'interprete)          | `.print("Ciao")`   |
| **achieve**        |        `!`         | Obiettivo da raggiungere (crea un sub-goal)        | `!pulire_stanza`   |
| **achieveNF**      |        `!!`        | Obiettivo "non-blocking" (fork di un'intenzione)   | `!!notifica`       |
| **test**           |        `?`         | Test di una credenza o recupero valori             | `?batteria(X)`     |
| **addBel**         |        `+`         | Aggiunta di una credenza                           | `+visto(ostacolo)` |
| **delBel**         |        `-`         | Rimozione di una credenza                          | `-visto(ostacolo)` |
| **delAddBel**      |        `-+`        | Aggiornamento di una credenza (rimuove e aggiunge) | `-+posizione(1,1)` |


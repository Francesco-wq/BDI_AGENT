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
In sintesi funzionano durante il runtime.
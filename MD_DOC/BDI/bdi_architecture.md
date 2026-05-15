# Sistema BDI (Belief-Desire-Intention)

Il modello **BDI** è un'architettura software utilizzata per progettare agenti intelligenti. Si basa sulla teoria della filosofia dell'azione umana (proposta da Michael Bratman) e modella il comportamento dell'agente attraverso tre componenti principali: **Beliefs** (Credenze), **Desires** (Desideri) e **Intentions** (Intenzioni).

## I Tre Pilastri

### 1. Beliefs (Credenze)
Rappresentano la conoscenza che l'agente ha del mondo e di se stesso. 
- Sono essenzialmente il "database" di informazioni dell'agente.
- Possono essere incomplete o errate (l'agente crede che qualcosa sia vero, ma il mondo potrebbe essere cambiato).
- Vengono aggiornate tramite la percezione dell'ambiente.

### 2. Desires (Desideri)
Rappresentano gli stati del mondo che l'agente vorrebbe raggiungere (i suoi obiettivi).
- Un desiderio non è necessariamente realizzabile nell'immediato.
- L'agente può avere più desideri, anche in conflitto tra loro.
- Non comportano ancora un impegno all'azione.

### 3. Intentions (Intenzioni)
Rappresentano i desideri che l'agente ha deciso di perseguire attivamente.
- Un'intenzione è un impegno (commitment) a eseguire un piano d'azione.
- L'agente dedica risorse computazionali per portare a termine le proprie intenzioni.
- Di solito, le intenzioni sono organizzate in **piani**.

---

## Il Ciclo di Ragionamento (Reasoning Cycle)

Il funzionamento di un sistema BDI segue un ciclo continuo che permette all'agente di adattarsi a un ambiente dinamico:

```mermaid
graph TD
    A[Percezione del Mondo] --> B[Aggiornamento Beliefs]
    B --> C{Generazione Eventi}
    C --> D[Selezione del Piano]
    D --> E[Formazione Intenzione]
    E --> F[Esecuzione Azione]
    F --> A
```

1. **Percezione**: L'agente riceve input dall'ambiente.
2. **Aggiornamento**: Se la percezione rivela cambiamenti, l'agente aggiorna le sue **Beliefs**.
3. **Deliberazione**: L'agente valuta quali **Desideri** perseguire in base alle nuove credenze, generando **Intenzioni**.
4. **Pianificazione (Means-Ends Reasoning)**: L'agente seleziona un piano (una sequenza di azioni) per soddisfare l'intenzione.
5. **Esecuzione**: L'agente esegue le azioni del piano. Se un'azione fallisce o il mondo cambia drasticamente, l'agente può riconsiderare i suoi piani.

---

## Perché usare BDI?

- **Reattività e Proattività**: L'agente può reagire a eventi improvvisi ma anche lavorare verso obiettivi a lungo termine.
- **Astrazione Elevata**: Permette di programmare agenti usando concetti quasi "umani", rendendo il codice più leggibile per logiche complesse.
- **Robustezza**: Grazie alla gestione delle intenzioni, l'agente non "dimentica" cosa stava facendo se viene interrotto da un evento prioritario.

### Strategie di Commitment (Impegno)
Un aspetto critico del BDI è quanto a lungo l'agente debba mantenere un'intenzione:
- **Blind Commitment**: L'agente mantiene l'intenzione finché non crede di averla raggiunta.
- **Single-minded Commitment**: L'agente mantiene l'intenzione finché crede di averla raggiunta o finché crede che non sia più possibile raggiungerla.
- **Open-minded Commitment**: L'agente mantiene l'intenzione finché è ancora tra i suoi desideri.

---

## Esempio in AgentSpeak
In linguaggi come **AgentSpeak** (molto comune nei sistemi BDI):
- `belief(valore).` -> Una credenza.
- `+!goal` -> Un desiderio di raggiungere un obiettivo.
- `+!goal : context <- action.` -> Un piano (se ho il desiderio `goal` e le credenze soddisfano `context`, allora l'intenzione diventa eseguire `action`).

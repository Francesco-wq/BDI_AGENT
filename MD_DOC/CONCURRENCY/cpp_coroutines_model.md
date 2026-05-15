# Concorrenza e Coroutine in C++20

L'esecuzione di migliaia di agenti richiede un modello di concorrenza più efficiente del semplice multi-threading.

## 1. Multi-threading vs Asincronismo
- **Modello Tradizionale**: Un thread per ogni agente. **Problema**: L'overhead dello stack del sistema operativo e del context switch limita il numero di agenti a poche migliaia.
- **Modello Event-Driven**: Gli agenti reagiscono a eventi in un loop asincrono. Molto più scalabile, ma può rendere il codice complesso da scrivere (callback hell).

## 2. Coroutine in C++20 (Stackless Coroutines)
Le coroutine introdotte in C++20 offrono il meglio dei due mondi: la leggibilità del codice sequenziale con l'efficienza dell'asincronismo.
- **Sospensione e Ripresa**: Un piano può sospendersi (es. aspettando un messaggio o un timeout) senza bloccare il thread fisico.
- **Leggerezza**: Una coroutine occupa pochissimi byte (solo lo stato necessario), permettendo di avere milioni di "piani" attivi contemporaneamente.

### Implementazione nel Runtime BDI
Nel tuo motore C++, ogni **Intenzione** (Intention) può essere modellata come una coroutine. Quando un'intenzione esegue un'azione o aspetta un sotto-obiettivo, "cede" il controllo allo scheduler, che può passare all'intenzione successiva.

```cpp
// Esempio concettuale di piano come coroutine
task execute_plan() {
    co_await perform_action("muovi");
    co_await wait_for_belief("raggiunto(target)");
    std::cout << "Target raggiunto!" << std::endl;
}
```

# Validazione: Native C++ vs Java Virtual Machine (JVM)

Uno degli obiettivi primari della tesi è il superamento dei limiti prestazionali delle architetture basate su VM (come Jason su Java).

## 1. Criticità della JVM nei Sistemi ad Agenti
*   **Impronta di Memoria (RAM Footprint)**: La JVM richiede una quantità significativa di memoria base. In simulazioni massive con migliaia di agenti, il consumo di RAM diventa proibitivo.
*   **Latenza e Garbage Collection (GC)**: Le pause improvvise del GC possono compromettere la reattività real-time degli agenti, cruciale in contesti di robotica o controllo industriale.
*   **Overhead di Astrazione**: Il passaggio continuo tra codice bytecode e runtime nativo rallenta le operazioni intensive di unificazione e matching logico.

## 2. Vantaggi del Runtime Nativo C++
*   **Esecuzione Diretta**: Il codice generato dal tuo transpiler viene compilato in linguaggio macchina, sfruttando appieno le ottimizzazioni del compilatore (GCC/Clang).
*   **Gestione della Memoria Deterministica**: L'uso di smart pointers, allocatori custom o pool di memoria permette di prevedere esattamente quando la memoria verrà liberata, senza pause impreviste.
*   **Integrazione Low-Level**: Facilità di accesso a socket asincroni, hardware specifico e librerie di calcolo ad alte prestazioni.

## 3. Parametri di Benchmark
Per la validazione del progetto, vengono misurati:
1.  **Tempo del Ciclo BDI**: Quanto tempo impiega l'agente a passare dalla percezione all'azione.
2.  **Latenza di Risposta agli Eventi**: Tempo intercorso tra l'arrivo di un messaggio e l'attivazione del piano corrispondente.
3.  **Scalabilità**: Numero massimo di agenti attivi prima che il sistema degradi sensibilmente nelle prestazioni.

# Teoria della Transpilazione e Parsing

Il progetto si basa sulla trasformazione automatica di codice AgentSpeak in C++. Questo processo è noto come **Transpilazione** (o compilazione sorgente-sorgente).

## 1. Il Transpiler
A differenza di un compilatore tradizionale che genera codice macchina (o bytecode), un transpiler traduce un linguaggio ad alto livello in un altro linguaggio ad alto livello.
- **Obiettivo**: Portare la logica dichiarativa di AgentSpeak su un runtime C++ ad alte prestazioni.
- **Vantaggi**: Manutenibilità (si scrive in AgentSpeak) unita a performance native (si esegue in C++).

---

## 2. Grammatiche e Parsing
Per scomporre il codice AgentSpeak, è necessario definire una grammatica formale.

### EBNF (Extended Backus-Naur Form)
La sintassi di AgentSpeak viene definita tramite regole EBNF. Un esempio semplificato:
```ebnf
plan       ::= triggering_event ":" context "<-" body "."
event      ::= "+" | "-" (belief | goal)
context    ::= literal (("&" | "|") literal)*
body       ::= action (";" action)*
```

### Algoritmi di Parsing
- **LL(k)**: Top-down, facile da implementare ma limitato.
- **LALR**: Potente (usato da Yacc/Bison), gestisce grammatiche complesse.
- **PEG (Parsing Expression Grammars)**: Deterministico, evita ambiguità ed è molto usato nei transpiler moderni.

---

## 3. L'Albero Sintattico Astratto (AST)
L'AST è la rappresentazione intermedia del codice. In un sistema BDI, l'AST deve catturare:
*   **Trigger**: L'evento che attiva il piano.
*   **Context**: La condizione logica da valutare tramite unificazione.
*   **Body**: La sequenza di istruzioni (azioni, update di credenze, nuovi obiettivi).
*   **Annotazioni**: Metadati associati a letterali o piani.

Nel tuo transpiler, l'AST viene poi visitato per generare le classi C++ corrispondenti ai piani.

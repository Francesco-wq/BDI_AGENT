// Stato iniziale della fabbrica
macchina(tornio, operativa).
macchina(pressa, operativa).
macchina(saldatrice, operativa).
produzione(attiva).

// Obiettivo iniziale: monitoraggio continuo
+!start : true <- 
    .print("Factory Manager avviato. Inizio monitoraggio...");
    !!monitora_macchine.

// Piano: Controllo periodico (usa !! per creare un'intenzione parallela)
+!monitora_macchine : produzione(attiva) <-
    .print("Controllo integrità sistema...");
    ?controllo_guasti;
    .wait(5000);
    !!monitora_macchine.

// Piano: Verifica se ci sono guasti (Uso di .findall)
+!controllo_guasti : true <-
    .findall(M, macchina(M, guasta), ListaGuasti);
    !gestisci_guasti(ListaGuasti).

// Piano: Gestione lista vuota (nessun guasto)
+!gestisci_guasti([]) : true <- 
    .print("Nessun guasto rilevato. Tutto procede regolarmente.").

// Piano: Gestione lista con guasti
+!gestisci_guasti([H|T]) : true <-
    .print("ATTENZIONE: Rilevato guasto su macchina: ", H);
    !ripara(H);
    !gestisci_guasti(T).

// Piano: Riparazione d'emergenza (priorità alta se è la pressa)
+!ripara(pressa) : true <-
    .print("EMERGENZA: La pressa è critica! Fermo la produzione.");
    -produzione(attiva);
    +produzione(ferma);
    chiama_tecnico(pressa);
    !aspetta_riparazione(pressa).

+!ripara(M) : M \== pressa <-
    .print("Segnalazione riparazione per macchina: ", M);
    invia_robot(M).

// Piano: Reazione a messaggi esterni (es. da un sensore)
+guasto(M)[source(S)] : not macchina(M, guasta) <-
    .print("Ricevuta segnalazione guasto da ", S, " per la macchina ", M);
    -macchina(M, operativa);
    +macchina(M, guasta);
    !!controllo_guasti.

// Piano: Ripristino produzione
+!aspetta_riparazione(M) : riparata(M) <-
    .print("Macchina ", M, " riparata. Ripristino produzione.");
    -produzione(ferma);
    +produzione(attiva);
    -macchina(M, guasta);
    +macchina(M, operativa);
    !!monitora_macchine.

// Credenze iniziali
batteria(100).
posizione(caricabatterie).
stanza(cucina).
stanza(soggiorno).
sporco(soggiorno).

// Obiettivo iniziale
+!start : true <- 
    .print("Robot pronto per le pulizie");
    !ispeziona.

// Piano: Ispeziona le stanze
+!ispeziona : batteria(B) & B > 30 <-
    .print("Batteria sufficiente (", B, "%). Inizio ispezione...");
    !pulisci_se_sporco.

// Piano: Vai a caricare se batteria bassa
+!ispeziona : batteria(B) & B <= 30 <-
    .print("Batteria bassa (", B, "%). Vado a ricaricare.");
    !ricarica.

// Piano: Cerca stanze sporche
+!pulisci_se_sporco : sporco(S) <-
    .print("Trovato sporco in: ", S);
    muoviti(S);
    -posizione(caricabatterie);
    +posizione(S);
    pulisci(S);
    -sporco(S);
    .print("Stanza ", S, " pulita!");
    !ispeziona.

+!pulisci_se_sporco : not sporco(_) <-
    .print("Tutte le stanze sono pulite. Riposo.");
    muoviti(caricabatterie);
    -posizione(soggiorno);
    -posizione(cucina);
    +posizione(caricabatterie).

// Piano: Ricarica
+!ricarica : posizione(caricabatterie) <-
    .print("In carica...");
    -batteria(_);
    +batteria(100);
    .print("Ricarica completata.");
    !ispeziona.

+!ricarica : not posizione(caricabatterie) <-
    muoviti(caricabatterie);
    -posizione(_);
    +posizione(caricabatterie);
    !ricarica.

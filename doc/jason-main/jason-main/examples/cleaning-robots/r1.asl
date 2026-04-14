// --- REGOLE INIZIALI ---
// Definisce cosa significa essere "presso" (at) una posizione P.
// L'agente crede di essere in P se la posizione di P (X,Y) coincide con la sua posizione attuale (X,Y).
at(P) :- pos(P,X,Y) & pos(r1,X,Y).

// --- OBIETTIVO INIZIALE ---
// Al suo avvio, l'agente riceve l'obiettivo di "controllare gli slot" (esplorare).
!check(slots).

// --- PIANI ---

// 1. Piano per esplorare (eseguito quando non ha spazzatura)
+!check(slots) : not garbage(r1)
   <- next(slot);    // Azione esterna: l'ambiente sposta il robot allo slot successivo
      !check(slots). // Ri-aggiunge l'obiettivo a se stesso (loop di esplorazione)

// 2. Quando l'agente "percepisce" di avere spazzatura (aggiunta del belief garbage(r1))
+garbage(r1) : not .desire(carry_to(r2))
   <- !carry_to(r2). // Se non lo sta già facendo, crea il desiderio di portarla a r2

// 3. Piano per trasportare la spazzatura a un robot R (r2)
+!carry_to(R)
   <- .drop_desire(check(slots)); // Smette temporaneamente di esplorare
      
      // Memorizza la posizione attuale come "last" per tornare qui dopo
      ?pos(r1,X,Y);     // Query: chiede alla propria Belief Base la posizione attuale
      -+pos(last,X,Y);  // belief update (-+): aggiorna o aggiunge il punto di ritorno

      !take(garb,R);    // Sotto-obiettivo: prendi la spazzatura e portala a R
      !at(last);        // Torna dove avevi interrotto l'esplorazione
      !!check(slots).   // Ricomincia ad esplorare (!! indica che il goal è aggiunto come nuova intenzione)

// 4. Sotto-piano per raccogliere un oggetto S e portalo alla posizione L
+!take(S,L)
   <- !ensure_pick(S);  // Assicurati di aver raccolto l'oggetto
      !at(L);           // Vai alla posizione L
      drop(S).          // Azione esterna: rilascia l'oggetto

// 5. Garantisce la raccolta (riprova finché non ha raccolto tutto)
+!ensure_pick(S) : garbage(r1)
   <- pick(garb);       // Azione esterna: raccogli un pezzo
      !ensure_pick(S).  // Ricorsione per controllare se c'è altro
+!ensure_pick(_).       // Caso base: se non c'è più spazzatura, il piano termina con successo

// 6. Piani per spostarsi in una posizione L
+!at(L) : at(L).        // Se sono già lì (grazie alla regola iniziale), non fare nulla
+!at(L) <- ?pos(L,X,Y); // Altrimenti: cerca le coordinate di L
           move_towards(X,Y); // Azione esterna: fai un passo verso la meta
           !at(L).      // Ripeti finché non arrivi (ricorsione)

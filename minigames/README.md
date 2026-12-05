# 🧠 VESNAPRO BDI — Suite Unificata di Minigiochi & White-Box Debugger (`minigames/`)

Questa cartella raccoglie **tutti i minigiochi del progetto** (sia i **4 nuovi minigiochi White-Box di debugging BDI** sia i **2 minigiochi preesistenti** `sims_bdi_game` e `cleaner_robot_demo`) all'interno di un unico progetto Godot 4 avviabile dal **Menu Hub Unificato** (`res://scenes/main_hub.tscn`), oltre a mantenere le copie autonome nelle sottocartelle `minigames/sims_bdi_game/` e `minigames/cleaner_robot_demo/`.

---

## 🚀 Avvio Rapido

```bash
# Avvia il Menu Hub Unificato con tutti i 6 minigiochi (Tasti rapidi 1..6)
./minigames/run_minigames.sh

# Oppure avvia direttamente uno specifico minigioco (1..6):
./minigames/run_minigames.sh 1   # MG1: Gold Miners & Contract-Net FIPA-ACL
./minigames/run_minigames.sh 2   # MG2: Smart Warehouse & Failure Recovery (-!goal)
./minigames/run_minigames.sh 3   # MG3: Maggiordomo Domestico (SLD/NAF & Catena FIPA)
./minigames/run_minigames.sh 4   # MG4: BDI Swarm Stress-Test & Frame Budget (WB1)
./minigames/run_minigames.sh 5   # MG5: BDI The Sims - Casa Condivisa Multi-Ruolo
./minigames/run_minigames.sh 6   # MG6: Cleaner & Smart Robot Demo (Plugin C++ GDExtension)

# Esegui la verifica automatica C++17 + Godot Headless E2E su tutti i 4 minigiochi:
./minigames/run_minigames.sh --verify
```

---

## 🔬 Architettura di Trasparenza White-Box (Causa $\rightarrow$ Effetto)

Per garantire la massima trasparenza tra **ciò che l'utente preme/fa** e **ciò che accade dietro le quinte nel motore BDI**, i quattro minigiochi `MG1`–`MG4` condividono l'ispettore universale [`BDIDebuggerHUD`](scripts/core/bdi_debugger_hud.gd) e l'esecutore AgentSpeak [`BDIUniversalAgent`](scripts/core/bdi_universal_agent.gd):

1. **Barra di Controllo Esecuzione (in alto)**:
   - `▶ Auto (60Hz)`: esecuzione continua in tempo reale.
   - `⏸ Pausa BDI`: congela i cicli deliberativi BDI per ispezionare con calma la mente degli agenti.
   - `⏭ Step +1 Ciclo BDI`: avanza **esattamente di 1 singolo ciclo di ragionamento BDI** su tutti gli agenti per seguire passo-passo l'evoluzione di EventQueue, Unificazione MGU, regole di Horn e Intenzioni.
2. **Box "Catena Causa $\rightarrow$ Effetto" (in alto a destra)**:
   - Ogni volta che l'utente preme un pulsante o clicca sulla mappa 2D, mostra istantaneamente i 4 anelli della catena:
     1. **1. INPUT UTENTE**: quale pulsante o elemento della mappa è stato premuto;
     2. **2. CHIAMATA API BDI**: l'esatta invocazione (`post_event`, `add_belief`, `remove_belief`, `BDIActionHandle.fail()`);
     3. **3. EVENTO GENERATO ($E$)**: il trigger AgentSpeak inserito in coda (`+!goal`, `-!goal`, `+belief`, `-belief`);
     4. **4. REAZIONE PIANO BDI**: quale regola di Horn SLD/NAF viene verificata e quale piano `.asl` viene attivato.
3. **3 Tab di Ispezione Live (a destra)**:
   - **🧠 Mente BDI ($B, D, I, \text{MGU}$)**: mostra l'ultima unificazione `bdi::UnionFind` (MGU), l'ultima query SLD+NAF, lo stato del ponte `BDIActionHandle` (`WAITING` / `OK` / `FAIL`), tutti i fatti della **Belief Base ($B$)**, la tabella di verità delle **Regole di Horn** (`[VERA]` / `[FALSA]`), la **Coda Eventi ($E$)** e lo **Stack Intenzioni ($I$)**.
   - **📄 Codice `.ASL` Live**: mostra il file sorgente `.asl` dell'agente selezionato **evidenziando in giallo in tempo reale (`▶`) le righe del piano attualmente in esecuzione**.
   - **📡 Trace & FIPA Log**: registro cronologico codificato a colori di tutte le mutazioni epistemiche, messaggi FIPA-ACL (`.send`) e azioni Godot.
4. **Tabella di Verità Live On-Canvas (in basso sulla mappa 2D)**:
   - Mostra direttamente sotto l'arena 2D il valore di verità corrente (`VERA ✅` / `FALSA ❌`) delle regole logiche che governano il caso di debug.

---

## 🔍 I Quattro Casi di Debugging Guidati (`MG1`–`MG4`)

### Caso di Debug 1 — `MG1`: Gold Miners & Contract-Net FIPA-ACL
* **File AgentSpeak**: [`asl/miner_leader.asl`](asl/miner_leader.asl), [`asl/gold_miner.asl`](asl/gold_miner.asl)
* **Cosa dimostra**: Comunicazione multi-agente FIPA-ACL (`.send` con performative `achieve` e `tell`), Unificazione MGU (`{Sector = sec_north, Miner = gold_miner_1}`), delega di obiettivi quando lo zaino è pieno (`bag_full :- not carrying(none)`) e gestione prioritaria della batteria (`low_battery :- battery(15)`).
* **Passaggi di Debug trasparenti**:
  1. Premi **`⛏ Pepita Settore Nord`** (o clicca direttamente sul Settore Nord nella mappa 2D): il Leader riceve `+!report_gold_found(sec_north)`, verifica la regola NAF `can_dispatch(sec_north)` e invia una busta FIPA viola `achieve: collect_gold(sec_north)` a `Miner 1`.
  2. Premi **`🎒 Zaino Pieno Miner 1 (Delega)`**: inietta `+carrying(granite_load)` su `Miner 1` + `+!collect_gold(sec_east)`. Osserva nella Tabella di Verità la regola NAF `bag_full :- not carrying(none)` diventare **VERA ✅**: `Miner 1` attiva il piano di delega e invia `.send(miner_leader, achieve, report_gold_found(sec_east))` al Leader!
  3. Premi **`🔋 Scarica Batteria Miner 1 (15%)`**: la regola `low_battery :- battery(15)` diventa **VERA ✅** e costringe `Miner 1` ad eseguire il sottogoal `!recharge_miner` al Dock prima di tornare a scavare.

### Caso di Debug 2 — `MG2`: Smart Warehouse & Failure Recovery (`-!goal`)
* **File AgentSpeak**: [`asl/warehouse_dispatcher.asl`](asl/warehouse_dispatcher.asl), [`asl/warehouse_robot.asl`](asl/warehouse_robot.asl)
* **Cosa dimostra**: Sospensione asincrona tramite `BDIActionHandle`, fallimento di un'azione esterna (`BDIActionHandle.fail()`) e attivazione automatica del **Piano di Ripristino Fallimento (`-!deliver_pkg(Order, Shelf)`)** con riassegnazione FIPA al robot di backup (`Robot Beta`).
* **Passaggi di Debug trasparenti**:
  1. Premi **`📦 Ordine #101 (Scaffale A)`**: il Dispatcher invia `.send(warehouse_robot_1, achieve, deliver_pkg(ord_101, shelf_a))` a `Robot Alpha`.
  2. Mentre `Robot Alpha` si muove (oppure cliccando **`🚧 Blocca/Sblocca Corridoio A`** sulla mappa o nella barra), premi **`💥 SABOTA ROBOT ALPHA (-!goal)`**:
     - Dietro le quinte viene invocato `fail_current_action()` (`BDIActionHandle.fail()`).
     - L'intenzione `+!deliver_pkg(ord_101, shelf_a)` viene abortita e il motore BDI genera automaticamente l'evento di **Goal Deletion `-!deliver_pkg(ord_101, shelf_a)`**.
     - Nel pannello `.ASL Live` vedrai illuminarsi il piano `-!deliver_pkg(Order, Shelf)` (riga 31 di `warehouse_robot.asl`): `Robot Alpha` registra `+obstacle_detected(shelf_a)`, rientra all'Hub e invia `.send(warehouse_dispatcher, achieve, reroute_order(ord_101, shelf_a))` che fa partire **`Robot Beta` (Backup)**!

### Caso di Debug 3 — `MG3`: Maggiordomo Domestico (SLD/NAF & Catena FIPA)
* **File AgentSpeak**: [`asl/butler_robot.asl`](asl/butler_robot.asl), [`asl/house_owner.asl`](asl/house_owner.asl), [`asl/supermarket_vendor.asl`](asl/supermarket_vendor.asl)
* **Cosa dimostra**: Selezione contestuale pura tra **3 piani alternativi con lo stesso identico trigger `+!bring_beer`**, discriminati esclusivamente dal risolutore SLD con Negation-As-Failure (`not`):
  1. `can_serve_owner :- stock_available(beer) & health_limit_ok(owner)` $\rightarrow$ **Piano 1** (Preleva birra dal Frigo e serve al Divano).
  2. `needs_restock :- not stock_available(beer)` $\rightarrow$ **Piano 2** (Frigo vuoto! Invia ordine FIPA al `Supermarket`, attende il furgone corriere alla Porta, rifornisce il Frigo e serve la birra).
  3. `limit_exceeded :- not health_limit_ok(owner)` $\rightarrow$ **Piano 3** (Limite medico 3/3 superato! Rifiuta l'alcol, va al Lavello Cucina e porta Acqua salutare).
* **Passaggi di Debug trasparenti**:
  - Usa i pulsanti **`🍺 1. Chiedi Birra`**, **`🧊 2. Svuota Frigo`**, **`⚕️ 3. Supera Limite Salute`** (o i pulsanti combo **4** e **5**) osservando la **Tabella di Verità Live** in basso accendersi in verde, giallo o rosso a seconda del ramo SLD/NAF attivo!

### Caso di Debug 4 — `MG4`: BDI Swarm Stress-Test & Frame Budget (`WB1`)
* **File AgentSpeak**: [`asl/swarm_agent.asl`](asl/swarm_agent.asl)
* **Cosa dimostra**: Scalabilità real-time di uno sciame di $N \in \{36, 100, 225\}$ agenti BDI concorrenti sottoposti a Onde Percettive Broadcast, collegandosi direttamente alla **Tabella 6.3 (`WB1.5`) della Tesi** (soglie `1.50 ms` AI Slice, `8.33 ms` 120 FPS, `16.67 ms` 60 FPS).
* **Passaggi di Debug trasparenti**:
  1. Premi **`☢️ 1. Onda Pericolo (+hazard)`**: broadcast di `+hazard_alert(core)` e `+!react_wave(core)` $\rightarrow$ la regola `must_evacuate :- hazard_alert(core) & energy_ok(true)` diventa **VERA ✅** e l'intero sciame evacua radialmente sul perimetro esterno.
  2. Premi **`⚡ 2. Onda Anomalia (NAF)`**: rimuove `-hazard_alert(core)` e inietta `+anomaly_detected(core)` $\rightarrow$ grazie a `not hazard_alert(core)`, la regola NAF `can_stabilize` diventa **VERA ✅** e lo sciame converge sull'anello di contenimento interno.
  3. Premi **`🔋 4. Scarica Energia Node #0`** e poi **`☢️ 1. Onda Pericolo`**: `swarm_0` (diventato viola) ha `-energy_ok(true)`, quindi la sua guardia `must_evacuate` valuta **FALSA ❌** e resta fermo mentre tutti gli altri $N-1$ nodi evacuano! Clicca su qualsiasi nodo nella mappa 2D per ispezionarne la mente in tempo reale.


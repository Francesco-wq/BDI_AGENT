# BDI The Sims - Autonomous Multi-Agent Life Simulator
## Simulazione Multi-Agente con Ruoli, Regole Formali e File `.asl` Dedicati

Questo gioco è un progetto dimostrativo **completamente a parte** rispetto alla simulazione dei robot pulitori, sviluppato in **Godot Engine 4** per mostrare in modo interattivo e visivo l'efficienza, l'autonomia e le potenzialità della tecnologia **BDI (Belief-Desire-Intention)** e del linguaggio **AgentSpeak(L)**.

---

## 🎯 Il Perno del Gioco: Ruoli, Regole e File `.asl` Indipendenti

Il cuore architetturale della simulazione si basa su tre pilastri:
1. **Ruoli e Mansioni Specializzate**: I personaggi non sono semplici automi generici, ma membri attivi di una comunità domestica, ognuno con una vocazione, doveri e responsabilità uniche per il sostentamento della casa.
2. **Regole di Inferenza Logica (`Head :- Body.`)**: Ogni agente valuta la realtà domestica tramite regole logiche di primo ordine che deducono quando scattano doveri, urgenze e idoneità.
3. **File `.asl` Dedicato per Ciascun Personaggio**: Ciascun Sim carica e interpreta al runtime il proprio file sorgente AgentSpeak(L), visibile direttamente dall'interfaccia di gioco tramite il visualizzatore ASL integrato.

---

## 👥 I Personaggi e i loro Ruoli BDI

### 1. 🍳 Alice — Ruolo: Chef di Casa & Gestore Dispensa
* **File ASL**: `res://asl/sim_alice_chef.asl`
* **Mansione**: Rifornire la dispensa, monitorare la fame dei coinquilini e preparare pasti caldi per tutti sui fornelli, servendoli poi sul tavolo da pranzo.
* **Regole di Inferenza del Ruolo (`.asl`)**:
  * `duty_cook :- household_hungry & fridge_stocked & kitchen_clean.`
  * `household_hungry :- hungry_roommates(N) & N >= 1.`
  * `needs_groceries :- fridge_empty & family_funds(F) & F >= 40.`
  * `kitchen_clean :- not stove_dirty.`
* **Piani di Ruolo**:
  * `+!evaluate_duties : duty_cook <- !cook_family_feast.`
  * `+!cook_family_feast : true <- interact_object("stove"); serve_meal_on("dining_table"); ...`
  * `+!restock_pantry : true <- buy_groceries(40); interact_object("fridge"); ...`

---

### 2. 💻 Bob — Ruolo: Freelance Developer & Tech Freelancer
* **File ASL**: `res://asl/sim_bob_coder.asl`
* **Mansione**: Lavorare al computer workstation per completare contratti software, incassando fondi familiari (§ Simoleons) per sostenere le spese della casa; gestire lo stress e il sonno con la caffeina.
* **Regole di Inferenza del Ruolo (`.asl`)**:
  * `deadline_urgent :- sprint_progress(P) & P < 70.`
  * `can_code :- energy(E) & E >= 20 & not mental_burnout.`
  * `mental_burnout :- fun(F) & F < 25.`
  * `needs_caffeine :- energy(E) & E < 50 & deadline_urgent.`
  * `duty_work :- deadline_urgent & can_code.`
* **Piani di Ruolo**:
  * `+!evaluate_duties : duty_work <- !develop_software_sprint.`
  * `+!develop_software_sprint : true <- interact_object("computer"); earn_funds(120); ...`
  * `+!drink_espresso : true <- interact_object("coffee_machine"); ...`

---

### 3. 🧹 Charlie — Ruolo: Housekeeper & Manutentore
* **File ASL**: `res://asl/sim_charlie_cleaner.asl`
* **Mansione**: Ispezionare la casa, igienizzare il bagno (doccia e lavandino), ripulire i fornelli dopo che Alice cucina e sparecchiare il tavolo da pranzo dopo i pasti dei coinquilini.
* **Regole di Inferenza del Ruolo (`.asl`)**:
  * `urgent_sanitation :- bathroom_dirty | dirty_dishes.`
  * `house_messy :- dirty_objects_count(D) & D >= 1.`
  * `ready_to_clean :- energy(E) & E >= 15.`
  * `duty_clean :- (urgent_sanitation | house_messy) & ready_to_clean.`
* **Piani di Ruolo**:
  * `+!evaluate_duties : urgent_sanitation & ready_to_clean <- !sanitize_urgent_area.`
  * `+!evaluate_duties : duty_clean <- !clean_and_organize_house.`
  * `+!clean_and_organize_house : true <- interact_object("dining_table"); interact_object("sink"); ...`

---

## 🔄 Emergenza Multi-Agente e Cooperazione BDI

I tre agenti formano un **ecosistema domestico cooperativo completo**:
1. **Alice cucina** sui fornelli quando qualcuno ha fame e serve il pasto sul tavolo da pranzo (`dining_table.serve_meal()`), sporcando i fornelli.
2. **Bob e Charlie** rilevano la credenza `food_served_ready` e si recano al tavolo da pranzo per consumare il pasto preparato da Alice, lasciando stoviglie sporche (`dirty_dishes`).
3. **Charlie** rileva le stoviglie sporche e i fornelli tramite la regola `duty_clean` e si attiva autonomamente per igienizzare e riordinare la cucina e il bagno.
4. **Bob** lavora al computer per incassare § Simoleons, rimpinguando il bilancio familiare con cui Alice acquista le provviste per la dispensa.

---

## 🧠 BDI Engine Mind Inspector & Visualizzatore ASL

L'HUD a schermo offre un pannello ispettivo diviso in due schede:
1. **⚡ Scheda Regole & Cognizione**:
   * **Latenza di Deliberazione**: telemetria in tempo reale ($~1.0\text{--}1.5\,\mu s$).
   * **Regole del Ruolo Attive (Live Inference Engine)**: lista di tutte le regole logiche estratte dal file `.asl`, con badge dinamico:
     * `[VERA]` (Verde brillante) se le condizioni sono soddisfatte in questo istante.
     * `[FALSA]` (Grigio) se le premesse non sono attualmente verificate.
   * **Credenze Attive (BeliefBase)**: visualizzazione dei predicati (`hunger(X)`, `sprint_progress(Y)`, `location(...)`).
   * **Registro Eventi BDI**: log cronologico di ogni intenzione adottata ed eseguita.
2. **📄 Scheda File ASL (.asl)**:
   * Mostra il **codice sorgente completo e non troncato del file `.asl`** del Sim correntemente selezionato, permettendo al giocatore o all'esaminatore di verificare direttamente la sintassi formale AgentSpeak(L).

---

## 🕹️ Comandi del Giocatore (Player Interaction & Override)

* **Selezione Sim**: Clic con il mouse sinistro su Alice, Bob o Charlie per selezionarli (appare il Plumbob animato in cima alla testa).
* **Barra dei Comandi (in basso al centro)**:
  * *Azioni Base*: 🍎 Mangia, 🛌 Dormi, 🚿 Doccia.
  * *Azioni Esclusive di Ruolo* (cambiano dinamicamente in base al Sim selezionato):
    * Se Alice (Chef): `[🍳 Cucina per Tutti]`, `[🍲 Snack Dispensa]`, `[🛒 Spesa (§40)]`.
    * Se Bob (Coder): `[💻 Sprint Software]`, `[☕ Espresso Focus]`, `[🎮 Pausa Gaming]`.
    * Se Charlie (Housekeeper): `[🧹 Pulisci Casa]`, `[✨ Sanifica Bagno]`, `[🧼 Sparecchia Tavola]`.
* **Velocità Simulazione**: Pausa (⏸), 1x (▶), 2x (⏩), 4x (⏭).
* **Movimento Telecamera**: Tasti freccia o **WASD** per scorrere la visuale top-down della casa.

---

## 📁 Struttura della Cartella (`sims_bdi_game/`)

```
sims_bdi_game/
├── project.godot                     # Configurazione Godot Engine 4
├── run_game.sh                       # Script per avviare il gioco
├── README.md                         # Documentazione completa dell'architettura
├── asl/                              # Specifiche formali AgentSpeak(L) dei Sim
│   ├── sim_alice_chef.asl            # File ASL Alice (Chef di Casa)
│   ├── sim_bob_coder.asl             # File ASL Bob (Freelance Coder)
│   ├── sim_charlie_cleaner.asl       # File ASL Charlie (Housekeeper)
│   ├── sim_alice.asl                 # Alias ASL Alice
│   ├── sim_bob.asl                   # Alias ASL Bob
│   └── sim_charlie.asl               # Alias ASL Charlie
├── scenes/
│   ├── sims_main.tscn                # Scena principale top-down con la casa e l'HUD
│   ├── sim_character.tscn            # Scena del personaggio Sim (Plumbob, avatar, fumetti)
│   └── interactive_object.tscn       # Oggetto d'arredo (frigo, letto, fornelli, PC, tavolo)
├── scripts/
│   ├── sim_agent.gd                  # Motore BDI del Sim con parser ASL e inference engine
│   ├── sims_hud.gd                   # HUD con indicatori di ruolo, bisogni e visualizzatore ASL
│   ├── interactive_object.gd         # Logica oggetti (sporcizia, cibo servito, interazioni)
│   └── sims_main.gd                  # Gestione globale della casa, fondi ed eventi
└── addons/
    └── bdi_agent/                    # Plugin GDExtension C++ nativo compilato
```

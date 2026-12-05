extends CanvasLayer
class_name SimsHUD

# Riferimenti nodi UI - Barra Superiore
@onready var clock_label: Label = $TopBar/HBox/ClockLabel
@onready var funds_label: Label = $TopBar/HBox/FundsLabel
@onready var fps_label: Label = $TopBar/HBox/FPSLabel

# Selezione Sim e Ruolo
@onready var sim_name_label: Label = $BottomLeftPanel/Margin/VBox/Header/SimNameLabel
@onready var sim_role_badge: Label = $BottomLeftPanel/Margin/VBox/Header/SimTraitLabel
@onready var sim_role_desc: Label = $BottomLeftPanel/Margin/VBox/RoleDescLabel
@onready var sim_intention_label: Label = $BottomLeftPanel/Margin/VBox/IntentionLabel

# Barre dei bisogni
@onready var bar_hunger: ProgressBar = $BottomLeftPanel/Margin/VBox/NeedsGrid/HungerBar
@onready var bar_energy: ProgressBar = $BottomLeftPanel/Margin/VBox/NeedsGrid/EnergyBar
@onready var bar_hygiene: ProgressBar = $BottomLeftPanel/Margin/VBox/NeedsGrid/HygieneBar
@onready var bar_fun: ProgressBar = $BottomLeftPanel/Margin/VBox/NeedsGrid/FunBar
@onready var bar_social: ProgressBar = $BottomLeftPanel/Margin/VBox/NeedsGrid/SocialBar

# Comandi Dinamici di Ruolo
@onready var btn_role1: Button = $CommandBar/HBox/BtnRole1
@onready var btn_role2: Button = $CommandBar/HBox/BtnRole2
@onready var btn_role3: Button = $CommandBar/HBox/BtnRole3

# Telemetria e Ispettore BDI (RightInspector)
@onready var latency_label: Label = $RightInspector/Margin/VBox/LatencyLabel
@onready var asl_path_label: Label = $RightInspector/Margin/VBox/AslPathLabel
@onready var rules_container: VBoxContainer = $RightInspector/Margin/VBox/TabsContainer/CognitionView/RulesScroll/RulesList
@onready var beliefs_label: Label = $RightInspector/Margin/VBox/TabsContainer/CognitionView/BeliefsLabel
@onready var log_text: RichTextLabel = $RightInspector/Margin/VBox/TabsContainer/CognitionView/LogText
@onready var asl_source_view: RichTextLabel = $RightInspector/Margin/VBox/TabsContainer/ASLView/ASLCodeText

# Schede Inspector
@onready var btn_tab_cognition: Button = $RightInspector/Margin/VBox/TabButtons/BtnTabCognition
@onready var btn_tab_asl: Button = $RightInspector/Margin/VBox/TabButtons/BtnTabASL
@onready var cognition_view: Control = $RightInspector/Margin/VBox/TabsContainer/CognitionView
@onready var asl_view: Control = $RightInspector/Margin/VBox/TabsContainer/ASLView

# Barra Selezione Rapida Sim
@onready var btn_select_alice: Button = get_node_or_null("SimSelectorBar/HBox/BtnSelectAlice")
@onready var btn_select_bob: Button = get_node_or_null("SimSelectorBar/HBox/BtnSelectBob")
@onready var btn_select_charlie: Button = get_node_or_null("SimSelectorBar/HBox/BtnSelectCharlie")

var current_sim: SimAgent = null
var sim_time_hours: float = 8.0
var sim_time_speed: float = 1.0

signal action_ordered(action_name: String, target_obj: String)
signal speed_changed(new_speed: float)
signal sim_switch_requested(sim_id: String)

func _ready():
	_setup_button_signals()
	_show_cognition_tab(true)

func _process(delta: float):
	# Aggiorna FPS
	if fps_label:
		fps_label.text = "FPS: %d (%.2f ms)" % [Engine.get_frames_per_second(), 1000.0 / max(1, Engine.get_frames_per_second())]

	# Aggiorna orologio Sim
	sim_time_hours += (delta * sim_time_speed) / 20.0
	if sim_time_hours >= 24.0:
		sim_time_hours -= 24.0
	
	var hrs = int(sim_time_hours)
	var mins = int((sim_time_hours - hrs) * 60.0)
	if clock_label:
		clock_label.text = "🕒 %02d:%02d" % [hrs, mins]

	# Aggiorna statistiche del Sim selezionato
	if current_sim:
		_update_sim_display()

func set_selected_sim(sim: SimAgent):
	current_sim = sim
	if sim_name_label:
		sim_name_label.text = sim.sim_name
	if sim_role_badge:
		sim_role_badge.text = "[%s %s]" % [sim.role_icon, sim.role_title.to_upper()]
		sim_role_badge.modulate = sim.avatar_color
	if sim_role_desc:
		sim_role_desc.text = sim.role_description
	if asl_path_label:
		asl_path_label.text = "📄 " + sim.asl_file_path

	if btn_select_alice:
		btn_select_alice.modulate = Color(0.3, 1.0, 0.4) if sim.sim_id == "alice" else Color(0.75, 0.75, 0.75, 0.8)
	if btn_select_bob:
		btn_select_bob.modulate = Color(0.3, 1.0, 0.4) if sim.sim_id == "bob" else Color(0.75, 0.75, 0.75, 0.8)
	if btn_select_charlie:
		btn_select_charlie.modulate = Color(0.3, 1.0, 0.4) if sim.sim_id == "charlie" else Color(0.75, 0.75, 0.75, 0.8)

	_update_role_command_buttons()
	_update_asl_code_view()
	add_log_message("[SELEZIONE] Selezionato %s (Ruolo: %s)" % [sim.sim_name, sim.role_title])
	_update_sim_display()

func _update_role_command_buttons():
	if not current_sim:
		return
	match current_sim.role_id:
		"chef":
			btn_role1.text = "🍳 Cucina per Tutti"
			btn_role2.text = "🍲 Snack Dispensa"
			btn_role3.text = "🛒 Spesa (§40)"
		"coder":
			btn_role1.text = "💻 Sprint Software"
			btn_role2.text = "☕ Espresso Focus"
			btn_role3.text = "🎮 Pausa Gaming"
		"housekeeper":
			btn_role1.text = "🧹 Pulisci Casa"
			btn_role2.text = "✨ Sanifica Bagno"
			btn_role3.text = "🧼 Sparecchia Tavola"

func _update_sim_display():
	if not current_sim:
		return

	if sim_intention_label:
		sim_intention_label.text = "Intenzione BDI: %s" % current_sim.current_intention

	# Gestione dinamica pulsante Dormi/Sveglia
	var btn_sleep = get_node_or_null("CommandBar/HBox/BtnSleep")
	if btn_sleep:
		if current_sim.is_sleeping:
			btn_sleep.text = "💤 Sveglia"
			btn_sleep.modulate = Color(1.0, 0.85, 0.2)
		else:
			btn_sleep.text = "🛌 Dormi"
			btn_sleep.modulate = Color(1.0, 1.0, 1.0)

	# Mutua esclusione: se il Sim è impegnato o dorme, disattiva temporaneamente i comandi concorrenti
	var is_busy = current_sim.is_sleeping or (current_sim.state == current_sim.SimState.INTERACTING and current_sim.is_locked_action)
	var btn_eat = get_node_or_null("CommandBar/HBox/BtnEat")
	var btn_shower = get_node_or_null("CommandBar/HBox/BtnShower")
	if is_busy:
		if btn_eat: btn_eat.disabled = true
		if btn_shower: btn_shower.disabled = true
		if btn_role1: btn_role1.disabled = true
		if btn_role2: btn_role2.disabled = true
		if btn_role3: btn_role3.disabled = true
	else:
		if btn_eat: btn_eat.disabled = false
		if btn_shower: btn_shower.disabled = false
		if btn_role1: btn_role1.disabled = false
		if btn_role2: btn_role2.disabled = false
		if btn_role3: btn_role3.disabled = false

	# Aggiorna barre bisogni
	_set_bar_value(bar_hunger, current_sim.hunger)
	_set_bar_value(bar_energy, current_sim.energy)
	_set_bar_value(bar_hygiene, current_sim.hygiene)
	_set_bar_value(bar_fun, current_sim.fun)
	_set_bar_value(bar_social, current_sim.social)

	# Telemetria BDI
	if latency_label:
		latency_label.text = "Latenza Deliberazione BDI: %.2f µs" % current_sim.bdi_latency_us

	# Regole del Ruolo attive/inattive
	_update_rules_display()

	# Credenze
	if beliefs_label:
		var txt = "Credenze Attive (BeliefBase):\n"
		for b in current_sim.active_beliefs:
			txt += " • " + str(b) + "\n"
		beliefs_label.text = txt

func _update_rules_display():
	if not rules_container or not current_sim:
		return
	
	# Ricrea le etichette delle regole del ruolo
	for child in rules_container.get_children():
		child.queue_free()
		
	for rule in current_sim.asl_rules:
		var lbl = Label.new()
		var is_ok = rule["is_satisfied"]
		var prefix = "[VERA] " if is_ok else "[FALSA] "
		lbl.text = prefix + rule["name"] + " :- " + rule["body"]
		lbl.add_theme_font_size_override("font_size", 10)
		lbl.modulate = Color(0.2, 1.0, 0.4) if is_ok else Color(0.65, 0.65, 0.65, 0.8)
		rules_container.add_child(lbl)

func _update_asl_code_view():
	if asl_source_view and current_sim:
		asl_source_view.text = current_sim.raw_asl_code

func _set_bar_value(bar: ProgressBar, val: float):
	if bar:
		bar.value = val
		if val > 60.0:
			bar.modulate = Color(0.2, 0.9, 0.3)
		elif val > 25.0:
			bar.modulate = Color(1.0, 0.8, 0.1)
		else:
			bar.modulate = Color(0.9, 0.2, 0.2)

func update_funds(amount: int):
	if funds_label:
		funds_label.text = "💵 § %d" % amount

func add_log_message(msg: String):
	if log_text:
		log_text.append_text(msg + "\n")

func _show_cognition_tab(show_cog: bool):
	if cognition_view: cognition_view.visible = show_cog
	if asl_view: asl_view.visible = not show_cog
	if btn_tab_cognition: btn_tab_cognition.modulate = Color(1, 1, 1, 1) if show_cog else Color(0.7, 0.7, 0.7, 0.7)
	if btn_tab_asl: btn_tab_asl.modulate = Color(1, 1, 1, 1) if not show_cog else Color(0.7, 0.7, 0.7, 0.7)

func _setup_button_signals():
	# Schede Tab
	if btn_tab_cognition:
		btn_tab_cognition.pressed.connect(func(): _show_cognition_tab(true))
	if btn_tab_asl:
		btn_tab_asl.pressed.connect(func(): _show_cognition_tab(false))

	# Barra Selezione Rapida Sim
	if btn_select_alice: btn_select_alice.pressed.connect(func(): sim_switch_requested.emit("alice"))
	if btn_select_bob: btn_select_bob.pressed.connect(func(): sim_switch_requested.emit("bob"))
	if btn_select_charlie: btn_select_charlie.pressed.connect(func(): sim_switch_requested.emit("charlie"))

	# Comandi Base
	var btn_eat = get_node_or_null("CommandBar/HBox/BtnEat")
	var btn_sleep = get_node_or_null("CommandBar/HBox/BtnSleep")
	var btn_shower = get_node_or_null("CommandBar/HBox/BtnShower")

	if btn_eat: btn_eat.pressed.connect(func(): action_ordered.emit("Mangia", "fridge"))
	if btn_sleep:
		btn_sleep.pressed.connect(func():
			if not current_sim: return
			if current_sim.is_sleeping:
				current_sim.wake_up()
			else:
				action_ordered.emit("Dormi", "bed_" + current_sim.sim_id)
		)
	if btn_shower: btn_shower.pressed.connect(func(): action_ordered.emit("Doccia", "shower"))

	# Comandi di Ruolo Dinamici
	if btn_role1:
		btn_role1.pressed.connect(func():
			if not current_sim: return
			match current_sim.role_id:
				"chef": action_ordered.emit("Cucina Banchetto", "stove")
				"coder": action_ordered.emit("Sprint Programmazione", "computer")
				"housekeeper": action_ordered.emit("Pulisci Casa", "dining_table")
		)
	if btn_role2:
		btn_role2.pressed.connect(func():
			if not current_sim: return
			match current_sim.role_id:
				"chef": action_ordered.emit("Snack Rapido", "fridge")
				"coder": action_ordered.emit("Espresso Focus", "coffee_machine")
				"housekeeper": action_ordered.emit("Sanifica Bagno", "shower")
		)
	if btn_role3:
		btn_role3.pressed.connect(func():
			if not current_sim: return
			match current_sim.role_id:
				"chef": action_ordered.emit("Spesa Dispensa", "fridge")
				"coder": action_ordered.emit("Pausa Gaming", "tv")
				"housekeeper": action_ordered.emit("Sparecchia Tavolo", "dining_table")
		)

	# Velocità di simulazione
	var btn_pause = get_node_or_null("TopBar/HBox/SpeedControls/BtnPause")
	var btn_1x = get_node_or_null("TopBar/HBox/SpeedControls/Btn1x")
	var btn_2x = get_node_or_null("TopBar/HBox/SpeedControls/Btn2x")
	var btn_4x = get_node_or_null("TopBar/HBox/SpeedControls/Btn4x")

	if btn_pause: btn_pause.pressed.connect(func(): _set_sim_speed(0.0))
	if btn_1x: btn_1x.pressed.connect(func(): _set_sim_speed(1.0))
	if btn_2x: btn_2x.pressed.connect(func(): _set_sim_speed(2.0))
	if btn_4x: btn_4x.pressed.connect(func(): _set_sim_speed(4.0))

func _set_sim_speed(spd: float):
	sim_time_speed = spd
	Engine.time_scale = max(0.001, spd) if spd > 0.0 else 0.0
	speed_changed.emit(spd)
	add_log_message("[SISTEMA] Velocità simulazione impostata a %.1fx" % spd)

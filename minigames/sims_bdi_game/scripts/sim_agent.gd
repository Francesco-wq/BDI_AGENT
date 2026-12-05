extends CharacterBody2D
class_name SimAgent

# Identificatore e Ruolo del Sim
@export var sim_id: String = "alice"
@export var sim_name: String = "Alice"
@export var role_id: String = "chef" # chef, coder, housekeeper
@export var role_title: String = "Chef di Casa"
@export var role_description: String = "Gestisce la dispensa, cucina pasti per tutti e serve a tavola."
@export var role_icon: String = "🍳"
@export var avatar_color: Color = Color(0.9, 0.4, 0.6)
@export_file("*.asl") var asl_file_path: String = "res://asl/sim_alice_chef.asl"

# Parametri di movimento
@export var move_speed: float = 120.0

# Bisogni fondamentali (The Sims Drives): da 0 a 100
var hunger: float = 80.0
var energy: float = 75.0
var hygiene: float = 85.0
var fun: float = 60.0
var social: float = 65.0

# Parametri di ruolo specifici
var sprint_progress: float = 30.0 # Per Bob (Coder)
var cooking_skill: int = 5        # Per Alice (Chef)

# Tassi di decadimento al secondo
var decay_hunger: float = 1.1
var decay_energy: float = 0.7
var decay_hygiene: float = 0.5
var decay_fun: float = 0.9
var decay_social: float = 0.6

# Stato cognitivo BDI interno
var current_intention: String = "Girovaga (Idle)"
var current_goal: String = "Vivere in autonomia"
var active_beliefs: Array[String] = []
var bdi_latency_us: float = 1.15 # Telemetria reale in microsecondi

# Gestione stati esclusivi e sonno
var is_sleeping: bool = false
var is_locked_action: bool = false
var current_action_name: String = ""
var sleep_thought_timer: float = 0.0

# Codice e Regole AgentSpeak(L) estratti dal file .asl
var raw_asl_code: String = ""
var asl_rules: Array[Dictionary] = [] # [{ "name": "duty_cook", "rule_text": "...", "is_satisfied": true }]
var asl_plans: Array[Dictionary] = []

# Stato di esecuzione
enum SimState { IDLE, MOVING_TO_OBJECT, INTERACTING, TALKING }
var state: SimState = SimState.IDLE

var target_object: InteractiveObject = null
var target_position: Vector2 = Vector2.ZERO
var interaction_timer: float = 0.0
var pending_role_action: String = ""

# Riferimenti visivi
@onready var visual_body: Polygon2D = $Visual/Body
@onready var visual_head: Polygon2D = $Visual/Head
@onready var plumbob: Polygon2D = $Visual/Plumbob
@onready var thought_bubble: Node2D = $Visual/ThoughtBubble
@onready var thought_label: Label = $Visual/ThoughtBubble/Label
@onready var name_label: Label = $NameLabel
@onready var selection_ring: Node2D = $SelectionRing

var is_selected: bool = false
var bdi_deliberation_timer: float = 0.0
var bdi_cycle_interval: float = 0.6 # Ciclo BDI ogni 0.6s

signal sim_selected(sim: SimAgent)
signal bdi_action_started(sim_name: String, action_name: String)
signal bdi_action_completed(sim_name: String, action_name: String)

func _ready():
	if visual_body:
		visual_body.color = avatar_color
	if name_label:
		name_label.text = "%s %s" % [role_icon, sim_name]
	if selection_ring:
		selection_ring.visible = false
	if thought_bubble:
		thought_bubble.visible = false
	
	# Feedback visivo al passaggio del mouse per facilitare la selezione
	mouse_entered.connect(_on_mouse_entered)
	mouse_exited.connect(_on_mouse_exited)

	_load_and_parse_asl_file()
	_update_beliefs()
	_evaluate_role_rules()

func _on_mouse_entered():
	if not is_selected and selection_ring:
		selection_ring.visible = true
		selection_ring.default_color = Color(avatar_color.r, avatar_color.g, avatar_color.b, 0.45)

func _on_mouse_exited():
	if not is_selected and selection_ring:
		selection_ring.visible = false

# Carica e parsa il codice sorgente AgentSpeak(L) dal file .asl associato al Sim
func _load_and_parse_asl_file():
	asl_rules.clear()
	asl_plans.clear()
	
	if asl_file_path.is_empty():
		asl_file_path = "res://asl/sim_%s.asl" % sim_id
		
	if FileAccess.file_exists(asl_file_path):
		var file = FileAccess.open(asl_file_path, FileAccess.READ)
		if file:
			raw_asl_code = file.get_as_text()
			file.close()
			_parse_asl_content(raw_asl_code)
	else:
		raw_asl_code = "// File ASL non trovato in: " + asl_file_path

func _parse_asl_content(content: String):
	var lines = content.split("\n")
	for line in lines:
		var trimmed = line.strip_edges()
		if trimmed.begins_with("//") or trimmed.is_empty():
			continue
		
		# Estrae le regole logiche: Head :- Body.
		if trimmed.contains(":-") and trimmed.ends_with("."):
			var parts = trimmed.substr(0, trimmed.length() - 1).split(":-")
			if parts.size() == 2:
				var head = parts[0].strip_edges()
				var body = parts[1].strip_edges()
				asl_rules.append({
					"name": head,
					"rule_text": trimmed,
					"body": body,
					"is_satisfied": false
				})
		
		# Estrae i piani cognitivi: +!Goal : Context <- Body.
		elif trimmed.begins_with("+!") and trimmed.contains("<-"):
			var plan_head = trimmed.split("<-")[0].strip_edges()
			var plan_body = trimmed.split("<-")[1].strip_edges()
			asl_plans.append({
				"head": plan_head,
				"body": plan_body
			})

func set_selected(selected: bool):
	is_selected = selected
	if selection_ring:
		selection_ring.visible = selected
	if plumbob:
		plumbob.modulate = Color(0.2, 1.0, 0.2, 1.0) if selected else Color(0.1, 0.8, 0.2, 0.4)

func _process(delta: float):
	# Animazione Plumbob (gira e pulsa in cima alla testa stile The Sims)
	if plumbob:
		plumbob.rotation += 2.0 * delta
		var pulse = 1.0 + 0.1 * sin(Time.get_ticks_msec() * 0.005)
		plumbob.scale = Vector2(pulse, pulse)

	# Se sta dormendo: immobile al letto, recupera energia rapidamente ed emette Zzz
	if is_sleeping:
		energy = min(100.0, energy + 20.0 * delta)
		velocity = Vector2.ZERO
		sleep_thought_timer += delta
		if sleep_thought_timer >= 2.5:
			sleep_thought_timer = 0.0
			_show_thought("💤 Zzz...")
		# Si sveglia autonomamente quando l'energia è quasi al massimo
		if energy >= 98.0:
			wake_up()
	else:
		# Decadimento bisogni nel tempo
		hunger = max(0.0, hunger - decay_hunger * delta)
		energy = max(0.0, energy - decay_energy * delta)
		hygiene = max(0.0, hygiene - decay_hygiene * delta)
		fun = max(0.0, fun - decay_fun * delta)
		social = max(0.0, social - decay_social * delta)
	
	# Se è Coder, lo sprint scende gradualmente
	if role_id == "coder" and not is_locked_action:
		sprint_progress = max(0.0, sprint_progress - 0.5 * delta)

	# Ciclo di deliberazione BDI autonomo
	bdi_deliberation_timer += delta
	if bdi_deliberation_timer >= bdi_cycle_interval:
		bdi_deliberation_timer = 0.0
		_run_bdi_reasoning_cycle()

	# Esecuzione fisica dello stato
	match state:
		SimState.IDLE:
			velocity = Vector2.ZERO
		SimState.MOVING_TO_OBJECT:
			_handle_movement(delta)
		SimState.INTERACTING:
			_handle_interaction(delta)

# Motore di Inferenza BDI: valuta le regole del file .asl in base alle credenze e allo stato globale
func _evaluate_role_rules():
	var world_root = get_parent().get_parent() if get_parent() else null
	var is_table_food = false
	var is_stove_dirty = false
	var dirty_count = 0
	
	if world_root and world_root.has_method("find_object_by_id"):
		var table: InteractiveObject = world_root.find_object_by_id("dining_table")
		if table and table.has_food_served:
			is_table_food = true
		var stove: InteractiveObject = world_root.find_object_by_id("stove")
		if stove and stove.is_dirty:
			is_stove_dirty = true
		if world_root.has_method("get_dirty_objects_count"):
			dirty_count = world_root.get_dirty_objects_count()

	# Aggiorna lo stato di ciascuna regola definita nel file .asl
	for rule in asl_rules:
		var rname = rule["name"]
		match rname:
			# Regole Chef (Alice)
			"duty_cook":
				rule["is_satisfied"] = (hunger < 70.0 or _check_roommates_hungry()) and not is_stove_dirty
			"household_hungry":
				rule["is_satisfied"] = _check_roommates_hungry()
			"needs_groceries":
				rule["is_satisfied"] = (hunger < 40.0)
			"kitchen_clean":
				rule["is_satisfied"] = not is_stove_dirty
			"exhausted":
				rule["is_satisfied"] = (energy < 25.0)
				
			# Regole Coder (Bob)
			"deadline_urgent":
				rule["is_satisfied"] = (sprint_progress < 60.0)
			"can_code":
				rule["is_satisfied"] = (energy >= 20.0 and fun >= 25.0)
			"mental_burnout":
				rule["is_satisfied"] = (fun < 25.0)
			"needs_caffeine":
				rule["is_satisfied"] = (energy < 45.0 and sprint_progress < 60.0)
			"duty_work":
				rule["is_satisfied"] = (sprint_progress < 60.0 and energy >= 20.0 and fun >= 25.0)
				
			# Regole Housekeeper (Charlie)
			"urgent_sanitation":
				rule["is_satisfied"] = (dirty_count > 0 or is_stove_dirty)
			"house_messy":
				rule["is_satisfied"] = (dirty_count >= 1)
			"ready_to_clean":
				rule["is_satisfied"] = (energy >= 15.0)
			"duty_clean":
				rule["is_satisfied"] = (dirty_count >= 1 and energy >= 15.0)
			"food_served_ready":
				rule["is_satisfied"] = is_table_food
			_:
				rule["is_satisfied"] = false

func _check_roommates_hungry() -> bool:
	var sims_container = get_parent()
	if not sims_container:
		return false
	for child in sims_container.get_children():
		if child is SimAgent and child != self and child.hunger < 50.0:
			return true
	return false

# Ciclo di deliberazione BDI principale: misura la latenza reale in microsecondi
func _run_bdi_reasoning_cycle():
	var start_usec = Time.get_ticks_usec()
	_update_beliefs()
	_evaluate_role_rules()

	# 1. Se il Sim sta dormendo, NON interrompere MAI il sonno finché non è ben riposato
	if is_sleeping:
		bdi_latency_us = max(0.95, float(Time.get_ticks_usec() - start_usec))
		return

	# 2. Se il Sim è impegnato in un'azione in corso (doccia, cucina, programmazione, pasto), non interrompere
	if state == SimState.INTERACTING:
		bdi_latency_us = max(0.95, float(Time.get_ticks_usec() - start_usec))
		return

	# 3. Se sta già raggiungendo un oggetto scelto, prosegue la rotta senza continui ripensamenti
	if state == SimState.MOVING_TO_OBJECT and target_object != null and hunger >= 15.0:
		bdi_latency_us = max(0.95, float(Time.get_ticks_usec() - start_usec))
		return

	# Controllo cibo servito a tavola (se c'è cibo caldo dello Chef e il Sim ha fame)
	var world_root = get_parent().get_parent() if get_parent() else null
	var table: InteractiveObject = world_root.find_object_by_id("dining_table") if world_root else null
	if table and table.has_food_served and hunger < 70.0 and state == SimState.IDLE:
		_adopt_intention("Mangia Pasto dello Chef", "hunger", ["dining_table"])
		bdi_latency_us = max(0.95, float(Time.get_ticks_usec() - start_usec))
		return

	# Valutazione Priorità secondo i piani del file .asl:
	# Priorità 1: Fame critica assoluta (< 28)
	if hunger < 28.0:
		_adopt_intention("Soddisfa Fame Personale", "hunger", ["fridge", "stove"])
	# Priorità 2: Sonno critico (< 25)
	elif energy < 25.0:
		_adopt_intention("Riposo a Letto", "energy", ["bed_" + sim_id, "bed_alice", "sofa"])
	# Priorità 3: COMPORTAMENTO GUIDATO DAL RUOLO E DALLE REGOLE .ASL
	else:
		match role_id:
			"chef":
				# Se la regola duty_cook è vera, cucina per tutti al fornello
				if _is_rule_true("duty_cook"):
					_adopt_intention("🍳 Cucina Banchetto per la Casa", "cook_family", ["stove"])
				elif _is_rule_true("needs_groceries"):
					_adopt_intention("🛒 Rifornisci Dispensa", "groceries", ["fridge"])
				elif hygiene < 35.0:
					_adopt_intention("Igiene Personale", "hygiene", ["shower"])
				elif fun < 40.0:
					_adopt_intention("Svago Personale", "fun", ["tv", "sofa"])
				else:
					if state == SimState.IDLE:
						_adopt_intention("Pausa Relax Chef", "social", ["dining_table", "sofa"])

			"coder":
				# Se la regola needs_caffeine è vera, prende il caffè prima di lavorare
				if _is_rule_true("needs_caffeine"):
					_adopt_intention("☕ Espresso di Focus", "coffee", ["coffee_machine"])
				# Se la regola duty_work è vera, programma allo sprint al computer
				elif _is_rule_true("duty_work"):
					_adopt_intention("💻 Sprint Programmazione (§)", "work", ["computer"])
				elif _is_rule_true("mental_burnout"):
					_adopt_intention("🎮 Pausa Antistress Gaming", "fun", ["tv", "sofa"])
				elif hygiene < 30.0:
					_adopt_intention("Igiene Personale", "hygiene", ["shower"])
				else:
					if state == SimState.IDLE:
						_adopt_intention("Studio & Documentazione", "work", ["computer"])

			"housekeeper":
				# Se la regola urgent_sanitation o duty_clean è vera, sanifica o pulisce
				if _is_rule_true("urgent_sanitation") or _is_rule_true("duty_clean"):
					var dirty_target = _find_messiest_object_id()
					_adopt_intention("🧹 Pulizia e Sanificazione Casa", "clean", [dirty_target, "sink", "shower"])
				elif hygiene < 40.0:
					_adopt_intention("Igiene Personale", "hygiene", ["shower"])
				elif fun < 40.0:
					_adopt_intention("Svago Housekeeper", "fun", ["tv", "sofa"])
				else:
					if state == SimState.IDLE:
						_adopt_intention("Ispezione Camere e Relax", "social", ["sofa", "dining_table"])

	bdi_latency_us = max(0.95, float(Time.get_ticks_usec() - start_usec))

func _is_rule_true(rname: String) -> bool:
	for r in asl_rules:
		if r["name"] == rname:
			return r["is_satisfied"]
	return false

func _find_messiest_object_id() -> String:
	var world_root = get_parent().get_parent() if get_parent() else null
	if world_root and world_root.has_method("find_dirty_object"):
		var obj = world_root.find_dirty_object()
		if obj:
			return obj.object_id
	return "dining_table"

func _update_beliefs():
	active_beliefs.clear()
	active_beliefs.append("role(\"%s\")" % role_id)
	active_beliefs.append("hunger(%.1f)" % hunger)
	active_beliefs.append("energy(%.1f)" % energy)
	active_beliefs.append("hygiene(%.1f)" % hygiene)
	active_beliefs.append("fun(%.1f)" % fun)
	active_beliefs.append("social(%.1f)" % social)
	active_beliefs.append("status(\"%s\")" % current_intention)
	active_beliefs.append("location(\"%s\")" % _get_current_room_name())
	if role_id == "coder":
		active_beliefs.append("sprint_progress(%.1f)" % sprint_progress)
	elif role_id == "chef":
		active_beliefs.append("cooking_skill(%d)" % cooking_skill)

func _get_current_room_name() -> String:
	var pos = global_position
	if pos.x < 420 and pos.y < 350: return "cucina"
	if pos.x >= 420 and pos.x < 850 and pos.y < 350: return "camera"
	if pos.x >= 850 and pos.y < 350: return "bagno"
	if pos.x < 640 and pos.y >= 350: return "soggiorno"
	return "studio"

# Adotta un'intenzione e individua l'oggetto idoneo nel mondo
func _adopt_intention(intention_name: String, need_req: String, candidate_objects: Array):
	if current_intention == intention_name and state != SimState.IDLE:
		return
		
	current_intention = intention_name
	current_goal = "Goal: " + need_req.capitalize()
	
	var world_root = get_parent().get_parent() if get_parent() else null
	if not world_root:
		return
		
	var found_obj: InteractiveObject = null
	for obj_id in candidate_objects:
		var candidate = world_root.find_object_by_id(obj_id)
		if candidate and not candidate.is_occupied:
			found_obj = candidate
			break

	if found_obj:
		_start_moving_to(found_obj)
	else:
		_show_thought("⚠️ Oggetto Occupato...")

# Ordine manuale del giocatore (Override BDI con verifica mutua esclusione)
func order_action(action_type: String, target_obj_id: String) -> bool:
	var world_root = get_parent().get_parent() if get_parent() else null
	if not world_root:
		return false

	# 1. Se il Sim dorme, non può essere disturbato né andare in giro
	if is_sleeping:
		_show_thought("💤 Sta dormendo profondamente!")
		if world_root.has_method("add_event_log"):
			world_root.add_event_log("⚠️ [AZIONE BLOCCATA] %s sta dormendo e non può fare '%s'! Usa 'Sveglia' per interrompere." % [sim_name, action_type])
		return false

	# 2. Se è occupato in un'azione esclusiva (doccia, cucina, programmazione, pasto), blocca azioni concorrenti
	if state == SimState.INTERACTING and is_locked_action:
		_show_thought("⚠️ Impegnato/a in: %s!" % current_action_name)
		if world_root.has_method("add_event_log"):
			world_root.add_event_log("⚠️ [AZIONE BLOCCATA] %s sta completando '%s'. Impossibile avviare '%s' prima di terminare!" % [sim_name, current_action_name, action_type])
		return false

	var obj = world_root.find_object_by_id(target_obj_id)
	if not obj:
		return false

	if obj.is_occupied and obj != target_object:
		_show_thought("❌ %s è occupato!" % obj.display_name)
		if world_root.has_method("add_event_log"):
			world_root.add_event_log("❌ [OGGETTO OCCUPATO] '%s' è attualmente in uso da un altro coinquilino!" % obj.display_name)
		return false

	current_intention = "Ordine Giocatore: " + action_type
	current_goal = "Comando Diretto"
	_show_thought("❗ " + action_type)
	_start_moving_to(obj)
	return true

# Sveglia esplicita del Sim (dal giocatore o quando riposato)
func wake_up():
	if not is_sleeping and not (state == SimState.INTERACTING and current_action_name == "Dormendo"):
		return
	is_sleeping = false
	is_locked_action = false
	current_action_name = ""
	energy = max(energy, 80.0)
	if target_object:
		_complete_current_interaction()
	_show_thought("☀️ Ben riposato!")
	var world_root = get_parent().get_parent() if get_parent() else null
	if world_root and world_root.has_method("add_event_log"):
		world_root.add_event_log("☀️ [RISVEGLIO] %s si è svegliato/a ed è pieno/a di energie!" % sim_name)

func _start_moving_to(obj: InteractiveObject):
	target_object = obj
	target_position = obj.global_position + Vector2(0, 25)
	state = SimState.MOVING_TO_OBJECT
	_show_thought("🚶 Verso " + obj.display_name)
	bdi_action_started.emit(sim_name, "Raggiunge " + obj.display_name)

func _handle_movement(delta: float):
	var dist = global_position.distance_to(target_position)
	if dist > 8.0:
		var dir = (target_position - global_position).normalized()
		velocity = dir * move_speed
		move_and_slide()
	else:
		velocity = Vector2.ZERO
		if target_object:
			if target_object.start_interaction(self):
				state = SimState.INTERACTING
				interaction_timer = 0.0
				
				# Identificazione delle azioni esclusive e bloccanti
				var obj_id = target_object.object_id
				if obj_id.begins_with("bed") or (obj_id == "sofa" and energy < 35.0):
					is_sleeping = true
					is_locked_action = true
					current_action_name = "Dormendo"
					current_intention = "🛌 Dorme a letto (Zzz...)"
					_show_thought("💤 Zzz...")
					bdi_action_started.emit(sim_name, "Dorme in " + target_object.display_name)
				elif obj_id == "shower":
					is_locked_action = true
					current_action_name = "In doccia"
					current_intention = "🚿 Facendo la doccia"
					_show_thought("🚿 Doccia calda...")
					bdi_action_started.emit(sim_name, "Fa la doccia")
				elif obj_id == "stove" and role_id == "chef":
					is_locked_action = true
					current_action_name = "Cucinando"
					current_intention = "🍳 Cucina per tutti sui fornelli"
					_show_thought("🍳 Ai fornelli...")
					bdi_action_started.emit(sim_name, "Cucina per la casa")
				elif obj_id == "computer" and role_id == "coder":
					is_locked_action = true
					current_action_name = "Programmazione"
					current_intention = "💻 Sprint software al PC"
					_show_thought("💻 Codice in corso...")
					bdi_action_started.emit(sim_name, "Lavora allo sprint")
				elif obj_id == "dining_table" and target_object.has_food_served:
					is_locked_action = true
					current_action_name = "Mangiando"
					current_intention = "🍲 Consuma pasto dello Chef"
					_show_thought("🍲 Mangiando...")
					bdi_action_started.emit(sim_name, "Mangia al tavolo")
				elif obj_id in ["sink", "shower", "stove", "dining_table"] and role_id == "housekeeper" and target_object.is_dirty:
					is_locked_action = true
					current_action_name = "Pulendo"
					current_intention = "🧹 Sanificazione e pulizia"
					_show_thought("🧹 Pulendo...")
					bdi_action_started.emit(sim_name, "Pulisce " + target_object.display_name)
				else:
					is_locked_action = false
					current_action_name = target_object.display_name
					_show_thought("✨ " + target_object.display_name)
					bdi_action_started.emit(sim_name, "Usa " + target_object.display_name)
			else:
				_show_thought("❌ Occupato!")
				state = SimState.IDLE
				target_object = null

func _handle_interaction(delta: float):
	if not target_object:
		state = SimState.IDLE
		is_locked_action = false
		is_sleeping = false
		return

	# Se sta dormendo: il sonno continua a riempire l'energia e si conclude al 98%
	if is_sleeping:
		interaction_timer += delta
		target_object.update_progress(min(target_object.duration_seconds, interaction_timer))
		if energy >= 98.0:
			wake_up()
		return

	interaction_timer += delta
	target_object.update_progress(interaction_timer)

	if interaction_timer >= target_object.duration_seconds:
		_complete_current_interaction()

func _complete_current_interaction():
	if not target_object:
		state = SimState.IDLE
		is_sleeping = false
		is_locked_action = false
		return

	var world_root = get_parent().get_parent() if get_parent() else null
	var obj_id = target_object.object_id
	
	# Se è il tavolo da pranzo e c'era cibo servito dallo Chef Alice:
	if obj_id == "dining_table" and target_object.has_food_served:
		target_object.consume_meal()
		hunger = 100.0
		_show_thought("😋 Ottimo pasto!")
	
	# Se Alice ha usato il fornello (ha cucinato per la casa):
	elif role_id == "chef" and obj_id == "stove":
		hunger = min(100.0, hunger + 50.0)
		target_object.set_dirty(true)
		if world_root:
			var table: InteractiveObject = world_root.find_object_by_id("dining_table")
			if table:
				table.serve_meal()
				world_root.add_event_log("🍲 [RUOLO CHEF] Alice ha preparato un banchetto per tutta la casa sul tavolo da pranzo!")
		_show_thought("🍲 Cibo pronto in tavola!")

	# Se Bob ha programmato alla workstation:
	elif role_id == "coder" and obj_id == "computer":
		sprint_progress = 100.0
		fun = max(0.0, fun - 12.0)
		energy = max(0.0, energy - 10.0)
		if world_root:
			world_root.add_family_funds(120)
			world_root.add_event_log("💻 [RUOLO CODER] Bob ha consegnato lo sprint software guadagnando §120!")
		_show_thought("💵 Sprint consegnato!")

	# Se Charlie ha fatto pulizie (Housekeeper):
	elif role_id == "housekeeper" and (target_object.is_dirty or obj_id in ["dining_table", "sink", "shower", "stove"]):
		target_object.set_dirty(false)
		if world_root:
			world_root.clean_all_house_objects()
			world_root.add_event_log("✨ [RUOLO HOUSEKEEPER] Charlie ha igienizzato e riordinato la casa!")
		_show_thought("✨ Tutto pulito e splendente!")

	# Applicazione standard dei bisogni dell'oggetto:
	match target_object.need_type:
		"hunger":
			hunger = min(100.0, hunger + target_object.satisfaction_amount)
		"energy":
			energy = min(100.0, energy + target_object.satisfaction_amount)
		"hygiene":
			hygiene = min(100.0, hygiene + target_object.satisfaction_amount)
		"fun":
			fun = min(100.0, fun + target_object.satisfaction_amount)
		"social":
			social = min(100.0, social + target_object.satisfaction_amount)
		"work":
			if role_id != "coder":
				if world_root: world_root.add_family_funds(40)

	target_object.end_interaction()
	bdi_action_completed.emit(sim_name, "Completato " + target_object.display_name)
	target_object = null
	state = SimState.IDLE
	is_sleeping = false
	is_locked_action = false
	current_action_name = ""
	current_intention = "Rilassato (Idle)"

func _show_thought(text: String):
	if thought_bubble and thought_label:
		thought_label.text = text
		thought_bubble.visible = true
		var t = create_tween()
		t.tween_interval(3.0)
		t.tween_callback(func(): thought_bubble.visible = false)

func _on_input_event(_viewport, event, _shape_idx):
	if event is InputEventMouseButton and event.pressed and event.button_index == MOUSE_BUTTON_LEFT:
		sim_selected.emit(self)

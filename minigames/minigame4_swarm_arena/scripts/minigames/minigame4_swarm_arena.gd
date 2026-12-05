extends Node2D

# ==============================================================================
# MINIGIOCO 4: BDI SWARM STRESS-TEST & PERCEPTION WAVE ARENA (WB1 / Tab. 6.3)
# Basato su Jason: examples/game-of-life & examples/room
# ==============================================================================
# Dimostra con totale trasparenza White-Box:
# 1) Deliberazione concorrente su sciame BDI (36 / 100 / 225 agenti)
# 2) Onde Percettive Broadcast (+hazard_alert, +anomaly_detected, +!reset_calm)
# 3) Discriminazione NAF su ciascun nodo:
#    - must_evacuate :- hazard_alert(core) & energy_ok(true).
#    - can_stabilize :- anomaly_detected(core) & not hazard_alert(core).
# 4) Confronto Live Frame-Budget con i benchmark della Tesi (1.50ms AI / 8.33ms 120FPS)
# ==============================================================================

var hud: BDIDebuggerHUD

const CORE_POS := Vector2(405, 258)
const SWARM_COUNTS := [36, 100, 225]
var count_idx: int = 0

var auto_bdi: bool = true
var bdi_timer: float = 0.0
var bdi_interval: float = 0.22

var agents: Array[BDIUniversalAgent] = []
var agent_positions: PackedVector2Array = PackedVector2Array()
var agent_home_positions: PackedVector2Array = PackedVector2Array()
var agent_targets: PackedVector2Array = PackedVector2Array()
var agent_modes: PackedStringArray = PackedStringArray() # "calm", "evacuating", "stabilizing"

var current_wave: String = "CALM (Formazione Nominale)"
var wave_cycle_idx: int = 0
var wave_ring_radius: float = 0.0
var wave_ring_color: Color = Color(0.25, 0.85, 0.45, 0.0)

var history_ms: Array[float] = []

var game_scale: float = 1.0
var game_offset: Vector2 = Vector2.ZERO

func _update_layout_transform() -> void:
	if not hud:
		return
	var avail: Rect2 = hud.get_available_game_rect()
	var design_w := 815.0
	var design_h := 595.0
	var sx := avail.size.x / design_w
	var sy := avail.size.y / design_h
	game_scale = clampf(minf(sx, sy), 0.3, 3.0)
	var scaled_w := design_w * game_scale
	var scaled_h := design_h * game_scale
	game_offset = Vector2(
		avail.position.x + (avail.size.x - scaled_w) * 0.5,
		avail.position.y + (avail.size.y - scaled_h) * 0.5 - 46.0 * game_scale
	)

func _ready() -> void:
	hud = BDIDebuggerHUD.new()
	add_child(hud)
	hud.setup_minigame_info(
		"MINIGIOCO 4: BDI SWARM STRESS-TEST & FRAME BUDGET (WB1)",
		"Jason: game-of-life + room | Telemetria 60/120 FPS"
	)
	hud.back_to_menu_requested.connect(_on_back_to_menu)
	hud.auto_mode_toggled.connect(func(en): auto_bdi = en)
	hud.manual_step_requested.connect(_step_all_agents_once)
	hud.action_button_pressed.connect(_on_action_button)
	hud.layout_changed.connect(func(_r): _update_layout_transform(); queue_redraw())
	get_viewport().size_changed.connect(func(): _update_layout_transform(); queue_redraw())
	_update_layout_transform()

	_rebuild_swarm(SWARM_COUNTS[count_idx])
	_setup_buttons()

	hud.record_user_cause_effect(
		"Avvio Arena Sciame: %d Agenti BDI autonomi in formazione" % SWARM_COUNTS[count_idx],
		"Istanziati %d nodi `swarm_agent.asl` con credenze +state(calm), +energy_ok(true)" % SWARM_COUNTS[count_idx],
		"Tutte le code eventi pronte per ricevere Onde Percettive Broadcast",
		"Premi '☢️ Onda Pericolo' o '⚡ Onda Anomalia (NAF)', oppure clicca qualsiasi nodo sulla mappa per ispezionarlo!"
	)

func _rebuild_swarm(n: int) -> void:
	for ag in agents:
		if is_instance_valid(ag):
			ag.queue_free()
	agents.clear()

	agent_positions.resize(n)
	agent_home_positions.resize(n)
	agent_targets.resize(n)
	agent_modes.resize(n)

	var cols := int(ceil(sqrt(float(n))))
	var rows := int(ceil(float(n) / float(cols)))
	var spacing_x := 520.0 / float(maxi(1, cols - 1))
	var spacing_y := 290.0 / float(maxi(1, rows - 1))
	var start_x := CORE_POS.x - 260.0
	var start_y := CORE_POS.y - 145.0

	var colors := [
		Color(0.32, 0.88, 0.55),
		Color(0.28, 0.80, 0.95),
		Color(0.65, 0.85, 0.45)
	]

	for i in range(n):
		var r := i / cols
		var c := i % cols
		var home := Vector2(start_x + c * spacing_x, start_y + r * spacing_y)
		if home.distance_to(CORE_POS) < 52.0:
			home = CORE_POS + (home - CORE_POS).normalized() * 62.0

		agent_positions[i] = home
		agent_home_positions[i] = home
		agent_targets[i] = home
		agent_modes[i] = "calm"

		var ag := BDIUniversalAgent.new()
		ag.agent_id = "swarm_%d" % i
		ag.agent_template = "swarm_agent"
		ag.display_name = "Node #%d" % i
		ag.role_badge = "SWARM"
		ag.theme_color = colors[i % colors.size()]
		ag.asl_path = "res://asl/swarm_agent.asl"
		var idx := i
		ag.environment_action_requested.connect(func(a: BDIUniversalAgent, action_name: String, args: Array):
			_on_swarm_agent_action(idx, a, action_name, args)
		)
		add_child(ag)
		agents.append(ag)

	hud.register_agents(agents)

func _setup_buttons() -> void:
	hud.configure_action_buttons([
		{
			"id": "wave_hazard",
			"label": "☢️ 1. Onda Pericolo (+hazard)",
			"api_hint": "+hazard_alert(core) -> must_evacuate",
			"color": Color(1.0, 0.42, 0.42)
		},
		{
			"id": "wave_anomaly",
			"label": "⚡ 2. Onda Anomalia (NAF)",
			"api_hint": "+anomaly & not hazard -> can_stabilize",
			"color": Color(1.0, 0.82, 0.32)
		},
		{
			"id": "wave_calm",
			"label": "🟢 3. Onda Calma (+!reset_calm)",
			"api_hint": "post_event(+!reset_calm)",
			"color": Color(0.42, 1.0, 0.62)
		},
		{
			"id": "drain_node0",
			"label": "🔋 4. Scarica Energia Node #0",
			"api_hint": "swarm_0: -energy_ok(true)",
			"color": Color(0.95, 0.62, 1.0)
		},
		{
			"id": "restore_node0",
			"label": "✨ 5. Ricarica Energia Node #0",
			"api_hint": "swarm_0: +energy_ok(true)",
			"color": Color(0.45, 0.90, 1.0)
		},
		{
			"id": "scale_swarm",
			"label": "📈 6. Scala Sciame (36/100/225)",
			"api_hint": "Cambia N agenti concorrenti",
			"color": Color(0.75, 0.88, 1.0)
		}
	])

func _on_action_button(action_id: String) -> void:
	match action_id:
		"wave_hazard":
			current_wave = "HAZARD ALERT (Evacuazione Perimetrale)"
			wave_ring_radius = 18.0
			wave_ring_color = Color(1.0, 0.32, 0.32, 0.90)
			for ag in agents:
				ag.add_belief("hazard_alert", ["core"], "percept", false)
				ag.post_event("+!", "react_wave", ["core"], "percept")
			hud.record_user_cause_effect(
				"Lanciata Onda Pericolo Broadcast su %d agenti" % agents.size(),
				"Broadcast: ag.add_belief('hazard_alert', ['core']) + post_event('+!', 'react_wave', ['core'])",
				"+hazard_alert(core) -> Regola `must_evacuate :- hazard_alert(core) & energy_ok(true)` == VERA",
				"Tutti i nodi con `energy_ok(true)` unificano `Zone = core` ed eseguono `swarm_evacuate(core)` verso l'anello esterno!"
			)
		"wave_anomaly":
			current_wave = "ANOMALY CONTAINMENT (Anello di Contenimento NAF)"
			wave_ring_radius = 18.0
			wave_ring_color = Color(1.0, 0.80, 0.22, 0.90)
			for ag in agents:
				ag.remove_belief("hazard_alert", ["core"], false)
				ag.add_belief("anomaly_detected", ["core"], "percept", false)
				ag.post_event("+!", "react_wave", ["core"], "percept")
			hud.record_user_cause_effect(
				"Lanciata Onda Anomalia (con Guardia NAF) su %d agenti" % agents.size(),
				"Broadcast: remove_belief('hazard_alert') + add_belief('anomaly_detected', ['core']) + post_event('+!', 'react_wave', ['core'])",
				"Regola NAF `can_stabilize :- anomaly_detected(core) & not hazard_alert(core)` == VERA",
				"Poiché `not hazard_alert(core)` ha successo per Negation-As-Failure, lo sciame converge sull'anello interno con `swarm_contain_anomaly(core)`!"
			)
		"wave_calm":
			current_wave = "CALM (Formazione Nominale)"
			wave_ring_radius = 18.0
			wave_ring_color = Color(0.32, 0.95, 0.52, 0.90)
			for ag in agents:
				ag.post_event("+!", "reset_calm", [], "user")
			hud.record_user_cause_effect(
				"Lanciata Onda Calma Broadcast (+!reset_calm)",
				"Broadcast su %d agenti: ag.post_event('+!', 'reset_calm', [])" % agents.size(),
				"+!reset_calm -> rimuove -hazard_alert(core) e -anomaly_detected(core)",
				"Tutti gli agenti eseguono `swarm_return_formation` e tornano alle rispettive coordinate di pattugliamento."
			)
		"drain_node0":
			if not agents.is_empty():
				var n0 := agents[0]
				n0.remove_belief("energy_ok", ["true"], true)
				hud.select_agent(n0)
				hud.record_user_cause_effect(
					"Rimossa Energia a Node #0 (`swarm_0`) per testare la guardia epistemica",
					"swarm_0.remove_belief('energy_ok', ['true'])",
					"-energy_ok(true) su swarm_0 -> `must_evacuate :- hazard_alert(core) & energy_ok(true)` diventa FALSA!",
					"Ora premi '☢️ 1. Onda Pericolo': vedrai tutti gli altri %d nodi evacuare mentre `swarm_0` fallisce la guardia `must_evacuate`!" % (agents.size() - 1)
				)
		"restore_node0":
			if not agents.is_empty():
				var n0 := agents[0]
				n0.add_belief("energy_ok", ["true"], "user", true)
				hud.select_agent(n0)
				hud.record_user_cause_effect(
					"Ripristinata Energia al 100% su Node #0 (`swarm_0`)",
					"swarm_0.add_belief('energy_ok', ['true'])",
					"+energy_ok(true)[source(user)] su swarm_0",
					"La guardia congiuntiva `energy_ok(true)` su `swarm_0` torna soddisfatta."
				)
		"scale_swarm":
			count_idx = (count_idx + 1) % SWARM_COUNTS.size()
			var new_n: int = SWARM_COUNTS[count_idx]
			_rebuild_swarm(new_n)
			hud.record_user_cause_effect(
				"Ridimensionato Sciame BDI a %d Agenti Concorrenti" % new_n,
				"_rebuild_swarm(%d) -> %d istanze BDIUniversalAgent" % [new_n, new_n],
				"+!start su %d agenti indipendenti" % new_n,
				"Osserva la barra Frame-Budget in basso e il badge in alto per verificare il rispetto della soglia real-time!"
			)

func _on_swarm_agent_action(idx: int, ag: BDIUniversalAgent, action_name: String, _args: Array) -> void:
	if idx < 0 or idx >= agent_home_positions.size():
		ag.complete_current_action()
		return
	var dir := (agent_home_positions[idx] - CORE_POS).normalized()
	if dir.length_squared() < 0.01:
		dir = Vector2.RIGHT.rotated(float(idx) * 0.4)

	match action_name:
		"swarm_evacuate":
			agent_modes[idx] = "evacuating"
			agent_targets[idx] = CORE_POS + dir * 195.0
			ag.complete_current_action()
		"swarm_contain_anomaly":
			agent_modes[idx] = "stabilizing"
			var angle := (TAU * float(idx)) / float(maxi(1, agents.size()))
			var ring_r := 76.0 + float(idx % 3) * 14.0
			agent_targets[idx] = CORE_POS + Vector2(cos(angle), sin(angle)) * ring_r
			ag.complete_current_action()
		"swarm_patrol", "swarm_return_formation":
			agent_modes[idx] = "calm"
			agent_targets[idx] = agent_home_positions[idx]
			ag.complete_current_action()
		_:
			ag.complete_current_action()

func _step_all_agents_once() -> void:
	for ag in agents:
		if not ag.event_queue.is_empty() or not ag.intentions.is_empty() or not ag.mailbox.is_empty():
			ag.run_reasoning_cycle()
		else:
			ag.last_cycle_usec = 0.05

func _process(delta: float) -> void:
	if wave_ring_color.a > 0.01:
		wave_ring_radius += delta * 290.0
		wave_ring_color.a = maxf(0.0, wave_ring_color.a - delta * 0.85)

	if auto_bdi:
		bdi_timer += delta
		if bdi_timer >= bdi_interval:
			bdi_timer = 0.0
			_step_all_agents_once()

	for i in range(agent_positions.size()):
		agent_positions[i] = agent_positions[i].move_toward(agent_targets[i], 210.0 * delta)

	var cur_ms := hud.total_squad_latency_usec / 1000.0
	history_ms.append(cur_ms)
	if history_ms.size() > 90:
		history_ms.pop_front()

	queue_redraw()

func _unhandled_input(event: InputEvent) -> void:
	if event is InputEventKey and event.pressed and event.keycode == KEY_ESCAPE:
		_on_back_to_menu()
	elif event is InputEventMouseButton and event.pressed and event.button_index == MOUSE_BUTTON_LEFT:
		var mp: Vector2 = (event.position - game_offset) / game_scale
		if mp.x < 0 or mp.x > 815 or mp.y < 46 or mp.y > 645:
			return
		# Click sul Reattore Centrale per ciclare le Onde Percettive
		if mp.distance_to(CORE_POS) <= 38.0:
			wave_cycle_idx = (wave_cycle_idx + 1) % 3
			var actions := ["wave_hazard", "wave_anomaly", "wave_calm"]
			_on_action_button(actions[wave_cycle_idx])
			return
		# Click su qualsiasi agente dello sciame per ispezionarlo nel White-Box Inspector
		var best_idx := -1
		var best_dist := 24.0
		for i in range(agent_positions.size()):
			var d := mp.distance_to(agent_positions[i])
			if d < best_dist:
				best_dist = d
				best_idx = i
		if best_idx >= 0:
			var ag := agents[best_idx]
			hud.select_agent(ag)
			hud.record_user_cause_effect(
				"Click diretto sulla mappa: Selezionato `%s` (%s)" % [ag.agent_id, ag.display_name],
				"hud.select_agent(%s)" % ag.agent_id,
				"Modalità corrente: %s | Posizione: %s" % [agent_modes[best_idx], str(agent_positions[best_idx].round())],
				"Ispeziona a destra le sue credenze B, le regole `must_evacuate` / `can_stabilize` e lo stack intenzioni!"
			)

func _draw() -> void:
	_update_layout_transform()
	draw_set_transform(game_offset, 0.0, Vector2(game_scale, game_scale))
	var font := ThemeDB.fallback_font
	draw_rect(Rect2(0, 46, 810, 600), Color(1.0, 1.0, 1.0), true)

	# 1. Perimetro Arena Sciame 2D
	draw_rect(Rect2(14, 54, 782, 416), Color(0.09, 0.12, 0.18), true)
	draw_rect(Rect2(14, 54, 782, 416), Color(0.25, 0.38, 0.58), false, 2.0)

	# Anelli Tattici (Perimetro Evacuazione & Anello Contenimento Anomalia)
	draw_arc(CORE_POS, 195.0, 0, TAU, 64, Color(0.95, 0.30, 0.30, 0.32), 2.0)
	draw_arc(CORE_POS, 88.0, 0, TAU, 48, Color(0.98, 0.80, 0.22, 0.34), 2.0)

	# Reattore Centrale (Cliccabile)
	var core_col := Color(0.25, 0.78, 0.95)
	if current_wave.begins_with("HAZARD"):
		core_col = Color(0.95, 0.25, 0.25)
	elif current_wave.begins_with("ANOMALY"):
		core_col = Color(0.95, 0.78, 0.20)
	draw_circle(CORE_POS, 30.0, core_col)
	draw_arc(CORE_POS, 35.0, 0, TAU, 36, Color(1, 1, 1, 0.75), 2.0)
	draw_string(font, CORE_POS + Vector2(-21, 5), "CORE", HORIZONTAL_ALIGNMENT_LEFT, -1, 12, Color(0.05, 0.06, 0.10))

	# Onda Percettiva in propagazione
	if wave_ring_color.a > 0.01:
		draw_arc(CORE_POS, wave_ring_radius, 0, TAU, 64, wave_ring_color, 3.5)

	# Disegna tutti i nodi dello sciame BDI
	for i in range(agents.size()):
		var pos := agent_positions[i]
		var mode := agent_modes[i]
		var col := Color(0.32, 0.88, 0.52)
		if mode == "evacuating":
			col = Color(0.98, 0.35, 0.35)
		elif mode == "stabilizing":
			col = Color(0.98, 0.82, 0.24)
		if not agents[i].has_belief("energy_ok", ["true"]):
			col = Color(0.75, 0.42, 0.98)

		var radius := 8.0 if agents.size() <= 36 else (6.5 if agents.size() <= 100 else 5.0)
		draw_circle(pos, radius, col)
		if hud.selected_agent == agents[i]:
			draw_arc(pos, radius + 5.0, 0, TAU, 24, Color(1.0, 0.95, 0.30), 2.5)
			draw_string(font, pos + Vector2(-24, -11), agents[i].agent_id, HORIZONTAL_ALIGNMENT_LEFT, -1, 11, Color(1.0, 0.95, 0.30))

	draw_string(font, Vector2(26, 76),
		"SCIAME BDI: %d Agenti  |  Onda: %s  |  (Clicca sul CORE o su qualsiasi nodo per ispezionarlo)" % [agents.size(), current_wave],
		HORIZONTAL_ALIGNMENT_LEFT, -1, 12, Color(0.85, 0.92, 1.0))

	# 2. Box Telemetria Frame-Budget & Confronto Tesi (Capitolo 6 - WB1.5 / Tabella 6.3)
	var box := Rect2(14, 478, 782, 150)
	draw_rect(box, Color(0.06, 0.09, 0.14, 0.96), true)
	draw_rect(box, Color(0.35, 0.88, 0.52, 0.85), false, 1.5)

	draw_string(font, Vector2(26, 498),
		"📊 CASO DI DEBUG 4: TELEMETRIA FRAME-BUDGET REAL-TIME & CONFRONTO TESI (WB1.5 / Tabella 6.3):",
		HORIZONTAL_ALIGNMENT_LEFT, -1, 12, Color(0.45, 0.98, 0.62))

	var sel_ag := hud.selected_agent if hud.selected_agent != null else agents[0]
	var r_evac := sel_ag.is_rule_true("must_evacuate")
	var r_stab := sel_ag.is_rule_true("can_stabilize")
	draw_string(font, Vector2(26, 520),
		"• Nodo Selezionato (%s): `must_evacuate` == %s  |  `can_stabilize` (NAF `not hazard_alert`) == %s" % [
			sel_ag.agent_id,
			"VERA ✅" if r_evac else "FALSA ❌",
			"VERA ✅" if r_stab else "FALSA ❌"
		],
		HORIZONTAL_ALIGNMENT_LEFT, -1, 11, Color(0.95, 0.88, 0.45))

	draw_string(font, Vector2(26, 542),
		"• AI Slice (<= 1.50 ms):  VESNAPRO C++17 sostiene ~1,000 agenti (0.988 ms)  vs  Jason 3.3.0 ~500 agenti (0.893 ms; a N=1,000 richiede 1.799 ms)",
		HORIZONTAL_ALIGNMENT_LEFT, -1, 11, Color(0.75, 0.92, 0.82))
	draw_string(font, Vector2(26, 562),
		"• 120 FPS (<= 8.33 ms):   VESNAPRO C++17 sostiene >= 5,000 agenti (5.111 ms) vs  Jason 3.3.0 ~2,500 agenti (3.871 ms; p95 a N=5,000 = 9.152 ms)",
		HORIZONTAL_ALIGNMENT_LEFT, -1, 11, Color(0.78, 0.88, 1.0))

	# Barra Visuale del Frame Budget (Scala 0 .. 16.67 ms = 60 FPS)
	var avg_ms := 0.0
	if not history_ms.is_empty():
		for v in history_ms:
			avg_ms += v
		avg_ms /= float(history_ms.size())

	var bar_bg := Rect2(26, 578, 470, 20)
	draw_rect(bar_bg, Color(0.14, 0.18, 0.25), true)
	var fill_ratio := clampf(avg_ms / 16.67, 0.01, 1.0)
	var fill_col := Color(0.30, 0.92, 0.50) if avg_ms <= 1.50 else (Color(0.98, 0.80, 0.25) if avg_ms <= 8.33 else Color(0.98, 0.35, 0.35))
	draw_rect(Rect2(26, 578, 470.0 * fill_ratio, 20), fill_col, true)
	draw_rect(bar_bg, Color(0.45, 0.58, 0.75), false, 1.0)

	var x_ai := 26.0 + 470.0 * (1.50 / 16.67)
	var x_120 := 26.0 + 470.0 * (8.33 / 16.67)
	draw_line(Vector2(x_ai, 574), Vector2(x_ai, 602), Color(1.0, 0.90, 0.30), 2.0)
	draw_line(Vector2(x_120, 574), Vector2(x_120, 602), Color(0.45, 0.82, 1.0), 2.0)
	draw_string(font, Vector2(508, 593), "Tick Sciame (%d ag): %.3f ms / 16.67 ms" % [agents.size(), avg_ms], HORIZONTAL_ALIGNMENT_LEFT, -1, 11, Color.WHITE)
	draw_string(font, Vector2(26, 616), "💡 Marker Giallo = 1.50ms (AI Slice) | Marker Azzurro = 8.33ms (120 FPS) | Fine Barra = 16.67ms (60 FPS)", HORIZONTAL_ALIGNMENT_LEFT, -1, 11, Color(0.65, 0.85, 1.0))

func _on_back_to_menu() -> void:
	if ResourceLoader.exists("res://scenes/main_hub.tscn"): get_tree().change_scene_to_file("res://scenes/main_hub.tscn")
	else: get_tree().quit()

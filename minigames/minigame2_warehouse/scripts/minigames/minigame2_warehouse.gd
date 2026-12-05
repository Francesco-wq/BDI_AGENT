extends Node2D

# ==============================================================================
# MINIGIOCO 2: SMART WAREHOUSE LOGISTICS & FAILURE RECOVERY (-!goal)
# Basato su Jason: scenario_f_warehouse_logistics & scenario_c_recovery
# ==============================================================================

var hud: BDIDebuggerHUD
var dispatcher: BDIUniversalAgent
var robot_alpha: BDIUniversalAgent
var robot_beta: BDIUniversalAgent

var auto_bdi: bool = true
var bdi_timer: float = 0.0
var bdi_interval: float = 0.35

var locations: Dictionary = {
	"dispatcher_desk": Vector2(140, 120),
	"hub": Vector2(140, 275),
	"charging_station": Vector2(140, 425),
	"shelf_a": Vector2(465, 145),
	"shelf_b": Vector2(465, 405),
	"shipping_bay": Vector2(675, 275)
}

var corridor_a_blocked: bool = false
var delivered_orders_count: int = 0
var recovery_events_count: int = 0

var agent_positions: Dictionary = {}
var agent_targets: Dictionary = {}
var agent_moving: Dictionary = {}
var agent_target_zone_name: Dictionary = {}
var agent_carrying_pkg: Dictionary = {}
var agent_batteries: Dictionary = {}
var agent_bubbles: Dictionary = {}
var fipa_packets: Array[Dictionary] = []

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

func _ready():
	hud = BDIDebuggerHUD.new()
	add_child(hud)
	hud.setup_minigame_info(
		"MINIGIOCO 2: SMART WAREHOUSE & FAILURE RECOVERY (-!goal)",
		"Jason: scenario_f_warehouse + scenario_c_recovery"
	)
	hud.back_to_menu_requested.connect(_on_back_to_menu)
	hud.auto_mode_toggled.connect(func(en): auto_bdi = en)
	hud.manual_step_requested.connect(_step_all_agents_once)
	hud.action_button_pressed.connect(_on_action_button)
	hud.layout_changed.connect(func(_r): _update_layout_transform(); queue_redraw())
	get_viewport().size_changed.connect(func(): _update_layout_transform(); queue_redraw())
	_update_layout_transform()

	_init_agents()
	_setup_buttons()

	# Avvia subito con Ordine #101 sullo Scaffale A
	dispatcher.post_event("+!", "dispatch_order", ["ord_101", "shelf_a"], "user")
	hud.record_user_cause_effect(
		"Avvio Scena: Ordine #101 assegnato allo Scaffale A (shelf_a)",
		"dispatcher.post_event('+!', 'dispatch_order', ['ord_101', 'shelf_a'])",
		"+!dispatch_order(ord_101, shelf_a)",
		"Il Dispatcher invia .send(warehouse_robot_1, achieve, deliver_pkg(ord_101, shelf_a)) a Robot Alpha."
	)

func _init_agents():
	dispatcher = BDIUniversalAgent.new()
	dispatcher.agent_id = "warehouse_dispatcher"
	dispatcher.agent_template = "warehouse_dispatcher"
	dispatcher.display_name = "Dispatcher"
	dispatcher.role_badge = "LOGISTICS"
	dispatcher.theme_color = Color(1.0, 0.78, 0.25)
	dispatcher.asl_path = "res://asl/warehouse_dispatcher.asl"
	add_child(dispatcher)
	dispatcher.environment_action_requested.connect(_on_agent_env_action)
	dispatcher.fipa_message_sent.connect(_on_fipa_message_sent)

	robot_alpha = BDIUniversalAgent.new()
	robot_alpha.agent_id = "warehouse_robot_1"
	robot_alpha.agent_template = "warehouse_robot"
	robot_alpha.display_name = "Robot Alpha"
	robot_alpha.role_badge = "PRIMARY"
	robot_alpha.theme_color = Color(0.25, 0.82, 1.0)
	robot_alpha.asl_path = "res://asl/warehouse_robot.asl"
	add_child(robot_alpha)
	robot_alpha.environment_action_requested.connect(_on_agent_env_action)
	robot_alpha.fipa_message_sent.connect(_on_fipa_message_sent)

	robot_beta = BDIUniversalAgent.new()
	robot_beta.agent_id = "warehouse_robot_2"
	robot_beta.agent_template = "warehouse_robot"
	robot_beta.display_name = "Robot Beta"
	robot_beta.role_badge = "BACKUP"
	robot_beta.theme_color = Color(0.35, 0.95, 0.55)
	robot_beta.asl_path = "res://asl/warehouse_robot.asl"
	add_child(robot_beta)
	robot_beta.environment_action_requested.connect(_on_agent_env_action)
	robot_beta.fipa_message_sent.connect(_on_fipa_message_sent)

	agent_positions["warehouse_dispatcher"] = locations["dispatcher_desk"]
	agent_targets["warehouse_dispatcher"] = locations["dispatcher_desk"]
	agent_moving["warehouse_dispatcher"] = false
	agent_bubbles["warehouse_dispatcher"] = "Centrale Ordini Attiva"

	agent_positions["warehouse_robot_1"] = locations["hub"] + Vector2(0, -24)
	agent_targets["warehouse_robot_1"] = agent_positions["warehouse_robot_1"]
	agent_moving["warehouse_robot_1"] = false
	agent_carrying_pkg["warehouse_robot_1"] = ""
	agent_batteries["warehouse_robot_1"] = 100.0
	agent_bubbles["warehouse_robot_1"] = "Pronto all'Hub"

	agent_positions["warehouse_robot_2"] = locations["hub"] + Vector2(0, 28)
	agent_targets["warehouse_robot_2"] = agent_positions["warehouse_robot_2"]
	agent_moving["warehouse_robot_2"] = false
	agent_carrying_pkg["warehouse_robot_2"] = ""
	agent_batteries["warehouse_robot_2"] = 100.0
	agent_bubbles["warehouse_robot_2"] = "Backup Pronto"

	hud.register_agents([robot_alpha, robot_beta, dispatcher])

func _setup_buttons():
	hud.configure_action_buttons([
		{
			"id": "order_101",
			"label": "📦 Ordine #101 (Scaffale A)",
			"api_hint": "+!dispatch_order(ord_101, shelf_a)",
			"color": Color(0.4, 0.9, 1.0)
		},
		{
			"id": "order_202",
			"label": "📦 Ordine #202 (Scaffale B)",
			"api_hint": "+!dispatch_order(ord_202, shelf_b)",
			"color": Color(0.4, 0.9, 1.0)
		},
		{
			"id": "sabotage_alpha",
			"label": "💥 SABOTA ROBOT ALPHA (-!goal)",
			"api_hint": "BDIActionHandle.fail() -> -!deliver_pkg",
			"color": Color(1.0, 0.4, 0.4)
		},
		{
			"id": "toggle_corridor",
			"label": "🚧 Blocca/Sblocca Corridoio A",
			"api_hint": "Ostacolo su shelf_a -> Handle.fail()",
			"color": Color(1.0, 0.75, 0.3)
		},
		{
			"id": "drain_alpha",
			"label": "🔋 Scarica Batteria Alpha (15%)",
			"api_hint": "+battery(15) -> !emergency_charge",
			"color": Color(0.95, 0.6, 1.0)
		},
		{
			"id": "reset_all",
			"label": "🔧 Ripristina & Pulisci Ostacoli",
			"api_hint": "remove_belief(obstacle_detected)",
			"color": Color(0.4, 1.0, 0.6)
		}
	])

func _on_action_button(action_id: String):
	match action_id:
		"order_101":
			dispatcher.remove_belief("dispatched", ["ord_101"], false)
			dispatcher.post_event("+!", "dispatch_order", ["ord_101", "shelf_a"], "user")
			hud.record_user_cause_effect(
				"Inviato Ordine #101 per Scaffale A (shelf_a)",
				"dispatcher.post_event('+!', 'dispatch_order', ['ord_101', 'shelf_a'])",
				"+!dispatch_order(ord_101, shelf_a)",
				"Dispatcher assegna l'ordine a Robot Alpha tramite FIPA .send(warehouse_robot_1, achieve, deliver_pkg(ord_101, shelf_a))"
			)
		"order_202":
			dispatcher.remove_belief("dispatched", ["ord_202"], false)
			dispatcher.post_event("+!", "dispatch_order", ["ord_202", "shelf_b"], "user")
			hud.record_user_cause_effect(
				"Inviato Ordine #202 per Scaffale B (shelf_b)",
				"dispatcher.post_event('+!', 'dispatch_order', ['ord_202', 'shelf_b'])",
				"+!dispatch_order(ord_202, shelf_b)",
				"Dispatcher assegna l'ordine a Robot Alpha tramite FIPA .send(warehouse_robot_1, achieve, deliver_pkg(ord_202, shelf_b))"
			)
		"sabotage_alpha":
			# Se Robot Alpha non ha un'intenzione in corso, ne avvia una e la fa fallire subito per mostrare -!deliver_pkg
			if robot_alpha.intentions.is_empty():
				robot_alpha.post_event("-!", "deliver_pkg", ["ord_101", "shelf_a"], "sabotage")
			else:
				agent_moving["warehouse_robot_1"] = false
				robot_alpha.fail_current_action("Sabotaggio Motore / Ostacolo")
			recovery_events_count += 1
			hud.select_agent(robot_alpha)
			hud.record_user_cause_effect(
				"SABOTAGGIO DIRETTO su Robot Alpha durante la consegna!",
				"BDIActionHandle.fail('Sabotaggio') -> post_event('-!', 'deliver_pkg', ['ord_101', 'shelf_a'])",
				"-!deliver_pkg(ord_101, shelf_a) [Goal Deletion / Failure Event]",
				"Scatta il piano di recovery '-!deliver_pkg(Order, Shelf)' su Robot Alpha: rientra all'Hub e invia .send(warehouse_dispatcher, achieve, reroute_order) che attiva Robot Beta!"
			)
		"toggle_corridor":
			corridor_a_blocked = not corridor_a_blocked
			if corridor_a_blocked:
				robot_alpha.remove_belief("path_clear", ["corridor_a"], true)
				hud.record_user_cause_effect(
					"Bloccato Corridoio A con un Ostacolo Fisico!",
					"robot_alpha.remove_belief('path_clear', ['corridor_a'])",
					"-path_clear(corridor_a)[source(percept)]",
					"Appena Robot Alpha tenta navigate_to(shelf_a), il sensore rileva il blocco e invoca BDIActionHandle.fail(), scatenando -!deliver_pkg!"
				)
			else:
				robot_alpha.add_belief("path_clear", ["corridor_a"], "user", true)
				robot_alpha.remove_belief("obstacle_detected", [], true)
				hud.record_user_cause_effect(
					"Corridoio A Sbloccato!",
					"robot_alpha.add_belief('path_clear', ['corridor_a'])",
					"+path_clear(corridor_a)[source(user)]",
					"Il corridoio verso lo Scaffale A è nuovamente percorribile."
				)
		"drain_alpha":
			agent_batteries["warehouse_robot_1"] = 15.0
			robot_alpha.remove_belief("battery", [], false)
			robot_alpha.add_belief("battery", ["15"], "user", true)
			robot_alpha.post_event("+!", "deliver_pkg", ["ord_101", "shelf_a"], "user")
			hud.select_agent(robot_alpha)
			hud.record_user_cause_effect(
				"Batteria di Robot Alpha abbassata al 15% (Soglia Critica)",
				"robot_alpha.add_belief('battery', [15]) + post_event('+!', 'deliver_pkg', ['ord_101', 'shelf_a'])",
				"Regola di Horn 'low_power :- battery(15)' valutata VERA",
				"Scatta il piano '+!deliver_pkg : low_power <- !emergency_charge; !deliver_pkg' che ricarica prima di consegnare!"
			)
		"reset_all":
			corridor_a_blocked = false
			agent_batteries["warehouse_robot_1"] = 100.0
			agent_batteries["warehouse_robot_2"] = 100.0
			robot_alpha.remove_belief("obstacle_detected", [], false)
			robot_alpha.remove_belief("battery", [], false)
			robot_alpha.add_belief("battery", ["100"], "user", false)
			robot_alpha.add_belief("path_clear", ["corridor_a"], "user", true)
			hud.record_user_cause_effect(
				"Ripristino Completo del Magazzino",
				"add_belief('path_clear', ['corridor_a']) + add_belief('battery', [100])",
				"+path_clear(corridor_a), +battery(100)",
				"Tutti i corridoi sono liberi e le batterie dei robot sono al 100%."
			)

func _on_agent_env_action(ag: BDIUniversalAgent, action_name: String, args: Array):
	var id_str = ag.agent_id
	var arg0 = str(args[0]) if args.size() > 0 else ""
	var arg1 = str(args[1]) if args.size() > 1 else ""

	match action_name:
		"navigate_to":
			# Se Robot Alpha prova ad andare a shelf_a mentre il corridoio A è bloccato -> FALLIMENTO BDIActionHandle!
			if id_str == "warehouse_robot_1" and arg0 == "shelf_a" and corridor_a_blocked:
				agent_bubbles[id_str] = "❌ BLOCCO CORRIDOIO A! Handle.fail()"
				recovery_events_count += 1
				ag.fail_current_action("Corridoio A Ostacolato")
				return
			var dest = locations.get(arg0, locations["hub"])
			agent_targets[id_str] = dest + (Vector2(0, -18) if id_str == "warehouse_robot_1" else Vector2(0, 18))
			agent_moving[id_str] = true
			agent_target_zone_name[id_str] = arg0
			agent_bubbles[id_str] = "🚶 navigate_to(%s)" % arg0
		"grab_package":
			agent_carrying_pkg[id_str] = arg0
			agent_bubbles[id_str] = "📦 Prelevato %s da %s" % [arg0, arg1]
			ag.complete_current_action()
		"drop_package":
			agent_carrying_pkg[id_str] = ""
			delivered_orders_count += 1
			agent_bubbles[id_str] = "✅ Consegnato %s alla Shipping Bay!" % arg0
			ag.complete_current_action()
		"execute_recovery_protocol":
			agent_carrying_pkg[id_str] = ""
			agent_bubbles[id_str] = "🚨 RECOVERY -!deliver_pkg(%s, %s)!" % [arg0, arg1]
			ag.complete_current_action()
		"fast_charge":
			agent_batteries[id_str] = 100.0
			agent_bubbles[id_str] = "⚡ Ricarica Rapida 100% Completata!"
			ag.complete_current_action()
		"assign_carrier":
			agent_bubbles[id_str] = "📡 Assegno %s (%s) a Robot Alpha" % [arg0, arg1]
			ag.complete_current_action()
		"log_reroute":
			agent_bubbles[id_str] = "🔄 REROUTE %s (%s) -> Robot Beta!" % [arg0, arg1]
			ag.complete_current_action()
		"complete_manifest":
			agent_bubbles[id_str] = "📋 Ordine %s Chiuso con Successo!" % arg0
			ag.complete_current_action()
		_:
			agent_bubbles[id_str] = "✨ %s(%s)" % [action_name, arg0]
			ag.complete_current_action()

func _on_fipa_message_sent(sender_id: String, receiver_id: String, performative: String, content_text: String):
	var p1 = agent_positions.get(sender_id, locations["dispatcher_desk"])
	var p2 = agent_positions.get(receiver_id, locations["hub"])
	fipa_packets.append({
		"from_pos": p1,
		"to_pos": p2,
		"t": 0.0,
		"label": "FIPA %s: %s" % [performative, content_text]
	})

func _step_all_agents_once():
	dispatcher.run_reasoning_cycle()
	robot_alpha.run_reasoning_cycle()
	robot_beta.run_reasoning_cycle()

func _process(delta: float):
	if auto_bdi:
		bdi_timer += delta
		if bdi_timer >= bdi_interval:
			bdi_timer = 0.0
			_step_all_agents_once()

	for ag in [dispatcher, robot_alpha, robot_beta]:
		var id_str = ag.agent_id
		if agent_moving.get(id_str, false):
			var cur: Vector2 = agent_positions[id_str]
			var tgt: Vector2 = agent_targets[id_str]
			if cur.distance_to(tgt) > 6.0:
				agent_positions[id_str] = cur.move_toward(tgt, 220.0 * delta)
			else:
				agent_positions[id_str] = tgt
				agent_moving[id_str] = false
				ag.complete_current_action()

	for i in range(fipa_packets.size() - 1, -1, -1):
		fipa_packets[i]["t"] += delta * 1.4
		if fipa_packets[i]["t"] >= 1.0:
			fipa_packets.remove_at(i)

	queue_redraw()

func _unhandled_input(event):
	if event is InputEventKey and event.pressed and event.keycode == KEY_ESCAPE:
		_on_back_to_menu()
	elif event is InputEventMouseButton and event.pressed and event.button_index == MOUSE_BUTTON_LEFT:
		var click_pos: Vector2 = (event.position - game_offset) / game_scale
		for ag in [dispatcher, robot_alpha, robot_beta]:
			var pos: Vector2 = agent_positions.get(ag.agent_id, Vector2.ZERO)
			if click_pos.distance_to(pos) <= 34.0:
				hud.select_agent(ag)
				return
		# Click diretto su Scaffale A / Scaffale B / Corridoio A
		var mid_corr_a: Vector2 = (locations["hub"] + locations["shelf_a"]) * 0.5
		if click_pos.distance_to(mid_corr_a) <= 60.0:
			_on_action_button("toggle_corridor")
			return
		if click_pos.distance_to(locations["shelf_a"]) <= 60.0:
			_on_action_button("order_101")
			return
		if click_pos.distance_to(locations["shelf_b"]) <= 60.0:
			_on_action_button("order_202")
			return

func _draw():
	_update_layout_transform()
	draw_set_transform(game_offset, 0.0, Vector2(game_scale, game_scale))
	var font = ThemeDB.fallback_font
	draw_rect(Rect2(0, 46, 810, 600), Color(1.0, 1.0, 1.0), true)

	# Disegna i corridoi logistici
	var corr_a_col = Color(1.0, 0.25, 0.25, 0.85) if corridor_a_blocked else Color(0.25, 0.65, 0.9, 0.5)
	draw_line(locations["hub"], locations["shelf_a"], corr_a_col, 4.0)
	draw_line(locations["hub"], locations["shelf_b"], Color(0.25, 0.85, 0.5, 0.5), 3.0)
	draw_line(locations["shelf_a"], locations["shipping_bay"], Color(0.4, 0.6, 0.8, 0.45), 3.0)
	draw_line(locations["shelf_b"], locations["shipping_bay"], Color(0.4, 0.6, 0.8, 0.45), 3.0)

	if corridor_a_blocked:
		var mid_a = (locations["hub"] + locations["shelf_a"]) * 0.5
		draw_rect(Rect2(mid_a - Vector2(65, 18), Vector2(130, 36)), Color(0.85, 0.15, 0.15, 0.95), true)
		draw_string(font, mid_a + Vector2(-55, 5), "🚧 CORRIDOIO A BLOCCATO", HORIZONTAL_ALIGNMENT_LEFT, -1, 11, Color.WHITE)

	# Disegna le stazioni del magazzino
	_draw_zone(locations["dispatcher_desk"], Vector2(175, 80), Color(0.2, 0.16, 0.08), Color(1.0, 0.8, 0.25), "🖥 DISPATCHER", "Ordini: %d | Recovery: %d" % [delivered_orders_count, recovery_events_count])
	_draw_zone(locations["hub"], Vector2(175, 95), Color(0.12, 0.18, 0.25), Color(0.4, 0.75, 1.0), "🏠 ROBOT HUB", "Stazione Alpha & Beta")
	_draw_zone(locations["charging_station"], Vector2(175, 80), Color(0.1, 0.22, 0.18), Color(0.3, 0.95, 0.6), "⚡ FAST CHARGER", "Ricarica Emergenza")
	_draw_zone(locations["shelf_a"], Vector2(175, 88), Color(0.18, 0.14, 0.24), Color(0.75, 0.55, 1.0), "📚 SCAFFALE A (shelf_a)", "Lotto Ordine #101")
	_draw_zone(locations["shelf_b"], Vector2(175, 88), Color(0.18, 0.14, 0.24), Color(0.75, 0.55, 1.0), "📚 SCAFFALE B (shelf_b)", "Lotto Ordine #202")
	_draw_zone(locations["shipping_bay"], Vector2(175, 105), Color(0.12, 0.24, 0.14), Color(0.35, 1.0, 0.5), "🚚 SHIPPING BAY", "Consegne Completate: %d" % delivered_orders_count)

	# Disegna gli Agenti
	for ag in [dispatcher, robot_alpha, robot_beta]:
		var id_str = ag.agent_id
		var pos: Vector2 = agent_positions.get(id_str, Vector2.ZERO)
		var is_sel = (hud.selected_agent == ag)
		if is_sel:
			draw_circle(pos, 28.0, Color(1.0, 1.0, 0.3, 0.28))
			draw_arc(pos, 28.0, 0, TAU, 32, Color(1.0, 0.95, 0.3), 2.5)

		draw_circle(pos, 19.0, ag.theme_color)
		draw_circle(pos, 19.0, Color.WHITE, false, 2.0)

		var pkg = agent_carrying_pkg.get(id_str, "")
		if not pkg.is_empty():
			draw_rect(Rect2(pos + Vector2(8, -22), Vector2(22, 16)), Color(0.95, 0.65, 0.2), true)
			draw_string(font, pos + Vector2(10, -10), "📦", HORIZONTAL_ALIGNMENT_LEFT, -1, 11, Color.WHITE)

		draw_string(font, pos + Vector2(-36, 34), ag.display_name, HORIZONTAL_ALIGNMENT_LEFT, -1, 12, Color.WHITE)

		var bub = agent_bubbles.get(id_str, "")
		if not bub.is_empty():
			var bw = max(140.0, float(bub.length() * 6.5))
			var brect = Rect2(pos.x - bw * 0.5, pos.y - 46, bw, 20)
			draw_rect(brect, Color(0.05, 0.07, 0.12, 0.92), true)
			draw_rect(brect, ag.theme_color, false, 1.2)
			draw_string(font, Vector2(brect.position.x + 6, brect.position.y + 14), bub, HORIZONTAL_ALIGNMENT_LEFT, -1, 11, Color.WHITE)

	for pkt in fipa_packets:
		var p: Vector2 = pkt["from_pos"].lerp(pkt["to_pos"], pkt["t"])
		draw_line(pkt["from_pos"], p, Color(0.95, 0.45, 1.0, 0.75), 2.2)
		draw_circle(p, 7.0, Color(0.95, 0.45, 1.0))
		draw_string(font, p + Vector2(10, -6), pkt["label"], HORIZONTAL_ALIGNMENT_LEFT, -1, 11, Color(1.0, 0.75, 1.0))

	# Box White-Box On-Canvas: Stato BDIActionHandle & Failure Recovery (-!deliver_pkg)
	var box := Rect2(14, 516, 782, 112)
	draw_rect(box, Color(0.06, 0.09, 0.14, 0.96), true)
	draw_rect(box, Color(0.92, 0.42, 0.25, 0.85), false, 1.5)
	draw_string(font, Vector2(26, 536), "🔍 CASO DI DEBUG 2 (Failure Recovery -!deliver_pkg & BDIActionHandle) — STATO LIVE:", HORIZONTAL_ALIGNMENT_LEFT, -1, 12, Color(1.0, 0.65, 0.40))

	var r_safe := robot_alpha.is_rule_true("route_safe")
	var r_low := robot_alpha.is_rule_true("low_power")
	draw_string(font, Vector2(26, 558),
		"• Corridoio A: %s  |  Robot Alpha `route_safe :- path_clear(corridor_a) & not low_power` == %s" % [
			"BLOCCATO DA OSTACOLO 🚧 (fail_current_action attivo)" if corridor_a_blocked else "LIBERO 🟢 (Clicca sul corridoio o sul bottone per bloccare)",
			"VERA ✅" if r_safe else "FALSA ❌"
		],
		HORIZONTAL_ALIGNMENT_LEFT, -1, 11, Color(1.0, 0.45, 0.45) if corridor_a_blocked else Color(0.45, 0.95, 0.55))
	draw_string(font, Vector2(26, 578),
		"• Ponte Godot Robot Alpha: %s  |  `low_power :- battery(15)` == %s" % [
			robot_alpha.last_env_action_trace,
			"VERA ✅ (!emergency_charge)" if r_low else "FALSA ❌"
		],
		HORIZONTAL_ALIGNMENT_LEFT, -1, 11, Color(0.85, 0.92, 1.0))
	draw_string(font, Vector2(26, 598),
		"• Eventi di Fallimento `-!deliver_pkg(Order, Shelf)` scatenati: %d  |  Consegne completate (Alpha + Beta Backup): %d" % [
			recovery_events_count, delivered_orders_count
		],
		HORIZONTAL_ALIGNMENT_LEFT, -1, 11, Color(0.98, 0.85, 0.45))
	draw_string(font, Vector2(26, 618),
		"💡 SUGGERIMENTO: Premi '💥 SABOTA ROBOT ALPHA' o '🚧 Blocca Corridoio A' mentre Alpha si muove per vedere `-!deliver_pkg` attivare Robot Beta!",
		HORIZONTAL_ALIGNMENT_LEFT, -1, 11, Color(0.55, 0.85, 1.0))

func _draw_zone(center: Vector2, sz: Vector2, bg: Color, border: Color, title: String, subtitle: String):
	var font = ThemeDB.fallback_font
	var r = Rect2(center - sz * 0.5, sz)
	draw_rect(r, bg, true)
	draw_rect(r, border, false, 2.0)
	draw_string(font, r.position + Vector2(10, 24), title, HORIZONTAL_ALIGNMENT_LEFT, -1, 12, border)
	draw_string(font, r.position + Vector2(10, 48), subtitle, HORIZONTAL_ALIGNMENT_LEFT, -1, 11, Color(0.85, 0.9, 0.95))

func _on_back_to_menu():
	if ResourceLoader.exists("res://scenes/main_hub.tscn"): get_tree().change_scene_to_file("res://scenes/main_hub.tscn")
	else: get_tree().quit()


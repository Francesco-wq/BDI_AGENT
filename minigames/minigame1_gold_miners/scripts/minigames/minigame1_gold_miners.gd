extends Node2D

# ==============================================================================
# MINIGIOCO 1: GOLD MINERS & FIPA CONTRACT-NET AUCTION
# Basato su Jason: examples/gold-miners & examples/contract-net-protocol
# ==============================================================================

var hud: BDIDebuggerHUD
var leader_agent: BDIUniversalAgent
var miners: Array[BDIUniversalAgent] = []

var auto_bdi: bool = true
var bdi_timer: float = 0.0
var bdi_interval: float = 0.35

# Coordinate nel mondo 2D (area a sinistra dell'Inspector, larghezza ~780px)
var locations: Dictionary = {
	"leader_tower": Vector2(145, 125),
	"depot": Vector2(145, 285),
	"dock": Vector2(145, 435),
	"sec_north": Vector2(530, 125),
	"sec_east": Vector2(610, 285),
	"sec_south": Vector2(520, 435)
}

var sector_has_gold: Dictionary = {
	"sec_north": true,
	"sec_east": false,
	"sec_south": true
}

var gold_deposited_count: int = 0

# Stato visuale degli agenti e dei pacchetti FIPA
var agent_positions: Dictionary = {}
var agent_targets: Dictionary = {}
var agent_moving: Dictionary = {}
var agent_batteries: Dictionary = {}
var agent_carrying_gold: Dictionary = {}
var agent_bubbles: Dictionary = {}
var fipa_packets: Array[Dictionary] = [] # [{from_pos, to_pos, t, label, color}]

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
		"MINIGIOCO 1: GOLD MINERS & CONTRACT-NET",
		"Jason: gold-miners + contract-net-protocol"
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

	# Avvia subito con una pepita segnalata nel Settore Nord
	leader_agent.post_event("+!", "report_gold_found", ["sec_north"], "percept")
	hud.record_user_cause_effect(
		"Avvio Scena: Pepita rilevata in Settore Nord (sec_north)",
		"leader.post_event('+!', 'report_gold_found', ['sec_north'])",
		"+!report_gold_found(sec_north)",
		"Il Leader valuta can_dispatch(sec_north) e invia .send(gold_miner_1, achieve, collect_gold(sec_north))"
	)

func _init_agents():
	leader_agent = BDIUniversalAgent.new()
	leader_agent.agent_id = "miner_leader"
	leader_agent.agent_template = "miner_leader"
	leader_agent.display_name = "Leader"
	leader_agent.role_badge = "AUCTIONEER"
	leader_agent.theme_color = Color(1.0, 0.78, 0.2)
	leader_agent.asl_path = "res://asl/miner_leader.asl"
	add_child(leader_agent)
	leader_agent.environment_action_requested.connect(_on_agent_env_action)
	leader_agent.fipa_message_sent.connect(_on_fipa_message_sent)

	agent_positions["miner_leader"] = locations["leader_tower"]
	agent_targets["miner_leader"] = locations["leader_tower"]
	agent_moving["miner_leader"] = false
	agent_batteries["miner_leader"] = 100.0
	agent_carrying_gold["miner_leader"] = false
	agent_bubbles["miner_leader"] = "Coordinatore Aste FIPA"

	var colors = [Color(0.25, 0.8, 1.0), Color(0.35, 0.95, 0.55), Color(0.95, 0.5, 0.85)]
	for i in range(3):
		var m = BDIUniversalAgent.new()
		var id_str = "gold_miner_%d" % (i + 1)
		m.agent_id = id_str
		m.agent_template = "gold_miner"
		m.display_name = "Miner %d" % (i + 1)
		m.role_badge = "MINER"
		m.theme_color = colors[i]
		m.asl_path = "res://asl/gold_miner.asl"
		add_child(m)
		m.environment_action_requested.connect(_on_agent_env_action)
		m.fipa_message_sent.connect(_on_fipa_message_sent)
		miners.append(m)

		var start_pos = locations["depot"] + Vector2(-45 + i * 45, 45)
		agent_positions[id_str] = start_pos
		agent_targets[id_str] = start_pos
		agent_moving[id_str] = false
		agent_batteries[id_str] = 100.0
		agent_carrying_gold[id_str] = false
		agent_bubbles[id_str] = "Pronto al Deposito"

	var all_ags: Array[BDIUniversalAgent] = [leader_agent]
	all_ags.append_array(miners)
	hud.register_agents(all_ags)

func _setup_buttons():
	hud.configure_action_buttons([
		{
			"id": "gold_north",
			"label": "⛏ Pepita Settore Nord",
			"api_hint": "post_event(+!report_gold_found(sec_north))",
			"color": Color(1.0, 0.9, 0.4)
		},
		{
			"id": "gold_east",
			"label": "⛏ Pepita Settore Est",
			"api_hint": "post_event(+!report_gold_found(sec_east))",
			"color": Color(1.0, 0.9, 0.4)
		},
		{
			"id": "gold_south",
			"label": "⛏ Pepita Settore Sud",
			"api_hint": "post_event(+!report_gold_found(sec_south))",
			"color": Color(1.0, 0.9, 0.4)
		},
		{
			"id": "full_bag_m1",
			"label": "🎒 Zaino Pieno Miner 1 (Delega)",
			"api_hint": "+carrying(rock) -> .send(leader)",
			"color": Color(0.9, 0.65, 1.0)
		},
		{
			"id": "low_bat_m1",
			"label": "🔋 Scarica Batteria Miner 1 (15%)",
			"api_hint": "+battery(15) -> Regola low_battery",
			"color": Color(1.0, 0.55, 0.45)
		},
		{
			"id": "free_bag_m1",
			"label": "✨ Libera Zaino Miner 1",
			"api_hint": "+carrying(none) -> Regola bag_free",
			"color": Color(0.45, 1.0, 0.65)
		}
	])

func _on_action_button(action_id: String):
	var m1 = miners[0]
	match action_id:
		"gold_north":
			sector_has_gold["sec_north"] = true
			leader_agent.post_event("+!", "report_gold_found", ["sec_north"], "user")
			hud.record_user_cause_effect(
				"Aggiunta Pepita d'Oro in Settore Nord (sec_north)",
				"leader.post_event('+!', 'report_gold_found', ['sec_north'])",
				"+!report_gold_found(sec_north)",
				"Leader verifica can_dispatch(sec_north) e assegna il contratto via FIPA .send(Miner, achieve, collect_gold(sec_north))"
			)
		"gold_east":
			sector_has_gold["sec_east"] = true
			leader_agent.post_event("+!", "report_gold_found", ["sec_east"], "user")
			hud.record_user_cause_effect(
				"Aggiunta Pepita d'Oro in Settore Est (sec_east)",
				"leader.post_event('+!', 'report_gold_found', ['sec_east'])",
				"+!report_gold_found(sec_east)",
				"Leader verifica can_dispatch(sec_east) e invia FIPA achieve collect_gold(sec_east) a un minatore libero"
			)
		"gold_south":
			sector_has_gold["sec_south"] = true
			leader_agent.post_event("+!", "report_gold_found", ["sec_south"], "user")
			hud.record_user_cause_effect(
				"Aggiunta Pepita d'Oro in Settore Sud (sec_south)",
				"leader.post_event('+!', 'report_gold_found', ['sec_south'])",
				"+!report_gold_found(sec_south)",
				"Leader assegna la raccolta in sec_south tramite protocollo FIPA Contract-Net"
			)
		"full_bag_m1":
			sector_has_gold["sec_east"] = true
			m1.remove_belief("carrying", [], false)
			m1.add_belief("carrying", ["granite_load"], "user", true)
			m1.post_event("+!", "collect_gold", ["sec_east"], "user")
			hud.select_agent(m1)
			hud.record_user_cause_effect(
				"Simulato Zaino Pieno su Miner 1 + Scoperta Pepita in sec_east",
				"miner_1.add_belief('carrying', ['granite_load']) + post_event('+!', 'collect_gold', ['sec_east'])",
				"+!collect_gold(sec_east) con regola bag_full :- not carrying(none) VERA",
				"Miner 1 non può raccogliere: scatta il piano '+!collect_gold : bag_full' che delega al Leader con .send(miner_leader, achieve, report_gold_found(sec_east))!"
			)
		"low_bat_m1":
			agent_batteries["gold_miner_1"] = 15.0
			m1.remove_belief("battery", [], false)
			m1.add_belief("battery", ["15"], "user", true)
			m1.post_event("+!", "patrol_mine", [], "user")
			hud.select_agent(m1)
			hud.record_user_cause_effect(
				"Forzata Batteria Critica (15%) su Miner 1",
				"miner_1.add_belief('battery', [15]) + post_event('+!', 'patrol_mine', [])",
				"+!patrol_mine con Regola di Horn 'low_battery :- battery(15)' VERA",
				"Scatta il piano prioritario '+!patrol_mine : low_battery <- !recharge_miner' che manda Miner 1 alla stazione di ricarica!"
			)
		"free_bag_m1":
			m1.remove_belief("carrying", [], false)
			m1.add_belief("carrying", ["none"], "user", true)
			agent_carrying_gold["gold_miner_1"] = false
			hud.select_agent(m1)
			hud.record_user_cause_effect(
				"Liberato lo zaino di Miner 1",
				"miner_1.add_belief('carrying', ['none'])",
				"+carrying(none)[source(user)]",
				"La regola NAF 'bag_free :- carrying(none) & not low_battery' torna VERA."
			)

func _on_agent_env_action(ag: BDIUniversalAgent, action_name: String, args: Array):
	var id_str = ag.agent_id
	var arg0 = str(args[0]) if not args.is_empty() else ""

	match action_name:
		"move_to_sector":
			var dest = locations.get(arg0, locations["depot"])
			agent_targets[id_str] = dest + Vector2(randf_range(-18, 18), randf_range(-12, 12))
			agent_moving[id_str] = true
			agent_bubbles[id_str] = "🚶 move_to_sector(%s)" % arg0
		"pick_up_gold":
			sector_has_gold[arg0] = false
			agent_carrying_gold[id_str] = true
			agent_bubbles[id_str] = "⛏ Raccolto oro in %s!" % arg0
			if ag.has_belief("battery", ["100"]):
				agent_batteries[id_str] = max(25.0, agent_batteries.get(id_str, 100.0) - 20.0)
			ag.complete_current_action()
		"deposit_gold":
			agent_carrying_gold[id_str] = false
			gold_deposited_count += 1
			agent_bubbles[id_str] = "💰 Depositato oro al Depot!"
			ag.complete_current_action()
		"recharge_battery":
			agent_batteries[id_str] = 100.0
			agent_bubbles[id_str] = "⚡ Batteria ricaricata al 100%!"
			ag.complete_current_action()
		"delegate_to_leader":
			agent_bubbles[id_str] = "📡 Zaino pieno! Delego %s al Leader" % arg0
			ag.complete_current_action()
		"announce_contract":
			var m_target = str(args[0]) if args.size() > 0 else "miner"
			var sec = str(args[1]) if args.size() > 1 else "sector"
			agent_bubbles[id_str] = "📜 Contratto: %s -> %s" % [m_target, sec]
			ag.complete_current_action()
		"record_gold":
			agent_bubbles[id_str] = "✅ Registrato lotto da %s" % arg0
			ag.complete_current_action()
		_:
			agent_bubbles[id_str] = "✨ %s(%s)" % [action_name, arg0]
			ag.complete_current_action()

func _on_fipa_message_sent(sender_id: String, receiver_id: String, performative: String, content_text: String):
	var p1 = agent_positions.get(sender_id, locations["leader_tower"])
	var p2 = agent_positions.get(receiver_id, locations["depot"])
	fipa_packets.append({
		"from_pos": p1,
		"to_pos": p2,
		"t": 0.0,
		"label": "FIPA %s: %s" % [performative, content_text]
	})

func _step_all_agents_once():
	leader_agent.run_reasoning_cycle()
	for m in miners:
		m.run_reasoning_cycle()

func _process(delta: float):
	# Avanza i cicli BDI se in modalità Auto
	if auto_bdi:
		bdi_timer += delta
		if bdi_timer >= bdi_interval:
			bdi_timer = 0.0
			_step_all_agents_once()

	# Avanza il movimento fisico 2D degli agenti e sblocca il BDIActionHandle all'arrivo
	var all_ags: Array[BDIUniversalAgent] = [leader_agent]
	all_ags.append_array(miners)
	for ag in all_ags:
		var id_str = ag.agent_id
		if agent_moving.get(id_str, false):
			var cur: Vector2 = agent_positions[id_str]
			var tgt: Vector2 = agent_targets[id_str]
			var dist = cur.distance_to(tgt)
			if dist > 6.0:
				agent_positions[id_str] = cur.move_toward(tgt, 210.0 * delta)
			else:
				agent_positions[id_str] = tgt
				agent_moving[id_str] = false
				ag.complete_current_action()

	# Avanza le buste dei messaggi FIPA-ACL
	for i in range(fipa_packets.size() - 1, -1, -1):
		fipa_packets[i]["t"] += delta * 1.35
		if fipa_packets[i]["t"] >= 1.0:
			fipa_packets.remove_at(i)

	queue_redraw()

func _unhandled_input(event):
	if event is InputEventKey and event.pressed and event.keycode == KEY_ESCAPE:
		_on_back_to_menu()
	elif event is InputEventMouseButton and event.pressed and event.button_index == MOUSE_BUTTON_LEFT:
		var click_pos: Vector2 = (event.position - game_offset) / game_scale
		# Controlla se l'utente ha cliccato su un agente per ispezionarlo
		var all_ags: Array[BDIUniversalAgent] = [leader_agent]
		all_ags.append_array(miners)
		for ag in all_ags:
			var pos: Vector2 = agent_positions.get(ag.agent_id, Vector2.ZERO)
			if click_pos.distance_to(pos) <= 34.0:
				hud.select_agent(ag)
				return
		# Oppure se ha cliccato su un settore minerario per far apparire una pepita!
		for sec_name in ["sec_north", "sec_east", "sec_south"]:
			if click_pos.distance_to(locations[sec_name]) <= 55.0:
				sector_has_gold[sec_name] = true
				leader_agent.post_event("+!", "report_gold_found", [sec_name], "click_map")
				hud.record_user_cause_effect(
					"Click diretto sulla mappa: Pepita aggiunta in " + sec_name,
					"leader.post_event('+!', 'report_gold_found', ['%s'])" % sec_name,
					"+!report_gold_found(%s)" % sec_name,
					"Il Leader assegna la raccolta in %s a un minatore libero via FIPA-ACL" % sec_name
				)
				return

func _draw():
	_update_layout_transform()
	draw_set_transform(game_offset, 0.0, Vector2(game_scale, game_scale))
	var font = ThemeDB.fallback_font
	# Sfondo Arena 2D
	draw_rect(Rect2(0, 46, 810, 600), Color(1.0, 1.0, 1.0), true)

	# Griglia tattica leggera
	for x in range(40, 800, 60):
		draw_line(Vector2(x, 55), Vector2(x, 630), Color(0.88, 0.90, 0.93, 0.85), 1.0)
	for y in range(60, 630, 60):
		draw_line(Vector2(10, y), Vector2(790, y), Color(0.88, 0.90, 0.93, 0.85), 1.0)

	# Linee di collegamento tra Torre Leader, Deposito, Dock e Settori
	for sec in ["sec_north", "sec_east", "sec_south"]:
		draw_dashed_line(locations["depot"], locations[sec], Color(0.3, 0.4, 0.55, 0.55), 2.0, 6.0)

	# Disegna le zone fisse
	_draw_zone(locations["leader_tower"], Vector2(165, 86), Color(0.22, 0.18, 0.08), Color(1.0, 0.8, 0.2), "🗼 TORRE LEADER FIPA", "Auctioneer (miner_leader)")
	_draw_zone(locations["depot"], Vector2(165, 92), Color(0.12, 0.22, 0.16), Color(0.3, 0.95, 0.5), "🏦 DEPOSITO ORO", "Pepite Racco.te: %d" % gold_deposited_count)
	_draw_zone(locations["dock"], Vector2(165, 84), Color(0.1, 0.18, 0.28), Color(0.35, 0.75, 1.0), "⚡ DOCK RICARICA", "Ripristino Batteria 100%")

	# Disegna i 3 Settori Minerari (cliccabili)
	var sec_titles = {
		"sec_north": "⛰ SETTORE NORD (sec_north)",
		"sec_east": "⛰ SETTORE EST (sec_east)",
		"sec_south": "⛰ SETTORE SUD (sec_south)"
	}
	for sec in ["sec_north", "sec_east", "sec_south"]:
		var has_g = sector_has_gold.get(sec, false)
		var border_col = Color(1.0, 0.85, 0.2) if has_g else Color(0.35, 0.42, 0.52)
		var sub = "✨ PEPITA D'ORO PRESENTE!" if has_g else "(Clicca per aggiungere pepita)"
		_draw_zone(locations[sec], Vector2(210, 92), Color(0.16, 0.15, 0.12), border_col, sec_titles[sec], sub)
		if has_g:
			draw_circle(locations[sec] + Vector2(65, 12), 13.0, Color(1.0, 0.85, 0.15))
			draw_circle(locations[sec] + Vector2(65, 12), 13.0, Color(1.0, 1.0, 0.7), false, 2.0)

	# Disegna gli Agenti BDI
	var all_ags: Array[BDIUniversalAgent] = [leader_agent]
	all_ags.append_array(miners)
	for ag in all_ags:
		var id_str = ag.agent_id
		var pos: Vector2 = agent_positions.get(id_str, Vector2.ZERO)
		var is_sel = (hud.selected_agent == ag)

		if is_sel:
			draw_circle(pos, 28.0, Color(1.0, 1.0, 0.3, 0.28))
			draw_arc(pos, 28.0, 0, TAU, 32, Color(1.0, 0.95, 0.3), 2.5)

		draw_circle(pos, 19.0, ag.theme_color)
		draw_circle(pos, 19.0, Color.WHITE, false, 2.0)

		# Se trasporta una pepita d'oro, disegnala sopra l'agente
		if agent_carrying_gold.get(id_str, false):
			draw_circle(pos + Vector2(14, -14), 8.0, Color(1.0, 0.85, 0.1))

		# Nome e barra batteria
		draw_string(font, pos + Vector2(-34, 34), ag.display_name, HORIZONTAL_ALIGNMENT_LEFT, -1, 12, Color.WHITE)
		if id_str != "miner_leader":
			var bat = agent_batteries.get(id_str, 100.0)
			draw_rect(Rect2(pos.x - 24, pos.y + 39, 48, 6), Color(0.15, 0.15, 0.15), true)
			var bcol = Color(0.2, 0.95, 0.4) if bat > 25.0 else Color(1.0, 0.3, 0.25)
			draw_rect(Rect2(pos.x - 24, pos.y + 39, 48.0 * (bat / 100.0), 6), bcol, true)

		# Fumetto BDI sopra la testa
		var bub = agent_bubbles.get(id_str, "")
		if not bub.is_empty():
			var bw = max(130.0, float(bub.length() * 6.5))
			var brect = Rect2(pos.x - bw * 0.5, pos.y - 46, bw, 20)
			draw_rect(brect, Color(0.05, 0.07, 0.12, 0.9), true)
			draw_rect(brect, ag.theme_color, false, 1.2)
			draw_string(font, Vector2(brect.position.x + 6, brect.position.y + 14), bub, HORIZONTAL_ALIGNMENT_LEFT, -1, 11, Color(0.95, 0.98, 1.0))

	# Disegna i pacchetti FIPA-ACL in volo
	for pkt in fipa_packets:
		var p: Vector2 = pkt["from_pos"].lerp(pkt["to_pos"], pkt["t"])
		draw_line(pkt["from_pos"], p, Color(0.95, 0.45, 1.0, 0.75), 2.2)
		draw_circle(p, 7.0, Color(0.95, 0.45, 1.0))
		draw_string(font, p + Vector2(10, -6), pkt["label"], HORIZONTAL_ALIGNMENT_LEFT, -1, 11, Color(1.0, 0.75, 1.0))

	# Box White-Box On-Canvas: Stato Regole di Horn (SLD + NAF) di Miner 1 & Leader
	var box := Rect2(14, 516, 782, 112)
	draw_rect(box, Color(0.06, 0.09, 0.14, 0.96), true)
	draw_rect(box, Color(0.92, 0.72, 0.18, 0.85), false, 1.5)
	draw_string(font, Vector2(26, 536), "🔍 CASO DI DEBUG 1 (Contract-Net FIPA & Delega NAF) — STATO LIVE REGOLE DI HORN:", HORIZONTAL_ALIGNMENT_LEFT, -1, 12, Color(0.98, 0.85, 0.35))

	var m1 := miners[0]
	var r_free := m1.is_rule_true("bag_free")
	var r_full := m1.is_rule_true("bag_full")
	var r_low := m1.is_rule_true("low_battery")
	draw_string(font, Vector2(26, 558),
		"• Miner 1 `bag_free :- carrying(none) & not low_battery` == %s  -> Se VERA: raccoglie e deposita l'oro" % ("VERA ✅" if r_free else "FALSA ❌"),
		HORIZONTAL_ALIGNMENT_LEFT, -1, 11, Color(0.45, 0.95, 0.55) if r_free else Color(0.62, 0.68, 0.76))
	draw_string(font, Vector2(26, 578),
		"• Miner 1 `bag_full :- not carrying(none)`               == %s  -> Se VERA: delega al Leader via FIPA .send(achieve, report_gold_found)!" % ("VERA ✅" if r_full else "FALSA ❌"),
		HORIZONTAL_ALIGNMENT_LEFT, -1, 11, Color(0.95, 0.65, 1.0) if r_full else Color(0.62, 0.68, 0.76))
	draw_string(font, Vector2(26, 598),
		"• Miner 1 `low_battery :- battery(15)`                   == %s  -> Se VERA: interrompe raccolta ed esegue !recharge_miner al Dock!" % ("VERA ✅" if r_low else "FALSA ❌"),
		HORIZONTAL_ALIGNMENT_LEFT, -1, 11, Color(1.0, 0.55, 0.45) if r_low else Color(0.62, 0.68, 0.76))
	draw_string(font, Vector2(26, 618),
		"💡 SUGGERIMENTO: Clicca direttamente sui Settori Nord/Est/Sud nella mappa per far apparire una pepita, o usa '⏸ Pausa BDI' + '⏭ Step +1 Ciclo'!",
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


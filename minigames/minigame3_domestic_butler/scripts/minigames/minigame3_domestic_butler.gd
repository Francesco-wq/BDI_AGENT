extends Node2D

# ==============================================================================
# MINIGIOCO 3: MAGGIORDOMO DOMESTICO, OWNER & SUPERMARKET (SLD/NAF & Catena FIPA)
# Basato su Jason: examples/domestic-robot & scenario_a_buyer_vendor
# ==============================================================================
# Dimostra con totale trasparenza White-Box:
# 1) Tre piani alternativi per lo stesso evento `+!bring_beer` su `butler_robot`
# 2) Discriminazione contestuale tramite Regole di Horn + Negation-As-Failure (NAF):
#    - can_serve_owner :- stock_available(beer) & health_limit_ok(owner).
#    - needs_restock   :- not stock_available(beer).
#    - limit_exceeded  :- not health_limit_ok(owner).
# 3) Catena di fornitura multi-agente FIPA-ACL (Owner -> Butler -> Supermarket)
# ==============================================================================

var hud: BDIDebuggerHUD
var butler: BDIUniversalAgent
var owner_agent: BDIUniversalAgent
var vendor_agent: BDIUniversalAgent

var auto_bdi: bool = true
var bdi_timer: float = 0.0
var bdi_interval: float = 0.35

# Coordinate nella mappa 2D (area a sinistra dell'Inspector, larghezza ~800px)
var locations: Dictionary = {
	"dock": Vector2(115, 155),
	"fridge": Vector2(305, 155),
	"kitchen": Vector2(485, 155),
	"sofa": Vector2(190, 355),
	"door": Vector2(515, 355),
	"supermarket": Vector2(695, 355)
}

var butler_pos: Vector2 = locations["dock"]
var butler_target: Vector2 = locations["dock"]
var butler_moving: bool = false
var butler_carrying: String = "" # "", "beer", "water", "crate"
var butler_bubble: String = "Pronto al Dock"

var owner_bubble: String = "Relax sul divano (Cliccami per chiedere birra!)"
var vendor_bubble: String = "Supermarket Online (Scorte: 100)"

var courier_pos: Vector2 = locations["supermarket"]
var courier_active: bool = false
var courier_returning: bool = false

var fridge_bottles: int = 2
var drinks_consumed: int = 1
var max_health_limit: int = 3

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

func _ready() -> void:
	hud = BDIDebuggerHUD.new()
	add_child(hud)
	hud.setup_minigame_info(
		"MINIGIOCO 3: MAGGIORDOMO DOMESTICO (SLD/NAF & CATENA FIPA)",
		"Jason: domestic-robot + buyer-vendor"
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

	hud.record_user_cause_effect(
		"Avvio Scena: Frigo con 2 birre (stock_available) e Salute Owner OK (1/3)",
		"Stato Epistemico Iniziale: +stock_available(beer), +health_limit_ok(owner)",
		"Regola di Horn `can_serve_owner` == VERA (NAF needs_restock=FALSA, limit_exceeded=FALSA)",
		"Premi '🍺 Chiedi Birra', '🧊 Svuota Frigo' o '⚕️ Supera Limite Salute' per testare i 3 rami SLD/NAF!"
	)

func _init_agents() -> void:
	butler = BDIUniversalAgent.new()
	butler.agent_id = "butler_robot"
	butler.agent_template = "butler_robot"
	butler.display_name = "Butler Robot"
	butler.role_badge = "SLD/NAF"
	butler.theme_color = Color(0.25, 0.78, 1.0)
	butler.asl_path = "res://asl/butler_robot.asl"
	add_child(butler)
	butler.environment_action_requested.connect(_on_butler_action)
	butler.fipa_message_sent.connect(_on_fipa_message_sent)

	owner_agent = BDIUniversalAgent.new()
	owner_agent.agent_id = "house_owner"
	owner_agent.agent_template = "house_owner"
	owner_agent.display_name = "House Owner"
	owner_agent.role_badge = "CLIENT"
	owner_agent.theme_color = Color(0.95, 0.72, 0.35)
	owner_agent.asl_path = "res://asl/house_owner.asl"
	add_child(owner_agent)
	owner_agent.environment_action_requested.connect(_on_owner_action)
	owner_agent.fipa_message_sent.connect(_on_fipa_message_sent)

	vendor_agent = BDIUniversalAgent.new()
	vendor_agent.agent_id = "supermarket_vendor"
	vendor_agent.agent_template = "supermarket_vendor"
	vendor_agent.display_name = "Supermarket"
	vendor_agent.role_badge = "VENDOR"
	vendor_agent.theme_color = Color(0.35, 0.92, 0.55)
	vendor_agent.asl_path = "res://asl/supermarket_vendor.asl"
	add_child(vendor_agent)
	vendor_agent.environment_action_requested.connect(_on_vendor_action)
	vendor_agent.fipa_message_sent.connect(_on_fipa_message_sent)

	hud.register_agents([butler, owner_agent, vendor_agent])

func _setup_buttons() -> void:
	hud.configure_action_buttons([
		{
			"id": "ask_beer",
			"label": "🍺 1. Chiedi Birra (Owner)",
			"api_hint": "owner.post_event(+!request_drink)",
			"color": Color(0.45, 1.0, 0.65)
		},
		{
			"id": "empty_fridge",
			"label": "🧊 2. Svuota Frigo (NAF Restock)",
			"api_hint": "-stock_available(beer) -> needs_restock",
			"color": Color(1.0, 0.78, 0.35)
		},
		{
			"id": "exceed_health",
			"label": "⚕️ 3. Supera Limite Salute (3/3)",
			"api_hint": "-health_limit_ok(owner) -> limit_exceeded",
			"color": Color(1.0, 0.45, 0.45)
		},
		{
			"id": "ask_empty_combo",
			"label": "🚚 4. Test Frigo Vuoto + Chiedi",
			"api_hint": "Svuota Frigo + !bring_beer -> Ordine FIPA",
			"color": Color(0.95, 0.65, 1.0)
		},
		{
			"id": "ask_health_combo",
			"label": "💧 5. Test Limite Salute + Chiedi",
			"api_hint": "Limite 3/3 + !bring_beer -> Porta Acqua",
			"color": Color(0.45, 0.85, 1.0)
		},
		{
			"id": "reset_home",
			"label": "🔄 6. Reset Frigo (2) & Salute OK",
			"api_hint": "+stock_available, +health_limit_ok",
			"color": Color(0.75, 0.9, 1.0)
		}
	])

func _on_action_button(action_id: String) -> void:
	match action_id:
		"ask_beer":
			owner_bubble = "🍺 'Maggiordomo, portami una birra!'"
			owner_agent.post_event("+!", "request_drink", [], "user")
			var branch_desc := "Regola `can_serve_owner` == VERA -> Seleziona PIANO 1 (Preleva birra dal Frigo e la serve al Divano)"
			if butler.is_rule_true("needs_restock"):
				branch_desc = "Regola NAF `needs_restock :- not stock_available(beer)` == VERA -> Seleziona PIANO 2 (Ordina al Supermarket via FIPA!)"
			elif butler.is_rule_true("limit_exceeded"):
				branch_desc = "Regola NAF `limit_exceeded :- not health_limit_ok(owner)` == VERA -> Seleziona PIANO 3 (Rifiuto medico -> Porta Acqua dal Lavello!)"
			hud.record_user_cause_effect(
				"L'Utente ordina a House Owner di chiedere una birra",
				"house_owner.post_event('+!', 'request_drink', []) -> .send(butler_robot, achieve, bring_beer)",
				"+!bring_beer[source(house_owner)] nella coda eventi di butler_robot",
				branch_desc
			)
		"empty_fridge":
			fridge_bottles = 0
			butler.remove_belief("stock_available", ["beer"], true)
			butler_bubble = "🧊 Frigo svuotato (0 bottiglie)!"
			hud.select_agent(butler)
			hud.record_user_cause_effect(
				"Svuotato il Frigo Smart (0 bottiglie)",
				"butler.remove_belief('stock_available', ['beer'])",
				"-stock_available(beer) -> NAF `not stock_available(beer)` diventa VERA!",
				"La regola `needs_restock` passa a VERA ✅ (mentre `can_serve_owner` diventa FALSA ❌). Ora premi '🍺 Chiedi Birra'!"
			)
		"exceed_health":
			drinks_consumed = max_health_limit
			if fridge_bottles == 0:
				fridge_bottles = 2
				butler.add_belief("stock_available", ["beer"], "user", false)
			butler.remove_belief("health_limit_ok", ["owner"], true)
			butler_bubble = "⚕️ Limite alcolico raggiunto (3/3)!"
			hud.select_agent(butler)
			hud.record_user_cause_effect(
				"Impostato contatore alcolico Owner a 3/3 (Limite Salute Superato)",
				"butler.remove_belief('health_limit_ok', ['owner'])",
				"-health_limit_ok(owner) -> NAF `not health_limit_ok(owner)` diventa VERA!",
				"La regola `limit_exceeded` passa a VERA ✅. Ora premi '🍺 Chiedi Birra' per vedere il Maggiordomo rifiutare e portare Acqua!"
			)
		"ask_empty_combo":
			fridge_bottles = 0
			butler.remove_belief("stock_available", ["beer"], true)
			owner_agent.post_event("+!", "request_drink", [], "user")
			hud.select_agent(butler)
			hud.record_user_cause_effect(
				"Combo Debug Caso 2: Svuota Frigo + Chiedi Birra",
				"remove_belief('stock_available', ['beer']) + owner.post_event('+!', 'request_drink')",
				"+!bring_beer con `needs_restock :- not stock_available(beer)` == VERA",
				"Scatta il PIANO 2 di butler_robot.asl: invia `.send(supermarket_vendor, achieve, deliver_order(beer))` -> Arriva il Corriere -> Rifornisce il Frigo -> Serve la birra!"
			)
		"ask_health_combo":
			drinks_consumed = max_health_limit
			if fridge_bottles == 0:
				fridge_bottles = 2
				butler.add_belief("stock_available", ["beer"], "user", false)
			butler.remove_belief("health_limit_ok", ["owner"], true)
			owner_agent.post_event("+!", "request_drink", [], "user")
			hud.select_agent(butler)
			hud.record_user_cause_effect(
				"Combo Debug Caso 3: Supera Limite Salute (3/3) + Chiedi Birra",
				"remove_belief('health_limit_ok', ['owner']) + owner.post_event('+!', 'request_drink')",
				"+!bring_beer con `limit_exceeded :- not health_limit_ok(owner)` == VERA",
				"Scatta il PIANO 3 di butler_robot.asl: rifiuta l'alcol per motivi medici, va al Lavello Cucina (`walk_to(kitchen)`) e porta un bicchiere d'acqua salutare!"
			)
		"reset_home":
			fridge_bottles = 2
			drinks_consumed = 1
			butler.add_belief("stock_available", ["beer"], "user", true)
			butler.add_belief("health_limit_ok", ["owner"], "user", true)
			butler_bubble = "🔄 Frigo (2 birre) & Salute (1/3) OK!"
			owner_bubble = "Pronto sul divano"
			hud.select_agent(butler)
			hud.record_user_cause_effect(
				"Ripristino Condizioni Nominali Casa Domotica",
				"add_belief('stock_available', ['beer']) + add_belief('health_limit_ok', ['owner'])",
				"+stock_available(beer), +health_limit_ok(owner)",
				"La regola `can_serve_owner :- stock_available(beer) & health_limit_ok(owner)` torna VERA ✅."
			)

func _on_owner_action(ag: BDIUniversalAgent, action_name: String, _args: Array) -> void:
	match action_name:
		"ask_butler_for_beer":
			owner_bubble = "🍺 'Portami una birra fresca!'"
			ag.complete_current_action()
		"drink_beer":
			drinks_consumed += 1
			owner_bubble = "😋 'Ottima birra! (%d/%d)'" % [drinks_consumed, max_health_limit]
			if drinks_consumed >= max_health_limit:
				butler.remove_belief("health_limit_ok", ["owner"], true)
			ag.complete_current_action()
		"drink_water":
			owner_bubble = "💧 'Grazie, bevo acqua fresca salutare!'"
			ag.complete_current_action()
		_:
			ag.complete_current_action()

func _on_butler_action(ag: BDIUniversalAgent, action_name: String, args: Array) -> void:
	var arg0 := str(args[0]) if not args.is_empty() else ""
	match action_name:
		"walk_to":
			var dest: Vector2 = locations.get(arg0, locations["dock"])
			if arg0 == "fridge" or arg0 == "kitchen":
				dest += Vector2(0, 46)
			elif arg0 == "sofa":
				dest += Vector2(68, 0)
			elif arg0 == "door":
				dest += Vector2(-42, 0)
			butler_target = dest
			butler_moving = true
			butler_bubble = "🚶 walk_to(%s)" % arg0
		"open_fridge_take_beer":
			fridge_bottles = maxi(0, fridge_bottles - 1)
			butler_carrying = "beer"
			butler_bubble = "🍺 Presa birra (rimaste in frigo: %d)" % fridge_bottles
			if fridge_bottles == 0:
				butler.remove_belief("stock_available", ["beer"], true)
			ag.complete_current_action()
		"hand_beer_to_owner":
			butler_carrying = ""
			butler_bubble = "✅ Birra servita al proprietario!"
			ag.complete_current_action()
		"notify_fridge_empty":
			butler_bubble = "⚠️ Frigo vuoto! Ordino al Supermarket..."
			ag.complete_current_action()
		"refuse_health_limit":
			butler_bubble = "⚕️ Limite medico (3/3)! Rifiuto birra."
			ag.complete_current_action()
		"bring_water_instead":
			butler_carrying = "water"
			butler_target = locations["sofa"] + Vector2(68, 0)
			butler_moving = true
			butler_bubble = "💧 Porto bicchiere d'acqua al divano..."
		"collect_delivery":
			butler_carrying = "crate"
			butler_bubble = "📦 Ritirata cassa di birre alla porta!"
			ag.complete_current_action()
		"refill_fridge":
			butler_carrying = ""
			fridge_bottles = 3
			butler.add_belief("stock_available", ["beer"], "percept", true)
			butler_bubble = "🧊 Frigo rifornito (3 bottiglie)!"
			ag.complete_current_action()
		_:
			ag.complete_current_action()

func _on_vendor_action(ag: BDIUniversalAgent, action_name: String, _args: Array) -> void:
	match action_name:
		"process_invoice":
			vendor_bubble = "🧾 Fattura ordine birra emessa!"
			ag.complete_current_action()
		"dispatch_courier":
			vendor_bubble = "🚚 Corriere in viaggio verso la porta!"
			courier_pos = locations["supermarket"]
			courier_active = true
			courier_returning = false
		_:
			ag.complete_current_action()

func _AgentPosition(agent_id: String) -> Vector2:
	match agent_id:
		"butler_robot": return butler_pos
		"house_owner": return locations["sofa"]
		"supermarket_vendor": return locations["supermarket"]
		_: return locations["dock"]

func _on_fipa_message_sent(sender_id: String, receiver_id: String, performative: String, content_text: String) -> void:
	fipa_packets.append({
		"from_pos": _AgentPosition(sender_id),
		"to_pos": _AgentPosition(receiver_id),
		"t": 0.0,
		"label": "FIPA %s: %s" % [performative, content_text]
	})

func _step_all_agents_once() -> void:
	owner_agent.run_reasoning_cycle()
	butler.run_reasoning_cycle()
	vendor_agent.run_reasoning_cycle()

func _process(delta: float) -> void:
	if auto_bdi:
		bdi_timer += delta
		if bdi_timer >= bdi_interval:
			bdi_timer = 0.0
			_step_all_agents_once()

	# Movimento fisico del Maggiordomo Robot (BDIActionHandle rimane WAITING finché non arriva)
	if butler_moving:
		if butler_pos.distance_to(butler_target) > 6.0:
			butler_pos = butler_pos.move_toward(butler_target, 215.0 * delta)
		else:
			butler_pos = butler_target
			butler_moving = false
			if butler_carrying == "water" and butler_pos.distance_to(locations["sofa"] + Vector2(68, 0)) <= 10.0:
				butler_carrying = ""
				butler_bubble = "✅ Acqua fresca consegnata!"
			butler.complete_current_action()

	# Movimento del furgone corriere dal Supermarket alla Porta di Casa
	if courier_active:
		var target_c: Vector2 = (locations["door"] + Vector2(36, 0)) if not courier_returning else locations["supermarket"]
		if courier_pos.distance_to(target_c) > 6.0:
			courier_pos = courier_pos.move_toward(target_c, 220.0 * delta)
		else:
			courier_pos = target_c
			if not courier_returning:
				courier_returning = true
				vendor_bubble = "✅ Cassa consegnata alla porta!"
				vendor_agent.complete_current_action()
			else:
				courier_active = false
				courier_returning = false
				vendor_bubble = "Supermarket Online (Scorte: 97)"

	for i in range(fipa_packets.size() - 1, -1, -1):
		fipa_packets[i]["t"] += delta * 1.35
		if fipa_packets[i]["t"] >= 1.0:
			fipa_packets.remove_at(i)

	queue_redraw()

func _unhandled_input(event: InputEvent) -> void:
	if event is InputEventKey and event.pressed and event.keycode == KEY_ESCAPE:
		_on_back_to_menu()
	elif event is InputEventMouseButton and event.pressed and event.button_index == MOUSE_BUTTON_LEFT:
		var mp: Vector2 = (event.position - game_offset) / game_scale
		if mp.x < 0 or mp.x > 815 or mp.y < 46 or mp.y > 645:
			return
		if mp.distance_to(butler_pos) <= 36.0:
			hud.select_agent(butler)
			return
		if mp.distance_to(locations["sofa"]) <= 55.0:
			hud.select_agent(owner_agent)
			_on_action_button("ask_beer")
			return
		if mp.distance_to(locations["supermarket"]) <= 55.0:
			hud.select_agent(vendor_agent)
			return
		if mp.distance_to(locations["fridge"]) <= 55.0:
			if fridge_bottles > 0:
				_on_action_button("empty_fridge")
			else:
				_on_action_button("reset_home")
			return

func _draw() -> void:
	_update_layout_transform()
	draw_set_transform(game_offset, 0.0, Vector2(game_scale, game_scale))
	var font := ThemeDB.fallback_font
	draw_rect(Rect2(0, 46, 810, 600), Color(1.0, 1.0, 1.0), true)

	# 1. Perimetro Casa Domotica
	draw_rect(Rect2(16, 58, 540, 410), Color(0.11, 0.14, 0.20), true)
	draw_rect(Rect2(16, 58, 540, 410), Color(0.30, 0.44, 0.65), false, 2.0)
	draw_string(font, Vector2(28, 80), "🏠 SMART HOME DOMOTICA (Clicca Frigo o Owner per interagire)", HORIZONTAL_ALIGNMENT_LEFT, -1, 12, Color(0.75, 0.88, 1.0))

	# 2. Edificio Supermarket Esterno + Strada Corriere
	draw_rect(Rect2(556, 330, 52, 50), Color(0.18, 0.20, 0.25), true)
	draw_dashed_line(locations["door"], locations["supermarket"], Color(0.45, 0.85, 0.55, 0.55), 2.0, 6.0)
	draw_rect(Rect2(608, 240, 186, 228), Color(0.11, 0.18, 0.14), true)
	draw_rect(Rect2(608, 240, 186, 228), Color(0.35, 0.85, 0.52), false, 2.0)
	draw_string(font, Vector2(620, 265), "🏪 SUPERMARKET", HORIZONTAL_ALIGNMENT_LEFT, -1, 12, Color(0.55, 0.98, 0.68))

	# Stazioni interne Casa
	_draw_zone(locations["dock"], Vector2(130, 76), Color(0.14, 0.20, 0.30), Color(0.40, 0.72, 1.0), "⚡ DOCK ROBOT", "Stazione Butler")
	var f_col := Color(0.30, 0.95, 0.55) if fridge_bottles > 0 else Color(1.0, 0.38, 0.38)
	_draw_zone(locations["fridge"], Vector2(165, 82), Color(0.14, 0.22, 0.18) if fridge_bottles > 0 else Color(0.26, 0.12, 0.14), f_col,
		"🧊 FRIGO SMART", "Birre: %d | stock: %s" % [fridge_bottles, "SI" if fridge_bottles > 0 else "NO"])
	_draw_zone(locations["kitchen"], Vector2(140, 76), Color(0.12, 0.22, 0.32), Color(0.45, 0.85, 1.0), "🚰 LAVELLO", "Acqua Salutare")

	# Porta d'ingresso
	draw_rect(Rect2(locations["door"] - Vector2(14, 38), Vector2(28, 76)), Color(0.55, 0.38, 0.20), true)
	draw_string(font, locations["door"] + Vector2(-34, -44), "🚪 PORTA", HORIZONTAL_ALIGNMENT_LEFT, -1, 11, Color(0.95, 0.82, 0.55))

	# Divano & House Owner
	var h_ok := butler.has_belief("health_limit_ok", ["owner"])
	_draw_zone(locations["sofa"], Vector2(195, 86), Color(0.24, 0.16, 0.30), Color(0.95, 0.72, 0.35) if h_ok else Color(1.0, 0.40, 0.40),
		"🛋️ DIVANO (House Owner)", "Alcol: %d/%d | Salute: %s" % [drinks_consumed, max_health_limit, "OK" if h_ok else "LIMITE!"])

	# Furgone Corriere
	if courier_active:
		draw_rect(Rect2(courier_pos - Vector2(26, 15), Vector2(52, 30)), Color(0.98, 0.75, 0.20), true)
		draw_rect(Rect2(courier_pos - Vector2(26, 15), Vector2(52, 30)), Color.WHITE, false, 1.5)
		draw_string(font, courier_pos + Vector2(-22, 5), "🚚 BEER", HORIZONTAL_ALIGNMENT_LEFT, -1, 11, Color(0.08, 0.08, 0.1))

	# Disegna i 3 Agenti BDI
	_draw_agent_node(owner_agent, locations["sofa"] + Vector2(-65, 0), owner_bubble)
	_draw_agent_node(vendor_agent, locations["supermarket"], vendor_bubble)
	_draw_agent_node(butler, butler_pos, butler_bubble)

	# Oggetto trasportato dal Maggiordomo
	if butler_carrying == "beer":
		draw_circle(butler_pos + Vector2(16, -15), 8.0, Color(1.0, 0.82, 0.18))
	elif butler_carrying == "water":
		draw_circle(butler_pos + Vector2(16, -15), 8.0, Color(0.30, 0.85, 1.0))
	elif butler_carrying == "crate":
		draw_rect(Rect2(butler_pos + Vector2(10, -22), Vector2(18, 15)), Color(0.90, 0.58, 0.20), true)

	# Pacchetti FIPA-ACL in volo
	for pkt in fipa_packets:
		var p: Vector2 = pkt["from_pos"].lerp(pkt["to_pos"], pkt["t"])
		draw_line(pkt["from_pos"], p, Color(0.95, 0.45, 1.0, 0.80), 2.2)
		draw_circle(p, 7.0, Color(0.95, 0.45, 1.0))
		draw_string(font, p + Vector2(10, -6), pkt["label"], HORIZONTAL_ALIGNMENT_LEFT, -1, 11, Color(1.0, 0.75, 1.0))

	# 3. Tabella di Verità Live SLD + NAF (Caso di Debug 3)
	var box := Rect2(14, 480, 782, 148)
	draw_rect(box, Color(0.06, 0.09, 0.14, 0.96), true)
	draw_rect(box, Color(0.28, 0.76, 0.95, 0.85), false, 1.5)
	draw_string(font, Vector2(26, 502),
		"🔍 CASO DI DEBUG 3: TABELLA DI VERITÀ LIVE REGOLE DI HORN + NAF (`butler_robot.asl` su trigger `+!bring_beer`):",
		HORIZONTAL_ALIGNMENT_LEFT, -1, 12, Color(0.45, 0.88, 1.0))

	var r1 := butler.is_rule_true("can_serve_owner")
	var r2 := butler.is_rule_true("needs_restock")
	var r3 := butler.is_rule_true("limit_exceeded")

	draw_string(font, Vector2(26, 526),
		"1) `can_serve_owner :- stock_available(beer) & health_limit_ok(owner)`  == %s  ➔ PIANO 1: Prende birra dal Frigo e la serve al Divano" % ("VERA ✅ [ATTIVO]" if r1 else "FALSA ❌"),
		HORIZONTAL_ALIGNMENT_LEFT, -1, 11, Color(0.45, 0.98, 0.58) if r1 else Color(0.58, 0.64, 0.72))
	draw_string(font, Vector2(26, 548),
		"2) `needs_restock   :- not stock_available(beer)`                       == %s  ➔ PIANO 2: NAF! Ordina cassa al Supermarket via FIPA (.send achieve)" % ("VERA ✅ [ATTIVO]" if r2 else "FALSA ❌"),
		HORIZONTAL_ALIGNMENT_LEFT, -1, 11, Color(1.0, 0.80, 0.32) if r2 else Color(0.58, 0.64, 0.72))
	draw_string(font, Vector2(26, 570),
		"3) `limit_exceeded  :- not health_limit_ok(owner)`                      == %s  ➔ PIANO 3: NAF! Rifiuto medico alcol, va al Lavello e porta Acqua!" % ("VERA ✅ [ATTIVO]" if r3 else "FALSA ❌"),
		HORIZONTAL_ALIGNMENT_LEFT, -1, 11, Color(1.0, 0.50, 0.50) if r3 else Color(0.58, 0.64, 0.72))
	draw_string(font, Vector2(26, 594),
		"• Ultima Query SLD Eseguita da Butler: %s" % butler.last_sld_trace,
		HORIZONTAL_ALIGNMENT_LEFT, -1, 11, Color(0.88, 0.92, 0.98))
	draw_string(font, Vector2(26, 616),
		"💡 SUGGERIMENTO: Premi i bottoni 1–5 in basso (o clicca direttamente sul Frigo e sull'Owner) per commutare i 3 rami logici SLD/NAF!",
		HORIZONTAL_ALIGNMENT_LEFT, -1, 11, Color(0.98, 0.86, 0.45))

func _draw_agent_node(ag: BDIUniversalAgent, pos: Vector2, bubble: String) -> void:
	var font := ThemeDB.fallback_font
	var is_sel := (hud.selected_agent == ag)
	if is_sel:
		draw_circle(pos, 27.0, Color(1.0, 1.0, 0.3, 0.28))
		draw_arc(pos, 27.0, 0, TAU, 32, Color(1.0, 0.95, 0.3), 2.5)
	draw_circle(pos, 18.0, ag.theme_color)
	draw_circle(pos, 18.0, Color.WHITE, false, 2.0)
	draw_string(font, pos + Vector2(-36, 33), ag.display_name, HORIZONTAL_ALIGNMENT_LEFT, -1, 11, Color.WHITE)
	if not bubble.is_empty():
		var bw := maxf(130.0, float(bubble.length() * 6.2))
		var brect := Rect2(pos.x - bw * 0.5, pos.y - 44, bw, 20)
		draw_rect(brect, Color(0.05, 0.07, 0.12, 0.92), true)
		draw_rect(brect, ag.theme_color, false, 1.2)
		draw_string(font, Vector2(brect.position.x + 6, brect.position.y + 14), bubble, HORIZONTAL_ALIGNMENT_LEFT, -1, 11, Color.WHITE)

func _draw_zone(center: Vector2, sz: Vector2, bg: Color, border: Color, title: String, subtitle: String) -> void:
	var font := ThemeDB.fallback_font
	var r := Rect2(center - sz * 0.5, sz)
	draw_rect(r, bg, true)
	draw_rect(r, border, false, 2.0)
	draw_string(font, r.position + Vector2(8, 22), title, HORIZONTAL_ALIGNMENT_LEFT, -1, 11, border)
	draw_string(font, r.position + Vector2(8, 44), subtitle, HORIZONTAL_ALIGNMENT_LEFT, -1, 11, Color(0.88, 0.92, 0.98))

func _on_back_to_menu() -> void:
	if ResourceLoader.exists("res://scenes/main_hub.tscn"): get_tree().change_scene_to_file("res://scenes/main_hub.tscn")
	else: get_tree().quit()

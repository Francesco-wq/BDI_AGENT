extends Control
## =============================================================================
## VESNAPRO BDI MINIGAMES SUITE - UNIFIED LAUNCHER & WHITE-BOX DEBUGGING HUB
## =============================================================================

const MINIGAMES := [
	{
		"num": "1",
		"title": "MG1: Gold Miners & Contract-Net FIPA-ACL",
		"subtitle": "Derivato da Jason examples/gold-miners & contract-net-protocol",
		"theory": "• Mailbox FIPA-ACL (.send tell / achieve)\n• Unificazione MGU (Union-Find {X, Y, Winner})\n• Regola Horn NAF: can_bid :- free(true) & battery_ok(true)",
		"debug_case": "Clicca 'Spawna Pepita' -> Il Leader bandisce l'asta FIPA -> Segui passo-passo (Step +1) le offerte dei 3 Minatori e l'assegnazione del contratto.",
		"asl": "miner_leader.asl, gold_miner.asl",
		"scene": "res://scenes/minigame1_gold_miners.tscn",
		"accent": Color(0.92, 0.72, 0.18)
	},
	{
		"num": "2",
		"title": "MG2: Warehouse Logistics & Failure Recovery (-!goal)",
		"subtitle": "Derivato da Jason failure_recovery_agent.asl & cleaning-robots",
		"theory": "• Sospensione BDIActionHandle (WAITING_HANDLE)\n• Sabotaggio Azione Esterna (fail_current_action)\n• Evento di Rimozione Goal (-!deliver_crate) & Piano di Ripristino",
		"debug_case": "Clicca 'Sabota Corridoio A' mentre il Robot trasporta la cassa -> L'handle fallisce -> Osserva lo stack generare -!deliver_crate e cambiare rotta sul Corridoio B!",
		"asl": "warehouse_dispatcher.asl, warehouse_robot.asl",
		"scene": "res://scenes/minigame2_warehouse.tscn",
		"accent": Color(0.92, 0.42, 0.25)
	},
	{
		"num": "3",
		"title": "MG3: Maggiordomo Domestico (SLD/NAF & Catena FIPA)",
		"subtitle": "Derivato da Jason examples/domestic-robot & scenario_a_buyer_vendor",
		"theory": "• 3 Piani alternativi per lo stesso trigger +!bring_beer\n• Discriminazione via Horn Rules + Negation-As-Failure (not)\n• Catena Multi-Agente (Owner -> Butler -> Supermarket)",
		"debug_case": "Alterna 'Chiedi Birra', 'Svuota Frigo' e 'Supera Limite Salute' -> Osserva in diretta la tabella di verità SLD/NAF scegliere tra Servizio, Ordine Corriere o Acqua.",
		"asl": "butler_robot.asl, house_owner.asl, supermarket_vendor.asl",
		"scene": "res://scenes/minigame3_domestic_butler.tscn",
		"accent": Color(0.28, 0.76, 0.95)
	},
	{
		"num": "4",
		"title": "MG4: BDI Swarm Stress-Test & Frame Budget (WB1 / Tab. 7.3)",
		"subtitle": "Derivato da Jason examples/game-of-life & examples/room",
		"theory": "• Onde Percettive Broadcast (+hazard_alert, +anomaly_detected)\n• Telemetria Frame-Budget 1.50ms (AI) / 8.33ms (120Hz) / 16.67ms (60Hz)\n• Ispezione White-Box cliccando qualsiasi agente dello sciame",
		"debug_case": "Scala lo sciame (36 / 100 / 225 agenti) e lancia Onda Pericolo o Onda Anomalia -> Misura la latenza di tick rispetto ai limiti real-time della Tabella 7.3.",
		"asl": "swarm_agent.asl",
		"scene": "res://scenes/minigame4_swarm_arena.tscn",
		"accent": Color(0.35, 0.88, 0.52)
	},
	{
		"num": "5",
		"title": "MG5: BDI The Sims - Casa Condivisa Multi-Ruolo",
		"subtitle": "Simulazione autonoma domestica con 3 Sims specializzati",
		"theory": "• Specializzazione comportamentale per ruolo (Chef, Coder, Housekeeper)\n• Degrado bisogni fisiologici & priorità deliberativa\n• Coesistenza multi-agente su oggetti interattivi condivisi",
		"debug_case": "Seleziona Alice (Tasto 1), Bob (Tasto 2) o Charlie (Tasto 3) e ordina azioni sugli oggetti di casa osservando il log BDI.",
		"asl": "sim_alice_chef.asl, sim_bob_coder.asl, sim_charlie_cleaner.asl",
		"scene": "res://scenes/sims_main.tscn",
		"accent": Color(0.68, 0.45, 0.95)
	},
	{
		"num": "6",
		"title": "MG6: Cleaner & Smart Robot Demo (Plugin C++ GDExtension)",
		"subtitle": "Demo originale con libreria nativa libbdi_agent.so",
		"theory": "• Esecuzione binaria nativa C++17 AOT (BDIAgentNode)\n• Gestione autonoma batteria e ricarica prioritaria\n• Confronto tra robot reattivo base e smart robot",
		"debug_case": "Sporca Cucina/Soggiorno o scarica le batterie per osservare il plugin C++ nativo interrompere la pulizia e andare al caricabatterie.",
		"asl": "cleaner_robot.asl, smart_robot.asl",
		"scene": "res://scenes/cleaner_demo.tscn",
		"accent": Color(0.45, 0.65, 0.95)
	}
]

func _ready() -> void:
	set_anchors_preset(Control.PRESET_FULL_RECT)
	_build_ui()

func _build_ui() -> void:
	var bg := ColorRect.new()
	bg.color = Color(0.06, 0.08, 0.12)
	bg.set_anchors_preset(Control.PRESET_FULL_RECT)
	add_child(bg)

	var main_vbox := VBoxContainer.new()
	main_vbox.set_anchors_preset(Control.PRESET_FULL_RECT)
	main_vbox.offset_left = 28
	main_vbox.offset_top = 18
	main_vbox.offset_right = -28
	main_vbox.offset_bottom = -18
	main_vbox.add_theme_constant_override("separation", 12)
	add_child(main_vbox)

	# Header Banner
	var header_panel := PanelContainer.new()
	var h_style := StyleBoxFlat.new()
	h_style.bg_color = Color(0.10, 0.14, 0.22)
	h_style.border_color = Color(0.32, 0.52, 0.82)
	h_style.set_border_width_all(2)
	h_style.set_corner_radius_all(8)
	h_style.content_margin_left = 18
	h_style.content_margin_right = 18
	h_style.content_margin_top = 12
	h_style.content_margin_bottom = 12
	header_panel.add_theme_stylebox_override("panel", h_style)
	main_vbox.add_child(header_panel)

	var h_vbox := VBoxContainer.new()
	header_panel.add_child(h_vbox)

	var title := Label.new()
	title.text = "🧠 VESNAPRO BDI — SUITE UNIFICATA DI MINIGIOCHI & WHITE-BOX DEBUGGER (GODOT 4)"
	title.add_theme_font_size_override("font_size", 20)
	title.add_theme_color_override("font_color", Color(0.96, 0.98, 1.0))
	h_vbox.add_child(title)

	var subtitle := Label.new()
	subtitle.text = "Tutti i 6 minigiochi del progetto raccolti in un unico Hub. I minigiochi MG1–MG4 includono l'ispettore White-Box Causa->Effetto (Input Utente -> API -> Evento/Belief -> Unificazione MGU / SLD+NAF -> Piano .asl -> BDIActionHandle) con esecuzione Passo-Passo (Step +1 Ciclo)."
	subtitle.autowrap_mode = TextServer.AUTOWRAP_WORD_SMART
	subtitle.add_theme_font_size_override("font_size", 13)
	subtitle.add_theme_color_override("font_color", Color(0.74, 0.84, 0.96))
	h_vbox.add_child(subtitle)

	# 2x3 Grid of Minigame Cards
	var grid := GridContainer.new()
	grid.columns = 2
	grid.size_flags_vertical = Control.SIZE_EXPAND_FILL
	grid.add_theme_constant_override("h_separation", 16)
	grid.add_theme_constant_override("v_separation", 12)
	main_vbox.add_child(grid)

	for mg in MINIGAMES:
		var card := PanelContainer.new()
		card.size_flags_horizontal = Control.SIZE_EXPAND_FILL
		card.size_flags_vertical = Control.SIZE_EXPAND_FILL
		var c_style := StyleBoxFlat.new()
		c_style.bg_color = Color(0.10, 0.13, 0.18)
		c_style.border_color = mg["accent"]
		c_style.set_border_width_all(2)
		c_style.set_corner_radius_all(8)
		c_style.content_margin_left = 14
		c_style.content_margin_right = 14
		c_style.content_margin_top = 10
		c_style.content_margin_bottom = 10
		card.add_theme_stylebox_override("panel", c_style)
		grid.add_child(card)

		var cv := VBoxContainer.new()
		cv.add_theme_constant_override("separation", 5)
		card.add_child(cv)

		var c_title := Label.new()
		c_title.text = "[Tasto %s]  %s" % [mg["num"], mg["title"]]
		c_title.add_theme_font_size_override("font_size", 15)
		c_title.add_theme_color_override("font_color", mg["accent"])
		cv.add_child(c_title)

		var c_sub := Label.new()
		c_sub.text = "%s   |   ASL: %s" % [mg["subtitle"], mg["asl"]]
		c_sub.add_theme_font_size_override("font_size", 11)
		c_sub.add_theme_color_override("font_color", Color(0.66, 0.76, 0.88))
		cv.add_child(c_sub)

		var c_theory := Label.new()
		c_theory.text = mg["theory"]
		c_theory.autowrap_mode = TextServer.AUTOWRAP_WORD_SMART
		c_theory.add_theme_font_size_override("font_size", 12)
		c_theory.add_theme_color_override("font_color", Color(0.88, 0.92, 0.96))
		cv.add_child(c_theory)

		var c_dbg := Label.new()
		c_dbg.text = "🔍 Caso di Debug: " + mg["debug_case"]
		c_dbg.autowrap_mode = TextServer.AUTOWRAP_WORD_SMART
		c_dbg.size_flags_vertical = Control.SIZE_EXPAND_FILL
		c_dbg.add_theme_font_size_override("font_size", 11)
		c_dbg.add_theme_color_override("font_color", Color(0.95, 0.85, 0.55))
		cv.add_child(c_dbg)

		var btn := Button.new()
		btn.text = "▶ Avvia %s" % mg["title"]
		btn.custom_minimum_size = Vector2(0, 32)
		var b_style := StyleBoxFlat.new()
		b_style.bg_color = mg["accent"].darkened(0.55)
		b_style.border_color = mg["accent"]
		b_style.set_border_width_all(1)
		b_style.set_corner_radius_all(5)
		btn.add_theme_stylebox_override("normal", b_style)
		var scene_path: String = mg["scene"]
		btn.pressed.connect(func():
			get_tree().change_scene_to_file(scene_path)
		)
		cv.add_child(btn)

func _unhandled_input(event: InputEvent) -> void:
	if event is InputEventKey and event.pressed and not event.echo:
		match event.keycode:
			KEY_1: get_tree().change_scene_to_file(MINIGAMES[0]["scene"])
			KEY_2: get_tree().change_scene_to_file(MINIGAMES[1]["scene"])
			KEY_3: get_tree().change_scene_to_file(MINIGAMES[2]["scene"])
			KEY_4: get_tree().change_scene_to_file(MINIGAMES[3]["scene"])
			KEY_5: get_tree().change_scene_to_file(MINIGAMES[4]["scene"])
			KEY_6: get_tree().change_scene_to_file(MINIGAMES[5]["scene"])


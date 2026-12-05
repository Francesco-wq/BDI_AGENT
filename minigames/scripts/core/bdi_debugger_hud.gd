extends CanvasLayer
class_name BDIDebuggerHUD

# ==============================================================================
# BDIDebuggerHUD - Pannello White-Box Universale per i 4 Minigiochi VESNAPRO
# ==============================================================================
# Costruisce programmaticamente un'interfaccia di debugging BDI trasparente:
# - Barra superiore con ritorno al Menu Hub, controlli Auto / Pausa / Step-by-Step,
#   e telemetria real-time (FPS, Latenza C++ in µs/ms, % del budget AI 1.50 ms).
# - Pannello destro White-Box con:
#   1) Box "Catena Causa -> Effetto" (cosa ha premuto l'utente -> API -> BDI -> Godot)
#   2) Tab "Mente BDI Live" (BeliefBase, Regole Horn SLD/NAF, Coda Eventi, Intenzioni + MGU)
#   3) Tab "Codice .ASL Live" (con la riga del piano attivo evidenziata in tempo reale)
#   4) Tab "Trace & FIPA Log" (registro cronologico colorato di tutti i passaggi)
# - Barra inferiore con i pulsanti interattivi di Causa-Effetto specifici del minigioco.
# ==============================================================================

signal back_to_menu_requested()
signal auto_mode_toggled(enabled: bool)
signal manual_step_requested()
signal action_button_pressed(action_id: String)
signal agent_selected_from_ui(agent: BDIUniversalAgent)
signal layout_changed(available_rect: Rect2)

var title_label: Label
var fps_badge: Label
var budget_badge: Label
var mode_btn_auto: Button
var mode_btn_pause: Button
var mode_btn_step: Button

var agent_selector_box: HBoxContainer
var cause_effect_label: RichTextLabel
var phase_banner_label: Label

# Tab views
var tab_btn_mind: Button
var tab_btn_asl: Button
var tab_btn_log: Button
var mind_scroll: ScrollContainer
var mind_text: RichTextLabel
var asl_text: RichTextLabel
var log_text: RichTextLabel

var action_buttons_box: HBoxContainer

# Controlli di ridimensionamento / minimizzazione del pannello destro
var right_panel: PanelContainer
var bottom_panel: PanelContainer
var drag_splitter: Panel
var is_dragging_splitter: bool = false
var toggle_inspector_btn: Button
var width_slider: HSlider
var width_val_lbl: Label
var is_inspector_collapsed: bool = false
const DEFAULT_PANEL_WIDTH: float = 380.0
const MIN_PANEL_WIDTH: float = 160.0
const MAX_PANEL_WIDTH: float = 850.0
var current_panel_width: float = 380.0

var registered_agents: Array[BDIUniversalAgent] = []
var selected_agent: BDIUniversalAgent = null
var is_auto_running: bool = true
var total_squad_latency_usec: float = 0.0

var _ui_built: bool = false

func _ready():
	layer = 10
	_ensure_ui_built()
	get_viewport().size_changed.connect(func():
		_set_inspector_width(current_panel_width)
	)

func _ensure_ui_built():
	if _ui_built:
		return
	_ui_built = true
	_build_ui()

func _process(_delta: float):
	var fps = Engine.get_frames_per_second()
	var frame_ms = 1000.0 / max(1, fps)
	if fps_badge:
		fps_badge.text = "FPS: %d (%.1f ms)" % [fps, frame_ms]

	# Calcola tempo totale BDI della squadra in ms e % rispetto a 1.50 ms AI Slice
	var total_us = 0.0
	for ag in registered_agents:
		if is_instance_valid(ag):
			total_us += ag.last_cycle_usec
	total_squad_latency_usec = total_us
	var total_ms = total_us / 1000.0
	var pct_ai = (total_ms / 1.50) * 100.0
	if budget_badge:
		budget_badge.text = "VESNAPRO Tick: %.3f ms (%.1f%% di 1.5ms AI Budget) | Agenti: %d" % [
			total_ms, pct_ai, registered_agents.size()
		]
		if total_ms <= 1.50:
			budget_badge.modulate = Color(0.3, 1.0, 0.5)
		elif total_ms <= 8.33:
			budget_badge.modulate = Color(1.0, 0.85, 0.25)
		else:
			budget_badge.modulate = Color(1.0, 0.35, 0.35)

	if selected_agent and is_instance_valid(selected_agent):
		_refresh_selected_agent_panels()

func setup_minigame_info(title_str: String, subtitle_str: String):
	_ensure_ui_built()
	if title_label:
		title_label.text = "%s  —  %s" % [title_str, subtitle_str]

func register_agents(agents: Array[BDIUniversalAgent]):
	_ensure_ui_built()
	registered_agents = agents
	for child in agent_selector_box.get_children():
		child.queue_free()

	var max_btns := mini(6, registered_agents.size())
	for i in range(max_btns):
		var ag := registered_agents[i]
		var btn = Button.new()
		btn.text = "%s (%s)" % [ag.display_name, ag.role_badge]
		btn.custom_minimum_size = Vector2(72, 26)
		btn.add_theme_font_size_override("font_size", 10)
		btn.pressed.connect(func(): select_agent(ag))
		agent_selector_box.add_child(btn)

	if registered_agents.size() > max_btns:
		var more_lbl := Label.new()
		more_lbl.text = "+%d (Clicca su mappa)" % (registered_agents.size() - max_btns)
		more_lbl.add_theme_font_size_override("font_size", 10)
		more_lbl.modulate = Color(0.7, 0.85, 1.0)
		agent_selector_box.add_child(more_lbl)

	for ag in registered_agents:
		if not ag.bdi_trace_event.is_connected(_on_agent_trace_event):
			ag.bdi_trace_event.connect(_on_agent_trace_event)

	if not registered_agents.is_empty():
		select_agent(registered_agents[0])

func select_agent(ag: BDIUniversalAgent):
	selected_agent = ag
	agent_selected_from_ui.emit(ag)
	_refresh_selected_agent_panels()
	_refresh_asl_code_panel()

func configure_action_buttons(buttons_spec: Array):
	_ensure_ui_built()
	# buttons_spec: [{id, label, api_hint, color}]
	for child in action_buttons_box.get_children():
		child.queue_free()

	for spec in buttons_spec:
		var btn = Button.new()
		btn.size_flags_horizontal = Control.SIZE_EXPAND_FILL
		btn.custom_minimum_size = Vector2(115, 48)
		btn.add_theme_font_size_override("font_size", 10)
		btn.text = "%s\n↳ %s" % [spec.get("label", "Azione"), spec.get("api_hint", "post_event()")]
		btn.autowrap_mode = TextServer.AUTOWRAP_WORD_SMART
		if spec.has("color"):
			btn.modulate = spec["color"]
		var act_id = spec.get("id", "")
		btn.pressed.connect(func(): action_button_pressed.emit(act_id))
		action_buttons_box.add_child(btn)

func record_user_cause_effect(user_action_desc: String, cpp_api_call: String, bdi_event_desc: String, expected_plan_desc: String):
	if not cause_effect_label:
		return
	var txt = "[b][color=#38bdf8]1. INPUT UTENTE:[/color][/b] %s\n" % user_action_desc
	txt += "[b][color=#facc15]2. CHIAMATA API BDI:[/color][/b] [code]%s[/code]\n" % cpp_api_call
	txt += "[b][color=#c084fc]3. EVENTO GENERATO (E):[/color][/b] [code]%s[/code]\n" % bdi_event_desc
	txt += "[b][color=#4ade80]4. REAZIONE PIANO BDI:[/color][/b] %s" % expected_plan_desc
	cause_effect_label.text = txt
	append_log("[color=#38bdf8][b][CLICK UTENTE][/b] %s -> %s[/color]" % [user_action_desc, cpp_api_call])

func _on_agent_trace_event(ag_id: String, category: String, message: String):
	if registered_agents.size() > 12:
		var is_sel := (selected_agent != null and selected_agent.agent_id == ag_id)
		if not is_sel and ag_id != "swarm_0" and ag_id != "swarm_1":
			return
	var col = "#cbd5e1"
	match category:
		"BELIEF+": col = "#4ade80"
		"BELIEF-": col = "#fb923c"
		"EVENT": col = "#facc15"
		"PLAN": col = "#38bdf8"
		"FIPA-OUT", "FIPA-IN": col = "#e879f9"
		"ACTION", "HANDLE_OK": col = "#2dd4bf"
		"HANDLE_FAIL": col = "#f87171"
	append_log("[color=%s][%s | %s] %s[/color]" % [col, ag_id, category, message])
	if selected_agent and selected_agent.agent_id == ag_id:
		_refresh_asl_code_panel()

func append_log(bbcode_line: String):
	if log_text:
		log_text.append_text(bbcode_line + "\n")

func _refresh_selected_agent_panels():
	if not selected_agent or not mind_text:
		return
	if phase_banner_label:
		phase_banner_label.text = "Agente: %s (%s)  |  %s  |  Tick: %.2f µs (Cicli: %d)" % [
			selected_agent.display_name,
			selected_agent.agent_id,
			selected_agent.current_bdi_phase,
			selected_agent.last_cycle_usec,
			selected_agent.total_cycles
		]

	var t = ""
	# 1. Unificazione & SLD Trace
	t += "[b][color=#38bdf8]■ ULTIMA UNIFICAZIONE (bdi::UnionFind MGU):[/color][/b]\n"
	t += "  [color=#e2e8f0]%s[/color]\n" % selected_agent.last_unification_trace
	t += "[b][color=#c084fc]■ ULTIMA VERIFICA CONTESTO (SLD + NAF):[/color][/b]\n"
	t += "  [color=#e2e8f0]%s[/color]\n" % selected_agent.last_sld_trace
	t += "[b][color=#2dd4bf]■ STATO PONTE GODOT (BDIActionHandle):[/color][/b]\n"
	t += "  [color=#e2e8f0]%s[/color]\n\n" % selected_agent.last_env_action_trace

	# 2. Belief Base (B)
	var beliefs = selected_agent.get_beliefs_strings()
	t += "[b][color=#4ade80]■ BELIEF BASE (B) — %d Fatti Indicizzati:[/color][/b]\n" % beliefs.size()
	if beliefs.is_empty():
		t += "  [color=#64748b](Nessuna credenza attiva)[/color]\n"
	else:
		for b in beliefs:
			t += "  • [code]%s[/code]\n" % b

	# 3. Regole di Horn (SLD Resolution)
	t += "\n[b][color=#facc15]■ REGOLE DEDUTTIVE DI HORN (SLD + NAF):[/color][/b]\n"
	if selected_agent.horn_rules.is_empty():
		t += "  [color=#64748b](Nessuna regola di Horn definita)[/color]\n"
	else:
		for r in selected_agent.horn_rules:
			var ok = r["is_true"]
			var badge = "[color=#4ade80][VERA][/color]" if ok else "[color=#94a3b8][FALSA][/color]"
			t += "  %s [code]%s :- %s[/code]\n" % [badge, r["head_text"], r["body_text"]]

	# 4. Coda Eventi (E / Desires D)
	var evs = selected_agent.get_events_strings()
	t += "\n[b][color=#fb923c]■ CODA EVENTI / DESIRES (E) — %d in coda:[/color][/b]\n" % evs.size()
	if evs.is_empty():
		t += "  [color=#64748b](Coda eventi vuota)[/color]\n"
	else:
		for e in evs:
			t += "  ➔ [code]%s[/code]\n" % e

	# 5. Stack Intenzioni (I)
	var intens = selected_agent.get_intentions_strings()
	t += "\n[b][color=#f472b6]■ STACK INTENZIONI ATTIVE (I) — %d attive:[/color][/b]\n" % intens.size()
	if intens.is_empty():
		t += "  [color=#64748b](Nessuna intenzione in esecuzione)[/color]\n"
	else:
		for s in intens:
			t += "  ▶ [color=#fde047][code]%s[/code][/color]\n" % s

	mind_text.text = t

func _refresh_asl_code_panel():
	if not selected_agent or not asl_text:
		return
	var lines = selected_agent.raw_asl_source.split("\n")
	var active_line = selected_agent.active_plan_line
	var out = "[b][color=#38bdf8]File: %s[/color][/b]\n\n" % selected_agent.asl_path
	for i in range(lines.size()):
		var ln = i + 1
		var text_escaped = lines[i].replace("[", "[lb]")
		if active_line > 0 and ln >= active_line and ln <= active_line + 6:
			out += "[color=#fde047][b]%02d ▶ %s[/b][/color]\n" % [ln, text_escaped]
		else:
			out += "[color=#94a3b8]%02d | %s[/color]\n" % [ln, text_escaped]
	asl_text.text = out

func _show_tab(tab_idx: int):
	mind_text.visible = (tab_idx == 0)
	asl_text.visible = (tab_idx == 1)
	log_text.visible = (tab_idx == 2)
	tab_btn_mind.modulate = Color(0.3, 1.0, 0.5) if tab_idx == 0 else Color(0.8, 0.8, 0.8)
	tab_btn_asl.modulate = Color(0.3, 1.0, 0.5) if tab_idx == 1 else Color(0.8, 0.8, 0.8)
	tab_btn_log.modulate = Color(0.3, 1.0, 0.5) if tab_idx == 2 else Color(0.8, 0.8, 0.8)

func get_available_game_rect() -> Rect2:
	var vp_size = get_viewport().get_visible_rect().size
	var top_h = 48.0
	var bot_h = 88.0
	var right_w = 38.0 if is_inspector_collapsed else current_panel_width
	var avail_w = maxf(120.0, vp_size.x - right_w - 12.0)
	var avail_h = maxf(120.0, vp_size.y - top_h - bot_h)
	return Rect2(8.0, top_h, avail_w, avail_h)

func _set_inspector_width(new_w: float):
	var vp_w = get_viewport().get_visible_rect().size.x
	var max_w = maxf(MIN_PANEL_WIDTH + 60.0, vp_w - 200.0)
	current_panel_width = clampf(new_w, MIN_PANEL_WIDTH, max_w)
	if width_slider:
		width_slider.max_value = max_w
		width_slider.set_value_no_signal(current_panel_width)
	if is_inspector_collapsed:
		right_panel.offset_left = -38
		if drag_splitter:
			drag_splitter.visible = false
	else:
		right_panel.offset_left = -current_panel_width
		if drag_splitter:
			drag_splitter.visible = true
			drag_splitter.offset_left = -current_panel_width - 6
			drag_splitter.offset_right = -current_panel_width + 4
	if bottom_panel:
		if is_inspector_collapsed:
			bottom_panel.offset_right = -44
		else:
			bottom_panel.offset_right = -current_panel_width - 8
	if width_val_lbl:
		width_val_lbl.text = "%d px" % int(current_panel_width)
	layout_changed.emit(get_available_game_rect())

func _toggle_inspector():
	is_inspector_collapsed = not is_inspector_collapsed
	if is_inspector_collapsed:
		right_panel.offset_left = -38
		toggle_inspector_btn.text = "◀"
		toggle_inspector_btn.tooltip_text = "Espandi Pannello White-Box Inspector"
		if drag_splitter:
			drag_splitter.visible = false
		if bottom_panel:
			bottom_panel.offset_right = -44
	else:
		right_panel.offset_left = -current_panel_width
		toggle_inspector_btn.text = "▶"
		toggle_inspector_btn.tooltip_text = "Riduci / Nascondi Pannello White-Box Inspector"
		if drag_splitter:
			drag_splitter.visible = true
			drag_splitter.offset_left = -current_panel_width - 6
			drag_splitter.offset_right = -current_panel_width + 4
		if bottom_panel:
			bottom_panel.offset_right = -current_panel_width - 8
	layout_changed.emit(get_available_game_rect())

func _input(event: InputEvent):
	if is_dragging_splitter:
		if event is InputEventMouseButton and not event.pressed and event.button_index == MOUSE_BUTTON_LEFT:
			is_dragging_splitter = false
		elif event is InputEventMouseMotion:
			var vp_w = get_viewport().get_visible_rect().size.x
			var mouse_x = get_viewport().get_mouse_position().x
			var target_w = vp_w - mouse_x
			_set_inspector_width(target_w)

func _on_splitter_gui_input(event: InputEvent):
	if event is InputEventMouseButton and event.button_index == MOUSE_BUTTON_LEFT:
		if event.pressed:
			if event.double_click:
				_toggle_inspector()
			else:
				is_dragging_splitter = true
		else:
			is_dragging_splitter = false

# ==============================================================================
# COSTRUZIONE PROGRAMMATICA DELL'INTERFACCIA UTENTE
# ==============================================================================
func _build_ui():
	# 1. TOP BAR
	var top_panel = PanelContainer.new()
	top_panel.set_anchors_preset(Control.PRESET_TOP_WIDE)
	top_panel.offset_bottom = 46
	var top_style = StyleBoxFlat.new()
	top_style.bg_color = Color(0.06, 0.08, 0.13, 0.96)
	top_style.border_width_bottom = 2
	top_style.border_color = Color(0.2, 0.45, 0.8, 0.9)
	top_panel.add_theme_stylebox_override("panel", top_style)
	add_child(top_panel)

	var top_hbox = HBoxContainer.new()
	top_hbox.add_theme_constant_override("separation", 10)
	top_panel.add_child(top_hbox)

	var btn_back = Button.new()
	btn_back.text = "⬅ Menu Minigiochi"
	btn_back.custom_minimum_size = Vector2(145, 34)
	btn_back.add_theme_font_size_override("font_size", 12)
	btn_back.modulate = Color(0.9, 0.95, 1.0)
	btn_back.pressed.connect(func(): back_to_menu_requested.emit())
	top_hbox.add_child(btn_back)

	title_label = Label.new()
	title_label.text = "VESNAPRO BDI Minigame"
	title_label.add_theme_font_size_override("font_size", 13)
	title_label.size_flags_horizontal = Control.SIZE_EXPAND_FILL
	top_hbox.add_child(title_label)

	# Controlli Auto / Pausa / Step-by-Step
	mode_btn_auto = Button.new()
	mode_btn_auto.text = "▶ Auto (60Hz)"
	mode_btn_auto.modulate = Color(0.3, 1.0, 0.5)
	mode_btn_auto.add_theme_font_size_override("font_size", 11)
	mode_btn_auto.pressed.connect(func():
		is_auto_running = true
		mode_btn_auto.modulate = Color(0.3, 1.0, 0.5)
		mode_btn_pause.modulate = Color(0.85, 0.85, 0.85)
		auto_mode_toggled.emit(true)
	)
	top_hbox.add_child(mode_btn_auto)

	mode_btn_pause = Button.new()
	mode_btn_pause.text = "⏸ Pausa BDI"
	mode_btn_pause.add_theme_font_size_override("font_size", 11)
	mode_btn_pause.pressed.connect(func():
		is_auto_running = false
		mode_btn_auto.modulate = Color(0.85, 0.85, 0.85)
		mode_btn_pause.modulate = Color(1.0, 0.85, 0.25)
		auto_mode_toggled.emit(false)
	)
	top_hbox.add_child(mode_btn_pause)

	mode_btn_step = Button.new()
	mode_btn_step.text = "⏭ Step +1 Ciclo BDI"
	mode_btn_step.modulate = Color(0.4, 0.85, 1.0)
	mode_btn_step.add_theme_font_size_override("font_size", 11)
	mode_btn_step.pressed.connect(func():
		is_auto_running = false
		mode_btn_auto.modulate = Color(0.85, 0.85, 0.85)
		mode_btn_pause.modulate = Color(1.0, 0.85, 0.25)
		auto_mode_toggled.emit(false)
		manual_step_requested.emit()
	)
	top_hbox.add_child(mode_btn_step)

	budget_badge = Label.new()
	budget_badge.text = "VESNAPRO Tick: 0.12 ms"
	budget_badge.add_theme_font_size_override("font_size", 11)
	top_hbox.add_child(budget_badge)

	fps_badge = Label.new()
	fps_badge.text = "FPS: 60"
	fps_badge.add_theme_font_size_override("font_size", 11)
	top_hbox.add_child(fps_badge)

	# 2. RIGHT WHITE-BOX INSPECTOR PANEL
	right_panel = PanelContainer.new()
	right_panel.set_anchors_preset(Control.PRESET_RIGHT_WIDE)
	right_panel.offset_left = -current_panel_width
	right_panel.offset_top = 48
	right_panel.offset_bottom = -4
	var right_style = StyleBoxFlat.new()
	right_style.bg_color = Color(0.07, 0.09, 0.14, 0.93)
	right_style.border_width_left = 2
	right_style.border_color = Color(0.22, 0.45, 0.78, 0.9)
	right_style.content_margin_left = 8
	right_style.content_margin_right = 8
	right_style.content_margin_top = 6
	right_style.content_margin_bottom = 6
	right_panel.add_theme_stylebox_override("panel", right_style)
	add_child(right_panel)

	# Splitter/handle trascinabile per ridimensionare il pannello destro con il mouse
	drag_splitter = Panel.new()
	drag_splitter.mouse_default_cursor_shape = Control.CURSOR_HSIZE
	drag_splitter.tooltip_text = "Trascina con il mouse per regolare la larghezza dell'Inspector\n(Doppio click per ridurre/espandere)"
	var split_style = StyleBoxFlat.new()
	split_style.bg_color = Color(0.2, 0.45, 0.85, 0.45)
	split_style.border_width_left = 1
	split_style.border_width_right = 1
	split_style.border_color = Color(0.4, 0.85, 1.0, 0.75)
	drag_splitter.add_theme_stylebox_override("panel", split_style)
	drag_splitter.set_anchors_preset(Control.PRESET_RIGHT_WIDE)
	drag_splitter.offset_left = -current_panel_width - 6
	drag_splitter.offset_right = -current_panel_width + 4
	drag_splitter.offset_top = 48
	drag_splitter.offset_bottom = -4
	drag_splitter.gui_input.connect(_on_splitter_gui_input)
	add_child(drag_splitter)

	var rvbox = VBoxContainer.new()
	rvbox.add_theme_constant_override("separation", 5)
	right_panel.add_child(rvbox)

	# Riga Titolo con Bottone Collassa/Espandi e Controlli Larghezza
	var header_hbox = HBoxContainer.new()
	header_hbox.add_theme_constant_override("separation", 6)
	rvbox.add_child(header_hbox)

	toggle_inspector_btn = Button.new()
	toggle_inspector_btn.text = "▶"
	toggle_inspector_btn.tooltip_text = "Mostra / Nascondi Pannello White-Box Inspector"
	toggle_inspector_btn.custom_minimum_size = Vector2(28, 24)
	toggle_inspector_btn.add_theme_font_size_override("font_size", 11)
	toggle_inspector_btn.pressed.connect(_toggle_inspector)
	header_hbox.add_child(toggle_inspector_btn)

	var insp_header = Label.new()
	insp_header.text = "🔬 WHITE-BOX INSPECTOR"
	insp_header.add_theme_font_size_override("font_size", 11)
	insp_header.size_flags_horizontal = Control.SIZE_EXPAND_FILL
	insp_header.modulate = Color(0.4, 0.85, 1.0)
	header_hbox.add_child(insp_header)

	var w_lbl = Label.new()
	w_lbl.text = "Larghezza:"
	w_lbl.add_theme_font_size_override("font_size", 10)
	w_lbl.modulate = Color(0.7, 0.75, 0.85)
	header_hbox.add_child(w_lbl)

	width_slider = HSlider.new()
	width_slider.min_value = MIN_PANEL_WIDTH
	width_slider.max_value = MAX_PANEL_WIDTH
	width_slider.value = current_panel_width
	width_slider.step = 10.0
	width_slider.custom_minimum_size = Vector2(75, 18)
	width_slider.size_flags_vertical = Control.SIZE_SHRINK_CENTER
	width_slider.value_changed.connect(func(v: float): _set_inspector_width(v))
	header_hbox.add_child(width_slider)

	width_val_lbl = Label.new()
	width_val_lbl.text = "%d px" % int(current_panel_width)
	width_val_lbl.add_theme_font_size_override("font_size", 10)
	width_val_lbl.custom_minimum_size = Vector2(40, 0)
	width_val_lbl.modulate = Color(0.85, 0.9, 1.0)
	header_hbox.add_child(width_val_lbl)

	# Box Catena Causa-Effetto
	var ce_panel = PanelContainer.new()
	var ce_style = StyleBoxFlat.new()
	ce_style.bg_color = Color(0.11, 0.14, 0.22, 0.95)
	ce_style.border_width_left = 3
	ce_style.border_color = Color(0.25, 0.8, 1.0)
	ce_style.content_margin_left = 8
	ce_style.content_margin_right = 8
	ce_style.content_margin_top = 4
	ce_style.content_margin_bottom = 4
	ce_panel.add_theme_stylebox_override("panel", ce_style)
	rvbox.add_child(ce_panel)

	cause_effect_label = RichTextLabel.new()
	cause_effect_label.bbcode_enabled = true
	cause_effect_label.fit_content = true
	cause_effect_label.custom_minimum_size = Vector2(0, 68)
	cause_effect_label.add_theme_font_size_override("normal_font_size", 10)
	cause_effect_label.add_theme_font_size_override("bold_font_size", 10)
	cause_effect_label.add_theme_font_size_override("mono_font_size", 10)
	cause_effect_label.text = "[b][color=#38bdf8]Premi un pulsante in basso o clicca sulla mappa[/color][/b]\nper vedere l'esatta catena [b]Input Utente ➔ API C++ ➔ Unificazione MGU ➔ Piano .asl ➔ Azione Godot[/b]."
	ce_panel.add_child(cause_effect_label)

	# Selettore Agente
	var sel_lbl = Label.new()
	sel_lbl.text = "Agente selezionato (o clicca su mappa 2D):"
	sel_lbl.add_theme_font_size_override("font_size", 10)
	rvbox.add_child(sel_lbl)

	agent_selector_box = HBoxContainer.new()
	agent_selector_box.add_theme_constant_override("separation", 6)
	rvbox.add_child(agent_selector_box)

	phase_banner_label = Label.new()
	phase_banner_label.text = "Fase BDI: IDLE"
	phase_banner_label.add_theme_font_size_override("font_size", 10)
	phase_banner_label.modulate = Color(1.0, 0.9, 0.4)
	rvbox.add_child(phase_banner_label)

	# Pulsanti Tab
	var tabs_hbox = HBoxContainer.new()
	tabs_hbox.add_theme_constant_override("separation", 6)
	rvbox.add_child(tabs_hbox)

	tab_btn_mind = Button.new()
	tab_btn_mind.text = "🧠 Mente (B,D,I)"
	tab_btn_mind.size_flags_horizontal = Control.SIZE_EXPAND_FILL
	tab_btn_mind.add_theme_font_size_override("font_size", 10)
	tab_btn_mind.pressed.connect(func(): _show_tab(0))
	tabs_hbox.add_child(tab_btn_mind)

	tab_btn_asl = Button.new()
	tab_btn_asl.text = "📄 .ASL Live"
	tab_btn_asl.size_flags_horizontal = Control.SIZE_EXPAND_FILL
	tab_btn_asl.add_theme_font_size_override("font_size", 10)
	tab_btn_asl.pressed.connect(func(): _show_tab(1))
	tabs_hbox.add_child(tab_btn_asl)

	tab_btn_log = Button.new()
	tab_btn_log.text = "📡 FIPA Log"
	tab_btn_log.size_flags_horizontal = Control.SIZE_EXPAND_FILL
	tab_btn_log.add_theme_font_size_override("font_size", 10)
	tab_btn_log.pressed.connect(func(): _show_tab(2))
	tabs_hbox.add_child(tab_btn_log)

	# Contenitori Testo per le 3 Tab (con Scroll dedicato e font leggibile)
	mind_text = RichTextLabel.new()
	mind_text.bbcode_enabled = true
	mind_text.size_flags_vertical = Control.SIZE_EXPAND_FILL
	mind_text.add_theme_font_size_override("normal_font_size", 10)
	mind_text.add_theme_font_size_override("bold_font_size", 10)
	mind_text.add_theme_font_size_override("mono_font_size", 10)
	rvbox.add_child(mind_text)

	asl_text = RichTextLabel.new()
	asl_text.bbcode_enabled = true
	asl_text.visible = false
	asl_text.size_flags_vertical = Control.SIZE_EXPAND_FILL
	asl_text.add_theme_font_size_override("normal_font_size", 10)
	asl_text.add_theme_font_size_override("bold_font_size", 10)
	asl_text.add_theme_font_size_override("mono_font_size", 10)
	rvbox.add_child(asl_text)

	log_text = RichTextLabel.new()
	log_text.bbcode_enabled = true
	log_text.scroll_following = true
	log_text.visible = false
	log_text.size_flags_vertical = Control.SIZE_EXPAND_FILL
	log_text.add_theme_font_size_override("normal_font_size", 10)
	log_text.add_theme_font_size_override("bold_font_size", 10)
	rvbox.add_child(log_text)

	_show_tab(0)

	# 3. BOTTOM INTERACTIVE CAUSE-EFFECT TOOLBAR (Left of RightInspector)
	bottom_panel = PanelContainer.new()
	bottom_panel.anchor_left = 0.0
	bottom_panel.anchor_top = 1.0
	bottom_panel.anchor_right = 1.0
	bottom_panel.anchor_bottom = 1.0
	bottom_panel.offset_left = 8
	bottom_panel.offset_top = -84
	bottom_panel.offset_right = -current_panel_width - 8
	bottom_panel.offset_bottom = -6
	var bot_style = StyleBoxFlat.new()
	bot_style.bg_color = Color(0.06, 0.08, 0.13, 0.95)
	bot_style.border_width_top = 2
	bot_style.border_color = Color(0.25, 0.55, 0.9, 0.9)
	bot_style.corner_radius_top_left = 6
	bot_style.corner_radius_top_right = 6
	bot_style.content_margin_left = 8
	bot_style.content_margin_right = 8
	bot_style.content_margin_top = 4
	bot_style.content_margin_bottom = 4
	bottom_panel.add_theme_stylebox_override("panel", bot_style)
	add_child(bottom_panel)

	var bot_vbox = VBoxContainer.new()
	bot_vbox.add_theme_constant_override("separation", 2)
	bottom_panel.add_child(bot_vbox)

	var bot_title = Label.new()
	bot_title.text = "⚡ COMANDI UTENTE & INIEZIONE EVENTI BDI (Scorri orizzontalmente se necessario):"
	bot_title.add_theme_font_size_override("font_size", 10)
	bot_title.modulate = Color(0.65, 0.88, 1.0)
	bot_vbox.add_child(bot_title)

	var btn_scroll = ScrollContainer.new()
	btn_scroll.vertical_scroll_mode = ScrollContainer.SCROLL_MODE_DISABLED
	btn_scroll.horizontal_scroll_mode = ScrollContainer.SCROLL_MODE_AUTO
	btn_scroll.size_flags_horizontal = Control.SIZE_EXPAND_FILL
	btn_scroll.size_flags_vertical = Control.SIZE_EXPAND_FILL
	btn_scroll.custom_minimum_size = Vector2(0, 52)
	bot_vbox.add_child(btn_scroll)

	action_buttons_box = HBoxContainer.new()
	action_buttons_box.add_theme_constant_override("separation", 6)
	action_buttons_box.size_flags_horizontal = Control.SIZE_EXPAND_FILL
	btn_scroll.add_child(action_buttons_box)


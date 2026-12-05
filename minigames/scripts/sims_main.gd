extends Node2D
class_name SimsMain

# Riferimenti ai Sims presenti nella casa
@onready var sim_alice: SimAgent = $Sims/Alice
@onready var sim_bob: SimAgent = $Sims/Bob
@onready var sim_charlie: SimAgent = $Sims/Charlie

# Riferimenti agli oggetti interattivi
@onready var objects_container: Node2D = $House/InteractiveObjects
@onready var hud: SimsHUD = $HUD
@onready var camera: Camera2D = $Camera2D

# Stato globale del gioco
var family_funds: int = 1500
var active_sim: SimAgent = null
var all_sims: Array = []
var interactive_objects: Dictionary = {}

func _ready():
	all_sims = [sim_alice, sim_bob, sim_charlie]

	# Registra tutti gli oggetti interattivi
	if objects_container:
		for child in objects_container.get_children():
			if child is InteractiveObject:
				interactive_objects[child.object_id] = child

	# Collega i segnali dei Sims
	for sim in all_sims:
		if sim:
			sim.sim_selected.connect(_on_sim_selected)
			sim.bdi_action_started.connect(_on_bdi_action_started)
			sim.bdi_action_completed.connect(_on_bdi_action_completed)

	# Collega i comandi dall'HUD
	if hud:
		hud.action_ordered.connect(_on_hud_action_ordered)
		hud.sim_switch_requested.connect(_on_sim_switch_requested)
		hud.update_funds(family_funds)

	# Seleziona Alice come Sim iniziale
	if sim_alice:
		_on_sim_selected(sim_alice)
	_create_back_to_hub_button()

	if hud:
		hud.add_log_message("=== Benvenuto in BDI The Sims: Ruoli & Regole ASL ===")
		hud.add_log_message("[SISTEMA] 3 Agenti BDI autonomi attivi con file .asl dedicati:")
		hud.add_log_message(" • Alice: Ruolo Chef di Casa (sim_alice_chef.asl) [Tasto 1]")
		hud.add_log_message(" • Bob: Ruolo Freelance Coder (sim_bob_coder.asl) [Tasto 2]")
		hud.add_log_message(" • Charlie: Ruolo Housekeeper (sim_charlie_cleaner.asl) [Tasto 3]")
		hud.add_log_message("[CONTROLLI] Premi 1, 2, 3 o TAB per cambiare Sim; WASD per la telecamera.")

func _unhandled_input(event):
	if event is InputEventKey and event.pressed and not event.echo:
		# Tasti di Selezione Rapida Personaggi (1, 2, 3 o Tab per ciclare)
		match event.keycode:
			KEY_1:
				if sim_alice: _on_sim_selected(sim_alice)
				return
			KEY_2:
				if sim_bob: _on_sim_selected(sim_bob)
				return
			KEY_3:
				if sim_charlie: _on_sim_selected(sim_charlie)
				return
			KEY_TAB:
				var cur_idx = all_sims.find(active_sim)
				var next_idx = (cur_idx + 1) % all_sims.size()
				_on_sim_selected(all_sims[next_idx])
				return
			KEY_SPACE, KEY_F:
				if camera and active_sim:
					var tw = create_tween()
					tw.tween_property(camera, "position", active_sim.position, 0.25)
				return

	# Controlli telecamera top-down (WASD / Frecce)
	if event is InputEventKey:
		var cam_speed = 300.0
		var dir = Vector2.ZERO
		if Input.is_key_pressed(KEY_A) or Input.is_key_pressed(KEY_LEFT): dir.x -= 1
		if Input.is_key_pressed(KEY_D) or Input.is_key_pressed(KEY_RIGHT): dir.x += 1
		if Input.is_key_pressed(KEY_W) or Input.is_key_pressed(KEY_UP): dir.y -= 1
		if Input.is_key_pressed(KEY_S) or Input.is_key_pressed(KEY_DOWN): dir.y += 1
		if camera and dir != Vector2.ZERO:
			camera.position += dir.normalized() * cam_speed * get_process_delta_time()

func _on_sim_switch_requested(sim_id: String):
	match sim_id:
		"alice": if sim_alice: _on_sim_selected(sim_alice)
		"bob": if sim_bob: _on_sim_selected(sim_bob)
		"charlie": if sim_charlie: _on_sim_selected(sim_charlie)

func _on_sim_selected(sim: SimAgent):
	if not sim: return
	active_sim = sim
	for s in all_sims:
		if s: s.set_selected(s == sim)
	if hud:
		hud.set_selected_sim(sim)
	if camera:
		var tween = create_tween()
		tween.tween_property(camera, "position", sim.position, 0.3).set_trans(Tween.TRANS_QUAD).set_ease(Tween.EASE_OUT)

func _on_hud_action_ordered(action_name: String, target_obj_id: String):
	if active_sim:
		hud.add_log_message("[GIOCATORE] Assegnato ordine a %s: '%s' su '%s'" % [active_sim.sim_name, action_name, target_obj_id])
		active_sim.order_action(action_name, target_obj_id)

func _on_bdi_action_started(sim_name_str: String, act_name: String):
	if hud:
		hud.add_log_message("[BDI] %s ha iniziato: %s" % [sim_name_str, act_name])

func _on_bdi_action_completed(sim_name_str: String, act_name: String):
	if hud:
		hud.add_log_message("[BDI] %s ha completato: %s" % [sim_name_str, act_name])

func find_object_by_id(id_str: String) -> InteractiveObject:
	return interactive_objects.get(id_str, null)

func get_dirty_objects_count() -> int:
	var count = 0
	for obj in interactive_objects.values():
		if obj.is_dirty:
			count += 1
	return count

func find_dirty_object() -> InteractiveObject:
	for obj in interactive_objects.values():
		if obj.is_dirty and not obj.is_occupied:
			return obj
	return null

func clean_all_house_objects():
	for obj in interactive_objects.values():
		obj.set_dirty(false)

func add_family_funds(amount: int):
	family_funds += amount
	if hud:
		hud.update_funds(family_funds)
		hud.add_log_message("[ECONOMIA] Guadagnati § %d! Bilancio attuale: § %d" % [amount, family_funds])

func add_event_log(msg: String):
	if hud:
		hud.add_log_message(msg)


func _create_back_to_hub_button() -> void:
	var layer := CanvasLayer.new()
	layer.layer = 50
	add_child(layer)
	var btn := Button.new()
	btn.text = "⬅ Menu Minigiochi"
	btn.position = Vector2(16, 56)
	btn.custom_minimum_size = Vector2(165, 36)
	btn.pressed.connect(func(): get_tree().change_scene_to_file("res://scenes/main_hub.tscn"))
	layer.add_child(btn)

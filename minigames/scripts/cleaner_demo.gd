# Questo script eredita tutte le funzionalità di un 
# nodo bidimensionale di Godot
extends Node2D

# Mappa delle posizioni delle stanze nel mondo 2D
# in sintesi è un metodo per dire all'agente quando si 
# trova in una certa stanza, dove deve andare in base al nome della stanza
# Struttura che contiene le coordinate (x,y) delle stanze 
# caricabatterie: coordinate (200,220)
# cucina: coordinate (550,220)
# soggiorno: coordinate (900,220)
# salotto: coordinate (900,220)
var room_positions = {
	"caricabatterie": Vector2(200, 220),
	"chargestation": Vector2(200, 220),
	"dock": Vector2(200, 220),
	"charging_dock": Vector2(200, 220),
	"cucina": Vector2(550, 220),
	"kitchen": Vector2(550, 220),
	"soggiorno": Vector2(900, 220),
	"salotto": Vector2(900, 220),
	"living_room": Vector2(900, 220)
}

# Prendo i riferimenti ai nodi C++ degli agenti BDI nella scena
# con onready si dice a godot di prendere i nodi quando la scena è pronta
# $CleanerAgentNode = get_node("CleanerAgentNode")
@onready var cleaner_agent_node = $CleanerAgentNode
@onready var smart_agent_node = $SmartAgentNode

# Prendo i nodi visivi 2D che rappresentano i robot a schermo
@onready var cleaner_robot_visual: Node2D = $Environment2D/CleanerRobotVisual
@onready var smart_robot_visual: Node2D = $Environment2D/SmartRobotVisual

# Riferimenti visivi per lo sporco nelle stanze
@onready var dirt_cucina_visual: ColorRect = $Environment2D/Rooms/Cucina/DirtVisual
@onready var dirt_soggiorno_visual: ColorRect = $Environment2D/Rooms/Soggiorno/DirtVisual

# Riferimento opzionale al pannello del log se presente
@onready var log_text_edit: TextEdit = get_node_or_null("UI/LogPanel/VBoxContainer/LogTextEdit")

# Barre della batteria ed etichette nell'interfaccia
@onready var cleaner_battery_bar: ProgressBar = $Environment2D/CleanerRobotVisual/BatteryBar
@onready var smart_battery_bar: ProgressBar = $Environment2D/SmartRobotVisual/BatteryBar
@onready var cleaner_battery_label: Label = $UI/HeaderPanel/VBoxContainer/BatteryInfoContainer/CleanerBatteryLabel
@onready var smart_battery_label: Label = $UI/HeaderPanel/VBoxContainer/BatteryInfoContainer/SmartBatteryLabel

# Valori correnti delle batterie dei due robot
var cleaner_battery_val: float = 100.0
var smart_battery_val: float = 80.0

# Tween per gestire le animazioni di movimento dei due robot
# in sintesi senza di esso l'oggetto si teletrasporterebbe 
# da una parte all'altra in modo immediato, invece con questo 
# lo spostamento avviene fotogramma per fotogramma
var cleaner_tween: Tween
var smart_tween: Tween


# Metodo di inizializzazione della scena principale
func _ready():
	_setup_dynamic_layout()
	get_viewport().size_changed.connect(_setup_dynamic_layout)
	_create_back_to_hub_button()
	
	log_message("=== Avvio Simulazione 2D Multi-Agente BDI ===")
	
	# Qui collego i segnali emessi dai nodi C++ dell'agente alle funzioni che muovono i robot
	cleaner_agent_node.environment_action.connect(_on_cleaner_agent_action)
	smart_agent_node.environment_action.connect(_on_smart_agent_action)
	
	# Rendiamo visibile lo sporco iniziale nelle stanze per la simulazione
	dirt_cucina_visual.visible = true
	dirt_soggiorno_visual.visible = true
	
	_update_battery_ui()
	log_message("[SISTEMA] Agenti collegati e pronti all'esecuzione.")


# Ridimensiona e centra le stanze ed il fondo in base alla risoluzione dello schermo
func _setup_dynamic_layout():
	var viewport_size = get_viewport_rect().size
	
	# Ridimensiona il fondo per coprire l'intero schermo
	var bg = get_node_or_null("Environment2D/Background")
	if bg:
		bg.size = viewport_size
		
	# Calcolo le posizioni delle stanze per distanziarle in percentuale sullo schermo
	var center_y = viewport_size.y * 0.45
	var margin_x = viewport_size.x * 0.20
	var center_x = viewport_size.x * 0.50
	var right_x = viewport_size.x * 0.80
	
	room_positions["caricabatterie"] = Vector2(margin_x, center_y)
	room_positions["chargestation"] = room_positions["caricabatterie"]
	room_positions["dock"] = room_positions["caricabatterie"]
	room_positions["charging_dock"] = room_positions["caricabatterie"]
	room_positions["cucina"] = Vector2(center_x, center_y)
	room_positions["kitchen"] = room_positions["cucina"]
	room_positions["soggiorno"] = Vector2(right_x, center_y)
	room_positions["salotto"] = room_positions["soggiorno"]
	room_positions["living_room"] = room_positions["soggiorno"]
	
	# Sposto i rettangoli delle stanze nelle nuove posizioni
	if has_node("Environment2D/Rooms/Caricabatterie"):
		get_node("Environment2D/Rooms/Caricabatterie").position = room_positions["caricabatterie"]
	if has_node("Environment2D/Rooms/Cucina"):
		get_node("Environment2D/Rooms/Cucina").position = room_positions["cucina"]
	if has_node("Environment2D/Rooms/Soggiorno"):
		get_node("Environment2D/Rooms/Soggiorno").position = room_positions["soggiorno"]
		
	# Posiziono inizialmente i due robot alla base di ricarica
	if cleaner_robot_visual and (cleaner_tween == null or not cleaner_tween.is_running()):
		cleaner_robot_visual.position = room_positions["caricabatterie"] + Vector2(-30, 0)
	if smart_robot_visual and (smart_tween == null or not smart_tween.is_running()):
		smart_robot_visual.position = room_positions["caricabatterie"] + Vector2(30, 0)


# Aggiorna i valori di testo ed i livelli delle barre della batteria
func _update_battery_ui():
	if cleaner_battery_bar:
		cleaner_battery_bar.value = cleaner_battery_val
	if smart_battery_bar:
		smart_battery_bar.value = smart_battery_val
		
	if cleaner_battery_label:
		var status = " OK" if cleaner_battery_val > 30 else " LOW"
		cleaner_battery_label.text = "Cleaner: %d%% (%s)" % [int(cleaner_battery_val), status]
		
	if smart_battery_label:
		var status = " OK" if smart_battery_val > 20 else " LOW"
		smart_battery_label.text = "Smart: %d%% (%s)" % [int(smart_battery_val), status]


# Gestione delle azioni richieste dall'agente Cleaner Robot (C++)
# Il RefCounted serve per tener traccia di quante volte viene richiesto di fare qualcosa
# in modo tale che l'agente possa eseguire più azioni contemporaneamente
# in pratica serve per sincronizzare l'agente C++ con il gioco
func _on_cleaner_agent_action(action_name: String, args: Array, action_handle: RefCounted):
	log_message("[CLEANER ROBOT BDI] Azione richiesta: " + action_name + "(" + str(args) + ")")
	
	match action_name:
		"muoviti", "move_to", "move":
			# Prendo la stanza di destinazione dagli argomenti dell'azione
			var target_room = str(args[0]) if args.size() > 0 else "chargestation"
			if cleaner_battery_val > 30.0 and target_room != "caricabatterie" and target_room != "chargestation" and target_room != "dock" and target_room != "charging_dock":
				cleaner_battery_val = max(35.0, cleaner_battery_val - 10.0)
				_update_battery_ui()
			# Avvio l'animazione di movimento del robot 2D. Quando finisce, chiamo complete() per sbloccare l'agente C++
			_move_robot(cleaner_robot_visual, target_room, Vector2(-30, 0), func():
				log_message("[CLEANER ROBOT] Raggiunta destinazione: " + target_room)
				action_handle.call("complete")
			)
			
		"pulisci", "clean_room", "clean":
			var room = str(args[0]) if args.size() > 0 else ""
			# Faccio l'effetto di pulizia e completo l'azione BDI
			_clean_room_effect(cleaner_robot_visual, room, func():
				log_message("[CLEANER ROBOT] Pulizia completata in: " + room)
				action_handle.call("complete")
			)
			
		"ricarica", "recharge":
			# Eseguo l'animazione di ricarica batteria e sblocco il piano BDI
			_recharge_effect(cleaner_robot_visual, true, func():
				log_message("[CLEANER ROBOT] Ricarica completata (100%).")
				action_handle.call("complete")
			)
			
		_:
			log_message("[CLEANER ROBOT] Azione generica completata: " + action_name)
			action_handle.call("complete")


# Gestione delle azioni richieste dall'agente Smart Robot (C++)
func _on_smart_agent_action(action_name: String, args: Array, action_handle: RefCounted):
	log_message("[SMART ROBOT BDI] Azione richiesta: " + action_name + "(" + str(args) + ")")
	
	match action_name:
		"muoviti", "move_to", "move":
			var target_room = str(args[0]) if args.size() > 0 else "chargestation"
			if smart_battery_val > 20.0 and target_room != "caricabatterie" and target_room != "chargestation" and target_room != "dock" and target_room != "charging_dock":
				smart_battery_val = max(25.0, smart_battery_val - 10.0)
				_update_battery_ui()
			_move_robot(smart_robot_visual, target_room, Vector2(30, 0), func():
				log_message("[SMART ROBOT] Raggiunta destinazione: " + target_room)
				action_handle.call("complete")
			)
			
		"pulisci", "clean_room", "clean":
			var room = str(args[0]) if args.size() > 0 else ""
			_clean_room_effect(smart_robot_visual, room, func():
				log_message("[SMART ROBOT] Pulizia completata in: " + room)
				action_handle.call("complete")
			)

		"ricarica", "recharge":
			_recharge_effect(smart_robot_visual, false, func():
				log_message("[SMART ROBOT] Ricarica completata (100%).")
				action_handle.call("complete")
			)
			
		_:
			log_message("[SMART ROBOT] Azione generica completata: " + action_name)
			action_handle.call("complete")


# Muove in modo fluido la figura 2D del robot usando un Tween di Godot
func _move_robot(robot_visual: Node2D, room_name: String, offset: Vector2, on_complete: Callable):
	var target_pos = room_positions.get(room_name, room_positions["caricabatterie"]) + offset
	
	# Creo l'animazione di movimento smooth di 1.2 secondi
	var tween = create_tween()
	tween.set_trans(Tween.TRANS_CUBIC).set_ease(Tween.EASE_IN_OUT)
	tween.tween_property(robot_visual, "position", target_pos, 1.2)
	tween.tween_callback(on_complete)


# Esegue l'effetto di pulizia nascondendo lo sporco nella stanza
func _clean_room_effect(robot_visual: Node2D, room_name: String, on_complete: Callable):
	# Nasconde lo sporco e aggiorna le credenze degli agenti
	if room_name == "cucina" or room_name == "kitchen":
		dirt_cucina_visual.visible = false
		cleaner_agent_node.remove_belief("sporco", ["cucina"])
		cleaner_agent_node.remove_belief("dirty", ["kitchen"])
		cleaner_agent_node.remove_belief("dirty", ["cucina"])
		smart_agent_node.remove_belief("dirt_detected", ["cucina"])
		smart_agent_node.remove_belief("dirt_detected", ["kitchen"])
	elif room_name == "soggiorno" or room_name == "salotto" or room_name == "living_room":
		dirt_soggiorno_visual.visible = false
		cleaner_agent_node.remove_belief("sporco", ["soggiorno"])
		cleaner_agent_node.remove_belief("dirty", ["living_room"])
		cleaner_agent_node.remove_belief("dirty", ["soggiorno"])
		smart_agent_node.remove_belief("dirt_detected", ["soggiorno"])
		smart_agent_node.remove_belief("dirt_detected", ["living_room"])
		
	# Effetto visivo di ingrandimento e pulsazione del robot
	var tween = create_tween()
	tween.tween_property(robot_visual, "scale", Vector2(1.3, 1.3), 0.2)
	tween.tween_property(robot_visual, "scale", Vector2(1.0, 1.0), 0.2)
	tween.tween_callback(on_complete)


# Fa l'animazione di ricarica della batteria alla stazione
func _recharge_effect(robot_visual: Node2D, is_cleaner: bool, on_complete: Callable):
	var start_val = cleaner_battery_val if is_cleaner else smart_battery_val
	var duration = 3.0
	
	# Fa pulsare il robot durante la carica
	var visual_tween = create_tween().set_loops(6)
	visual_tween.tween_property(robot_visual, "modulate", Color(1.5, 1.5, 0.5), 0.25)
	visual_tween.tween_property(robot_visual, "modulate", Color(1.0, 1.0, 1.0), 0.25)
	
	# Aumenta gradualmente la barra della batteria
	var battery_tween = create_tween()
	battery_tween.set_trans(Tween.TRANS_LINEAR)
	
	battery_tween.tween_method(func(val: float):
		if is_cleaner:
			cleaner_battery_val = val
		else:
			smart_battery_val = val
		_update_battery_ui()
	, start_val, 100.0, duration)
	
	battery_tween.tween_callback(func():
		if is_cleaner:
			cleaner_battery_val = 100.0
		else:
			smart_battery_val = 100.0
		_update_battery_ui()
		on_complete.call()
	)


# Pulsante per aggiungere sporco in Cucina
func _on_btn_dirty_cucina_pressed():
	log_message("[UTENTE] Inserito sporco in Cucina.")
	dirt_cucina_visual.visible = true
	cleaner_agent_node.add_belief("sporco", ["cucina"])
	cleaner_agent_node.add_belief("dirty", ["kitchen"])
	smart_agent_node.add_belief("dirt_detected", ["cucina"])
	smart_agent_node.add_belief("dirt_detected", ["kitchen"])
	cleaner_agent_node.post_event("+!", "ispeziona", [])
	cleaner_agent_node.post_event("+!", "inspect_rooms", [])
	smart_agent_node.post_event("+!", "clean_rooms", [])


# Pulsante per aggiungere sporco in Soggiorno
func _on_btn_dirty_soggiorno_pressed():
	log_message("[UTENTE] Inserito sporco in Soggiorno.")
	dirt_soggiorno_visual.visible = true
	cleaner_agent_node.add_belief("sporco", ["soggiorno"])
	cleaner_agent_node.add_belief("dirty", ["living_room"])
	smart_agent_node.add_belief("dirt_detected", ["soggiorno"])
	smart_agent_node.add_belief("dirt_detected", ["living_room"])
	cleaner_agent_node.post_event("+!", "ispeziona", [])
	cleaner_agent_node.post_event("+!", "inspect_rooms", [])
	smart_agent_node.post_event("+!", "clean_rooms", [])


# Pulsante per simulare la batteria bassa sul Cleaner Robot
func _on_btn_low_battery_cleaner_pressed():
	log_message("[UTENTE] Simulata Batteria Bassa (15%) su Cleaner Robot.")
	cleaner_battery_val = 15.0
	_update_battery_ui()
	cleaner_agent_node.remove_belief("batteria", [100])
	cleaner_agent_node.remove_belief("battery", [100])
	cleaner_agent_node.add_belief("batteria", [15])
	cleaner_agent_node.add_belief("battery", [15])
	cleaner_agent_node.post_event("+!", "ispeziona", [])
	cleaner_agent_node.post_event("+!", "inspect_rooms", [])


# Pulsante per simulare la batteria bassa sullo Smart Robot
func _on_btn_low_battery_smart_pressed():
	log_message("[UTENTE] Simulata Batteria Bassa (15%) su Smart Robot.")
	smart_battery_val = 15.0
	_update_battery_ui()
	smart_agent_node.remove_belief("battery_level", [80])
	smart_agent_node.remove_belief("battery_level", [100])
	smart_agent_node.add_belief("battery_level", [15])
	smart_agent_node.post_event("+!", "clean_rooms", [])


# Stampa il messaggio di log in console
func log_message(text: String):
	print(text)
	if log_text_edit:
		log_text_edit.text += text + "\n"


func _create_back_to_hub_button() -> void:
	var layer := CanvasLayer.new()
	layer.layer = 50
	add_child(layer)
	var btn := Button.new()
	btn.text = "⬅ Menu Minigiochi"
	btn.position = Vector2(16, 14)
	btn.custom_minimum_size = Vector2(165, 36)
	btn.pressed.connect(func(): get_tree().change_scene_to_file("res://scenes/main_hub.tscn"))
	layer.add_child(btn)

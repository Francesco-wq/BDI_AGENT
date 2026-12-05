extends Area2D
class_name InteractiveObject

# Identificatore logico dell'oggetto (corrisponde ai predicati BDI nei file .asl)
@export var object_id: String = "fridge"
@export var display_name: String = "Frigorifero"
@export var room_name: String = "Cucina"
@export var need_type: String = "hunger" # hunger, energy, hygiene, fun, social, work, clean
@export var satisfaction_amount: float = 50.0
@export var duration_seconds: float = 3.0
@export var money_reward: int = 0

# Stato fisico e domestico dell'oggetto
var is_occupied: bool = false
var current_user: Node = null
var is_dirty: bool = false
var has_food_served: bool = false # Per il tavolo da pranzo

# Riferimenti visivi
@onready var visual_rect: ColorRect = $VisualRect
@onready var label: Label = $Label
@onready var status_label: Label = $StatusLabel
@onready var progress_bar: ProgressBar = $ProgressBar

var original_color: Color = Color.WHITE

func _ready():
	if visual_rect:
		original_color = visual_rect.color
	if label:
		label.text = display_name
	_update_status_display()
	if progress_bar:
		progress_bar.visible = false
		progress_bar.max_value = duration_seconds
		progress_bar.value = 0.0

# Aggiorna il testo e il colore dello stato dell'oggetto
func _update_status_display():
	if not status_label:
		return
		
	if is_occupied and current_user:
		status_label.text = "In uso: " + current_user.sim_name
		status_label.modulate = Color(1.0, 0.65, 0.1)
	elif has_food_served:
		status_label.text = "🍲 Cibo Servito!"
		status_label.modulate = Color(0.2, 1.0, 0.4)
	elif is_dirty:
		status_label.text = "⚠️ Sporco"
		status_label.modulate = Color(0.9, 0.4, 0.2)
	else:
		status_label.text = "Libero"
		status_label.modulate = Color(0.3, 0.9, 0.3)

# Avvia l'interazione da parte di un Sim
func start_interaction(sim: Node) -> bool:
	if is_occupied:
		return false
	is_occupied = true
	current_user = sim
	_update_status_display()
	if progress_bar:
		progress_bar.visible = true
		progress_bar.value = 0.0
	return true

func update_progress(current_time: float):
	if progress_bar:
		progress_bar.value = current_time

# Conclude l'interazione liberando l'oggetto e aggiornando sporco/cibo
func end_interaction():
	is_occupied = false
	current_user = null
	
	# Usare certi oggetti li rende sporchi nel tempo
	if object_id in ["stove", "dining_table", "sink", "shower"] and randf() < 0.45:
		set_dirty(true)
		
	_update_status_display()
	if progress_bar:
		progress_bar.visible = false
		progress_bar.value = 0.0

func set_dirty(dirty: bool):
	is_dirty = dirty
	if visual_rect:
		if is_dirty:
			visual_rect.color = original_color.lerp(Color(0.4, 0.3, 0.2), 0.5)
		else:
			visual_rect.color = original_color
	_update_status_display()

func serve_meal():
	has_food_served = true
	_update_status_display()
	if visual_rect:
		visual_rect.color = Color(0.9, 0.7, 0.3)

func consume_meal():
	has_food_served = false
	set_dirty(true)
	_update_status_display()

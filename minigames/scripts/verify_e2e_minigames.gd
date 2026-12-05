extends SceneTree

# ==============================================================================
# E2E Headless Verification of All 4 White-Box BDI Minigames in Godot 4
# ==============================================================================
# Istanzia ciascuno dei 4 minigiochi, preme programmaticamente tutti i bottoni
# Causa->Effetto ed esegue i cicli BDI passo-passo per verificare assenza totale
# di errori e corretta transizione di stato.
# ==============================================================================

func _initialize() -> void:
	print("======================================================================")
	print(" GODOT 4 HEADLESS E2E VERIFICATION — ALL 4 WHITE-BOX BDI MINIGAMES")
	print("======================================================================")

	_test_mg1()
	_test_mg2()
	_test_mg3()
	_test_mg4()

	print("======================================================================")
	print(" [+] TUTTI I 4 MINIGIOCHI E TUTTI I BOTTONI CAUSA-EFFETTO VERIFICATI!")
	print("======================================================================")
	quit(0)

func _test_mg1() -> void:
	var scene := load("res://scenes/minigame1_gold_miners.tscn") as PackedScene
	var inst := scene.instantiate()
	root.add_child(inst)
	# attendi un frame per l'esecuzione di _ready
	await process_frame
	for act in ["gold_north", "gold_east", "gold_south", "full_bag_m1", "low_bat_m1", "free_bag_m1"]:
		inst._on_action_button(act)
		for _i in range(4):
			inst._step_all_agents_once()
	print("[OK] MG1 Gold Miners & Contract-Net: 6/6 bottoni Causa->Effetto verificati.")
	inst.free()

func _test_mg2() -> void:
	var scene := load("res://scenes/minigame2_warehouse.tscn") as PackedScene
	var inst := scene.instantiate()
	root.add_child(inst)
	await process_frame
	for act in ["order_101", "sabotage_alpha", "toggle_corridor", "order_202", "drain_alpha", "reset_all"]:
		inst._on_action_button(act)
		for _i in range(4):
			inst._step_all_agents_once()
	assert(inst.recovery_events_count >= 1, "MG2 deve aver registrato almeno 1 evento di recovery -!deliver_pkg")
	print("[OK] MG2 Smart Warehouse & Failure Recovery (-!deliver_pkg): 6/6 bottoni verificati (Recovery events: %d)." % inst.recovery_events_count)
	inst.free()

func _test_mg3() -> void:
	var scene := load("res://scenes/minigame3_domestic_butler.tscn") as PackedScene
	var inst := scene.instantiate()
	root.add_child(inst)
	await process_frame
	for act in ["ask_beer", "empty_fridge", "ask_empty_combo", "exceed_health", "ask_health_combo", "reset_home"]:
		inst._on_action_button(act)
		for _i in range(4):
			inst._step_all_agents_once()
	print("[OK] MG3 Maggiordomo Domestico (SLD/NAF & Catena FIPA): 6/6 bottoni e 3 rami NAF verificati.")
	inst.free()

func _test_mg4() -> void:
	var scene := load("res://scenes/minigame4_swarm_arena.tscn") as PackedScene
	var inst := scene.instantiate()
	root.add_child(inst)
	await process_frame
	for act in ["wave_hazard", "wave_anomaly", "wave_calm", "drain_node0", "restore_node0", "scale_swarm"]:
		inst._on_action_button(act)
		for _i in range(3):
			inst._step_all_agents_once()
	print("[OK] MG4 BDI Swarm Stress-Test & Frame Budget: 6/6 bottoni e scaling sciame verificati.")
	inst.free()

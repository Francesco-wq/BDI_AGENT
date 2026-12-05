@tool
extends EditorPlugin

var btn: Button

# @brief Metodo chiamato nel momento di caricamento del plugin
# Viene eseguito nel esatto momento in cui il plugin viene 
# abilitato nelle impostazioni del progetto
func _enter_tree():
	# Crea un bottone che viene chiamato Transpile ASL
	btn = Button.new()
	btn.text = "Transpile ASL"

	# Connette il segnale del bottone premuto al 
	# metodo _on_transpile_pressed
	btn.pressed.connect(_on_transpile_pressed)
	
	# Il bottone viene aggiunto nella toolbar
	add_control_to_container(CONTAINER_TOOLBAR, btn)
	
	# Viene creata una nuova classe BDIAgentNode che
	# possa essere usata per creare agenti, il preload 
	# contiene l'effettiva logica del nodo
	add_custom_type("BDIAgentNode", "Node", preload("bdi_agent_node.gd"), null)


# @brief Metodo chiamato nel momento in cui il plugin viene 
# disabilitato nelle impostazioni del progetto
func _exit_tree():
	# Rimuove il tipo personalizzato BDIAgentNode
	remove_custom_type("BDIAgentNode")
	
	# Rimuove il bottone dalla toolbar
	if btn:
		remove_control_from_container(CONTAINER_TOOLBAR, btn)
		btn.queue_free()


# @brief Funzione chiamata quando il bottone "Transpile ASL" 
# viene premuto 
func _on_transpile_pressed():
	print("--- Inizio transpilazione BDI ---")

	# Si prende il percorso del file Transpiler.py
	var transpiler_path = ProjectSettings.globalize_path("res://addons/bdi_agent/transpiler/Transpiler.py")

	# Se non viene trovato il file, viene stampato un errore
	# e si termina l'esecuzione della funzione
	if not FileAccess.file_exists(transpiler_path):
		printerr("Impossibile trovare Transpiler.py in: ", transpiler_path)
		return

	# Controlla se esiste la cartella res://asl/, altrimenti la crea
	# per poi terminare l'esecuzione della funzione
	var dir = DirAccess.open("res://")
	if not dir.dir_exists("asl"):
		dir.make_dir("asl")
		print("Creata cartella res://asl/ per i file AgentSpeak (.asl)")
		return 
	
	var asl_files = []
	
	# Apre la cartella res://asl/
	var asl_dir = DirAccess.open("res://asl")
	if asl_dir:

		# Avvia l'iterazione sui file della cartella
		asl_dir.list_dir_begin()

		# Ottiene il nome del file
		var file_name = asl_dir.get_next()
		while file_name != "":
			if not asl_dir.current_is_dir() and file_name.ends_with(".asl"):
				asl_files.append("res://asl/" + file_name)
			file_name = asl_dir.get_next()
			
	# Se non viene trovato nessun file allora vengono 
	# copiati i file demo per la prova
	if asl_files.size() == 0:
		print("Nessun file .asl trovato in res://asl/. Copio i file demo...")
		var demo_src_dir = ProjectSettings.globalize_path("res://addons/bdi_agent/transpiler")
		for demo_file in ["cleaner_robot.asl", "smart_robot.asl"]:
			var src_path = demo_src_dir + "/" + demo_file
			var dest_path = ProjectSettings.globalize_path("res://asl/" + demo_file)
			if FileAccess.file_exists(src_path):
				var err = DirAccess.copy_absolute(src_path, dest_path)
				if err == OK:
					asl_files.append("res://asl/" + demo_file)
					print("Copiato file demo: " + demo_file)

	# Se, anche dopo il tentativo di copia, non c'è nessun file,
	# viene stampato un errore e si termina l'esecuzione
	if asl_files.size() == 0:
		printerr("Nessun file .asl trovato in res://asl/ per la compilazione.")
		return
		
	# Si convertono i percorsi dei file da formato Godot (res://)
	# a percorsi assoluti di sistema
	var abs_asl_paths = []
	for file in asl_files:
		abs_asl_paths.append(ProjectSettings.globalize_path(file))
		
	# Vengono preparati gli argomenti e si avvia l'esecuzione 
	# del transpiler tramite Python
	var py_output = []
	var py_args = [transpiler_path, "--godot"] + abs_asl_paths
	print("Eseguo: python3 ", py_args)
	
	var py_err = OS.execute("python3", py_args, py_output, true)
	
	# Stampa a schermo l'output prodotto dallo script Python
	for line in py_output:
		print(line)
		
	# Se si verifica un errore durante la transpilazione, 
	# viene stampato e si termina la funzione
	if py_err != 0:
		printerr("Errore durante la transpilazione Python (codice ", py_err, ").")
		return
		
	print("Transpilazione completata con successo! Inizio compilazione C++ con SCons...")

	# Si prende il percorso della cartella dell'addon per cercare il file SConstruct.
	# Se non viene trovato, viene stampato un errore e si termina l'esecuzione
	var scons_dir = ProjectSettings.globalize_path("res://addons/bdi_agent")
	if not FileAccess.file_exists(scons_dir + "/SConstruct"):
		printerr("Impossibile trovare SConstruct in: ", scons_dir)
		return

	# Si imposta il comando scons. Se l'eseguibile scons 
	# si trova nella cartella locale dell'utente, si usa quello
	var scons_cmd = "scons"
	var home_scons = OS.get_environment("HOME") + "/.local/bin/scons"
	if FileAccess.file_exists(home_scons):
		scons_cmd = home_scons

	# Vengono preparati gli argomenti (compresa la piattaforma target) 
	# e si avvia la compilazione tramite SCons
	var scons_output = []
	var scons_args = ["-C", scons_dir, "platform=linux", "target=template_debug", "precision=single"]
	print("Eseguo: ", scons_cmd, " ", scons_args)
	
	var scons_err = OS.execute(scons_cmd, scons_args, scons_output, true)
	
	# Stampa a schermo l'output della compilazione SCons
	for line in scons_output:
		print(line)
		
	# Se la compilazione fallisce, viene stampato un errore
	# e si termina la funzione
	if scons_err != 0:
		printerr("Errore durante la compilazione SCons (codice ", scons_err, ").")
		return
		
	# Notifica il completamento dell'intero processo
	print("--- Transpilazione e compilazione C++ completate con successo! ---")
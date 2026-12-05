@tool
class_name BDIAgentNode
extends Node

# Nome identificativo dell'agente BDI (deve essere uguale a quello scritto nel file .asl)
@export var agent_name: String = "bdi agent"

# Numero di cicli di ragionamento che l'agente C++ deve eseguire in ciascun frame (_process)
@export var cycles_per_frame: int = 1

# Permette di attivare o mettere in pausa l'agente dall'Inspector
@export var active: bool = true

# Segnale emesso quando il motore C++ richiede di eseguire un'azione nel gioco
signal environment_action(action_name: String, args: Array, handle: Object)

# Riferimento interno al nodo nativo C++ registrato in ClassDB
var _cpp_node: Node = null


# Inizializzazione del nodo quando entra nella scena
func _ready():
	# Se siamo nell'Editor di Godot non eseguiamo la logica dell'agente
	if Engine.is_editor_hint():
		return
		
	# Controlla se la classe C++ nativa BDIAgentNative è registrata in ClassDB
	if ClassDB.class_exists("BDIAgentNative") and ClassDB.can_instantiate("BDIAgentNative"):
		print("[BDI Plugin GDScript] Initializing BDIAgentNode for agent: ", agent_name)
		var cpp_instance = ClassDB.instantiate("BDIAgentNative")
		
		# Se l'istanza C++ viene creata con successo
		if cpp_instance:
			_cpp_node = cpp_instance
			
			# Imposta le proprietà dell'agente C++ prendendole dall'Inspector
			_cpp_node.set("agent_name", agent_name)
			_cpp_node.set("cycles_per_frame", cycles_per_frame)
			_cpp_node.set("active", active)
			
			# Collega il segnale del C++ alla nostra funzione interna di inoltro
			if _cpp_node.has_signal("environment_action"):
				_cpp_node.connect("environment_action", Callable(self, "_on_cpp_env_action"))
			
			# Aggiunge il nodo C++ come figlio per farlo entrare nel ciclo dei frame (_process)
			add_child(_cpp_node)
	else:
		printerr("[BDI Plugin ERROR] Classe C++ BDIAgentNative NON trovata in ClassDB! Assicurarsi che la libreria GDExtension sia compilata.")


# Ad ogni frame sincronizza le modifiche fatte dall'Inspector verso l'agente C++
func _process(_delta: float):
	if Engine.is_editor_hint():
		return
	if _cpp_node:
		_cpp_node.set("active", active)
		_cpp_node.set("cycles_per_frame", cycles_per_frame)


# Riceve il segnale dal C++ e lo reinvia agli script della scena principale (es. main.gd)
func _on_cpp_env_action(action_name: String, args: Array, handle: Object):
	environment_action.emit(action_name, args, handle)


# Aggiunge una credenza nella memoria dell'agente C++
func add_belief(functor: String, args: Array):
	if _cpp_node and _cpp_node.has_method("add_belief"):
		_cpp_node.call("add_belief", functor, args)


# Rimuove una credenza dalla memoria dell'agente C++
func remove_belief(functor: String, args: Array):
	if _cpp_node and _cpp_node.has_method("remove_belief"):
		_cpp_node.call("remove_belief", functor, args)


# Verifica se una credenza è presente nella memoria dell'agente C++
func check_belief(functor: String, args: Array) -> bool:
	if _cpp_node and _cpp_node.has_method("check_belief"):
		return _cpp_node.call("check_belief", functor, args)
	return false


# Invia un nuovo evento o obiettivo alla coda eventi dell'agente C++
func post_event(trigger_type: String, functor: String, args: Array):
	if _cpp_node and _cpp_node.has_method("post_event"):
		_cpp_node.call("post_event", trigger_type, functor, args)


# Invia un messaggio FIPA-ACL direttamente a un altro agente C++ (o "*" per broadcast)
func send_fipa_message(receiver: String, performative: String, functor: String, args: Array):
	if _cpp_node and _cpp_node.has_method("send_fipa_message"):
		_cpp_node.call("send_fipa_message", receiver, performative, functor, args)


# Restituisce la lista di tutte le credenze attualmente nella BeliefBase C++
func get_beliefs_list() -> Array:
	if _cpp_node and _cpp_node.has_method("get_beliefs_list"):
		return _cpp_node.call("get_beliefs_list")
	return []


# Restituisce la lista degli eventi in coda nella EventQueue C++
func get_events_list() -> Array:
	if _cpp_node and _cpp_node.has_method("get_events_list"):
		return _cpp_node.call("get_events_list")
	return []


# Restituisce la lista delle intenzioni attive (inclusi i legami MGU Union-Find) nel motore C++
func get_intentions_list() -> Array:
	if _cpp_node and _cpp_node.has_method("get_intentions_list"):
		return _cpp_node.call("get_intentions_list")
	return []


# Restituisce il tempo in microsecondi dell'ultimo ciclo di ragionamento C++
func get_last_cycle_usec() -> float:
	if _cpp_node and _cpp_node.has_method("get_last_cycle_usec"):
		return float(_cpp_node.call("get_last_cycle_usec"))
	return 0.0


# Restituisce il numero totale di cicli eseguiti dal motore C++
func get_total_cycles() -> int:
	if _cpp_node and _cpp_node.has_method("get_total_cycles"):
		return int(_cpp_node.call("get_total_cycles"))
	return 0


# Esegue un singolo ciclo manuale di ragionamento C++ (utile per Step-by-Step Debugging)
func step_cycle() -> float:
	if _cpp_node and _cpp_node.has_method("step_cycle"):
		return float(_cpp_node.call("step_cycle"))
	return 0.0


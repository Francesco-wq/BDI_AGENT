extends Node
class_name BDIUniversalAgent

# ==============================================================================
# BDIUniversalAgent - White-Box AgentSpeak(L) + C++ GDExtension Bridge
# ==============================================================================
# Esegue i file .asl reali (con Unificazione MGU, Regole di Horn SLD + NAF,
# Coda Eventi +!/+/-/ -!, Mailbox FIPA-ACL e BDIActionHandle asincrono)
# esponendo ogni singola fase interna al Debugger Visuale in tempo reale.
# ==============================================================================

@export var agent_id: String = "agent_1"
@export var agent_template: String = "gold_miner"
@export var display_name: String = "Miner 1"
@export var role_badge: String = "MINER"
@export var theme_color: Color = Color(0.25, 0.75, 1.0)
@export var asl_path: String = "res://asl/gold_miner.asl"

# Stato di esecuzione del ciclo BDI
var active: bool = true
var step_by_step_mode: bool = false
var current_bdi_phase: String = "IDLE (In attesa di eventi)"
var last_cycle_usec: float = 0.42
var total_cycles: int = 0

# Strutture Dati Cognitive BDI (1:1 con bdi::Agent C++17)
var belief_base: Array[Dictionary] = []   # [{functor, args, source, text}]
var horn_rules: Array[Dictionary] = []    # [{head_functor, head_args, body_text, conditions, is_true, last_mgu}]
var plans_library: Array[Dictionary] = [] # [{id, trigger_type, functor, args, context_text, body_steps, raw_line}]
var event_queue: Array[Dictionary] = []   # [{trigger, functor, args, source, text}]
var mailbox: Array[Dictionary] = []       # [{sender, performative, functor, args, text}]
var intentions: Array[Dictionary] = []    # [{plan_id, trigger_text, current_step, steps, mgu, status, raw_plan, handle_action}]

var raw_asl_source: String = ""
var active_plan_line: int = -1
var last_unification_trace: String = "Nessuna unificazione recente"
var last_sld_trace: String = "Nessuna query SLD recente"
var last_env_action_trace: String = "Nessuna azione ambiente attiva"

# Registro globale degli agenti per comunicazione FIPA-ACL (.send / .broadcast)
static var directory: Dictionary = {}

# Segnali verso la scena 2D e il Debugger White-Box
signal environment_action_requested(agent: BDIUniversalAgent, action_name: String, args: Array)
signal fipa_message_sent(sender_id: String, receiver_id: String, performative: String, content_text: String)
signal bdi_trace_event(agent_id: String, category: String, message: String)
signal state_updated(agent: BDIUniversalAgent)

func _ready():
	directory[agent_id] = self
	if plans_library.is_empty() and belief_base.is_empty():
		load_asl_file(asl_path)
	_evaluate_all_horn_rules()
	post_event("+!", "start", [], "self")

func _exit_tree():
	if directory.get(agent_id) == self:
		directory.erase(agent_id)

# ==============================================================================
# 1. PARSER AGENTSPEAK (.ASL) -> AST (Beliefs, Horn Rules, Plans)
# ==============================================================================
func load_asl_file(path: String):
	asl_path = path
	belief_base.clear()
	horn_rules.clear()
	plans_library.clear()
	raw_asl_source = ""

	if not FileAccess.file_exists(path):
		raw_asl_source = "// File .asl non trovato: " + path
		return

	var f = FileAccess.open(path, FileAccess.READ)
	if not f:
		return
	raw_asl_source = f.get_as_text()
	f.close()

	var lines = raw_asl_source.split("\n")
	var current_plan_lines: Array[String] = []
	var current_plan_start_line: int = -1
	var in_plan: bool = false

	for i in range(lines.size()):
		var raw_l = lines[i]
		var trimmed = raw_l.strip_edges()
		if trimmed.is_empty() or trimmed.begins_with("//") or trimmed.begins_with("/*") or trimmed.begins_with("*"):
			continue

		if not in_plan:
			# Caso 1: Inizio di un Piano (+!g, -!g, +b, -b)
			if trimmed.begins_with("+") or trimmed.begins_with("-"):
				in_plan = true
				current_plan_lines = [trimmed]
				current_plan_start_line = i + 1
				if trimmed.ends_with("."):
					_parse_complete_plan(" ".join(current_plan_lines), current_plan_start_line)
					in_plan = false
					current_plan_lines.clear()
			# Caso 2: Regola di Horn (Head :- Body.)
			elif trimmed.contains(":-") and trimmed.ends_with("."):
				_parse_horn_rule(trimmed.substr(0, trimmed.length() - 1))
			# Caso 3: Credenza Iniziale (Fatto Ground)
			elif trimmed.ends_with("."):
				var fact_str = trimmed.substr(0, trimmed.length() - 1).strip_edges()
				var parsed = _parse_literal_string(fact_str)
				if not parsed["functor"].is_empty():
					add_belief(parsed["functor"], parsed["args"], "self", false)
		else:
			current_plan_lines.append(trimmed)
			if trimmed.ends_with("."):
				_parse_complete_plan(" ".join(current_plan_lines), current_plan_start_line)
				in_plan = false
				current_plan_lines.clear()

func _parse_horn_rule(rule_str: String):
	var parts = rule_str.split(":-")
	if parts.size() != 2:
		return
	var head_parsed = _parse_literal_string(parts[0].strip_edges())
	var body_str = parts[1].strip_edges()
	var cond_strs = body_str.split("&")
	var conds: Array = []
	for c in cond_strs:
		var ct = c.strip_edges()
		var is_neg = false
		if ct.begins_with("not "):
			is_neg = true
			ct = ct.substr(4).strip_edges()
		var lit = _parse_literal_string(ct)
		conds.append({"negated": is_neg, "functor": lit["functor"], "args": lit["args"], "raw": c.strip_edges()})
	horn_rules.append({
		"head_functor": head_parsed["functor"],
		"head_args": head_parsed["args"],
		"head_text": parts[0].strip_edges(),
		"body_text": body_str,
		"conditions": conds,
		"is_true": false,
		"last_mgu": {}
	})

func _parse_complete_plan(plan_str: String, line_num: int):
	var clean = plan_str.strip_edges()
	if clean.ends_with("."):
		clean = clean.substr(0, clean.length() - 1).strip_edges()
	var arrow_idx = clean.find("<-")
	if arrow_idx == -1:
		return
	var head_part = clean.substr(0, arrow_idx).strip_edges()
	var body_part = clean.substr(arrow_idx + 2).strip_edges()

	var colon_idx = head_part.find(":")
	var trig_str = head_part
	var ctx_str = "true"
	if colon_idx != -1:
		trig_str = head_part.substr(0, colon_idx).strip_edges()
		ctx_str = head_part.substr(colon_idx + 1).strip_edges()

	var trigger_type = "+"
	var lit_str = trig_str
	if trig_str.begins_with("+!") or trig_str.begins_with("-!") or trig_str.begins_with("+?") or trig_str.begins_with("-?"):
		trigger_type = trig_str.substr(0, 2)
		lit_str = trig_str.substr(2).strip_edges()
	elif trig_str.begins_with("+") or trig_str.begins_with("-"):
		trigger_type = trig_str.substr(0, 1)
		lit_str = trig_str.substr(1).strip_edges()

	var trig_lit = _parse_literal_string(lit_str)
	var raw_steps = body_part.split(";")
	var steps: Array = []
	for s in raw_steps:
		var st = s.strip_edges()
		if not st.is_empty():
			steps.append(_parse_plan_step(st))

	plans_library.append({
		"id": "Plan_%s_%d" % [agent_template, plans_library.size()],
		"trigger_type": trigger_type,
		"functor": trig_lit["functor"],
		"args": trig_lit["args"],
		"context_text": ctx_str,
		"steps": steps,
		"line_num": line_num,
		"raw_header": "%s%s : %s" % [trigger_type, lit_str, ctx_str],
		"raw_full": plan_str
	})

func _parse_plan_step(step_str: String) -> Dictionary:
	if step_str.begins_with(".send("):
		var inner = step_str.substr(6, step_str.length() - 7).strip_edges()
		var args = _split_top_level_args(inner)
		var rec = args[0] if args.size() > 0 else ""
		var perf = args[1] if args.size() > 1 else "tell"
		var content_str = args[2] if args.size() > 2 else "ping"
		var content_lit = _parse_literal_string(content_str)
		return {
			"type": "fipa_send",
			"receiver": rec,
			"performative": perf,
			"functor": content_lit["functor"],
			"args": content_lit["args"],
			"raw": step_str
		}
	elif step_str.begins_with("!"):
		var lit = _parse_literal_string(step_str.substr(1).strip_edges())
		return {"type": "subgoal", "functor": lit["functor"], "args": lit["args"], "raw": step_str}
	elif step_str.begins_with("+"):
		var lit = _parse_literal_string(step_str.substr(1).strip_edges())
		return {"type": "add_belief", "functor": lit["functor"], "args": lit["args"], "raw": step_str}
	elif step_str.begins_with("-"):
		var lit = _parse_literal_string(step_str.substr(1).strip_edges())
		return {"type": "remove_belief", "functor": lit["functor"], "args": lit["args"], "raw": step_str}
	else:
		var lit = _parse_literal_string(step_str)
		return {"type": "env_action", "functor": lit["functor"], "args": lit["args"], "raw": step_str}

func _parse_literal_string(s: String) -> Dictionary:
	var clean = s.strip_edges()
	var p_open = clean.find("(")
	var p_close = clean.rfind(")")
	if p_open == -1 or p_close == -1 or p_close < p_open:
		return {"functor": clean, "args": []}
	var func_name = clean.substr(0, p_open).strip_edges()
	var inside = clean.substr(p_open + 1, p_close - p_open - 1).strip_edges()
	var args = _split_top_level_args(inside)
	return {"functor": func_name, "args": args}

func _split_top_level_args(s: String) -> Array:
	var res: Array = []
	if s.is_empty():
		return res
	var depth = 0
	var cur = ""
	for i in range(s.length()):
		var ch = s[i]
		if ch == "(" or ch == "[":
			depth += 1
			cur += ch
		elif ch == ")" or ch == "]":
			depth -= 1
			cur += ch
		elif ch == "," and depth == 0:
			res.append(cur.strip_edges())
			cur = ""
		else:
			cur += ch
	if not cur.strip_edges().is_empty():
		res.append(cur.strip_edges())
	return res

# ==============================================================================
# 2. OPERAZIONI SULLA BELIEF BASE (B), EVENTI (E) E MESSAGGI FIPA-ACL
# ==============================================================================
func _has_reactive_plan(trigger_type: String, functor: String) -> bool:
	for p in plans_library:
		if p["trigger_type"] == trigger_type and p["functor"] == functor:
			return true
	return false

func add_belief(functor: String, args: Array, source: String = "percept", emit_evt: bool = true):
	var clean_args: Array = []
	for a in args:
		clean_args.append(str(a))
	# Evita duplicati identici nella BeliefBase
	var already_present := false
	for b in belief_base:
		if b["functor"] == functor and b["args"] == clean_args:
			b["source"] = source
			b["text"] = _format_literal(functor, clean_args, source)
			already_present = true
			break
	if not already_present:
		var entry = {
			"functor": functor,
			"args": clean_args,
			"source": source,
			"text": _format_literal(functor, clean_args, source)
		}
		belief_base.append(entry)
	_evaluate_all_horn_rules()
	var formatted_txt = _format_literal(functor, clean_args, source)
	if emit_evt:
		bdi_trace_event.emit(agent_id, "BELIEF+", "Aggiunta credenza: +" + formatted_txt)
		if _has_reactive_plan("+", functor):
			post_event("+", functor, clean_args, source)
	state_updated.emit(self)

func remove_belief(functor: String, args: Array, emit_evt: bool = true):
	var clean_args: Array = []
	for a in args:
		clean_args.append(str(a))
	for i in range(belief_base.size() - 1, -1, -1):
		var b = belief_base[i]
		if b["functor"] == functor and (clean_args.is_empty() or b["args"] == clean_args):
			var removed_txt = b["text"]
			belief_base.remove_at(i)
			if emit_evt:
				bdi_trace_event.emit(agent_id, "BELIEF-", "Rimossa credenza: -" + removed_txt)
				if _has_reactive_plan("-", functor):
					post_event("-", functor, clean_args, "percept")
	_evaluate_all_horn_rules()
	state_updated.emit(self)

func has_belief(functor: String, args: Array = []) -> bool:
	var mgu = {}
	return _query_belief_or_rule(functor, args, mgu)

func is_rule_true(head_functor: String, query_args: Array = []) -> bool:
	var clean_args: Array = []
	for a in query_args:
		clean_args.append(str(a))
	for rule in horn_rules:
		if rule["head_functor"] == head_functor:
			if clean_args.is_empty():
				return bool(rule["is_true"])
			var test_mgu = {}
			if _unify_args(rule["head_args"], clean_args, test_mgu):
				return _evaluate_conditions_list(rule["conditions"], test_mgu)
	return false

func post_event(trigger: String, functor: String, args: Array = [], source: String = "self", high_priority: bool = false):
	var clean_args: Array = []
	for a in args:
		clean_args.append(str(a))
	var txt = "%s%s" % [trigger, _format_literal(functor, clean_args, source)]
	var ev_entry = {
		"trigger": trigger,
		"functor": functor,
		"args": clean_args,
		"source": source,
		"text": txt
	}
	if high_priority:
		event_queue.push_front(ev_entry)
	else:
		event_queue.append(ev_entry)
	if trigger != "+" and trigger != "-":
		bdi_trace_event.emit(agent_id, "EVENT", "Nuovo evento in coda (E): " + txt)
	state_updated.emit(self)

func receive_fipa_message(sender: String, performative: String, functor: String, args: Array):
	var clean_args: Array = []
	for a in args:
		clean_args.append(str(a))
	var txt = "msg(%s, %s, %s)" % [sender, performative, _format_literal(functor, clean_args, "")]
	mailbox.append({
		"sender": sender,
		"performative": performative,
		"functor": functor,
		"args": clean_args,
		"text": txt
	})
	bdi_trace_event.emit(agent_id, "FIPA-IN", "Ricevuto FIPA [%s] da %s: %s" % [performative.to_upper(), sender, _format_literal(functor, clean_args, "")])
	state_updated.emit(self)

func send_fipa_message(receiver_id: String, performative: String, functor: String, args: Array):
	var clean_args: Array = []
	for a in args:
		clean_args.append(str(a))
	var content_txt = _format_literal(functor, clean_args, "")
	bdi_trace_event.emit(agent_id, "FIPA-OUT", ".send(%s, %s, %s)" % [receiver_id, performative, content_txt])
	fipa_message_sent.emit(agent_id, receiver_id, performative, content_txt)
	if directory.has(receiver_id):
		var target: BDIUniversalAgent = directory[receiver_id]
		target.receive_fipa_message(agent_id, performative, functor, clean_args)

# ==============================================================================
# 3. MOTORE DI UNIFICAZIONE (UNION-FIND MGU) E RISOLUZIONE SLD + NAF
# ==============================================================================
func _is_variable(token: String) -> bool:
	if token.is_empty():
		return false
	var first = token[0]
	return (first >= "A" and first <= "Z") or first == "_"

func _resolve_term(token: String, mgu: Dictionary) -> String:
	var cur = token.strip_edges()
	var guard = 0
	while mgu.has(cur) and guard < 16:
		cur = str(mgu[cur])
		guard += 1
	return cur

func _unify_args(pattern_args: Array, concrete_args: Array, mgu: Dictionary) -> bool:
	if pattern_args.size() != concrete_args.size():
		return false
	var temp_mgu = mgu.duplicate()
	for i in range(pattern_args.size()):
		var p = _resolve_term(str(pattern_args[i]), temp_mgu)
		var c = _resolve_term(str(concrete_args[i]), temp_mgu)
		if p == "_" or c == "_":
			continue
		if _is_variable(p):
			temp_mgu[p] = c
		elif _is_variable(c):
			temp_mgu[c] = p
		elif p != c:
			return false
	for k in temp_mgu.keys():
		mgu[k] = temp_mgu[k]
	return true

func _query_belief_or_rule(functor: String, query_args: Array, mgu: Dictionary) -> bool:
	if functor == "true":
		return true
	# 1. Cerca nei fatti ground della BeliefBase
	for b in belief_base:
		if b["functor"] == functor:
			var local_mgu = mgu.duplicate()
			if _unify_args(query_args, b["args"], local_mgu):
				for k in local_mgu.keys():
					mgu[k] = local_mgu[k]
				return true
	# 2. Cerca tramite Risoluzione SLD sulle Regole di Horn
	for rule in horn_rules:
		if rule["head_functor"] == functor:
			var rule_mgu = mgu.duplicate()
			if _unify_args(rule["head_args"], query_args, rule_mgu):
				if _evaluate_conditions_list(rule["conditions"], rule_mgu):
					for k in rule_mgu.keys():
						mgu[k] = rule_mgu[k]
					return true
	return false

func _evaluate_conditions_list(conditions: Array, mgu: Dictionary) -> bool:
	for c in conditions:
		var resolved_args: Array = []
		for a in c["args"]:
			resolved_args.append(_resolve_term(str(a), mgu))
		var sub_mgu = mgu.duplicate()
		var ok = _query_belief_or_rule(c["functor"], resolved_args, sub_mgu)
		if c["negated"]:
			# Negation-as-Failure (NAF): ha successo se e solo se la prova fallisce
			if ok:
				return false
		else:
			if not ok:
				return false
			for k in sub_mgu.keys():
				mgu[k] = sub_mgu[k]
	return true

func _evaluate_context_string(ctx_str: String, mgu: Dictionary) -> bool:
	var trimmed = ctx_str.strip_edges()
	if trimmed == "true" or trimmed.is_empty():
		last_sld_trace = "Context 'true' -> VERO"
		return true
	var parts = trimmed.split("&")
	var conds: Array = []
	for p in parts:
		var pt = p.strip_edges()
		var is_neg = false
		if pt.begins_with("not "):
			is_neg = true
			pt = pt.substr(4).strip_edges()
		var lit = _parse_literal_string(pt)
		conds.append({"negated": is_neg, "functor": lit["functor"], "args": lit["args"]})
	var res = _evaluate_conditions_list(conds, mgu)
	last_sld_trace = "SLD Query [%s] -> %s (MGU: %s)" % [trimmed, "VERO" if res else "FALSO", _format_mgu(mgu)]
	return res

func _evaluate_all_horn_rules():
	for rule in horn_rules:
		var test_mgu = {}
		rule["is_true"] = _evaluate_conditions_list(rule["conditions"], test_mgu)
		rule["last_mgu"] = test_mgu

# ==============================================================================
# 4. CICLO DI RAGIONAMENTO BDI A 10 STEP (AUTO & STEP-BY-STEP DEBUGGING)
# ==============================================================================
func run_reasoning_cycle() -> float:
	var t0 = Time.get_ticks_usec()
	total_cycles += 1

	# FASE 1: Consumo Mailbox FIPA-ACL (BRF Comunicativa)
	if not mailbox.is_empty():
		var msg = mailbox.pop_front()
		current_bdi_phase = "Fase 1: Ricezione FIPA-ACL (%s)" % msg["performative"]
		if msg["performative"] == "tell":
			add_belief(msg["functor"], msg["args"], msg["sender"], true)
		elif msg["performative"] == "untell":
			remove_belief(msg["functor"], msg["args"], true)
		elif msg["performative"] == "achieve":
			post_event("+!", msg["functor"], msg["args"], msg["sender"])

	# FASE 2-6: Selezione Evento (S_E), Unificazione Trigger (T_r), SLD Context (T_c), Scelta Piano (S_O)
	if not event_queue.is_empty():
		var ev = event_queue.pop_front()
		current_bdi_phase = "Fase 2-6: Deliberazione su " + ev["text"]
		_deliberate_on_event(ev)

	# FASE 7-10: Scheduling Intenzioni (S_I) ed Esecuzione Step (Macchina a Stati)
	if not intentions.is_empty():
		_execute_active_intention_step()
	elif event_queue.is_empty() and mailbox.is_empty():
		current_bdi_phase = "IDLE (Nessun evento o intenzione attiva)"
		active_plan_line = -1

	_evaluate_all_horn_rules()
	var t1 = Time.get_ticks_usec()
	last_cycle_usec = max(0.08, float(t1 - t0))
	state_updated.emit(self)
	return last_cycle_usec

func _deliberate_on_event(ev: Dictionary):
	for plan in plans_library:
		if plan["trigger_type"] != ev["trigger"] or plan["functor"] != ev["functor"]:
			continue
		var mgu = {}
		if not _unify_args(plan["args"], ev["args"], mgu):
			continue
		last_unification_trace = "Trigger %s%s unificato con %s -> MGU %s" % [
			plan["trigger_type"], _format_literal(plan["functor"], plan["args"], ""),
			ev["text"], _format_mgu(mgu)
		]
		if _evaluate_context_string(plan["context_text"], mgu):
			active_plan_line = plan["line_num"]
			var new_inten = {
				"plan_id": plan["id"],
				"trigger_type": ev["trigger"],
				"trigger_functor": ev["functor"],
				"trigger_args": ev["args"],
				"trigger_text": ev["text"],
				"current_step": 0,
				"steps": plan["steps"].duplicate(true),
				"mgu": mgu,
				"status": "RUNNING",
				"line_num": plan["line_num"],
				"raw_header": plan["raw_header"],
				"waiting_action": ""
			}
			intentions.push_front(new_inten)
			bdi_trace_event.emit(agent_id, "PLAN", "Attivato %s per %s | MGU %s" % [plan["id"], ev["text"], _format_mgu(mgu)])
			return

func _execute_active_intention_step():
	var inten = intentions[0]
	active_plan_line = inten["line_num"]

	# Se l'intenzione è sospesa su un BDIActionHandle (animazione 2D in corso), attende
	if inten["status"] == "WAITING_HANDLE":
		current_bdi_phase = "Fase 8: WAITING BDIActionHandle (%s)" % inten["waiting_action"]
		return

	if inten["current_step"] >= inten["steps"].size():
		bdi_trace_event.emit(agent_id, "INTENTION", "Completata intenzione %s (%s)" % [inten["plan_id"], inten["trigger_text"]])
		intentions.pop_front()
		if intentions.is_empty():
			active_plan_line = -1
		return

	var step = inten["steps"][inten["current_step"]]
	var mgu: Dictionary = inten["mgu"]
	var resolved_args: Array = []
	for a in step["args"]:
		resolved_args.append(_resolve_term(str(a), mgu))

	current_bdi_phase = "Fase 8: Step %d -> %s" % [inten["current_step"], step["raw"]]

	match step["type"]:
		"add_belief":
			add_belief(step["functor"], resolved_args, "self", true)
			inten["current_step"] += 1
		"remove_belief":
			remove_belief(step["functor"], resolved_args, true)
			inten["current_step"] += 1
		"subgoal":
			inten["current_step"] += 1
			post_event("+!", step["functor"], resolved_args, "self", true)
		"fipa_send":
			var rec = _resolve_term(step["receiver"], mgu)
			var perf = _resolve_term(step["performative"], mgu)
			send_fipa_message(rec, perf, step["functor"], resolved_args)
			inten["current_step"] += 1
		"env_action":
			var act_str = _format_literal(step["functor"], resolved_args, "")
			inten["status"] = "WAITING_HANDLE"
			inten["waiting_action"] = act_str
			last_env_action_trace = "BDIActionHandle ATTIVO: %s [WAITING]" % act_str
			bdi_trace_event.emit(agent_id, "ACTION", "Emissione environment_action: %s (Intenzione Sospesa)" % act_str)
			environment_action_requested.emit(self, step["functor"], resolved_args)

# Corrisponde a BDIActionHandle.complete() in C++
func complete_current_action():
	if intentions.is_empty():
		return
	var inten = intentions[0]
	if inten["status"] == "WAITING_HANDLE":
		var done_act = inten["waiting_action"]
		inten["status"] = "RUNNING"
		inten["waiting_action"] = ""
		inten["current_step"] += 1
		last_env_action_trace = "BDIActionHandle.complete() -> %s [OK]" % done_act
		bdi_trace_event.emit(agent_id, "HANDLE_OK", "BDIActionHandle.complete() ricevuto per %s" % done_act)
		state_updated.emit(self)

# Corrisponde a BDIActionHandle.fail() in C++ -> Scatena Goal Deletion (-!goal)!
func fail_current_action(reason: String = "Ostacolo / Sabotaggio"):
	if intentions.is_empty():
		return
	var failed_inten = intentions.pop_front()
	var failed_act = failed_inten.get("waiting_action", "azione")
	last_env_action_trace = "BDIActionHandle.fail(%s) -> Generato -!%s" % [reason, failed_inten["trigger_functor"]]
	bdi_trace_event.emit(agent_id, "HANDLE_FAIL", "FALLIMENTO AZIONE (%s)! Generazione evento di recovery -!%s" % [
		reason, _format_literal(failed_inten["trigger_functor"], failed_inten["trigger_args"], "")
	])
	if failed_inten["trigger_type"] == "+!":
		post_event("-!", failed_inten["trigger_functor"], failed_inten["trigger_args"], "self")
	state_updated.emit(self)

# ==============================================================================
# 5. FORMATTAZIONE E RIEPILOGO PER L'ISPETTORE WHITE-BOX
# ==============================================================================
func _format_literal(functor: String, args: Array, source: String) -> String:
	var s = functor
	if not args.is_empty():
		s += "(" + ", ".join(PackedStringArray(args)) + ")"
	if not source.is_empty():
		s += "[source(%s)]" % source
	return s

func _format_mgu(mgu: Dictionary) -> String:
	if mgu.is_empty():
		return "{}"
	var pairs: Array[String] = []
	for k in mgu.keys():
		pairs.append("%s = %s" % [k, str(mgu[k])])
	return "{ " + ", ".join(PackedStringArray(pairs)) + " }"

func get_beliefs_strings() -> Array[String]:
	var out: Array[String] = []
	for b in belief_base:
		out.append(b["text"])
	return out

func get_events_strings() -> Array[String]:
	var out: Array[String] = []
	for e in event_queue:
		out.append(e["text"])
	return out

func get_intentions_strings() -> Array[String]:
	var out: Array[String] = []
	for inten in intentions:
		var step_info = "Fine"
		if inten["current_step"] < inten["steps"].size():
			step_info = "step %d/%d: %s" % [
				inten["current_step"] + 1,
				inten["steps"].size(),
				inten["steps"][inten["current_step"]]["raw"]
			]
		out.append("%s | %s | MGU %s | [%s] (%s)" % [
			inten["plan_id"],
			inten["trigger_text"],
			_format_mgu(inten["mgu"]),
			inten["status"],
			step_info
		])
	return out


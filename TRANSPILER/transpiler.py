"""
@file transpiler.py
@brief Pipeline AgentSpeak (.asl) → codice C++ via Lark + Jinja2.
"""

import os
import sys

from jinja2 import Template
from lark import Lark, Transformer

from cpp_template import cpp_main_template, cpp_plan_template_logic
from grammar import agentspeak_grammar


# ── AST Transformer ──────────────────────────────────────────────────────────

class AgentSpeakToData(Transformer):
    """
    @class AgentSpeakToData
    @brief Converte l'albero sintattico (AST) generato da Lark in dizionari Python tipizzati.
    
    Questa classe estende `lark.Transformer` e viene usata per processare i nodi
    del parse tree e trasformarli in una struttura dati più semplice.
    """

    # Token di base
    
    def __init__(self):
        super().__init__()
        self.anon_counter = 0

    """
     @brief Trasforma un nodo functor nel suo valore stringa.
     @param m Gli elementi del nodo.
     @return Il nome del funtore come stringa.
     """
    def functor(self, m):       return str(m[0])
    
    """
     @brief Trasforma un nodo variabile in un dizionario tipizzato.
     @param m Gli elementi del nodo.
     @return Un dizionario che rappresenta una variabile.
     """
    def var(self, m):
        name = str(m[0])
        if name == "_":
            self.anon_counter += 1
            name = f"__anon_{self.anon_counter}"
        return {"type": "variable", "name": name}
    
    """
    @brief Trasforma una costante stringa rimuovendo le virgolette.
    @param m Gli elementi del nodo.
    @return Un dizionario che rappresenta la stringa.
    """
    def string_const(self, m):  return {"type": "string", "value": str(m[0]).strip('"')}
    
    """
    @brief Trasforma un nodo numero in un valore float.
    @param m Gli elementi del nodo.
    @return Un dizionario che rappresenta il numero.
    """
    def num_const(self, m):     return {"type": "number", "value": float(m[0])}

    # Letterali e annotazioni
    def annotations(self, m):   return list(m)

    def literal(self, m):
        functor, args, annots = m[0], [], []
        for item in m[1:]:
            if isinstance(item, list):
                annots = item
            elif isinstance(item, dict):
                args.append(item)
            elif item is not None:
                args.append({"type": "literal", "functor": str(item), "args": [], "annotations": []})
        return {"type": "literal", "functor": functor, "args": args, "annotations": annots}

    def trigger(self, m):
        return {"type": "trigger", "trigger_type": str(m[0]), **m[1]}

    def belief_check(self, m):
        return {"type": "belief_check", **m[0]}

    # Logica di contesto
    def logical_or(self, m):   return {"type": "logical_or",   "left": m[0], "right": m[1]}
    def logical_and(self, m):  return {"type": "logical_and",  "left": m[0], "right": m[1]}
    def logical_not(self, m):  return {"type": "logical_not",  "expr": m[0]}
    def comparison(self, m):   return {"type": "comparison",   "left": m[0], "op": str(m[1]), "right": m[2]}
    def context(self, m):      return m[0]
    def true_context(self, m): return {"type": "true"}

    # Goal e azioni
    def achievement_goal(self, m):
        return {"type": "achievement_goal", "functor": m[0], "args": [x for x in m[1:] if x is not None]}

    def parallel_goal(self, m):
        return {"type": "parallel_goal", "functor": m[0], "args": [x for x in m[1:] if x is not None]}

    def test_goal(self, m):
        return {"type": "test_goal", "functor": m[0], "args": [x for x in m[1:] if x is not None]}

    def mental_update(self, m):
        return {"type": "mental_update", "op": str(m[0]), "functor": m[1], "args": [x for x in m[2:] if x is not None]}

    def internal_action(self, m):
        return {"type": "internal_action", "functor": m[0], "args": [x for x in m[1:] if x is not None]}

    def external_action(self, m):
        return {"type": "external_action", "functor": m[0], "args": [x for x in m[1:] if x is not None]}

    # Liste
    def list_contents(self, m):
        return list(m)

    def list_expr(self, m):
        contents = m[0] if m else []
        if contents is None:
            contents = []
        elif not isinstance(contents, list):
            contents = [contents]
        return {"type": "list", "elements": contents}

    def list_head_tail(self, m):
        return {"type": "list_head_tail", "head": m[0], "tail": m[1]}

    # Aritmetica
    def arith_add(self, m): return {"type": "arith_add", "left": m[0], "right": m[1]}
    def arith_sub(self, m): return {"type": "arith_sub", "left": m[0], "right": m[1]}
    def arith_mul(self, m): return {"type": "arith_mul", "left": m[0], "right": m[1]}
    def arith_div(self, m): return {"type": "arith_div", "left": m[0], "right": m[1]}
    def arith_neg(self, m): return {"type": "arith_neg", "operand": m[0]}

    # Struttura
    def body(self, m):   return list(m)
    def plan(self, m):   return {"type": "plan", "trigger": m[0], "context": m[1], "body": m[2]}
    def belief(self, m): res = m[0]; res["type"] = "belief"; return res
    def source(self, m): return m


# ── Post-processing AST ──────────────────────────────────────────────────────

def normalize_logic_expr(expr):
    """
    @brief Converte i letterali usati come condizioni booleane in controlli espliciti sulle credenze (`belief_check`).
    @param expr L'espressione logica da normalizzare.
    @return L'espressione logica normalizzata.
    """
    if not isinstance(expr, dict):
        return expr

    t = expr.get("type")
    if t == "literal":
        return {"type": "belief_check", **{k: v for k, v in expr.items() if k != "type"}}
    if t in ("logical_and", "logical_or"):
        expr["left"]  = normalize_logic_expr(expr["left"])
        expr["right"] = normalize_logic_expr(expr["right"])
    elif t == "logical_not":
        expr["expr"] = normalize_logic_expr(expr["expr"])
    return expr


def link_logic_nodes(expr, parent_and=None):
    """
    @brief Aggiunge il riferimento al nodo padre per gestire correttamente il backtracking.
    @param expr L'espressione logica corrente.
    @param parent_and Riferimento al nodo `logical_and` padre, se presente.
    """
    if not isinstance(expr, dict):
        return

    expr["_parent_and"] = parent_and

    if expr["type"] == "logical_and":
        link_logic_nodes(expr["left"],  expr)
        link_logic_nodes(expr["right"], parent_and)
    elif expr["type"] == "logical_or":
        link_logic_nodes(expr["left"],  None)
        link_logic_nodes(expr["right"], None)
    elif expr["type"] == "logical_not":
        link_logic_nodes(expr["expr"], None)


# ── Compilazione ───────────────────────────────────────────────────────────────

def compile_mas(file_paths, output_dir="generated_cpp_file"):
    """
    @brief Compila i file sorgenti AgentSpeak in codice C++.
    @param file_paths Lista dei percorsi dei file `.asl` da compilare.
    @param output_dir Cartella di destinazione per i file C++ generati.
    """
    parser      = Lark(agentspeak_grammar, parser="lalr")
    transformer = AgentSpeakToData()
    agents      = []

    for path in file_paths:
        if not os.path.exists(path):
            print(f"[ERROR] File non trovato: {path}")
            continue

        agent_name = os.path.splitext(os.path.basename(path))[0]
        with open(path, "r", encoding="utf-8") as f:
            asl_code = f.read()

        extracted = transformer.transform(parser.parse(asl_code))

        for node in extracted:
            if node["type"] == "plan" and node["context"]["type"] != "true":
                node["context"] = normalize_logic_expr(node["context"])
                link_logic_nodes(node["context"])

        agents.append({
            "name":    agent_name,
            "plans":   [d for d in extracted if d["type"] == "plan"],
            "beliefs": [d for d in extracted if d["type"] == "belief"],
        })

    os.makedirs(output_dir, exist_ok=True)

    plan_tpl = Template(cpp_plan_template_logic)

    with open(os.path.join(output_dir, "generated_agent_plans.cpp"), "w", encoding="utf-8") as f:
        f.write('/**\n * @file generated_agent_plans.cpp\n * @brief Piani degli agenti generati automaticamente dal transpiler.\n * \n * Questo file è generato automaticamente. Modificarlo manualmente\n * potrebbe comportare la perdita delle modifiche.\n */\n')
        f.write('#include <iostream>\n#include "../CPP_LIB/bdi_core.hpp"\n\n')
        for agent in agents:
            for i, plan in enumerate(agent["plans"]):
                f.write(plan_tpl.render(plan_id=f"{agent['name']}_{i}", data=plan))
                f.write("\n\n")

    with open(os.path.join(output_dir, "main.cpp"), "w", encoding="utf-8") as f:
        f.write(Template(cpp_main_template).render(agents=agents))

    print(f"[TRANSPILER] Generazione completata in '{output_dir}' ({len(agents)} agenti).")


if __name__ == "__main__":
    if len(sys.argv) < 2:
        print("Utilizzo: python3 transpiler.py <file1.asl> [file2.asl ...]")
    else:
        compile_mas(sys.argv[1:])

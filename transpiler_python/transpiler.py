"""
@file transpiler.py
@brief Il cuore del transpiler: trasforma l'ASL in codice C++.

Questo modulo si occupa di analizzare i file sorgente AgentSpeak (.asl),
trasformarli in un albero sintattico (AST) e infine generare il codice C++
corrispondente utilizzando dei template Jinja2.
"""

from lark import Lark, Transformer
from jinja2 import Template
import sys
import os
from grammar import agentspeak_grammar
from cpp_template import cpp_plan_template_logic, cpp_main_template


class AgentSpeakToData(Transformer):
    """
    @class AgentSpeakToData
    @brief Trasformatore Lark che converte i nodi dell'AST in dizionari Python.
    
    Ogni metodo corrisponde a una regola della grammatica definita in grammar.py.
    """
    def functor(self, matches): return str(matches[0])
    def var(self, matches): return {"type": "variable", "name": str(matches[0])}
    def string_const(self, matches): return {"type": "string", "value": str(matches[0]).strip('"')}
    def num_const(self, matches): return {"type": "number", "value": float(matches[0])}
    
    def annotations(self, matches):
        return list(matches)

    def literal(self, matches):
        """ Trasforma un letterale in un dizionario strutturato con argomenti e annotazioni. """
        functor = matches[0]
        args = []
        annots = []
        for m in matches[1:]:
            if isinstance(m, list): # matches annotations rule
                annots = m
            elif m is not None:
                args.append(m)
        return {"functor": functor, "args": args, "annotations": annots}

    def trigger(self, matches):
        return {"type": str(matches[0]), **matches[1]}
        
    def belief_check(self, matches):
        return {"type": "belief_check", **matches[0]}

    def logical_or(self, matches): return {"type": "logical_or", "left": matches[0], "right": matches[1]}
    def logical_and(self, matches): return {"type": "logical_and", "left": matches[0], "right": matches[1]}
    def logical_not(self, matches): return {"type": "logical_not", "expr": matches[0]}
    def comparison(self, matches): return {"type": "comparison", "left": matches[0], "op": str(matches[1]), "right": matches[2]}

    def context(self, matches): return matches[0]

    def true_context(self, matches): return {"type": "true"}
    
    def achievement_goal(self, matches):
        return {"type": "achievement_goal", "functor": matches[0], "args": [m for m in matches[1:] if m is not None]}
    def test_goal(self, matches):
        return {"type": "test_goal", "functor": matches[0], "args": [m for m in matches[1:] if m is not None]}
    def mental_update(self, matches):
        return {"type": "mental_update", "op": str(matches[0]), "functor": matches[1], "args": [m for m in matches[2:] if m is not None]}

    def internal_action(self, matches):
        return {"type": "internal_action", "functor": matches[0], "args": [m for m in matches[1:] if m is not None]}
    def external_action(self, matches):
        return {"type": "external_action", "functor": matches[0], "args": [m for m in matches[1:] if m is not None]}
    
    def body(self, matches): return list(matches)
    def plan(self, matches): return {"trigger": matches[0], "context": matches[1], "body": matches[2]}
    def belief(self, matches): return {"type": "belief", **matches[0]}
    def source(self, matches): return matches


def link_logic_nodes(expr, parent_and=None):
    """
    @brief Collega i nodi logici di una congiunzione per la generazione di codice.
    
    Questa funzione attraversa l'albero sintattico del contesto per impostare
    i riferimenti ai nodi successivi, necessari al template C++ per implementare
    correttamente il backtracking durante l'esecuzione del piano.
    """
    if not isinstance(expr, dict): return
    expr["_parent_and"] = parent_and
    if expr["type"] == "logical_and":
        link_logic_nodes(expr["left"], expr)
        link_logic_nodes(expr["right"], parent_and)
    elif expr["type"] == "logical_or":
        link_logic_nodes(expr["left"], None)
        link_logic_nodes(expr["right"], None)
    elif expr["type"] == "logical_not":
        link_logic_nodes(expr["expr"], None)

def compile_mas(file_paths):
    """
    @brief Compila un sistema multi-agente partendo da una lista di file ASL.
    
    @param file_paths Lista di percorsi ai file .asl degli agenti.
    Genera i file:
    - generated_agent_plans.cpp: Contenente le classi dei piani.
    - main.cpp: Il punto di ingresso della simulazione.
    """
    parser = Lark(agentspeak_grammar, parser='lalr')
    transformer = AgentSpeakToData()
    
    all_agents_info = []
    
    for path in file_paths:
        if not os.path.exists(path):
            print(f"[ERROR] File non trovato: {path}")
            continue
            
        agent_name = os.path.splitext(os.path.basename(path))[0]
        with open(path, "r") as f:
            asl_code = f.read()
            
        extracted_data = transformer.transform(parser.parse(asl_code))
        
        # Colleghiamo i nodi logici in ogni piano
        for d in extracted_data:
            if d["type"] != "belief" and d["context"]["type"] != "true":
                link_logic_nodes(d["context"])
                
        plans = [d for d in extracted_data if d["type"] != "belief"]
        beliefs = [d for d in extracted_data if d["type"] == "belief"]

        
        all_agents_info.append({
            "name": agent_name,
            "plans": plans,
            "beliefs": beliefs
        })
    
    # Generazione dei Piani
    with open("generated_agent_plans.cpp", "w") as f:
        f.write("// --- CODICE GENERATO AUTOMATICAMENTE ---\n")
        f.write("#include <iostream>\n")
        f.write("#include \"cppLibrary/bdi_core.hpp\"\n\n")
        
        t_plan = Template(cpp_plan_template_logic)
        for agent in all_agents_info:
            for i, p in enumerate(agent["plans"]):
                f.write(t_plan.render(plan_id=f"{agent['name']}_{i}", data=p) + "\n\n")
            
    # Generazione del Main
    with open("main.cpp", "w") as f:
        f.write(Template(cpp_main_template).render(agents=all_agents_info))
    
    print(f"[TRANSPILER] Generazione completata per {len(all_agents_info)} agenti.")

if __name__ == "__main__":
    if len(sys.argv) < 2:
        print("Utilizzo: python3 transpiler.py <file1.asl> <file2.asl> ...")
    else:
        compile_mas(sys.argv[1:])




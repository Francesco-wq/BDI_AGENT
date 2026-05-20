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

# importazione di grammatica per il linguaggio AgentSpeak 
# e dei vari template per il codice C++ che verranno prodotti
from grammar import agentspeak_grammar
from cpp_template import cpp_plan_template_logic, cpp_main_template


class AgentSpeakToData(Transformer):
    """
    @class AgentSpeakToData
    @brief Trasformatore Lark che converte i nodi dell'albero grammaticale in dizionari Python.
    
    Quando lark legge il codice, crea un albero. 
    Questa classe converte i vari elementi che compongono il codice AgentSpeak (es. variabili, numeri) 
    in dizionari Python per renderli facilmente manipolabili.
    """
    
    # il matches contiene tutte le cose che la grammatica ha riconosciuto 
    # la posizione degli elementi nel matches e già definita all'interno 
    # della grammatica stessa per questo non è necessario specificarla
    def functor(self, matches): return str(matches[0])
    def var(self, matches): return {"type": "variable", "name": str(matches[0])}
    def string_const(self, matches): return {"type": "string", "value": str(matches[0]).strip('"')}
    def num_const(self, matches): return {"type": "number", "value": float(matches[0])}
    
    def annotations(self, matches):
        return list(matches)

    def literal(self, matches):
        """
        Trasforma un letterale (es. `predicato(arg1)[annotazione]`) in un dizionario.
        Un letterale è come un'affermazione. 
        Un letterale è composto da: 
        --> functor: il nome del letterale
        --> args: gli argomenti tra parentesi
        --> annotations: note aggiuntive opzionali tra parentesi quadre
        """
        functor = matches[0] 
        args = []            
        annots = []          
        
        # ciclo che scorre tutti gli argomenti e li mette nelle liste giuste
        # non viene preso in considerazione l'indice 0 in quanto lì viene salvato
        # il funtore del letterale
        for m in matches[1:]:

            # controlla di che tipo di elemento si tratta e se l'elemento 
            # in questione è una lista viene salvato in annot, se è un dizionario
            # viene salvato in args, se è diverso da none viene salvato in args
            if isinstance(m, list): 
                annots = m 
            elif isinstance(m, dict):
                args.append(m) 
            elif m is not None:
                args.append({"type": "literal", "functor": str(m), "args": [], "annotations": []})
        
        return {"type": "literal", "functor": functor, "args": args, "annotations": annots}

    def trigger(self, matches):
        return {"type": "trigger", "trigger_type": str(matches[0]), **matches[1]}
        
    def belief_check(self, matches):
        return {"type": "belief_check", **matches[0]}

    # Operazioni logiche di base (E, O, NON)
    def logical_or(self, matches): return {"type": "logical_or", "left": matches[0], "right": matches[1]}
    def logical_and(self, matches): return {"type": "logical_and", "left": matches[0], "right": matches[1]}
    def logical_not(self, matches): return {"type": "logical_not", "expr": matches[0]}
    def comparison(self, matches): return {"type": "comparison", "left": matches[0], "op": str(matches[1]), "right": matches[2]}

    def context(self, matches): return matches[0]

    def true_context(self, matches): return {"type": "true"}
    
    # I vari tipi di obiettivi (goal)
    def achievement_goal(self, matches):
        return {"type": "achievement_goal", "functor": matches[0], "args": [m for m in matches[1:] if m is not None]}
    def parallel_goal(self, matches):
        return {"type": "parallel_goal", "functor": matches[0], "args": [m for m in matches[1:] if m is not None]}
    def test_goal(self, matches):
        return {"type": "test_goal", "functor": matches[0], "args": [m for m in matches[1:] if m is not None]}
    def mental_update(self, matches):
        return {"type": "mental_update", "op": str(matches[0]), "functor": matches[1], "args": [m for m in matches[2:] if m is not None]}

    def list_expr(self, matches):
        return {"type": "list", "elements": matches[0] if matches else []}
    def list_head_tail(self, matches):
        return {"type": "list_head_tail", "head": matches[0], "tail": matches[1]}

    # viene preso il "funtore" che in realtà è 
    # il nome dell'azione che verrà eseguita
    def internal_action(self, matches):
        return {"type": "internal_action", "functor": matches[0], "args": [m for m in matches[1:] if m is not None]}
    def external_action(self, matches):
        return {"type": "external_action", "functor": matches[0], "args": [m for m in matches[1:] if m is not None]}
    
    def body(self, matches): return list(matches)
    def plan(self, matches): return {"type": "plan", "trigger": matches[0], "context": matches[1], "body": matches[2]}
    def belief(self, matches): 
        res = matches[0]
        res["type"] = "belief"
        return res
    def source(self, matches): return matches


def link_logic_nodes(expr, parent_and=None):
    """
    @brief Collega i nodi logici (E, O, NON) per dire al programma "cosa fare dopo".
    
    Nel codice C++ che genereremo, il programma dovrà valutare delle condizioni 
    logiche complesse. Questa funzione aggiunge delle "briciole di pane" (_parent_and)
    così il C++ saprà sempre qual è la prossima condizione da verificare.
    """
    if not isinstance(expr, dict): return
    
    # Salva il riferimento al nodo genitore, che rappresenta il "prossimo passo"
    expr["_parent_and"] = parent_and
    
    if expr["type"] == "logical_and":
        # Nel caso di 'A & B', dopo aver verificato A, deve passare a questo nodo (che valuterà B)
        link_logic_nodes(expr["left"], expr)
        link_logic_nodes(expr["right"], parent_and)
    elif expr["type"] == "logical_or":
        # Con O, non c'è una prosecuzione lineare come per la E
        link_logic_nodes(expr["left"], None)
        link_logic_nodes(expr["right"], None)
    elif expr["type"] == "logical_not":
        # Il NON si risolve immediatamente sul posto
        link_logic_nodes(expr["expr"], None)


def compile_mas(file_paths):
    """
    @brief Il motore principale che unisce tutto.
    Prende i vari file che vengono passati in input li trasforma 
    ed infine li converte in file C++ pronti all'uso. 
    Tutti i file C++ vengono salvati nella cartella generated_cpp_file 
    """
    # Prepara il lettore della grammatica basato su LARK
    # LARK è una libreria Python che serve per analizzare il codice sorgente e 
    # trasformarlo in una struttura dati ad albero (AST). 
    # In pratica, legge il file .asl e lo trasforma in un gigantesco dizionario Python 
    parser = Lark(agentspeak_grammar, parser='lalr')
    transformer = AgentSpeakToData()
    
    # Tutte le informazioni estratte dai file verranno salvate qui dentro
    # all_agents_info contiene le informazioni di tutti gli agenti del sistema
    all_agents_info = []
    
    # Iteriamo su ogni file (ogni agente) che abbiamo passato
    # @param path è il percorso del file (es: "robot.asl")
    # @param file_paths è una lista di percorsi di file
    for path in file_paths:
        
        # Caso in cui il file non è presente nel path
        # semplicmente stampa l'errore e passa al file successivo
        if not os.path.exists(path):
            print(f"[ERROR] File non trovato: {path}")
            continue

        # Estrae il nome del file e poi legge il 
        # contenuto del file
        agent_name = os.path.splitext(os.path.basename(path))[0]
        with open(path, "r") as f:
            asl_code = f.read()
        
        # Estrae i vari elementi dai file ASL
        # li trasforma in una struttura dati ad albero (AST). 
        # In pratica, legge il file .asl e lo trasforma in un gigantesco dizionario Python
        extracted_data = transformer.transform(parser.parse(asl_code))
        for d in extracted_data:
            if d["type"] == "plan" and d["context"]["type"] != "true":
                link_logic_nodes(d["context"])
        
        # Separiao i vari elementi estratti in 
        # "piani" "credenze" per farlo prendo come 
        # riferimento il campo "type" presente in ogni elemento estratto
        plans = [d for d in extracted_data if d["type"] == "plan"]
        beliefs = [d for d in extracted_data if d["type"] == "belief"]

        # Aggiunge le informazioni di questo agente al contenitore principale
        # le informazioni vengono aggiunte e salvate nel seguente modo 
        #  con la seguente lista di "chiavi" "valori"
        #  "name": "nome dell'agente",
        #  "plans": "lista di piani",
        #  "beliefs": "lista di credenze"
        all_agents_info.append({
            "name": agent_name,
            "plans": plans,
            "beliefs": beliefs
        })
    
    # Si definisce il nome della cartella dove verranno salvati i 
    # vari file C++
    output_dir = "generated_cpp_file"
    
    # Si crea la cartella. L'opzione 'exist_ok=True' dice a Python:
    # "Se la cartella esiste già, va bene lo stesso, non dare nessun errore"
    os.makedirs(output_dir, exist_ok=True)
    
    # Si crea il file principale dove ci saranno tutti i piani tradotti
    # Si apre un nuovo file in modalità scrittura ("w" sta per write)
    with open(os.path.join(output_dir, "generated_agent_plans.cpp"), "w") as f:
        # Si scrive l'intestazione del file C++ (le librerie di base che gli serviranno)
        f.write("#include <iostream>\n")
        f.write("#include \"../cppLibrary/bdi_core.hpp\"\n\n")
        
        # Carica il "modello" (template) per i piani
        # Un template è come un modulo cartaceo pre-stampato con degli spazi vuoti da riempire
        t_plan = Template(cpp_plan_template_logic)
        
        # Scorriamo tutti gli agenti e tutti i loro piani
        for agent in all_agents_info:
            for i, p in enumerate(agent["plans"]):
                # Il comando 'render' prende il modulo pre-stampato e lo riempie 
                # con i dati veri del nostro piano. Poi scriviamo il risultato nel file.
                f.write(t_plan.render(plan_id=f"{agent['name']}_{i}", data=p) + "\n\n")
            
    # 2. Crea un altro file (main.cpp) che serve per avviare l'intero sistema
    with open(os.path.join(output_dir, "main.cpp"), "w") as f:
        # Anche qui usiamo un modello pre-stampato per il file principale del programma C++
        # e gli passiamo la lista di tutti gli agenti (all_agents_info)
        f.write(Template(cpp_main_template).render(agents=all_agents_info))
    
    # Stampiamo un messaggio a schermo per avvisare l'utente che abbiamo finito con successo!
    print(f"[TRANSPILER] Generazione completata nella cartella '{output_dir}' per {len(all_agents_info)} agenti.")

if __name__ == "__main__":
    # sys.argv contiene le parole scritte nel terminale. 
    # Es: se scrivi "python3 transpiler.py robot.asl", 
    # sys.argv è una lista con due elementi: ["transpiler.py", "robot.asl"]
    
    if len(sys.argv) < 2:
        # Se c'è solo un elemento (cioè hai scritto solo "python3 transpiler.py"),
        # significa che l'utente ha dimenticato di specificare il file dell'agente!
        print("Utilizzo: python3 transpiler.py <file1.asl> <file2.asl> ...")
    else:
        # Se ci sono file specificati (dal secondo elemento in poi, cioè sys.argv[1:]),
        # prendili e avvia tutto il meccanismo passandoli alla funzione compile_mas!
        compile_mas(sys.argv[1:])
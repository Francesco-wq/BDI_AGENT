from lark import Lark, Transformer
from jinja2 import Template
from grammar import agentspeak_grammar
from cpp_template import cpp_plan_template, cpp_main_template


class AgentSpeakToData(Transformer):
    def functor(self, matches): return str(matches[0])
    def var(self, matches): return {"type": "variable", "name": str(matches[0])}
    def string_const(self, matches): return {"type": "string", "value": str(matches[0]).strip('"')}
    def num_const(self, matches): return {"type": "number", "value": float(matches[0])}
    def context(self, matches): return matches[0]
    def trigger(self, matches):
        return {"type": str(matches[0]), "functor": matches[1], "args": [m for m in matches[2:] if m is not None]}
    def true_context(self, matches): return {"type": "true"}
    def belief_check(self, matches):
        return {"type": "belief_check", "functor": matches[0], "args": [m for m in matches[1:] if m is not None]}
    def internal_action(self, matches):
        return {"type": "internal_action", "functor": matches[0], "args": [m for m in matches[1:] if m is not None]}
    def external_action(self, matches):
        return {"type": "external_action", "functor": matches[0], "args": [m for m in matches[1:] if m is not None]}
    def body(self, matches): return list(matches)
    def plan(self, matches): return {"trigger": matches[0], "context": matches[1], "body": matches[2]}
    def source(self, matches): return [m for m in matches if isinstance(m, dict) and "trigger" in m]

# 3. TEMPLATE C++ PER I PIANI
def compile_mas(asl_code, agent_names):
    parser = Lark(agentspeak_grammar, parser='lalr')
    extracted_plans = AgentSpeakToData().transform(parser.parse(asl_code))
    
    with open("generated_agent_plans.cpp", "w") as f:
        t = Template(cpp_plan_template)
        for i, p in enumerate(extracted_plans):
            f.write(t.render(plan_id=f"Plan_{i}", data=p) + "\n\n")
            
    with open("main.cpp", "w") as f:
        f.write(Template(cpp_main_template).render(agent_names=agent_names, plan_count=len(extracted_plans)))
    
    print("[TRANSPILER] Generazione MAS completata con successo.")

if __name__ == "__main__":
    codice_asl = '+!allarme(X, "stanza1") : alleato(X) <- .print("Pericolo"); muovi_braccio.'
    agenti = ["Agente_Alfa", "Agente_Beta"]
    compile_mas(codice_asl, agenti)

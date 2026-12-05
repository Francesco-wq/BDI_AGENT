# Architettura Software e Schemi UML del Transpiler BDI {#architecture_uml}

Questo documento descrive formalmente l'architettura software del progetto **VESNAPRO C++ / BDI_AGENT**, integrando diagrammi UML dei componenti, diagrammi delle classi, diagrammi di sequenza del ciclo di ragionamento e il modello di memoria Data-Oriented.

---

## 1. Diagramma dei Componenti: Pipeline del Transpiler

La pipeline trasforma programmi dichiarativi scritti in **AgentSpeak (.asl)** in codice nativo **C++20** ad alte prestazioni, eliminando l'interprete a runtime.

\dot
digraph TranspilerPipeline {
    rankdir=LR;
    node [shape=box, fontname="Helvetica", fontsize=10, style="filled,rounded", fillcolor="#f8f9fa", color="#343a40"];
    edge [fontname="Helvetica", fontsize=9, color="#495057"];

    subgraph cluster_input {
        label = "User Source Code";
        style = filled;
        color = "#e9ecef";
        ASL [label="AgentSpeak Source\n(*.asl)", fillcolor="#d0ebff", color="#1971c2", shape=note];
    }

    subgraph cluster_transpiler {
        label = "Transpiler Pipeline (Python)";
        style = filled;
        color = "#e9ecef";
        
        Grammar [label="Grammar.py\n(Lark CFG Grammar)", fillcolor="#fff3bf", color="#f08c00"];
        AST [label="AgentSpeakToData.py\n(AST Data Transformer)", fillcolor="#fff3bf", color="#f08c00"];
        Template [label="Cpp_template.py\n(Jinja2 Code Generator)", fillcolor="#fff3bf", color="#f08c00"];
    }

    subgraph cluster_output {
        label = "Generated Native Code (C++)";
        style = filled;
        color = "#e9ecef";
        GenPlans [label="generated_agent_plans.cpp\n(Static Plan Classes)", fillcolor="#d3f9d8", color="#2f9e44", shape=note];
        GenMain  [label="main.cpp\n(Agent Instantiation & Boot)", fillcolor="#d3f9d8", color="#2f9e44", shape=note];
    }

    subgraph cluster_runtime {
        label = "C++ Core Library (CPP_LIB)";
        style = filled;
        color = "#e9ecef";
        BDICore [label="bdi_core.hpp\n(Agent, Plan, BeliefBase,\nIntention, Term, Unify)", fillcolor="#ffc9c9", color="#e03131", shape=box3d];
    }

    ASL -> Grammar [label="Tokenize & Parse"];
    Grammar -> AST [label="Parse Tree -> AST"];
    AST -> Template [label="Intermediate Dicts"];
    Template -> GenPlans [label="Render Plans"];
    Template -> GenMain [label="Render Setup"];
    GenPlans -> BDICore [label="Implements\nbdi::Plan"];
    GenMain -> BDICore [label="Instantiates\nbdi::Agent"];
}
\enddot

---

## 2. Diagramma UML delle Classi: C++ BDI Core (`CPP_LIB/`)

Il runtime C++ è strutturato secondo il paradigma **Data-Oriented**, minimizzando le allocazioni sull'heap e garantendo navigazione ad accesso $O(1)$ mediante indici hash e vettori contigui.

\dot
digraph BDIClassDiagram {
    rankdir=BT;
    node [shape=record, fontname="Helvetica", fontsize=10, style=filled, fillcolor="#ffffff", color="#212529"];
    edge [fontname="Helvetica", fontsize=9, color="#495057", arrowhead="empty"];

    AgentContext [label="{«interface»\nbdi::AgentContext|+ get_name() : string\l+ add_belief(literal) : void\l+ remove_belief(literal) : void\l+ check_belief(literal, uf) : bool\l+ has_active_goal(functor) : bool\l+ send_message(msg) : void\l+ request_action(act, args, intention) : void\l}"];

    Agent [label="{bdi::Agent|- name_ : string\l- beliefs_ : BeliefBase\l- intentions_ : vector\<Intention*\>\l- events_ : deque\<Event\>\l- plan_library_ : vector\<unique_ptr\<Plan\>\>\l- action_registry_ : map\<string, ActionFn\>\l|+ reasoning_cycle() : bool\l+ add_plan(plan) : void\l+ post_event(trigger, literal) : void\l+ sense_and_update() : void\l}"];

    BeliefBase [label="{bdi::BeliefBase|- beliefs_ : vector\<Literal\>\l- functor_index_ : unordered_multimap\<string, size_t\>\l|+ add_belief(literal) : bool\l+ remove_belief(literal) : bool\l+ check(literal, uf) : bool\l+ get_matching(functor) : vector\<Literal\>\l}"];

    Plan [label="{«abstract»\nbdi::Plan|- trigger_type_ : TriggerType\l- trigger_literal_ : Literal\l|+ is_relevant(event) : bool\l+ check_context(ctx, uf) : bool\l+ execute(ctx, intention, step, uf) : PlanResult\l}"];

    Intention [label="{bdi::Intention|- id_ : uint64_t\l- stack_ : vector\<PlanFrame\>\l- state_ : IntentionState\l- wait_timeout_ms_ : double\l|+ is_finished() : bool\l+ push_frame(plan, uf) : void\l+ pop_frame() : void\l+ current_frame() : PlanFrame&\l}"];

    Event [label="{bdi::Event|+ type : EventType\l+ literal : Literal\l+ intention_id : uint64_t\l+ is_external : bool\l}"];

    Literal [label="{bdi::Literal|+ functor : string\l+ arguments : vector\<Term\>\l+ annotations : vector\<Term\>\l+ is_negated : bool\l|+ unify_with(other, uf) : bool\l}"];

    Term [label="{bdi::Term|+ type : TermType\l+ data : variant\<double, string, vector\<Term\>, ...\>\l|+ is_var() : bool\l+ is_ground() : bool\l+ apply_substitution(uf) : Term\l}"];

    UnionFind [label="{bdi::UnionFind|- parent_ : vector\<size_t\>\l- rank_ : vector\<size_t\>\l- bindings_ : unordered_map\<string, Term\>\l|+ find(var) : string\l+ unite(var1, var2) : void\l+ bind(var, term) : bool\l}"];

    ResolutionEngine [label="{bdi::ResolutionEngine|- clauses_ : vector\<Clause\>\l|+ add_clause(clause) : void\l+ query(query_lit, uf) : bool\l}"];

    Agent -> AgentContext [label="implements", style=dashed, arrowhead=empty];
    Agent -> BeliefBase [label="owns 1", arrowhead=diamond];
    Agent -> Plan [label="manages *", arrowhead=diamond];
    Agent -> Intention [label="manages *", arrowhead=diamond];
    Agent -> Event [label="queues *", arrowhead=vee];
    Plan -> Literal [label="trigger & context", arrowhead=vee];
    Literal -> Term [label="contains *", arrowhead=vee];
    Plan -> UnionFind [label="uses for MGU", arrowhead=vee, style=dashed];
    Agent -> ResolutionEngine [label="consults for SLD", arrowhead=vee];
}
\enddot

---

## 3. Diagramma di Sequenza: Ciclo di Ragionamento BDI (`reasoning_cycle()`)

La sequenza illustra le 10 fasi formali di elaborazione del ciclo operativo dell'agente:

\dot
digraph ReasoningCycleSequence {
    rankdir=TB;
    node [shape=box, fontname="Helvetica", fontsize=10, style="filled,rounded", fillcolor="#f1f3f5", color="#495057"];
    edge [fontname="Helvetica", fontsize=9, color="#212529"];

    P1 [label="1. Cycle Start: Agent::reasoning_cycle()", fillcolor="#e7f5ff", color="#1c7ed6"];
    P2 [label="2. Perception Sync & Belief Revision (BeliefBase::add / remove)", fillcolor="#e7f5ff", color="#1c7ed6"];
    P3 [label="3. Belief Event Generation (+b / -b)", fillcolor="#e7f5ff", color="#1c7ed6"];
    P4 [label="4. Event Selection S_E from Queue (deque<Event>)", fillcolor="#fff9db", color="#f59f00"];
    P5 [label="5. Relevant Plan Retrieval T_r (Trigger Unification)", fillcolor="#fff9db", color="#f59f00"];
    P6 [label="6. Context Evaluation for Applicable Plans T_c (BeliefBase Context Query)", fillcolor="#fff9db", color="#f59f00"];
    P7 [label="7. Option Selection S_O (Winning Plan Selection)", fillcolor="#fff9db", color="#f59f00"];
    P8 [label="8. Intention Selection S_I (Round-Robin Across Active Intentions)", fillcolor="#e6fcf5", color="#0ca678"];
    P9 [label="9. Execute Top Call-Stack Step (Action / Sub-Goal / Test-Goal)", fillcolor="#e6fcf5", color="#0ca678"];
    P10 [label="10. Cleanup & Retiring of Completed / Failed Intentions", fillcolor="#e6fcf5", color="#0ca678"];

    P1 -> P2 -> P3 -> P4 -> P5 -> P6 -> P7 -> P8 -> P9 -> P10;
    P10 -> P1 [label="Next Tick (Fixed 60 Hz)", style=dashed, color="#868e96"];
}
\enddot

---

## 4. Modello di Memoria Data-Oriented (AoS vs SoA)

Nel transpiler VESNAPRO, il layout di memoria evita l'inseguimento di puntatori sparsi (*pointer chasing*) favorendo l'accesso contiguo alle linee di cache da 64 byte:

\dot
digraph MemoryLayout {
    rankdir=LR;
    node [shape=record, fontname="Helvetica", fontsize=9, style=filled];

    subgraph cluster_oop {
        label = "Traditional OOP (Java / Sparse C++ - Cache Thrashing)";
        style = filled;
        color = "#ffe3e3";
        NodeA [label="{Agent Object A | ptr_beliefs | ptr_plans | ptr_intentions}", fillcolor="#ffc9c9"];
        NodeB [label="{Heap Node B | Literal('pos') | args [10, 20]}", fillcolor="#ffc9c9"];
        NodeC [label="{Heap Node C | Plan vptr | context_tree}", fillcolor="#ffc9c9"];
        NodeA -> NodeB [label="dereference miss", color="#e03131", style=dashed];
        NodeA -> NodeC [label="dereference miss", color="#e03131", style=dashed];
    }

    subgraph cluster_dod {
        label = "VESNAPRO Data-Oriented Layout (Contiguous in Cache Line)";
        style = filled;
        color = "#d3f9d8";
        ContigTable [label="{<f0> Literal 0 | <f1> Literal 1 | <f2> Literal 2 | <f3> Literal 3 | <f4> Literal 4 | <f5> ...} | {64-byte Cache Line | 100% Cache Hit | Active Prefetcher}", fillcolor="#b2f2bb"];
    }
}
\enddot

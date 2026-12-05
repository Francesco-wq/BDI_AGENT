"""
@file Transpiler.py
@brief Compilation and transpiling pipeline from AgentSpeak (.asl) sources to native C++ code.
@details Serves as the primary entrypoint for the Python transpiler.
Uses the Lark parsing library to parse the AgentSpeak EBNF grammar, converts .asl source files
into a structured Abstract Syntax Tree (AST) via AgentSpeakToData, and synthesizes the corresponding
C++ source code (for standalone execution or Godot Engine GDExtension module) using Jinja2 templates.
"""

import os
import sys

# Configure path insertion to allow importing sibling transpiler modules
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))

from jinja2 import Template
from lark import Lark, Transformer

from Cpp_template import cpp_main_template, cpp_plan_template_logic, gd_agent_template, gd_register_template
from Grammar import agentspeak_grammar
from AgentSpeakToData import AgentSpeakToData


def normalize_logic_expr(expr):
    """
    @brief Converts literal predicates used as boolean conditions into explicit belief checks (`belief_check`).
    @details Recursively traverses the logical expression tree (plan context guard)
    and transforms each literal node into a 'belief_check' node, handling logical AND,
    OR, and NOT operators.
    @param expr AST dictionary representing the logical expression to normalize.
    @return The normalized logical expression dictionary.
    """

    # If the expression is not a dictionary (e.g. boolean primitive), return unchanged
    if not isinstance(expr, dict):
        return expr

    t = expr.get("type")
    
    # If node is a pure literal, convert to explicit belief check
    if t == "literal":
        return {"type": "belief_check", **{k: v for k, v in expr.items() if k != "type"}}
        
    # If node is binary AND or OR, recursively normalize both branches
    if t in ("logical_and", "logical_or"):
        expr["left"]  = normalize_logic_expr(expr["left"])
        expr["right"] = normalize_logic_expr(expr["right"])
    elif t == "logical_not":
        # If unary NOT, normalize nested inner expression
        expr["expr"] = normalize_logic_expr(expr["expr"])
    return expr


def link_logic_nodes(expr, parent_and=None):
    """
    @brief Assigns parent node references to logical expression nodes for backtracking support.
    @details Traverses the logical condition tree in a plan context, storing references
    to the enclosing `logical_and` parent node to ensure proper control flow and substitution
    restoration (backtracking) during C++ code generation.
    @param expr Current logical expression node.
    @param parent_and Reference to the parent `logical_and` node, if present.
    """
    # Base termination condition for non-dictionary nodes
    if not isinstance(expr, dict):
        return

    # Store reference to parent AND node
    expr["_parent_and"] = parent_and

    # Recursive traversal based on node type
    if expr["type"] == "logical_and":
        link_logic_nodes(expr["left"],  expr)
        link_logic_nodes(expr["right"], parent_and)
    elif expr["type"] == "logical_or":
        link_logic_nodes(expr["left"],  parent_and)
        link_logic_nodes(expr["right"], parent_and)
    elif expr["type"] == "logical_not":
        # In negated branch, binding environment is isolated
        link_logic_nodes(expr["expr"], None)


def ensure_source_annotation(target, default_source="self"):
    """
    @brief Ensures that a belief or annotation list contains an epistemic [source(...)] annotation.
    @details If no explicit belief source annotation is present, implicitly adds
    [source(default_source)] (default: 'self'). Supports passing either a belief AST dictionary
    or a list of annotations.
    @param target Belief dictionary or list of annotations.
    @param default_source Default source identifier string ("self").
    @return Updated list of annotations with guaranteed epistemic source.
    """
    # Case where target is a full belief AST dictionary
    if isinstance(target, dict):
        annotations = target.get("annotations", [])
        for ann in annotations:
            if isinstance(ann, dict) and ann.get("functor") == "source":
                return annotations
        new_ann = {
            "type": "literal",
            "functor": "source",
            "args": [{"type": "string", "value": default_source}],
            "annotations": []
        }
        target["annotations"] = list(annotations) + [new_ann]
        return target["annotations"]
    # Case where target is directly a list of annotation terms
    elif isinstance(target, list):
        for ann in target:
            if isinstance(ann, dict) and ann.get("functor") == "source":
                return target
        new_ann = {
            "type": "literal",
            "functor": "source",
            "args": [{"type": "string", "value": default_source}],
            "annotations": []
        }
        return list(target) + [new_ann]
    return target


def compile_mas(file_paths, output_dir="generated_cpp_file", mode="standalone"):
    """
    @brief Compiles one or more AgentSpeak (.asl) source files into native C++ code.
    @details Parses the provided .asl files using Lark, extracts facts, Horn rules, and plans,
    normalizes context guard expressions, and renders C++ sources and headers
    via Jinja2 templates for standalone execution or Godot Engine plugin integration.
    @param file_paths List of `.asl` source file paths to compile.
    @param output_dir Destination directory for generated C++ files (default: "generated_cpp_file").
    @param mode Compilation mode ("standalone" or "godot").
    """
    # Initialize Lark parser from Grammar.lark (with Earley fallback for extended syntax)
    parser_lalr = None
    try:
        parser_lalr = Lark(agentspeak_grammar, parser="lalr")
    except Exception:
        pass
    parser_earley = Lark(agentspeak_grammar, parser="earley")

    transformer = AgentSpeakToData()
    agents      = []

    # Process each .asl file path argument
    for path in file_paths:
        # Verify source file existence on disk
        if not os.path.exists(path):
            print(f"[ERROR] File not found: {path}")
            continue

        # Determine agent name from file base name
        agent_name = os.path.splitext(os.path.basename(path))[0]
        with open(path, "r", encoding="utf-8") as f:
            asl_code = f.read()

        # Parse source code using LALR (fast) or Earley (robust) and transform into structured AST
        try:
            if parser_lalr is not None:
                tree = parser_lalr.parse(asl_code)
            else:
                tree = parser_earley.parse(asl_code)
        except Exception:
            tree = parser_earley.parse(asl_code)

        extracted = transformer.transform(tree)
        extracted = [node for node in extracted if isinstance(node, dict) and node.get("type") != "directive"]

        #  Normalize and link logical nodes in context guards across all plans
        for node in extracted:
            if node["type"] == "plan" and node["context"]["type"] != "true":
                node["context"] = normalize_logic_expr(node["context"])
                link_logic_nodes(node["context"])

        def flatten_rule_body(body_node):
            """
            @brief Recursively flattens an AST logical expression tree into a sequence of Horn rule antecedent literals.
            @details Decomposes logical AND expressions into a linear list of antecedent conditions.
            Converts negated conditions (`logical_not`) into internal `~not~` literals to support Negation as Failure (NAF).
            @param body_node AST node representing the rule body or context condition.
            @return Flat list of literal dictionaries representing the conjunctive antecedent goals.
            """
            if not isinstance(body_node, dict):
                return []
            if body_node.get("type") == "logical_and":
                return flatten_rule_body(body_node["left"]) + flatten_rule_body(body_node["right"])
            elif body_node.get("type") == "belief_check":
                lit = body_node.get("literal", body_node)
                return [{"type": "literal", "functor": lit.get("functor", ""), "args": lit.get("args", []), "annotations": lit.get("annotations", [])}]
            elif body_node.get("type") == "literal":
                return [body_node]
            elif body_node.get("type") == "logical_not":
                inner = body_node["expr"]
                if inner.get("type") == "belief_check":
                    inner = inner.get("literal", inner)
                inner_lit = {"type": "literal", "functor": inner.get("functor", ""), "args": inner.get("args", []), "annotations": inner.get("annotations", [])}
                return [{"type": "literal", "functor": "~not~", "args": [inner_lit], "annotations": []}]
            return []

        rules = []
        beliefs = []
        
        #  Separate simple atomic facts from Horn rules with antecedent bodies
        for d in extracted:
            if d["type"] == "belief":
                annots = ensure_source_annotation(d.get("annotations", []))
                d["annotations"] = annots
                if d.get("context") is not None:
                    # Has context: constitutes a Horn rule
                    head = {
                        "functor": d["functor"],
                        "args": d["args"],
                        "annotations": annots
                    }
                    flat_body = flatten_rule_body(d["context"])
                    rules.append({"head": head, "body": flat_body})
                else:
                    # Otherwise represents an unconditional fact (initial belief)
                    beliefs.append(d)

        #  Store compiled agent metadata and extracted components
        agents.append({
            "name":    agent_name,
            "plans":   [d for d in extracted if d["type"] == "plan"],
            "beliefs": beliefs,
            "rules":   rules,
        })

    # Create destination directory if it does not exist
    os.makedirs(output_dir, exist_ok=True)

    #  Render C++ plan implementations using Jinja2 template
    plan_tpl = Template(cpp_plan_template_logic)

    with open(os.path.join(output_dir, "generated_agent_plans.cpp"), "w", encoding="utf-8") as f:
        if mode == "godot":
            f.write('#include <iostream>\n#include "../../TRANSPILER/CPP_LIB/bdi_core.hpp"\n\n')
        else:
            f.write('#include <iostream>\n#include "../CPP_LIB/bdi_core.hpp"\n\n')
        for agent in agents:
            for i, plan in enumerate(agent["plans"]):
                f.write(plan_tpl.render(plan_id=f"{agent['name']}_{i}", data=plan))
                f.write("\n\n")

    # Generate headers for Godot Engine or standalone main.cpp
    if mode == "godot":
        with open(os.path.join(output_dir, "generated_agent_setup.hpp"), "w", encoding="utf-8") as f:
            f.write(Template(gd_agent_template).render(agents=agents))
        with open(os.path.join(output_dir, "generated_bdi_register.hpp"), "w", encoding="utf-8") as f:
            f.write(Template(gd_register_template).render(agents=agents))
    else:
        with open(os.path.join(output_dir, "main.cpp"), "w", encoding="utf-8") as f:
            f.write(Template(cpp_main_template).render(agents=agents))

    print(f"[TRANSPILER] Generation successfully completed in '{output_dir}' ({len(agents)} agents, mode={mode}).")


if __name__ == "__main__":
    # Parse command-line arguments when invoked as main script
    if len(sys.argv) < 2:
        print("Usage: python3 Transpiler.py [--godot] <file1.asl> [file2.asl ...]")
    else:
        args = sys.argv[1:]
        mode = "standalone"
        output_dir = "generated_cpp_file"
        
        # Recognize optional --godot flag to redirect output to Godot plugin folder
        if "--godot" in args:
            mode = "godot"
            args.remove("--godot")
            addon_dir = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
            target_gen = os.path.join(addon_dir, "generated")
            if os.path.exists(addon_dir) and (os.path.basename(addon_dir) == "bdi_agent" or os.path.exists(target_gen)):
                output_dir = target_gen
            else:
                output_dir = os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", "godot_bdi_plugin", "generated")
        
        # Run compilation across specified AgentSpeak source files
        compile_mas(args, output_dir=output_dir, mode=mode)



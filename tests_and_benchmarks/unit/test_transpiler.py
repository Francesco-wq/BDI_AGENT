"""
@file test_transpiler.py
@brief Unit test suite for AST transformation, logic normalization, and C++ transpilation.
@details Validates the core functions of the AgentSpeak-to-C++ pipeline:
- Logical expression normalization (literal -> belief_check)
- Context tree parent linking for backtracking
- Horn clause and belief parsing
- Arithmetic AST construction
- Implicit epistemic source annotation [source(self)]
"""

import unittest
import os
import shutil
from lark import Lark
from Transpiler import normalize_logic_expr, link_logic_nodes, compile_mas
from Grammar import agentspeak_grammar
from AgentSpeakToData import AgentSpeakToData

class TestTranspiler(unittest.TestCase):
    """
    @class TestTranspiler
    @brief Test cases verifying the AgentSpeak AST transformer and C++ code generator.
    """

    def setUp(self):
        """Initializes the Lark LALR parser, AST transformer, and sandbox output directory."""
        self.parser = Lark(agentspeak_grammar, parser="lalr")
        self.transformer = AgentSpeakToData()
        self.test_dir = "test_output_dir"
        if not os.path.exists(self.test_dir):
            os.makedirs(self.test_dir)

    def tearDown(self):
        """Cleans up temporary files and directories created during test execution."""
        if os.path.exists(self.test_dir):
            shutil.rmtree(self.test_dir)
        if os.path.exists("mock_agent.asl"):
            os.remove("mock_agent.asl")

    def test_normalize_logic_expr(self):
        """Verifies that bare literals in plan context guards are converted to explicit belief checks."""
        expr = {"type": "literal", "functor": "test_belief", "args": []}
        normalized = normalize_logic_expr(expr)
        self.assertEqual(normalized["type"], "belief_check")
        self.assertEqual(normalized["functor"], "test_belief")

        # Test logical_and normalization
        expr_and = {"type": "logical_and", "left": {"type": "literal", "functor": "A"}, "right": {"type": "literal", "functor": "B"}}
        normalized_and = normalize_logic_expr(expr_and)
        self.assertEqual(normalized_and["type"], "logical_and")
        self.assertEqual(normalized_and["left"]["type"], "belief_check")
        self.assertEqual(normalized_and["right"]["type"], "belief_check")

    def test_link_logic_nodes(self):
        """Verifies parent pointer linking in context guard trees to support backtracking during execution."""
        expr = {"type": "logical_and", "left": {"type": "belief_check"}, "right": {"type": "belief_check"}}
        link_logic_nodes(expr)
        self.assertIsNone(expr.get("_parent_and"))
        self.assertEqual(expr["left"]["_parent_and"], expr)
        self.assertIsNone(expr["right"].get("_parent_and"))

    def test_parse_belief(self):
        """Verifies AST parsing of belief atoms with numeric arguments."""
        code = "test_belief(1, 2)."
        tree = self.parser.parse(code)
        ast = self.transformer.transform(tree)
        self.assertEqual(len(ast), 1)
        self.assertEqual(ast[0]["type"], "belief")
        self.assertEqual(ast[0]["functor"], "test_belief")
        self.assertEqual(len(ast[0]["args"]), 2)
        self.assertEqual(ast[0]["args"][0]["value"], 1.0)
        self.assertEqual(ast[0]["args"][1]["value"], 2.0)

    def test_parse_rule(self):
        """Verifies parsing of deductive Horn rules with variable arguments in the head and body."""
        code = "test_rule(X) :- test_belief(X)."
        tree = self.parser.parse(code)
        ast = self.transformer.transform(tree)
        self.assertEqual(len(ast), 1)
        self.assertEqual(ast[0]["type"], "belief")
        self.assertEqual(ast[0]["functor"], "test_rule")
        self.assertEqual(ast[0]["args"][0]["type"], "variable")
        self.assertEqual(ast[0]["args"][0]["name"], "X")
        self.assertIsNotNone(ast[0].get("context"))

    def test_parse_plan(self):
        """Verifies parsing of an AgentSpeak plan including trigger (+!), context (true), and internal action."""
        code = "+!test_goal(X) : true <- .print(X)."
        tree = self.parser.parse(code)
        ast = self.transformer.transform(tree)
        self.assertEqual(len(ast), 1)
        self.assertEqual(ast[0]["type"], "plan")
        self.assertEqual(ast[0]["trigger"]["trigger_type"], "+!")
        self.assertEqual(ast[0]["trigger"]["literal"]["functor"], "test_goal")
        self.assertEqual(ast[0]["context"]["type"], "true")
        self.assertEqual(len(ast[0]["body"]), 1)
        self.assertEqual(ast[0]["body"][0]["type"], "internal_action")
        self.assertEqual(ast[0]["body"][0]["functor"], "print")

    def test_parse_arithmetic(self):
        """Verifies operator precedence and binary tree structuring for arithmetic expressions."""
        code = "test_math(1 + 2 * 3 - 4 / 2)."
        tree = self.parser.parse(code)
        ast = self.transformer.transform(tree)
        # 1 + 2 * 3 - 4 / 2 -> arith_sub(arith_add(1, arith_mul(2, 3)), arith_div(4, 2))
        self.assertEqual(ast[0]["type"], "belief")
        arg = ast[0]["args"][0]
        self.assertEqual(arg["type"], "arith_sub")
        self.assertEqual(arg["left"]["type"], "arith_add")
        self.assertEqual(arg["right"]["type"], "arith_div")

    def test_parse_logical_not(self):
        """Verifies negation as failure (NAF) parsing in rule antecedents using the 'not' keyword."""
        code = "test_not(X) :- not test_belief(X)."
        tree = self.parser.parse(code)
        ast = self.transformer.transform(tree)
        self.assertEqual(ast[0]["type"], "belief")
        self.assertEqual(ast[0]["context"]["type"], "logical_not")
        self.assertEqual(ast[0]["context"]["expr"]["literal"]["functor"], "test_belief")

    def test_nested_logic_linking(self):
        """Verifies parent pointer linking in nested disjunctive and conjunctive context expressions."""
        # Context: (a | b) & c
        code = "+!test : (a | b) & c <- .print."
        tree = self.parser.parse(code)
        ast = self.transformer.transform(tree)
        plan = ast[0]
        ctx = normalize_logic_expr(plan["context"])
        link_logic_nodes(ctx)
        # Left of root AND is OR
        self.assertEqual(ctx["type"], "logical_and")
        or_node = ctx["left"]
        self.assertEqual(or_node["type"], "logical_or")
        # Check that child links of OR node point to root AND
        self.assertEqual(or_node["left"]["_parent_and"], ctx)
        self.assertEqual(or_node["right"]["_parent_and"], ctx)

    def test_compile_complex_negation(self):
        """Verifies end-to-end C++ code generation for complex negated context conditions."""
        # Context: not (a | b)
        code = '+!test : not (a | b) <- .print("ok").'
        with open("mock_agent.asl", "w") as f:
            f.write(code)
        compile_mas(["mock_agent.asl"], output_dir=self.test_dir)
        self.assertTrue(os.path.exists(os.path.join(self.test_dir, "main.cpp")))
        self.assertTrue(os.path.exists(os.path.join(self.test_dir, "generated_agent_plans.cpp")))

    def test_compile_mas(self):
        """Verifies end-to-end compilation from ASL source file to generated C++ plan and main files."""
        code = '''
test_belief("hello").
+!start : test_belief(X) <- .print(X).
'''
        with open("mock_agent.asl", "w") as f:
            f.write(code)
        
        compile_mas(["mock_agent.asl"], output_dir=self.test_dir)
        self.assertTrue(os.path.exists(os.path.join(self.test_dir, "main.cpp")))
        self.assertTrue(os.path.exists(os.path.join(self.test_dir, "generated_agent_plans.cpp")))

    def test_implicit_source_annotation(self):
        """Verify that initial beliefs implicitly receive [source(self)]."""
        code = '''
credenza_semplice.
credenza_con_arg("dati").
'''
        with open("mock_agent.asl", "w") as f:
            f.write(code)
        
        compile_mas(["mock_agent.asl"], output_dir=self.test_dir)
        main_cpp = os.path.join(self.test_dir, "main.cpp")
        self.assertTrue(os.path.exists(main_cpp))
        with open(main_cpp, "r") as f:
            src = f.read()
        self.assertIn('"source"', src)
        self.assertIn('"self"', src)
        self.assertIn('"credenza_semplice"', src)
        self.assertIn('"credenza_con_arg"', src)

if __name__ == "__main__":
    unittest.main()

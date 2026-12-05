"""
@file Grammar.py
@brief Module for loading the AgentSpeak EBNF grammar for the Lark parser.
@details Locates the absolute path of the `Grammar.lark` specification file,
reads the grammar content, and exposes it via the `agentspeak_grammar` global variable
for consumption by Lark parser instances during AST construction.
"""

import os

# Determine directory where Grammar.py is located
_DIR = os.path.dirname(os.path.abspath(__file__))

# Build absolute path to Lark grammar file
_GRAMMAR_FILE = os.path.join(_DIR, "Grammar.lark")

# Read grammar file content
with open(_GRAMMAR_FILE, "r") as f:
    ## @var agentspeak_grammar
    #  @brief String containing the EBNF grammar rules for the AgentSpeak Lark parser.
    agentspeak_grammar = f.read()



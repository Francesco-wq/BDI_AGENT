"""
@file grammar.py
@brief Grammatica EBNF AgentSpeak per il parser Lark.
"""

import os

_DIR = os.path.dirname(os.path.abspath(__file__))
_GRAMMAR_FILE = os.path.join(_DIR, "grammar.lark")

with open(_GRAMMAR_FILE, "r") as f:
    agentspeak_grammar = f.read()

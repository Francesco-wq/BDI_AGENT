"""
@file Cpp_template.py
@brief Module for loading Jinja2 templates used in C++ code synthesis.
@details Handles file reads from disk for template files (`.j2`)
employed by the transpiler to generate C++ plan bodies, the standalone `main.cpp`
entrypoint, and Godot Engine GDExtension bindings (`GDAgent_template.j2`, `GDRegister_template.j2`).
"""

import os

# Determine transpiler base directory path
_DIR = os.path.dirname(os.path.abspath(__file__))

# Load Jinja2 template for C++ plan execution logic
with open(os.path.join(_DIR, "templates", "Plan_template.j2"), "r") as f:
    ## @var cpp_plan_template_logic
    #  @brief Jinja2 template for generating C++ plan classes and execution bodies.
    cpp_plan_template_logic = f.read()

# Load Jinja2 template for standalone executable entrypoint (main.cpp)
with open(os.path.join(_DIR, "templates", "Main_template.j2"), "r") as f:
    ## @var cpp_main_template
    #  @brief Jinja2 template for generating main() function and agent initialization.
    cpp_main_template = f.read()

# Load Jinja2 template for Godot Engine integration (GDAgent class wrapper)
with open(os.path.join(_DIR, "templates", "GDAgent_template.j2"), "r") as f:
    ## @var gd_agent_template
    #  @brief Jinja2 template for Godot node wrapper classes.
    gd_agent_template = f.read()

# Load Jinja2 template for Godot class registration
with open(os.path.join(_DIR, "templates", "GDRegister_template.j2"), "r") as f:
    ## @var gd_register_template
    #  @brief Jinja2 template for GDExtension type registration.
    gd_register_template = f.read()



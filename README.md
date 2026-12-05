# VEsNA-ProC++

**Making AgentSpeak(L) Available to C++ Game Developers via an Ahead-Of-Time Transpiler**

Master's Thesis artifact — University of Genoa (DIBRIS), MSc in Computer Science  
**Author:** Francesco Matano  
**Advisors:** Davide Ancona, Viviana Mascardi, Fabio Casale | **Examiner:** Giovanni Lagorio

---

## Overview

**VEsNA-ProC++** is an Ahead-Of-Time (AOT) source-to-source transpiler and **header-only C++17 BDI runtime** (`CPP_LIB`) that compiles declarative **AgentSpeak(L)** (`.asl`) programs directly into native, strongly typed C++17 state machines (`switch(step)`), embedded inside **Godot 4** via **GDExtension** with zero Garbage Collection pauses and zero IPC serialization overhead.

## Repository Structure

| Directory | Description |
| :--- | :--- |
| `TRANSPILER/` | Python AOT transpiler (`Grammar.py`, `AgentSpeakToData.py`, `Transpiler.py`, `Cpp_template.py`, Jinja2 templates) and the header-only C++17 BDI runtime (`TRANSPILER/CPP_LIB/bdi_core.hpp`). |
| `godot_bdi_plugin/` | Native Godot 4 **GDExtension** (`BDIAgentNative`, `BDIActionHandle`) and the Zero-Terminal Editor Plugin (`bdi_plugin.gd`, `bdi_agent_node.gd`). |
| `minigames/` | Standalone Godot 4 projects, including the 2D multi-agent Cleaning Robot case study (`cleaner_robot_demo/`) and four additional multi-agent minigames (`minigame1_gold_miners/`, `minigame2_warehouse/`, `minigame3_domestic_butler/`, `minigame4_swarm_arena/`). |
| `tests_and_benchmarks/` | Reproducible 3,400-run comparative evaluation suite (`WB1`–`WB5`) comparing **VEsNA-ProC++** (`multi_agent_bench.cpp`) head-to-head against **Jason 3.3.0** (`MultiAgentBench.java`) up to $N = 5{,}000$ agents, including raw CSV data and summary plots. |
| `prolog_api_prototype/` | Initial exploratory prototype embedding SWI-Prolog (`libswipl`) in C++ (preserved for architectural comparison). |

---

## Quick Start

### 1. Transpile an AgentSpeak(L) File to C++17
```bash
python3 TRANSPILER/Transpiler.py --godot minigames/cleaner_robot_demo/asl/cleaner_robot.asl
```

### 2. Build the Godot 4 GDExtension
```bash
scons -C godot_bdi_plugin platform=linux target=template_debug
```
Inside Godot 4, enable the plugin under **Project Settings → Plugins** to get the one-click **`Transpile ASL`** toolbar button and the custom **`BDIAgentNode`** type.

### 3. Reproduce the Comparative Benchmarks (`WB1`–`WB5`)
```bash
cd tests_and_benchmarks
python3 run_comparative_benchmarks.py
```
Requires `g++` (C++17, `-O3 -DNDEBUG`) and OpenJDK 25 + Jason 3.3.0 JARs for the Java baseline.

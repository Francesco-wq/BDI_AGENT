# ==============================================================================
# Makefile - BDI Agent Architecture, Transpiler, Godot Integration & Benchmarks
# ==============================================================================

SHELL := /bin/bash
PYTHON := python3
CXX := g++
CXXFLAGS := -std=c++17 -O3 -Wall -pthread

# Paths
REPO_ROOT := $(shell pwd)
TRANSPILER_DIR := $(REPO_ROOT)/TRANSPILER
TESTS_DIR := $(REPO_ROOT)/tests_and_benchmarks
GODOT_PLUGIN_DIR := $(REPO_ROOT)/godot_bdi_plugin
SYNC_SCRIPT := $(REPO_ROOT)/sync_transpiler.sh

# Terminal formatting
GREEN  := $(shell tput -Txterm setaf 2 2>/dev/null || echo '')
YELLOW := $(shell tput -Txterm setaf 3 2>/dev/null || echo '')
BLUE   := $(shell tput -Txterm setaf 4 2>/dev/null || echo '')
BOLD   := $(shell tput -Txterm bold 2>/dev/null || echo '')
RESET  := $(shell tput -Txterm sgr0 2>/dev/null || echo '')

.PHONY: all help compile-transpiler integrate-godot test benchmark clean sync-check build-godot-plugin compare-jason

# ------------------------------------------------------------------------------
# DEFAULT TARGET: Help Banner
# ------------------------------------------------------------------------------
all: help

help:
	@echo ""
	@echo "$(BOLD)$(BLUE)======================================================================$(RESET)"
	@echo "$(BOLD)$(BLUE)       BDI AGENT FRAMEWORK & TRANSPILER - MAKEFILE AUTOMATION         $(RESET)"
	@echo "$(BOLD)$(BLUE)======================================================================$(RESET)"
	@echo ""
	@echo "Available primary commands:"
	@echo "  $(GREEN)make compile-transpiler$(RESET) : Run and validate Transpiler (.asl -> C++ standalone)"
	@echo "  $(GREEN)make integrate-godot$(RESET)    : Sync Transpiler and CPP_LIB with Godot addon and regenerate files"
	@echo "  $(GREEN)make test$(RESET)               : Run ALL tests (Unit, C++ Functional, 8 MAS Scenarios)"
	@echo "  $(GREEN)make benchmark$(RESET)          : Run ALL benchmarks (Latency, Memory, and Complex Stress Tests)"
	@echo "  $(GREEN)make benchmark-stress$(RESET)   : Run ONLY the complex Stress Test suite (Big Data, SLD Graphs, Flooding)"
	@echo "  $(GREEN)make compare-jason$(RESET)      : Run direct 1:1 empirical comparison between Jason 3.3.0 (Java) and C++"
	@echo "  $(GREEN)make benchmark-plots$(RESET)    : Run multi-agent scaling comparison (JASON vs VESNAPRO), export CSVs & plots"
	@echo "  $(GREEN)make sync-check$(RESET)         : Verify consistency across all Transpiler and CPP_LIB copies"
	@echo "  $(GREEN)make clean$(RESET)              : Clean temporary files, Python cache, and compiled binaries"
	@echo ""
	@echo "Optional targets:"
	@echo "  $(YELLOW)make build-godot-plugin$(RESET)  : Compile GDExtension shared library using SCons (if installed)"
	@echo ""

# ------------------------------------------------------------------------------
# TARGET 1: Compile / Run Transpiler
# ------------------------------------------------------------------------------
compile-transpiler:
	@echo ""
	@echo "$(BOLD)$(BLUE)>>> 1. COMPILING AND VALIDATING AGENTSPEAK -> C++ TRANSPILER <<<$(RESET)"
	@echo "[*] Verifying Python dependencies (lark, jinja2)..."
	@$(PYTHON) -c "import lark; import jinja2" 2>/dev/null || { \
		echo "$(YELLOW)[!] Missing lark or jinja2 libraries. Installing...$(RESET)"; \
		$(PYTHON) -m pip install lark jinja2; \
	}
	@echo "[*] Transpiling demonstration agents (cleaner_robot.asl, smart_robot.asl)..."
	@cd $(TRANSPILER_DIR) && $(PYTHON) Transpiler.py cleaner_robot.asl smart_robot.asl
	@echo "[*] Compiling standalone C++ executable (run_agent)..."
	@cd $(TRANSPILER_DIR) && $(CXX) $(CXXFLAGS) \
		-I CPP_LIB \
		-I CPP_LIB/agent \
		-I generated_cpp_file \
		generated_cpp_file/main.cpp \
		generated_cpp_file/generated_agent_plans.cpp \
		-o run_agent
	@echo "$(GREEN)[+] [SUCCESS] Transpiler compiled successfully. Executable generated: TRANSPILER/run_agent$(RESET)"

# Aliases
build-transpiler: compile-transpiler
transpile: compile-transpiler

# ------------------------------------------------------------------------------
# TARGET 2: Godot Engine Integration
# ------------------------------------------------------------------------------
integrate-godot:
	@echo ""
	@echo "$(BOLD)$(BLUE)>>> 2. INTEGRATING TRANSPILER AND CPP_LIB WITH GODOT ENGINE <<<$(RESET)"
	@echo "[*] Synchronizing files from TRANSPILER/ to godot_bdi_plugin/demo/addons/bdi_agent/..."
	@$(SYNC_SCRIPT) --to-godot
	@echo "[*] Generating C++ sources and registers for Godot in godot_bdi_plugin/generated/..."
	@cd $(TRANSPILER_DIR) && $(PYTHON) Transpiler.py --godot \
		$(TRANSPILER_DIR)/cleaner_robot.asl \
		$(TRANSPILER_DIR)/smart_robot.asl
	@echo "[*] Performing final consistency check..."
	@$(SYNC_SCRIPT) --check
	@echo "$(GREEN)[+] [SUCCESS] Integration with Godot completed successfully!$(RESET)"

godot: integrate-godot
sync-godot: integrate-godot

# Optional target to build Godot plugin with SCons (if requested)
build-godot-plugin: integrate-godot
	@echo "[*] Compiling Godot GDExtension shared library..."
	@cd $(GODOT_PLUGIN_DIR) && ./build_plugin.sh

# ------------------------------------------------------------------------------
# TARGET 3: Run ALL Tests
# ------------------------------------------------------------------------------
test:
	@echo ""
	@echo "$(BOLD)$(BLUE)>>> 3. EXECUTING FULL TEST SUITE <<<$(RESET)"
	@$(TESTS_DIR)/run_all_tests.py

run-tests: test
check: test

# ------------------------------------------------------------------------------
# TARGET 4: Run ALL Benchmarks
# ------------------------------------------------------------------------------
benchmark:
	@echo ""
	@echo "$(BOLD)$(BLUE)>>> 4. EXECUTING FULL BENCHMARK SUITE <<<$(RESET)"
	@$(TESTS_DIR)/run_all_benchmarks.py

benchmark-stress:
	@echo ""
	@echo "$(BOLD)$(BLUE)>>> EXECUTING COMPLEX STRESS TEST SUITE (BIG DATA / FLOODING) <<<$(RESET)"
	@$(TESTS_DIR)/run_all_benchmarks.py --stress-only

benchmark-basic:
	@echo ""
	@echo "$(BOLD)$(BLUE)>>> EXECUTING BASIC BENCHMARKS (LATENCY & MEMORY) <<<$(RESET)"
	@$(TESTS_DIR)/run_all_benchmarks.py --basic-only

run-benchmarks: benchmark
bench: benchmark

# ------------------------------------------------------------------------------
# TARGET 4.1: Direct Empirical Comparison Jason 3.3.0 (Java) vs C++17
# ------------------------------------------------------------------------------
compare-jason:
	@echo ""
	@echo "$(BOLD)$(BLUE)>>> DIRECT EMPIRICAL COMPARISON: JASON 3.3.0 (JAVA) VS TRANSPILER C++17 <<<$(RESET)"
	@$(PYTHON) $(TESTS_DIR)/jason_comparison/run_direct_comparison.py

benchmark-plots:
	@echo ""
	@echo "$(BOLD)$(BLUE)>>> MULTI-AGENT COMPARATIVE BENCHMARK & PLOT GENERATOR (JASON VS VESNAPRO) <<<$(RESET)"
	@$(PYTHON) $(TESTS_DIR)/run_comparative_benchmarks.py

benchmark-compare: benchmark-plots

# ------------------------------------------------------------------------------
# TARGET 5: Consistency Check
# ------------------------------------------------------------------------------
sync-check:
	@$(SYNC_SCRIPT) --check

# ------------------------------------------------------------------------------
# TARGET 6: Clean Temporary and Build Files
# ------------------------------------------------------------------------------
clean:
	@echo "[*] Cleaning temporary files, binaries, and build artifacts..."
	@rm -rf $(TESTS_DIR)/build_tmp
	@rm -rf $(TRANSPILER_DIR)/tests/build_tmp 2>/dev/null || true
	@rm -rf $(TRANSPILER_DIR)/test_output_dir
	@rm -f $(TRANSPILER_DIR)/run_agent
	@rm -f $(TRANSPILER_DIR)/run_benchmark
	@rm -f $(TRANSPILER_DIR)/run_mem_benchmark
	@rm -f $(TRANSPILER_DIR)/test_val
	@rm -f $(TRANSPILER_DIR)/mock_agent.asl
	@find . -type d -name "__pycache__" -exec rm -rf {} + 2>/dev/null || true
	@find . -type f -name "*.pyc" -delete 2>/dev/null || true
	@echo "$(GREEN)[+] Cleanup completed.$(RESET)"

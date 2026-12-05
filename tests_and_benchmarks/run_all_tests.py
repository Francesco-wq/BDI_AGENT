#!/usr/bin/env python3
"""
tests_and_benchmarks/run_all_tests.py
Master Test Runner for BDI Multi-Agent Transpiler and C++ Execution Engine.

Executes:
1. Python Unit Tests (AST, Grammar, Logic Normalization, Epistemic Sources)
2. C++ Unit Tests (SLD Resolution Engine)
3. C++ Functional Validation (smart_robot, cleaner_robot, epistemic sources, Horn rules)
4. Multi-Agent System (MAS) End-to-End Scenarios (8 Scenarios: A to H)
"""

import os
import sys
import shutil
import subprocess
import unittest
import time
from pathlib import Path

# Paths configuration
REPO_ROOT = Path(__file__).resolve().parent.parent
TRANSPILER_DIR = REPO_ROOT / "TRANSPILER"
TESTS_DIR = REPO_ROOT / "tests_and_benchmarks"
BUILD_TMP_DIR = TESTS_DIR / "build_tmp"

# Ensure TRANSPILER module is importable
sys.path.insert(0, str(TRANSPILER_DIR))
sys.path.insert(0, str(TESTS_DIR / "unit"))

from Transpiler import compile_mas
from test_transpiler_suite import TestTranspilerSuite
from test_transpiler import TestTranspiler

def run_python_unit_tests() -> bool:
    """
    @brief Executes Phase 1: Python unit tests for the AST transformer and Lark grammar.
    @details Loads tests from `TestTranspilerSuite` and `TestTranspiler`, covering belief annotations,
    Horn clauses, context guard normalization, and Jinja2 C++ code generation.
    @return True if all tests pass, False otherwise.
    """
    print("\n" + "=" * 70)
    print(" [PHASE 1/4] PYTHON UNIT TESTS (AST, Lark Grammar, Epistemic Sources)")
    print("=" * 70)

    loader = unittest.TestLoader()
    suite = unittest.TestSuite()
    suite.addTests(loader.loadTestsFromTestCase(TestTranspilerSuite))
    suite.addTests(loader.loadTestsFromTestCase(TestTranspiler))

    runner = unittest.TextTestRunner(verbosity=2)
    result = runner.run(suite)

    if not result.wasSuccessful():
        print("[-] [ERROR] Some Python unit tests failed.")
        return False

    print(f"[+] [SUCCESS] All {result.testsRun} Python unit tests passed.")
    return True

def run_cpp_resolution_test() -> bool:
    """
    @brief Executes Phase 2: C++ unit test validating the SLD Resolution Engine.
    @details Compiles and runs `test_resolution.cpp` with g++ -std=c++17, verifying Martelli-Montanari
    unification with Tarjan's Disjoint-Set union-find, occurs check, and backtrackable choice points.
    @return True if compilation and SLD execution succeed, False otherwise.
    """
    print("\n" + "=" * 70)
    print(" [PHASE 2/4] C++ UNIT TEST (SLD Unify Resolution Engine)")
    print("=" * 70)

    src_file = TESTS_DIR / "unit" / "test_resolution.cpp"
    out_bin = BUILD_TMP_DIR / "test_resolution"
    BUILD_TMP_DIR.mkdir(parents=True, exist_ok=True)

    cmd_compile = [
        "g++", "-std=c++17", "-O2",
        f"-I{TRANSPILER_DIR}/CPP_LIB",
        f"-I{TRANSPILER_DIR}/CPP_LIB/types",
        f"-I{TRANSPILER_DIR}/CPP_LIB/resolution",
        f"-I{TRANSPILER_DIR}/CPP_LIB/agent",
        str(src_file),
        "-o", str(out_bin)
    ]

    print(f"[*] Compiling: {' '.join(cmd_compile)}")
    res = subprocess.run(cmd_compile, stdout=subprocess.PIPE, stderr=subprocess.PIPE, text=True)
    if res.returncode != 0:
        print(f"[-] [ERROR] Compilation failed for {src_file.name}:\n{res.stderr}")
        return False

    print("[*] Running SLD resolution test...")
    res_run = subprocess.run([str(out_bin)], stdout=subprocess.PIPE, stderr=subprocess.PIPE, text=True)
    print(res_run.stdout)
    if res_run.returncode != 0 or "SUCCESS" not in res_run.stdout:
        print("[-] [ERROR] Resolution test failed.")
        return False

    print("[+] [SUCCESS] SLD resolution test completed successfully.")
    return True

def run_cpp_functional_validation() -> bool:
    """
    @brief Executes Phase 3: C++ functional test suites for agent perception, epistemic sources, and Horn deduction.
    @details Generates static plan classes from `cleaner_robot.asl` and `smart_robot.asl`, compiles `test_bdi_validation.cpp`,
    and executes 5 validation suites verifying belief addition/removal, asymmetric annotation unification, and Horn rules.
    @return True if all 5 suites achieve 100% pass rate, False otherwise.
    """
    print("\n" + "=" * 70)
    print(" [PHASE 3/4] C++ FUNCTIONAL TESTS (Smart Robot, Cleaner, Epistemic Sources, Horn)")
    print("=" * 70)

    # Ensure generated static plans exist
    asl_smart = TRANSPILER_DIR / "smart_robot.asl"
    asl_cleaner = TRANSPILER_DIR / "cleaner_robot.asl"
    if not (TRANSPILER_DIR / "generated_cpp_file" / "generated_agent_plans.cpp").exists():
        print("[*] Generating plans for functional tests from smart_robot.asl and cleaner_robot.asl...")
        compile_mas([str(asl_cleaner), str(asl_smart)], output_dir=str(TRANSPILER_DIR / "generated_cpp_file"), mode="standalone")

    src_file = TESTS_DIR / "functional" / "test_bdi_validation.cpp"
    out_bin = BUILD_TMP_DIR / "test_val"

    cmd_compile = [
        "g++", "-std=c++17", "-O2",
        f"-I{TRANSPILER_DIR}",
        f"-I{TRANSPILER_DIR}/CPP_LIB",
        f"-I{TRANSPILER_DIR}/CPP_LIB/agent",
        f"-I{TRANSPILER_DIR}/generated_cpp_file",
        str(src_file),
        "-o", str(out_bin)
    ]

    print(f"[*] Compiling functional test: {out_bin.name}")
    res = subprocess.run(cmd_compile, stdout=subprocess.PIPE, stderr=subprocess.PIPE, text=True)
    if res.returncode != 0:
        print(f"[-] [ERROR] Compilation failed:\n{res.stderr}")
        return False

    print("[*] Executing functional and epistemic validation...")
    res_run = subprocess.run([str(out_bin)], stdout=subprocess.PIPE, stderr=subprocess.PIPE, text=True)
    print(res_run.stdout)
    if res_run.returncode != 0 or "PASSED 100%" not in res_run.stdout:
        print(f"[-] [ERROR] Functional tests failed (exit code {res_run.returncode}).")
        return False

    print("[+] [SUCCESS] All 5 functional validation suites passed 100%.")
    return True

def run_mas_scenarios() -> bool:
    """
    @brief Executes Phase 4: Full Multi-Agent System (MAS) end-to-end integration scenarios (A to H).
    @details For each scenario:
    1. Transpiles participating agent .asl files into standalone C++ code.
    2. Builds the simulation binary using g++ -std=c++17 -pthread.
    3. Runs the compiled executable and matches console output against expected semantic tokens.
    @return True if all 8 scenarios pass, False otherwise.
    """
    print("\n" + "=" * 70)
    print(" [PHASE 4/4] MULTI-AGENT SYSTEM (MAS) END-TO-END SCENARIOS (8 Scenarios: A - H)")
    print("=" * 70)

    scenarios = [
        {
            "name": "scenario_a_buyer_vendor",
            "files": ["buyer.asl", "vendor.asl"],
            "expected": [
                "Buyer: Requesting quote for laptop at max 80",
                "Vendor: Offer for laptop of 80 ACCEPTED.",
                "Buyer: Accepting offer for laptop at price 80",
                "Buyer: Transaction complete. New budget: 20"
            ]
        },
        {
            "name": "scenario_b_leader_workers",
            "files": ["leader.asl", "worker1.asl", "worker2.asl"],
            "expected": [
                "Leader: Starting broadcast transmission to all workers...",
                "Worker1: Executing broadcast task: area_inspection",
                "Worker2: Executing broadcast task: area_inspection"
            ]
        },
        {
            "name": "scenario_c_recovery",
            "files": ["recovery_agent.asl"],
            "expected": [
                "RecoveryAgent: System startup...",
                "RecoveryAgent: Primary connection FAILED. Activating emergency network.",
                "RecoveryAgent: Emergency network ACTIVATED successfully."
            ]
        },
        {
            "name": "scenario_d_logic_lists",
            "files": ["logic_agent.asl"],
            "expected": [
                "LogicAgent: Starting logic and lists test...",
                "LogicAgent: Elements found > 8: [10] Count: 1",
                "LogicAgent: List length: 3 Sorted list: [10, 20, 30]"
            ]
        },
        {
            "name": "scenario_e_contract_net",
            "files": ["manager.asl", "contractor1.asl", "contractor2.asl"],
            "expected": [
                "Manager: Starting Call For Proposal (CFP) for: heavy_transport",
                "Contractor1: Evaluating CFP for heavy_transport",
                "Contractor2: Evaluating CFP for heavy_transport",
                "Manager: Received proposal with cost: 45",
                "Manager: Excellent offer received ( 45 ) - Immediate assignment.",
                "Contractor1: Awarded task heavy_transport - Starting work!",
                "Contractor1: Task heavy_transport COMPLETED successfully."
            ]
        },
        {
            "name": "scenario_f_warehouse_logistics",
            "files": ["dispatcher.asl", "robot_alpha.asl"],
            "expected": [
                "Dispatcher: Warehouse order assignment in progress...",
                "Dispatcher: Assigning order: Package_A destined for: Zone_North",
                "RobotAlpha: Handling Package_A for Zone_North . Initial battery: 100",
                "RobotAlpha: Delivery of Package_A completed in Zone_North . Remaining battery: 65",
                "RobotAlpha: Handling Package_B for Zone_South . Initial battery: 65",
                "RobotAlpha: Delivery of Package_B completed in Zone_South . Remaining battery: 30"
            ]
        },
        {
            "name": "scenario_g_complex_mas",
            "files": ["coordinator.asl", "worker_alpha.asl", "worker_beta.asl"],
            "expected": [
                "Coordinator: Starting complex MAS system...",
                "Coordinator: Calculated input list length:",
                "Coordinator: Reversed list via internal action:",
                "Coordinator: Background supervision activated (parallel goal)!",
                "Coordinator: Assigning task from head of cons list:",
                "WorkerAlpha: Received cons task:",
                "WorkerAlpha: Applied annotation to task:",
                "Coordinator: All tasks in the cons list have been distributed!"
            ]
        },
        {
            "name": "scenario_h_epistemic_sources",
            "files": ["sensor_agent.asl", "controller.asl"],
            "expected": [
                "SensorAgent: Sensor initialization completed.",
                "Controller: Detected obstacle in direction:  north",
                "Controller: Epistemic source unified for obstacle:  sensor_agent",
                "Controller: [TEST PASSED 1] Dynamic source unification from tell succeeded!",
                "Controller: Received temperature reading:  23.500000",
                "Controller: Verified internal status with source(self):  active",
                "Controller: [TEST PASSED 2] Asymmetric subset matching and source(self) query succeeded!",
                "Controller: Received monitoring goal sent by:  sensor_agent",
                "Controller: [TEST PASSED 3] Epistemic tracking in achieve goal succeeded!",
                "Controller: ALL EPISTEMIC VERIFICATIONS SCENARIO H COMPLETED SUCCESSFULLY."
            ]
        }
    ]

    all_passed = True
    scenarios_dir = TESTS_DIR / "mas_scenarios"

    # Create symlink to CPP_LIB in BUILD_TMP_DIR so that '#include "../CPP_LIB/bdi_core.hpp"' always resolves
    cpp_lib_link = BUILD_TMP_DIR / "CPP_LIB"
    if not cpp_lib_link.exists():
        try:
            cpp_lib_link.symlink_to(TRANSPILER_DIR / "CPP_LIB", target_is_directory=True)
        except OSError:
            pass

    for sc in scenarios:
        sc_name = sc["name"]
        print(f"\n--- Scenario: {sc_name} ---")
        out_dir = BUILD_TMP_DIR / sc_name
        out_dir.mkdir(parents=True, exist_ok=True)

        asl_paths = [str(scenarios_dir / sc_name / f) for f in sc["files"]]
        try:
            compile_mas(asl_paths, output_dir=str(out_dir), mode="standalone")
        except Exception as e:
            print(f"[-] [ERROR] Transpilation failed for {sc_name}: {e}")
            all_passed = False
            continue

        main_cpp = out_dir / "main.cpp"
        exe_bin = out_dir / "mas_sim"
        cmd_build = [
            "g++", "-std=c++17", "-pthread",
            f"-I{TRANSPILER_DIR}",
            f"-I{TRANSPILER_DIR}/CPP_LIB",
            f"-I{TRANSPILER_DIR}/CPP_LIB/agent",
            f"-I{out_dir}",
            str(main_cpp), "-o", str(exe_bin)
        ]
        res_build = subprocess.run(cmd_build, stdout=subprocess.PIPE, stderr=subprocess.PIPE, text=True)
        if res_build.returncode != 0:
            print(f"[-] [ERROR] C++ compilation failed for {sc_name}:\n{res_build.stderr}")
            all_passed = False
            continue

        try:
            res_run = subprocess.run([str(exe_bin)], stdout=subprocess.PIPE, stderr=subprocess.PIPE, text=True, timeout=10)
            output = res_run.stdout
        except subprocess.TimeoutExpired:
            print(f"[-] [TIMEOUT] Scenario {sc_name} exceeded 10s timeout!")
            all_passed = False
            continue

        scenario_ok = True
        for token in sc["expected"]:
            if token in output:
                print(f"  [PASSED] Token found: '{token[:60]}...'")
            else:
                print(f"  [FAILED] Missing token: '{token}'")
                scenario_ok = False

        if scenario_ok:
            print(f"[+] Scenario '{sc_name}': OK.")
        else:
            print(f"[-] Scenario '{sc_name}': FAILED.")
            all_passed = False

    return all_passed

def main():
    start_time = time.time()
    BUILD_TMP_DIR.mkdir(parents=True, exist_ok=True)

    print("=" * 70)
    print(" GLOBAL BDI MULTI-AGENT & TRANSPILER TEST SUITE")
    print("=" * 70)

    p1 = run_python_unit_tests()
    p2 = run_cpp_resolution_test()
    p3 = run_cpp_functional_validation()
    p4 = run_mas_scenarios()

    # Clean up temporary build folder
    if BUILD_TMP_DIR.exists():
        shutil.rmtree(BUILD_TMP_DIR)

    elapsed = time.time() - start_time

    print("\n" + "=" * 70)
    print(" FINAL TEST SUITE SUMMARY")
    print("=" * 70)
    print(f"  1. Python Unit Tests:        {'PASSED' if p1 else 'FAILED'}")
    print(f"  2. C++ Resolution Test:      {'PASSED' if p2 else 'FAILED'}")
    print(f"  3. Functional Validation:    {'PASSED' if p3 else 'FAILED'}")
    print(f"  4. Multi-Agent Scenarios:    {'PASSED (8/8)' if p4 else 'FAILED'}")
    print(f"  Total Execution Time:        {elapsed:.2f} seconds")
    print("=" * 70)

    if p1 and p2 and p3 and p4:
        print("\n>>> ALL TESTS COMPLETED SUCCESSFULLY! <<<\n")
        sys.exit(0)
    else:
        print("\n>>> SOME TESTS FAILED. CHECK LOGS ABOVE. <<<\n")
        sys.exit(1)

if __name__ == "__main__":
    main()

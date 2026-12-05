#!/usr/bin/env python3
"""Transpile the parity workload and cleaner_robot.asl into parity/generated.

The output directory is private to the comparison: tracked generated files are never touched.
"""
import sys
from pathlib import Path

HERE = Path(__file__).resolve().parent
REPO = HERE.parents[2]
sys.path.insert(0, str(REPO / "TRANSPILER"))

from Transpiler import compile_mas  # noqa: E402

compile_mas([str(HERE / "parity_workload.asl"), str(REPO / "TRANSPILER" / "cleaner_robot.asl")],
            output_dir=str(HERE / "generated"),
            mode="standalone")

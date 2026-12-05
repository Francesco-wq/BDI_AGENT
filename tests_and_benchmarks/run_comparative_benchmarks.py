#!/usr/bin/env python3
"""
tests_and_benchmarks/run_comparative_benchmarks.py

Multi-Agent Comparative Benchmark Orchestrator, CSV Collector & Chart Generator
Compares VESNAPRO (C++17 Transpiler) vs JASON 3.3.0 (Java 25) across all 5 Workbenches
by scaling the number of concurrent BDI agents (N) over multiple independent runs.

Outputs:
  1. tests_and_benchmarks/results/benchmark_raw_runs.csv       (Every individual run measurement)
  2. tests_and_benchmarks/results/benchmark_summary_stats.csv  (Aggregated mean, median, std, p95, p99, speedup)
  3. tests_and_benchmarks/results/BENCHMARK_COMPARISON_REPORT.md (Detailed comparative report & crossover analysis)
  4. tests_and_benchmarks/results/plots/*.{svg,pdf,png}        (Publication-quality vector & raster comparative charts)
"""

import argparse
import csv
import math
import os
import shutil
import subprocess
import sys
import time
from collections import defaultdict
from pathlib import Path
from typing import Dict, List, Tuple

import numpy as np

REPO_ROOT = Path(__file__).resolve().parent.parent
TRANSPILER_DIR = REPO_ROOT / "TRANSPILER"
JASON_DIR = REPO_ROOT / "tests_and_benchmarks" / "jason_comparison"
BUILD_TMP_DIR = REPO_ROOT / "tests_and_benchmarks" / "build_tmp"
RESULTS_DIR = REPO_ROOT / "tests_and_benchmarks" / "results"
PLOTS_DIR = RESULTS_DIR / "plots"

DEFAULT_AGENTS = [1, 10, 25, 50, 100, 250, 500, 1000, 2500, 5000]
DEFAULT_RUNS = 10
DEFAULT_WORKBENCHES = ["WB1", "WB2", "WB3", "WB4", "WB5"]

TEST_LABELS = {
    "wb1_idle_tick": "WB1.1 Idle Tick (Zero Load)",
    "wb1_plan_trigger": "WB1.2 Plan Trigger + Unify + Guard",
    "wb1_plan_step": "WB1.3 Plan Step + Belief Mutation",
    "wb1_sld_naf": "WB1.4 Deductive SLD + NAF Guard",
    "wb1_mixed_frame_tick": "WB1.5 Mixed Simulation Frame Tick",
    "wb2_swarm_memory_idle": "WB2.1 Swarm Instantiation & Idle Heap",
    "wb2_swarm_memory_active": "WB2.2 Active Swarm Deliberation & Peak Heap",
    "wb3_bb_scaling": "WB3.1 High-Density BeliefBase Update & Query",
    "wb3_deep_sld": "WB3.2 Deep Recursive SLD Graph Resolution",
    "wb3_plan_library": "WB3.3 50-Plan Candidate Library Worst-Case Scan",
    "wb3_msg_flooding": "WB3.4 Multi-Agent KQML Message Flooding",
    "wb3_intention_stack": "WB3.5 Intention Stack Nesting (10 Levels)",
    "wb4_compound_unify": "WB4.1 Nested Compound Term Unification",
    "wb4_list_deconstruct": "WB4.2 Recursive [Head|Tail] List Deconstruction",
    "wb5_perception_churn": "WB5.1 High-Frequency Perception Churn",
    "wb5_multi_intention": "WB5.2 Multi-Intention Round-Robin Interleaving",
    "wb5_parity_workload": "WB5.3 End-to-End Recursive ASL Loop Workload",
}


# ==============================================================================
# 1. COMPILATION & EXECUTION HARNESS
# ==============================================================================
def compile_harnesses() -> Tuple[Path, Path]:
    BUILD_TMP_DIR.mkdir(parents=True, exist_ok=True)
    bin_dir = JASON_DIR / "bin"
    bin_dir.mkdir(parents=True, exist_ok=True)

    cpp_src = JASON_DIR / "multi_agent_bench.cpp"
    cpp_bin = BUILD_TMP_DIR / "run_multi_agent_bench"

    print("[*] Compiling VESNAPRO C++17 Multi-Agent Benchmark (-O3)...")
    cmd_cpp = [
        "g++", "-std=c++17", "-O3",
        f"-I{TRANSPILER_DIR}",
        f"-I{TRANSPILER_DIR}/CPP_LIB",
        f"-I{TRANSPILER_DIR}/CPP_LIB/agent",
        f"-I{TRANSPILER_DIR}/generated_cpp_file",
        str(cpp_src),
        "-o", str(cpp_bin),
    ]
    res_cpp = subprocess.run(cmd_cpp, capture_output=True, text=True)
    if res_cpp.returncode != 0:
        print("[-] [ERROR] C++ compilation failed:\n", res_cpp.stderr)
        sys.exit(1)

    print("[*] Compiling JASON 3.3.0 Java Multi-Agent Benchmark...")
    java_src = JASON_DIR / "MultiAgentBench.java"
    jason_jar = JASON_DIR / "lib" / "jason.jar"
    cmd_java = [
        "java", "--module", "jdk.compiler/com.sun.tools.javac.Main",
        "-d", str(bin_dir),
        "-cp", str(jason_jar),
        str(java_src),
    ]
    res_java = subprocess.run(cmd_java, capture_output=True, text=True)
    if res_java.returncode != 0:
        print("[-] [ERROR] Java compilation failed:\n", res_java.stderr)
        sys.exit(1)

    return cpp_bin, bin_dir


def parse_bench_lines(stdout_text: str) -> List[Dict]:
    rows = []
    for line in stdout_text.splitlines():
        if not line.startswith("[BENCH_CSV]"):
            continue
        payload = line.replace("[BENCH_CSV]", "").strip()
        parts = [p.strip() for p in payload.split(",")]
        if len(parts) != 14:
            continue
        rows.append({
            "engine": parts[0],
            "workbench": parts[1],
            "test_name": parts[2],
            "agent_count": int(parts[3]),
            "run_id": int(parts[4]),
            "total_time_ms": float(parts[5]),
            "per_agent_us": float(parts[6]),
            "throughput_ops_sec": float(parts[7]),
            "memory_total_mb": float(parts[8]),
            "memory_per_agent_kb": float(parts[9]),
            "rss_mb": float(parts[10]),
            "pct_60fps": float(parts[11]),
            "pct_120fps": float(parts[12]),
            "pct_ai_budget": float(parts[13]),
        })
    return rows


def execute_benchmarks(
    cpp_bin: Path,
    java_bin_dir: Path,
    agents: List[int],
    runs: int,
    workbenches: List[str],
) -> List[Dict]:
    agents_arg = ",".join(str(a) for a in agents)
    wbs_arg = ",".join(workbenches)
    all_rows: List[Dict] = []

    print(f"\n[*] Running VESNAPRO (C++17) across N = {agents} ({runs} runs per config)...")
    t0 = time.time()
    res_cpp = subprocess.run(
        [str(cpp_bin), "--agents", agents_arg, "--runs", str(runs), "--workbenches", wbs_arg],
        capture_output=True,
        text=True,
    )
    if res_cpp.returncode != 0:
        print("[-] [ERROR] VESNAPRO execution failed:\n", res_cpp.stderr)
        sys.exit(1)
    cpp_rows = parse_bench_lines(res_cpp.stdout)
    all_rows.extend(cpp_rows)
    print(f"[+] VESNAPRO completed {len(cpp_rows)} measurements in {time.time() - t0:.2f}s.")

    print(f"\n[*] Running JASON 3.3.0 (Java 25) across N = {agents} ({runs} runs per config)...")
    t1 = time.time()
    jason_jar = JASON_DIR / "lib" / "jason.jar"
    cp = f"{java_bin_dir}:{jason_jar}"
    res_java = subprocess.run(
        [
            "java", "-Xmx4G", "-cp", cp,
            "jason_comparison.MultiAgentBench",
            "--agents", agents_arg,
            "--runs", str(runs),
            "--workbenches", wbs_arg,
        ],
        capture_output=True,
        text=True,
    )
    if res_java.returncode != 0:
        print("[-] [ERROR] JASON execution failed:\n", res_java.stderr)
        sys.exit(1)
    java_rows = parse_bench_lines(res_java.stdout)
    all_rows.extend(java_rows)
    print(f"[+] JASON completed {len(java_rows)} measurements in {time.time() - t1:.2f}s.")

    return all_rows


# ==============================================================================
# 2. CSV PERSISTENCE & STATISTICAL AGGREGATION
# ==============================================================================
def save_raw_csv(rows: List[Dict], path: Path) -> None:
    path.parent.mkdir(parents=True, exist_ok=True)
    fieldnames = [
        "engine", "workbench", "test_name", "agent_count", "run_id",
        "total_time_ms", "per_agent_us", "throughput_ops_sec",
        "memory_total_mb", "memory_per_agent_kb", "rss_mb",
        "pct_60fps", "pct_120fps", "pct_ai_budget",
    ]
    with open(path, "w", newline="", encoding="utf-8") as f:
        writer = csv.DictWriter(f, fieldnames=fieldnames)
        writer.writeheader()
        writer.writerows(rows)
    print(f"[+] Raw measurements saved to: {path.relative_to(REPO_ROOT)} ({len(rows)} rows)")


def load_raw_csv(path: Path) -> List[Dict]:
    rows = []
    with open(path, "r", encoding="utf-8") as f:
        reader = csv.DictReader(f)
        for r in reader:
            rows.append({
                "engine": r["engine"],
                "workbench": r["workbench"],
                "test_name": r["test_name"],
                "agent_count": int(r["agent_count"]),
                "run_id": int(r["run_id"]),
                "total_time_ms": float(r["total_time_ms"]),
                "per_agent_us": float(r["per_agent_us"]),
                "throughput_ops_sec": float(r["throughput_ops_sec"]),
                "memory_total_mb": float(r["memory_total_mb"]),
                "memory_per_agent_kb": float(r["memory_per_agent_kb"]),
                "rss_mb": float(r["rss_mb"]),
                "pct_60fps": float(r["pct_60fps"]),
                "pct_120fps": float(r["pct_120fps"]),
                "pct_ai_budget": float(r["pct_ai_budget"]),
            })
    return rows


def compute_summary_stats(rows: List[Dict], summary_csv_path: Path) -> List[Dict]:
    grouped: Dict[Tuple[str, str, int, str], List[Dict]] = defaultdict(list)
    keys_order = []
    seen_keys = set()

    for r in rows:
        base_key = (r["workbench"], r["test_name"], r["agent_count"])
        if base_key not in seen_keys:
            seen_keys.add(base_key)
            keys_order.append(base_key)
        grouped[(r["workbench"], r["test_name"], r["agent_count"], r["engine"])].append(r)

    def calc_metrics(items: List[Dict]) -> Dict[str, float]:
        if not items:
            return {
                "runs": 0, "mean_ms": 0.0, "median_ms": 0.0, "std_ms": 0.0,
                "min_ms": 0.0, "max_ms": 0.0, "p95_ms": 0.0, "p99_ms": 0.0,
                "per_agent_us": 0.0, "throughput": 0.0,
                "mem_mb": 0.0, "mem_per_agent_kb": 0.0, "rss_mb": 0.0,
                "pct_60fps": 0.0, "pct_120fps": 0.0, "pct_ai_budget": 0.0,
            }
        times = np.array([x["total_time_ms"] for x in items], dtype=float)
        per_ag = np.array([x["per_agent_us"] for x in items], dtype=float)
        tput = np.array([x["throughput_ops_sec"] for x in items], dtype=float)
        mem_mb = np.array([x["memory_total_mb"] for x in items], dtype=float)
        mem_kb = np.array([x["memory_per_agent_kb"] for x in items], dtype=float)
        rss = np.array([x["rss_mb"] for x in items], dtype=float)

        mean_ms = float(np.mean(times))
        return {
            "runs": len(items),
            "mean_ms": mean_ms,
            "median_ms": float(np.median(times)),
            "std_ms": float(np.std(times, ddof=1)) if len(times) > 1 else 0.0,
            "min_ms": float(np.min(times)),
            "max_ms": float(np.max(times)),
            "p95_ms": float(np.percentile(times, 95)),
            "p99_ms": float(np.percentile(times, 99)),
            "per_agent_us": float(np.median(per_ag)),
            "throughput": float(np.median(tput)),
            "mem_mb": float(np.median(mem_mb)),
            "mem_per_agent_kb": float(np.median(mem_kb)),
            "rss_mb": float(np.median(rss)),
            "pct_60fps": (mean_ms / 16.6667) * 100.0,
            "pct_120fps": (mean_ms / 8.3333) * 100.0,
            "pct_ai_budget": (mean_ms / 1.5000) * 100.0,
        }

    summary_rows = []
    for wb, tname, n_agents in sorted(keys_order, key=lambda x: (x[0], x[1], x[2])):
        v_stats = calc_metrics(grouped.get((wb, tname, n_agents, "VESNAPRO"), []))
        j_stats = calc_metrics(grouped.get((wb, tname, n_agents, "JASON"), []))

        speedup_mean = (
            j_stats["mean_ms"] / v_stats["mean_ms"]
            if v_stats["mean_ms"] > 0 and j_stats["mean_ms"] > 0
            else 0.0
        )
        speedup_median = (
            j_stats["median_ms"] / v_stats["median_ms"]
            if v_stats["median_ms"] > 0 and j_stats["median_ms"] > 0
            else 0.0
        )
        mem_ratio = (
            j_stats["mem_mb"] / v_stats["mem_mb"]
            if v_stats["mem_mb"] > 0 and j_stats["mem_mb"] > 0
            else 0.0
        )

        summary_rows.append({
            "workbench": wb,
            "test_name": tname,
            "agent_count": n_agents,
            "runs": v_stats["runs"],
            "vesnapro_mean_ms": round(v_stats["mean_ms"], 6),
            "vesnapro_median_ms": round(v_stats["median_ms"], 6),
            "vesnapro_std_ms": round(v_stats["std_ms"], 6),
            "vesnapro_p95_ms": round(v_stats["p95_ms"], 6),
            "vesnapro_p99_ms": round(v_stats["p99_ms"], 6),
            "vesnapro_per_agent_us": round(v_stats["per_agent_us"], 4),
            "vesnapro_throughput": round(v_stats["throughput"], 2),
            "vesnapro_mem_mb": round(v_stats["mem_mb"], 4),
            "vesnapro_mem_per_agent_kb": round(v_stats["mem_per_agent_kb"], 3),
            "vesnapro_rss_mb": round(v_stats["rss_mb"], 2),
            "vesnapro_pct_60fps": round(v_stats["pct_60fps"], 4),
            "vesnapro_pct_ai_budget": round(v_stats["pct_ai_budget"], 4),
            "jason_mean_ms": round(j_stats["mean_ms"], 6),
            "jason_median_ms": round(j_stats["median_ms"], 6),
            "jason_std_ms": round(j_stats["std_ms"], 6),
            "jason_p95_ms": round(j_stats["p95_ms"], 6),
            "jason_p99_ms": round(j_stats["p99_ms"], 6),
            "jason_per_agent_us": round(j_stats["per_agent_us"], 4),
            "jason_throughput": round(j_stats["throughput"], 2),
            "jason_mem_mb": round(j_stats["mem_mb"], 4),
            "jason_mem_per_agent_kb": round(j_stats["mem_per_agent_kb"], 3),
            "jason_rss_mb": round(j_stats["rss_mb"], 2),
            "jason_pct_60fps": round(j_stats["pct_60fps"], 4),
            "jason_pct_ai_budget": round(j_stats["pct_ai_budget"], 4),
            "speedup_mean_x": round(speedup_mean, 2),
            "speedup_median_x": round(speedup_median, 2),
            "memory_reduction_x": round(mem_ratio, 2),
        })

    summary_csv_path.parent.mkdir(parents=True, exist_ok=True)
    with open(summary_csv_path, "w", newline="", encoding="utf-8") as f:
        writer = csv.DictWriter(f, fieldnames=list(summary_rows[0].keys()))
        writer.writeheader()
        writer.writerows(summary_rows)
    print(f"[+] Summary statistics saved to: {summary_csv_path.relative_to(REPO_ROOT)} ({len(summary_rows)} rows)")
    return summary_rows


# ==============================================================================
# 3. PUBLICATION-QUALITY VECTOR CHART GENERATOR (SVG + PDF + 300-DPI PNG)
# ==============================================================================
class SvgChartBuilder:
    """Generates clean scientific SVG charts and converts them to PDF and 300-DPI PNG."""

    COLOR_VESNA = "#0072B2"      # Scientific Blue (Okabe-Ito colorblind-safe)
    COLOR_JASON = "#D55E00"      # Scientific Vermilion/Orange
    COLOR_AI_BUDGET = "#009E73"  # Bluish Green (1.5 ms AI Slice)
    COLOR_120FPS = "#E69F00"     # Amber (8.33 ms 120 FPS)
    COLOR_60FPS = "#CC79A7"      # Reddish Purple (16.66 ms 60 FPS)

    @staticmethod
    def _escape(s: str) -> str:
        return (
            s.replace("&", "&amp;")
            .replace("<", "&lt;")
            .replace(">", "&gt;")
            .replace('"', "&quot;")
        )

    @staticmethod
    def save_and_convert(svg_content: str, base_path: Path) -> None:
        base_path.parent.mkdir(parents=True, exist_ok=True)
        svg_path = base_path.with_suffix(".svg")
        pdf_path = base_path.with_suffix(".pdf")
        png_path = base_path.with_suffix(".png")

        with open(svg_path, "w", encoding="utf-8") as f:
            f.write(svg_content)

        if shutil.which("rsvg-convert"):
            subprocess.run(["rsvg-convert", "-f", "pdf", "-o", str(pdf_path), str(svg_path)], check=False)
            subprocess.run(
                ["rsvg-convert", "-f", "png", "-d", "300", "-p", "300", "-o", str(png_path), str(svg_path)],
                check=False,
            )

    @classmethod
    def render_subplot_panel(
        cls,
        x0: float,
        y0: float,
        w: float,
        h: float,
        title: str,
        x_vals: List[int],
        y_vesna: List[float],
        err_vesna: List[float],
        y_jason: List[float],
        err_jason: List[float],
        y_label: str,
        log_x: bool = True,
        log_y: bool = True,
        thresholds: List[Tuple[float, str, str]] = None,
    ) -> str:
        pad_l, pad_r, pad_t, pad_b = 72, 24, 38, 52
        pw = w - pad_l - pad_r
        ph = h - pad_t - pad_b
        px0 = x0 + pad_l
        py0 = y0 + pad_t

        all_y = [v for v in (y_vesna + y_jason) if v > 0]
        if thresholds:
            all_y.extend([t[0] for t in thresholds if t[0] > 0])
        if not all_y:
            all_y = [0.001, 10.0]

        if log_y:
            min_exp = math.floor(math.log10(min(all_y) * 0.7))
            max_exp = math.ceil(math.log10(max(all_y) * 1.4))
            if max_exp <= min_exp:
                max_exp = min_exp + 1
            y_min, y_max = 10 ** min_exp, 10 ** max_exp
        else:
            y_min = 0.0
            y_max = max(all_y) * 1.15
            if y_max <= 0:
                y_max = 1.0

        x_min, x_max = min(x_vals), max(x_vals)

        def map_x(xv: float) -> float:
            if log_x:
                if xv <= 0:
                    xv = 1.0
                lo, hi = math.log10(max(1.0, x_min)), math.log10(max(10.0, x_max))
                return px0 + ((math.log10(xv) - lo) / (hi - lo)) * pw if hi > lo else px0 + pw / 2
            return px0 + ((xv - x_min) / (x_max - x_min)) * pw if x_max > x_min else px0 + pw / 2

        def map_y(yv: float) -> float:
            if log_y:
                yv = max(yv, y_min)
                lo, hi = math.log10(y_min), math.log10(y_max)
                return py0 + ph - ((math.log10(yv) - lo) / (hi - lo)) * ph
            yv = max(0.0, min(yv, y_max))
            return py0 + ph - (yv / y_max) * ph

        out = []
        # Panel background
        out.append(f'<rect x="{px0:.1f}" y="{py0:.1f}" width="{pw:.1f}" height="{ph:.1f}" fill="#FAFAFC" stroke="#CBD5E1" stroke-width="1.2"/>')

        # Y grid & ticks
        if log_y:
            for exp in range(min_exp, max_exp + 1):
                val = 10 ** exp
                gy = map_y(val)
                out.append(f'<line x1="{px0:.1f}" y1="{gy:.1f}" x2="{px0 + pw:.1f}" y2="{gy:.1f}" stroke="#E2E8F0" stroke-width="1" stroke-dasharray="3,3"/>')
                lbl = f"{val:g}" if val >= 0.01 else f"10^{exp}"
                out.append(f'<text x="{px0 - 8:.1f}" y="{gy + 4:.1f}" text-anchor="end" font-family="DejaVu Sans, Arial, sans-serif" font-size="12.5" fill="#334155">{lbl}</text>')
        else:
            steps = 5
            for s in range(steps + 1):
                val = (y_max / steps) * s
                gy = map_y(val)
                out.append(f'<line x1="{px0:.1f}" y1="{gy:.1f}" x2="{px0 + pw:.1f}" y2="{gy:.1f}" stroke="#E2E8F0" stroke-width="1" stroke-dasharray="3,3"/>')
                lbl = f"{val:.1f}" if y_max < 50 else f"{val:.0f}"
                out.append(f'<text x="{px0 - 8:.1f}" y="{gy + 4:.1f}" text-anchor="end" font-family="DejaVu Sans, Arial, sans-serif" font-size="12.5" fill="#334155">{lbl}</text>')

        # X grid & ticks
        if log_x:
            shown_x = [x for x in x_vals if x in (1, 10, 50, 100, 500, 1000, 5000)]
        else:
            shown_x = [x for x in x_vals if x in (1, 1000, 2500, 5000)]
        for xv in shown_x:
            gx = map_x(xv)
            out.append(f'<line x1="{gx:.1f}" y1="{py0:.1f}" x2="{gx:.1f}" y2="{py0 + ph:.1f}" stroke="#EDF2F7" stroke-width="1"/>')
            out.append(f'<line x1="{gx:.1f}" y1="{py0 + ph:.1f}" x2="{gx:.1f}" y2="{py0 + ph + 4:.1f}" stroke="#475569" stroke-width="1"/>')
            out.append(f'<text x="{gx:.1f}" y="{py0 + ph + 17:.1f}" text-anchor="middle" font-family="DejaVu Sans, Arial, sans-serif" font-size="12" fill="#334155">{xv}</text>')

        # Threshold lines
        if thresholds:
            for t_val, t_label, t_col in thresholds:
                if y_min <= t_val <= y_max:
                    ty = map_y(t_val)
                    out.append(f'<line x1="{px0:.1f}" y1="{ty:.1f}" x2="{px0 + pw:.1f}" y2="{ty:.1f}" stroke="{t_col}" stroke-width="1.8" stroke-dasharray="6,4"/>')
                    out.append(f'<text x="{px0 + 6:.1f}" y="{ty - 5:.1f}" font-family="DejaVu Sans, Arial, sans-serif" font-size="11.5" font-weight="bold" fill="{t_col}">{cls._escape(t_label)}</text>')

        # Shaded error bands (+/- 1 std)
        def draw_series(xs, ys, errs, color, is_dashed=False):
            pts = [(map_x(x), map_y(y)) for x, y in zip(xs, ys) if y > 0]
            if not pts:
                return
            upper_pts = []
            lower_pts = []
            for x, y, e in zip(xs, ys, errs):
                if y <= 0:
                    continue
                upper_pts.append((map_x(x), map_y(y + e)))
                lower_pts.append((map_x(x), map_y(max(y * 0.1 if log_y else 0.0, y - e))))
            if len(upper_pts) >= 2:
                poly = " ".join(f"{px:.1f},{py:.1f}" for px, py in (upper_pts + list(reversed(lower_pts))))
                out.append(f'<polygon points="{poly}" fill="{color}" fill-opacity="0.16" stroke="none"/>')

            path_d = "M " + " L ".join(f"{px:.1f},{py:.1f}" for px, py in pts)
            dash = 'stroke-dasharray="5,3"' if is_dashed else ""
            out.append(f'<path d="{path_d}" fill="none" stroke="{color}" stroke-width="2.6" {dash}/>')
            for px, py in pts:
                out.append(f'<circle cx="{px:.1f}" cy="{py:.1f}" r="4.0" fill="{color}" stroke="#FFFFFF" stroke-width="1.2"/>')

        draw_series(x_vals, y_jason, err_jason, cls.COLOR_JASON, is_dashed=False)
        draw_series(x_vals, y_vesna, err_vesna, cls.COLOR_VESNA, is_dashed=False)

        # Titles & Axis labels
        out.append(f'<text x="{px0 + pw / 2:.1f}" y="{y0 + 22:.1f}" text-anchor="middle" font-family="DejaVu Sans, Arial, sans-serif" font-size="14.5" font-weight="bold" fill="#0F172A">{cls._escape(title)}</text>')
        out.append(f'<text x="{px0 + pw / 2:.1f}" y="{y0 + h - 8:.1f}" text-anchor="middle" font-family="DejaVu Sans, Arial, sans-serif" font-size="13" fill="#1E293B">Number of Concurrent BDI Agents (N)</text>')
        yc = py0 + ph / 2
        xc = x0 + 16
        out.append(f'<text x="{xc:.1f}" y="{yc:.1f}" text-anchor="middle" transform="rotate(-90 {xc:.1f} {yc:.1f})" font-family="DejaVu Sans, Arial, sans-serif" font-size="13" fill="#1E293B">{cls._escape(y_label)}</text>')

        return "\n".join(out)

    @classmethod
    def render_legend(cls, x: float, y: float) -> str:
        return f"""
        <g transform="translate({x:.1f}, {y:.1f})">
          <rect x="0" y="0" width="420" height="30" rx="5" fill="#FFFFFF" stroke="#CBD5E1" stroke-width="1"/>
          <line x1="14" y1="15" x2="42" y2="15" stroke="{cls.COLOR_VESNA}" stroke-width="2.8"/>
          <circle cx="28" cy="15" r="4.2" fill="{cls.COLOR_VESNA}" stroke="#FFF" stroke-width="1"/>
          <text x="50" y="20" font-family="DejaVu Sans, Arial, sans-serif" font-size="13.5" font-weight="bold" fill="#0F172A">VESNAPRO (C++17)</text>
          <line x1="215" y1="15" x2="243" y2="15" stroke="{cls.COLOR_JASON}" stroke-width="2.8"/>
          <circle cx="229" cy="15" r="4.2" fill="{cls.COLOR_JASON}" stroke="#FFF" stroke-width="1"/>
          <text x="251" y="20" font-family="DejaVu Sans, Arial, sans-serif" font-size="13.5" font-weight="bold" fill="#0F172A">Jason 3.3.0 (Java 25)</text>
        </g>
        """


def generate_all_charts(summary_rows: List[Dict], plots_dir: Path) -> List[Path]:
    plots_dir.mkdir(parents=True, exist_ok=True)
    by_test: Dict[str, List[Dict]] = defaultdict(list)
    for r in summary_rows:
        by_test[r["test_name"]].append(r)
    for k in by_test:
        by_test[k].sort(key=lambda x: x["agent_count"])

    generated_files = []

    def get_series(test_name: str, field_v: str, field_v_err: str, field_j: str, field_j_err: str):
        items = by_test.get(test_name, [])
        xs = [x["agent_count"] for x in items]
        yv = [x[field_v] for x in items]
        ev = [x[field_v_err] if field_v_err else 0.0 for x in items]
        yj = [x[field_j] for x in items]
        ej = [x[field_j_err] if field_j_err else 0.0 for x in items]
        return xs, yv, ev, yj, ej

    # --------------------------------------------------------------------------
    # CHART 1: WB1 Mixed Frame Budget Scaling (Log-Log + Linear side-by-side)
    # --------------------------------------------------------------------------
    if "wb1_mixed_frame_tick" in by_test:
        xs, yv, ev, yj, ej = get_series(
            "wb1_mixed_frame_tick", "vesnapro_mean_ms", "vesnapro_std_ms", "jason_mean_ms", "jason_std_ms"
        )
        thresholds = [
            (1.5, "1.5 ms (AI Slice Budget)", SvgChartBuilder.COLOR_AI_BUDGET),
            (8.333, "8.33 ms (120 FPS Frame)", SvgChartBuilder.COLOR_120FPS),
            (16.667, "16.67 ms (60 FPS Frame)", SvgChartBuilder.COLOR_60FPS),
        ]
        w, h = 980, 460
        svg = [
            f'<svg xmlns="http://www.w3.org/2000/svg" width="{w}" height="{h}" viewBox="0 0 {w} {h}">',
            f'<rect width="{w}" height="{h}" fill="#FFFFFF"/>',
            f'<text x="{w/2}" y="26" text-anchor="middle" font-family="DejaVu Sans, Arial, sans-serif" font-size="17" font-weight="bold" fill="#0F172A">WB1.5: Frame Time vs. Real-Time Budgets</text>',
            SvgChartBuilder.render_legend(w / 2 - 210, 36),
            SvgChartBuilder.render_subplot_panel(
                10, 72, 475, 375,
                "Log-Log Scale (1 to 5,000 Agents)",
                xs, yv, ev, yj, ej,
                "Frame Time (ms)",
                log_x=True, log_y=True, thresholds=thresholds,
            ),
            SvgChartBuilder.render_subplot_panel(
                495, 72, 475, 375,
                "Linear Scale (Latency Divergence)",
                xs, yv, ev, yj, ej,
                "Frame Time (ms)",
                log_x=False, log_y=False, thresholds=thresholds,
            ),
            "</svg>",
        ]
        out_base = plots_dir / "wb1_frame_budget_scaling"
        SvgChartBuilder.save_and_convert("\n".join(svg), out_base)
        generated_files.append(out_base.with_suffix(".png"))

    # --------------------------------------------------------------------------
    # CHART 2: WB1 Deliberative Phases Breakdown (2x2 Grid)
    # --------------------------------------------------------------------------
    wb1_phases = [
        ("wb1_idle_tick", "1.1 Idle Tick (Zero Load)"),
        ("wb1_plan_trigger", "1.2 Plan Trigger + Unify + Guard"),
        ("wb1_plan_step", "1.3 Plan Step + Belief Mutation"),
        ("wb1_sld_naf", "1.4 Deductive SLD + NAF Guard"),
    ]
    if any(p[0] in by_test for p in wb1_phases):
        w, h = 980, 760
        svg = [
            f'<svg xmlns="http://www.w3.org/2000/svg" width="{w}" height="{h}" viewBox="0 0 {w} {h}">',
            f'<rect width="{w}" height="{h}" fill="#FFFFFF"/>',
            f'<text x="{w/2}" y="26" text-anchor="middle" font-family="DejaVu Sans, Arial, sans-serif" font-size="17" font-weight="bold" fill="#0F172A">WB1: Scaling Across Deliberative Phases</text>',
            SvgChartBuilder.render_legend(w / 2 - 210, 36),
        ]
        coords = [(10, 72), (495, 72), (10, 415), (495, 415)]
        for (tname, title), (cx, cy) in zip(wb1_phases, coords):
            if tname not in by_test:
                continue
            xs, yv, ev, yj, ej = get_series(
                tname, "vesnapro_mean_ms", "vesnapro_std_ms", "jason_mean_ms", "jason_std_ms"
            )
            svg.append(SvgChartBuilder.render_subplot_panel(
                cx, cy, 475, 330, title, xs, yv, ev, yj, ej,
                "Total Squad Time (ms)", log_x=True, log_y=True,
                thresholds=[(1.5, "1.5 ms AI Budget", SvgChartBuilder.COLOR_AI_BUDGET)],
            ))
        svg.append("</svg>")
        out_base = plots_dir / "wb1_phases_scaling"
        SvgChartBuilder.save_and_convert("\n".join(svg), out_base)
        generated_files.append(out_base.with_suffix(".png"))

    # --------------------------------------------------------------------------
    # CHART 3: WB2 Memory Footprint & Heap Scalability (1x2 Grid)
    # --------------------------------------------------------------------------
    if "wb2_swarm_memory_idle" in by_test:
        xs, yv_heap, _, yj_heap, _ = get_series(
            "wb2_swarm_memory_idle", "vesnapro_mem_mb", "", "jason_mem_mb", ""
        )
        _, yv_act, _, yj_act, _ = get_series(
            "wb2_swarm_memory_active", "vesnapro_mem_mb", "", "jason_mem_mb", ""
        )
        w, h = 980, 460
        svg = [
            f'<svg xmlns="http://www.w3.org/2000/svg" width="{w}" height="{h}" viewBox="0 0 {w} {h}">',
            f'<rect width="{w}" height="{h}" fill="#FFFFFF"/>',
            f'<text x="{w/2}" y="26" text-anchor="middle" font-family="DejaVu Sans, Arial, sans-serif" font-size="17" font-weight="bold" fill="#0F172A">WB2: Swarm Dynamic Heap Scaling (1 to 5,000 Agents)</text>',
            SvgChartBuilder.render_legend(w / 2 - 210, 36),
            SvgChartBuilder.render_subplot_panel(
                10, 72, 475, 375,
                "2.1 Idle Swarm Heap (Log-Log MB)",
                xs, yv_heap, [0.0]*len(xs), yj_heap, [0.0]*len(xs),
                "Allocated Heap (MB)", log_x=True, log_y=True,
            ),
            SvgChartBuilder.render_subplot_panel(
                495, 72, 475, 375,
                "2.2 Peak Active Heap (Linear MB)",
                xs, yv_act, [0.0]*len(xs), yj_act, [0.0]*len(xs),
                "Peak Heap (MB)", log_x=False, log_y=False,
            ),
            "</svg>",
        ]
        out_base = plots_dir / "wb2_memory_scaling"
        SvgChartBuilder.save_and_convert("\n".join(svg), out_base)
        generated_files.append(out_base.with_suffix(".png"))

    # --------------------------------------------------------------------------
    # CHART 4: WB3 Cognitive Stress Testing (2x2 Grid)
    # --------------------------------------------------------------------------
    wb3_tests = [
        ("wb3_bb_scaling", "3.1 BeliefBase Update + Query"),
        ("wb3_deep_sld", "3.2 Deep SLD Resolution"),
        ("wb3_plan_library", "3.3 50-Plan Library Scan"),
        ("wb3_msg_flooding", "3.4 KQML Message Flooding"),
    ]
    if any(p[0] in by_test for p in wb3_tests):
        w, h = 980, 760
        svg = [
            f'<svg xmlns="http://www.w3.org/2000/svg" width="{w}" height="{h}" viewBox="0 0 {w} {h}">',
            f'<rect width="{w}" height="{h}" fill="#FFFFFF"/>',
            f'<text x="{w/2}" y="26" text-anchor="middle" font-family="DejaVu Sans, Arial, sans-serif" font-size="17" font-weight="bold" fill="#0F172A">WB3: Cognitive Stress-Testing Scalability</text>',
            SvgChartBuilder.render_legend(w / 2 - 210, 36),
        ]
        coords = [(10, 72), (495, 72), (10, 415), (495, 415)]
        for (tname, title), (cx, cy) in zip(wb3_tests, coords):
            if tname not in by_test:
                continue
            xs, yv, ev, yj, ej = get_series(
                tname, "vesnapro_mean_ms", "vesnapro_std_ms", "jason_mean_ms", "jason_std_ms"
            )
            svg.append(SvgChartBuilder.render_subplot_panel(
                cx, cy, 475, 330, title, xs, yv, ev, yj, ej,
                "Execution Time (ms)", log_x=True, log_y=True,
                thresholds=[(16.667, "16.67 ms (60 FPS)", SvgChartBuilder.COLOR_60FPS)],
            ))
        svg.append("</svg>")
        out_base = plots_dir / "wb3_cognitive_stress_scaling"
        SvgChartBuilder.save_and_convert("\n".join(svg), out_base)
        generated_files.append(out_base.with_suffix(".png"))

    # --------------------------------------------------------------------------
    # CHART 5: WB4 & WB5 Unification, Lists, Churn & Parity Loop (2x2 Grid)
    # --------------------------------------------------------------------------
    wb45_tests = [
        ("wb4_compound_unify", "4.1 Compound Term Unification"),
        ("wb4_list_deconstruct", "4.2 [Head|Tail] List Deconstruction"),
        ("wb5_perception_churn", "5.1 High-Frequency Perception Churn"),
        ("wb5_parity_workload", "5.3 Recursive ASL Loop Workload"),
    ]
    if any(p[0] in by_test for p in wb45_tests):
        w, h = 980, 760
        svg = [
            f'<svg xmlns="http://www.w3.org/2000/svg" width="{w}" height="{h}" viewBox="0 0 {w} {h}">',
            f'<rect width="{w}" height="{h}" fill="#FFFFFF"/>',
            f'<text x="{w/2}" y="26" text-anchor="middle" font-family="DejaVu Sans, Arial, sans-serif" font-size="17" font-weight="bold" fill="#0F172A">WB4 &amp; WB5: Unification, Lists &amp; Perception Churn</text>',
            SvgChartBuilder.render_legend(w / 2 - 210, 36),
        ]
        coords = [(10, 72), (495, 72), (10, 415), (495, 415)]
        for (tname, title), (cx, cy) in zip(wb45_tests, coords):
            if tname not in by_test:
                continue
            xs, yv, ev, yj, ej = get_series(
                tname, "vesnapro_mean_ms", "vesnapro_std_ms", "jason_mean_ms", "jason_std_ms"
            )
            svg.append(SvgChartBuilder.render_subplot_panel(
                cx, cy, 475, 330, title, xs, yv, ev, yj, ej,
                "Execution Time (ms)", log_x=True, log_y=True,
                thresholds=[(16.667, "16.67 ms (60 FPS)", SvgChartBuilder.COLOR_60FPS)],
            ))
        svg.append("</svg>")
        out_base = plots_dir / "wb4_wb5_unify_churn_scaling"
        SvgChartBuilder.save_and_convert("\n".join(svg), out_base)
        generated_files.append(out_base.with_suffix(".png"))

    # --------------------------------------------------------------------------
    # CHART 6: Global Speedup Summary Horizontal Bar Chart (at N = 1000 Agents)
    # --------------------------------------------------------------------------
    target_n = 1000
    bars = []
    for tname, label in TEST_LABELS.items():
        if tname not in by_test:
            continue
        items = by_test[tname]
        match = next((x for x in items if x["agent_count"] == target_n), items[-1])
        sp = match["speedup_mean_x"]
        if tname.startswith("wb2_") and match["memory_reduction_x"] > 0:
            bars.append((label + " (Memory Ratio)", match["memory_reduction_x"], "#009E73"))
        else:
            bars.append((label, sp, SvgChartBuilder.COLOR_VESNA))

    if bars:
        w = 920
        row_h = 34
        pad_t, pad_b, pad_l, pad_r = 72, 48, 345, 95
        h = pad_t + pad_b + len(bars) * row_h
        pw = w - pad_l - pad_r
        max_sp = max(max(b[1] for b in bars) * 1.12, 10.0)

        svg = [
            f'<svg xmlns="http://www.w3.org/2000/svg" width="{w}" height="{h}" viewBox="0 0 {w} {h}">',
            f'<rect width="{w}" height="{h}" fill="#FFFFFF"/>',
            f'<text x="{w/2}" y="28" text-anchor="middle" font-family="DejaVu Sans, Arial, sans-serif" font-size="17" font-weight="bold" fill="#0F172A">VESNAPRO C++17 Speedup vs. Jason 3.3.0 (N = {target_n} Agents)</text>',
            f'<text x="{w/2}" y="50" text-anchor="middle" font-family="DejaVu Sans, Arial, sans-serif" font-size="13" fill="#475569">Execution Speedup (x faster) &amp; Heap Memory Reduction (x lower)</text>',
            f'<rect x="{pad_l}" y="{pad_t}" width="{pw}" height="{len(bars)*row_h}" fill="#FAFAFC" stroke="#CBD5E1" stroke-width="1"/>',
        ]
        for s in range(6):
            val = (max_sp / 5) * s
            gx = pad_l + (val / max_sp) * pw
            svg.append(f'<line x1="{gx:.1f}" y1="{pad_t}" x2="{gx:.1f}" y2="{pad_t + len(bars)*row_h}" stroke="#E2E8F0" stroke-width="1" stroke-dasharray="3,3"/>')
            svg.append(f'<text x="{gx:.1f}" y="{pad_t + len(bars)*row_h + 20}" text-anchor="middle" font-family="DejaVu Sans, Arial, sans-serif" font-size="12.5" fill="#334155">{val:.0f}x</text>')

        for idx, (lbl, val, col) in enumerate(bars):
            by = pad_t + idx * row_h + 5
            bh = row_h - 10
            bw = max(2.0, (val / max_sp) * pw)
            svg.append(f'<text x="{pad_l - 10}" y="{by + bh - 5}" text-anchor="end" font-family="DejaVu Sans, Arial, sans-serif" font-size="12.5" fill="#1E293B">{SvgChartBuilder._escape(lbl)}</text>')
            svg.append(f'<rect x="{pad_l}" y="{by}" width="{bw:.1f}" height="{bh}" rx="3" fill="{col}"/>')
            svg.append(f'<text x="{pad_l + bw + 6:.1f}" y="{by + bh - 5}" font-family="DejaVu Sans, Arial, sans-serif" font-size="12.5" font-weight="bold" fill="#0F172A">{val:.1f}x</text>')

        svg.append("</svg>")
        out_base = plots_dir / "global_speedup_by_workbench"
        SvgChartBuilder.save_and_convert("\n".join(svg), out_base)
        generated_files.append(out_base.with_suffix(".png"))

    print(f"[+] Generated {len(generated_files)} comparative chart suites (.svg, .pdf, .png) in: {plots_dir.relative_to(REPO_ROOT)}")
    return generated_files


# ==============================================================================
# 4. MARKDOWN REPORT GENERATOR
# ==============================================================================
def generate_markdown_report(summary_rows: List[Dict], report_path: Path, runs: int) -> None:
    by_test: Dict[str, List[Dict]] = defaultdict(list)
    for r in summary_rows:
        by_test[r["test_name"]].append(r)

    def find_max_agents_under_budget(test_name: str, engine_field: str, budget_ms: float) -> str:
        items = by_test.get(test_name, [])
        passed = [x["agent_count"] for x in items if x[engine_field] <= budget_ms]
        if not passed:
            return "< 1 agent"
        mx = max(passed)
        if mx == max(x["agent_count"] for x in items):
            return f">= {mx} agents"
        return f"~{mx} agents"

    lines = [
        "# MULTI-AGENT BENCHMARK REPORT: VESNAPRO (C++17) VS. JASON 3.3.0 (JAVA 21)",
        "",
        "## 1. Methodology & Experimental Configuration",
        f"- **Independent Repetitions per Data Point:** `{runs}` runs",
        f"- **Agent Scaling Progression ($N$):** `{sorted(list({r['agent_count'] for r in summary_rows}))}`",
        "- **Raw Dataset CSV:** [`benchmark_raw_runs.csv`](benchmark_raw_runs.csv)",
        "- **Aggregated Statistical CSV:** [`benchmark_summary_stats.csv`](benchmark_summary_stats.csv)",
        "- **Generated Charts Directory:** [`plots/`](plots/) (`.svg`, `.pdf`, `.png`)",
        "",
        "---",
        "",
        "## 2. Real-Time Frame Budget Capacity (`wb1_mixed_frame_tick`)",
        "",
        "| Target Real-Time Budget | Max Concurrent Agents in JASON 3.3.0 | Max Concurrent Agents in VESNAPRO C++17 |",
        "| :--- | :---: | :---: |",
        f"| **AI Subsystem Slice ($\\le 1.50\\,\\text{{ms}}$)** | **{find_max_agents_under_budget('wb1_mixed_frame_tick', 'jason_mean_ms', 1.5)}** | **{find_max_agents_under_budget('wb1_mixed_frame_tick', 'vesnapro_mean_ms', 1.5)}** |",
        f"| **120 FPS Frame Budget ($\\le 8.33\\,\\text{{ms}}$)** | **{find_max_agents_under_budget('wb1_mixed_frame_tick', 'jason_mean_ms', 8.333)}** | **{find_max_agents_under_budget('wb1_mixed_frame_tick', 'vesnapro_mean_ms', 8.333)}** |",
        f"| **60 FPS Frame Budget ($\\le 16.67\\,\\text{{ms}}$)** | **{find_max_agents_under_budget('wb1_mixed_frame_tick', 'jason_mean_ms', 16.667)}** | **{find_max_agents_under_budget('wb1_mixed_frame_tick', 'vesnapro_mean_ms', 16.667)}** |",
        "",
        "---",
        "",
        "## 3. Detailed Workbench Scaling Tables",
        "",
    ]

    for tname, label in TEST_LABELS.items():
        if tname not in by_test:
            continue
        lines.append(f"### {label} (`{tname}`)")
        if tname.startswith("wb2_"):
            lines.append("| Agents ($N$) | VESNAPRO Heap (MB) | JASON Heap (MB) | VESNAPRO KB/Ag | JASON KB/Ag | Memory Reduction | VESNAPRO Time (ms) | JASON Time (ms) |")
            lines.append("| ---: | ---: | ---: | ---: | ---: | :---: | ---: | ---: |")
            for r in by_test[tname]:
                lines.append(
                    f"| **{r['agent_count']}** | `{r['vesnapro_mem_mb']:.3f} MB` | `{r['jason_mem_mb']:.3f} MB` | "
                    f"`{r['vesnapro_mem_per_agent_kb']:.2f} KB` | `{r['jason_mem_per_agent_kb']:.2f} KB` | "
                    f"**{r['memory_reduction_x']:.1f}x lower** | `{r['vesnapro_mean_ms']:.3f} ms` | `{r['jason_mean_ms']:.3f} ms` |"
                )
        else:
            lines.append("| Agents ($N$) | VESNAPRO Mean $\\pm\\sigma$ (ms) | VESNAPRO p95 (ms) | JASON Mean $\\pm\\sigma$ (ms) | JASON p95 (ms) | VESNAPRO % 60FPS | JASON % 60FPS | C++ Speedup |")
            lines.append("| ---: | :---: | ---: | :---: | ---: | ---: | ---: | :---: |")
            for r in by_test[tname]:
                lines.append(
                    f"| **{r['agent_count']}** | `{r['vesnapro_mean_ms']:.4f} ± {r['vesnapro_std_ms']:.4f}` | `{r['vesnapro_p95_ms']:.4f}` | "
                    f"`{r['jason_mean_ms']:.4f} ± {r['jason_std_ms']:.4f}` | `{r['jason_p95_ms']:.4f}` | "
                    f"`{r['vesnapro_pct_60fps']:.2f}%` | `{r['jason_pct_60fps']:.2f}%` | **{r['speedup_mean_x']:.1f}x** |"
                )
        lines.append("")

    report_path.parent.mkdir(parents=True, exist_ok=True)
    with open(report_path, "w", encoding="utf-8") as f:
        f.write("\n".join(lines))
    print(f"[+] Markdown report saved to: {report_path.relative_to(REPO_ROOT)}")


# ==============================================================================
# 5. CLI ENTRY POINT
# ==============================================================================
def main():
    parser = argparse.ArgumentParser(
        description="Run multi-agent comparative benchmarks (VESNAPRO vs JASON), collect CSVs, and plot charts."
    )
    parser.add_argument(
        "--agents",
        type=str,
        default=",".join(str(x) for x in DEFAULT_AGENTS),
        help="Comma-separated list of agent counts N (default: 1,10,25,50,100,250,500,1000,2500,5000)",
    )
    parser.add_argument(
        "--runs",
        type=int,
        default=DEFAULT_RUNS,
        help="Number of repetitions per configuration (default: 10)",
    )
    parser.add_argument(
        "--workbenches",
        type=str,
        default=",".join(DEFAULT_WORKBENCHES),
        help="Comma-separated workbenches to execute: WB1,WB2,WB3,WB4,WB5",
    )
    parser.add_argument(
        "--skip-run",
        action="store_true",
        help="Skip executing C++/Java binaries and regenerate summary CSV + charts from existing raw CSV.",
    )
    args = parser.parse_args()

    agents = [int(x.strip()) for x in args.agents.split(",") if x.strip()]
    workbenches = [x.strip() for x in args.workbenches.split(",") if x.strip()]

    raw_csv_path = RESULTS_DIR / "benchmark_raw_runs.csv"
    summary_csv_path = RESULTS_DIR / "benchmark_summary_stats.csv"
    report_path = RESULTS_DIR / "BENCHMARK_COMPARISON_REPORT.md"

    print("=" * 78)
    print(" MULTI-AGENT COMPARATIVE BENCHMARK SUITE: VESNAPRO (C++17) VS JASON 3.3.0")
    print("=" * 78)

    if not args.skip_run:
        cpp_bin, java_bin_dir = compile_harnesses()
        raw_rows = execute_benchmarks(cpp_bin, java_bin_dir, agents, args.runs, workbenches)
        save_raw_csv(raw_rows, raw_csv_path)
    else:
        if not raw_csv_path.exists():
            print(f"[-] [ERROR] Raw CSV not found at {raw_csv_path}. Run without --skip-run first.")
            sys.exit(1)
        print(f"[*] Loading existing raw measurements from {raw_csv_path.relative_to(REPO_ROOT)}...")
        raw_rows = load_raw_csv(raw_csv_path)

    summary_rows = compute_summary_stats(raw_rows, summary_csv_path)
    generate_all_charts(summary_rows, PLOTS_DIR)
    generate_markdown_report(summary_rows, report_path, args.runs)

    print("\n" + "=" * 78)
    print(" >>> COMPARATIVE BENCHMARK PIPELINE COMPLETED SUCCESSFULLY! <<<")
    print("=" * 78)


if __name__ == "__main__":
    main()

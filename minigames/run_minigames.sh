#!/bin/bash
# ==============================================================================
# VESNAPRO BDI — Unified Minigames Suite & White-Box Debugger Launcher
# ==============================================================================
# Uso:
#   ./run_minigames.sh          -> Avvia il Menu Hub Unificato (MG1–MG6)
#   ./run_minigames.sh 1        -> Avvia direttamente MG1 (Gold Miners & Contract-Net)
#   ./run_minigames.sh 2        -> Avvia direttamente MG2 (Smart Warehouse & -!goal)
#   ./run_minigames.sh 3        -> Avvia direttamente MG3 (Maggiordomo Domestico SLD/NAF)
#   ./run_minigames.sh 4        -> Avvia direttamente MG4 (BDI Swarm Arena & Frame Budget)
#   ./run_minigames.sh 5        -> Avvia direttamente MG5 (BDI The Sims)
#   ./run_minigames.sh 6        -> Avvia direttamente MG6 (Cleaner & Smart Robot Demo C++)
#   ./run_minigames.sh --verify -> Esegue la verifica automatica C++17 + Godot Headless E2E
# ==============================================================================
set -e

DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"

if [ -f "$DIR/../tools/godot/Godot_v4.3-stable_linux.x86_64" ]; then
    GODOT_BIN="$DIR/../tools/godot/Godot_v4.3-stable_linux.x86_64"
elif command -v godot &> /dev/null; then
    GODOT_BIN="godot"
elif command -v godot4 &> /dev/null; then
    GODOT_BIN="godot4"
elif [ -f "/home/samshia/Scaricati/Godot_v4.7.1-stable_linux.x86_64/godot_4.7" ]; then
    GODOT_BIN="/home/samshia/Scaricati/Godot_v4.7.1-stable_linux.x86_64/godot_4.7"
else
    echo "[ERRORE] Eseguibile Godot 4 non trovato."
    exit 1
fi

if [ "$1" = "--verify" ]; then
    echo "=== 1. Verifica Nativa C++17 (bdi_core.hpp) ==="
    g++ -std=c++17 -O3 -pthread "$DIR/cpp_verification/verify_4_minigames.cpp" -o "$DIR/cpp_verification/verify_4_minigames"
    "$DIR/cpp_verification/verify_4_minigames"
    echo ""
    echo "=== 2. Verifica E2E Godot 4 Headless (MG1-MG4 + 24 Bottoni Causa-Effetto) ==="
    "$GODOT_BIN" --headless --path "$DIR" -s res://scripts/verify_e2e_minigames.gd
    exit 0
fi

SCENE="res://scenes/main_hub.tscn"
case "$1" in
    1) SCENE="res://scenes/minigame1_gold_miners.tscn"; shift ;;
    2) SCENE="res://scenes/minigame2_warehouse.tscn"; shift ;;
    3) SCENE="res://scenes/minigame3_domestic_butler.tscn"; shift ;;
    4) SCENE="res://scenes/minigame4_swarm_arena.tscn"; shift ;;
    5) SCENE="res://scenes/sims_main.tscn"; shift ;;
    6) SCENE="res://scenes/cleaner_demo.tscn"; shift ;;
esac

echo "=== Avvio Suite Unificata Minigiochi BDI VESNAPRO ($SCENE) ==="
"$GODOT_BIN" --path "$DIR" "$SCENE" "$@"


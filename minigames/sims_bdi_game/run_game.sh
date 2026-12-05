#!/bin/bash
# Script per avviare il gioco "BDI The Sims"
set -e

DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"

# Ricerca dell'eseguibile di Godot
if [ -f "$DIR/../tools/godot/Godot_v4.3-stable_linux.x86_64" ]; then
    GODOT_BIN="$DIR/../tools/godot/Godot_v4.3-stable_linux.x86_64"
elif command -v godot &> /dev/null; then
    GODOT_BIN="godot"
elif command -v godot4 &> /dev/null; then
    GODOT_BIN="godot4"
elif [ -f "/home/samshia/Scaricati/Godot_v4.7.1-stable_linux.x86_64/godot_4.7" ]; then
    GODOT_BIN="/home/samshia/Scaricati/Godot_v4.7.1-stable_linux.x86_64/godot_4.7"
elif [ -f "$HOME/Scaricati/godot" ]; then
    GODOT_BIN="$HOME/Scaricati/godot"
else
    # Cerca nel sistema
    GODOT_FOUND=$(find /home/samshia -maxdepth 4 -name "*godot*" -type f -executable 2>/dev/null | grep -E "godot_4|Godot_v4" | head -n 1 || true)
    if [ -n "$GODOT_FOUND" ]; then
        GODOT_BIN="$GODOT_FOUND"
    else
        echo "[INFO] Eseguibile Godot 4 non trovato nel PATH. Avvia Godot e apri il progetto in: $DIR"
        exit 0
    fi
fi

echo "=== Avvio di BDI The Sims (Autonomous Multi-Agent Life Sim) ==="
"$GODOT_BIN" --path "$DIR" "$@"

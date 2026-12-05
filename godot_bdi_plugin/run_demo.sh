#!/bin/bash
# Script automation for the start of the 2D Godot simulation
if [ -f "$(dirname "$0")/../tools/godot/Godot_v4.3-stable_linux.x86_64" ]; then
    GODOT_BIN="$(dirname "$0")/../tools/godot/Godot_v4.3-stable_linux.x86_64"
elif command -v godot &> /dev/null; then
    GODOT_BIN="godot"
elif command -v godot4 &> /dev/null; then
    GODOT_BIN="godot4"
elif [ -f "/home/samshia/Scaricati/Godot_v4.7.1-stable_linux.x86_64/godot_4.7" ]; then
    GODOT_BIN="/home/samshia/Scaricati/Godot_v4.7.1-stable_linux.x86_64/godot_4.7"
elif [ -f "$HOME/Scaricati/godot" ]; then
    GODOT_BIN="$HOME/Scaricati/godot"
else
    echo "[ERROR] Godot executable not found."
    exit 1
fi

echo "=== Starting the 2D Godot simulation (Multi-Agent BDI) ==="
"$GODOT_BIN" --path "$(dirname "$0")/demo" "$@"

#!/bin/bash
# Script per aprire l'Editor di Godot sul progetto demo
GODOT_BIN="/home/samshia/Scaricati/Godot_v4.7.1-stable_linux.x86_64/godot_4.7"

if [ ! -f "$GODOT_BIN" ]; then
    echo "[ERRORE] Eseguibile Godot non trovato in: $GODOT_BIN"
    exit 1
fi

echo "=== Apertura Editor di Godot per il progetto BDI ==="
"$GODOT_BIN" -e --path "$(dirname "$0")/demo" "$@"

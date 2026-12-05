#!/bin/bash
# Quick script to verify and synchronize copies of the transpiler and CPP_LIB
set -e

DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
python3 "$DIR/tools/sync_transpiler.py" "$@"

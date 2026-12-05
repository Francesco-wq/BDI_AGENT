#!/bin/bash
# Script automation for the build of the BDI plugin for Godot Engine
set -e

# Move to the plugin directory
cd "$(dirname "$0")"

echo "=== Starting build of the BDI plugin for Godot ==="

# Find scons executable
if [ -f "$HOME/.local/bin/scons" ]; then
    SCONS_BIN="$HOME/.local/bin/scons"
elif command -v scons &> /dev/null; then
    SCONS_BIN="scons"
else
    echo "[ERROR - 1] scons not found \n 
          [ERROR - 2] Please install scons and try again. 
          [ERROR - 3] For linux users you can install it using the command: 
          [ERROR - 4] sudo apt install scons"
    exit 1
fi

# Compile the shared C++ library with SCons
"$SCONS_BIN" platform=linux target=template_debug

echo "\n  === [SUCCESS] Build completed! === 
      \n  The shared library 'libbdi_agent.linux.template_debug.x86_64.so' 
  \n  is in demo/bin/"

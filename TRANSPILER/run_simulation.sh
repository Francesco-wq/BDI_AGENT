#!/bin/bash

# Verify that at least one .asl argument is provided
if [ "$#" -eq 0 ]; then
    echo "Usage: $0 <file1.asl> [file2.asl ...]"
    exit 1
fi

# Execute AgentSpeak -> C++ transpiler
python3 Transpiler.py "$@"
if [ $? -ne 0 ]; then
    echo "[ERROR] C++ code generation failed."
    exit 1
fi

OUTPUT_DIR="generated_cpp_file"
MAIN_FILE="$OUTPUT_DIR/main.cpp"
PLANS_FILE="$OUTPUT_DIR/generated_agent_plans.cpp"
EXEC_NAME="run_agent"

# Verify existence of generated files
if [ ! -f "$MAIN_FILE" ] || [ ! -f "$PLANS_FILE" ]; then
    echo "[ERROR] Files $MAIN_FILE or $PLANS_FILE do not exist."
    exit 1
fi

# Compile C++ standalone executable
echo "Compiling: g++ -std=c++17 $MAIN_FILE $PLANS_FILE -o $EXEC_NAME"
g++ -std=c++17 "$MAIN_FILE" "$PLANS_FILE" -o "$EXEC_NAME"

if [ $? -ne 0 ]; then
    echo "[ERROR] C++ compilation failed with g++."
    exit 1
fi

echo "[SUCCESS] Build completed successfully. Executable: ./$EXEC_NAME"
echo ""

# Run generated executable
./"$EXEC_NAME"


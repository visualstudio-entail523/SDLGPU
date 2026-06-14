#!/bin/bash
set -e # Exit immediately if a command fails

# 1. Resolve paths relative to the script's actual location, not where you run it from
SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"

SHADERCROSS="$SCRIPT_DIR/SDL3_shadercross-3.0.0-linux-x64/bin/shadercross"
SHADER_DIR="$SCRIPT_DIR/assets/shaders"

if [ ! -x "$SHADERCROSS" ]; then
    echo "Error: shadercross not found or not executable at $SHADERCROSS"
    exit 1
fi

# 2. Change directory to the shader folder
cd "$SHADER_DIR" || exit 1

for shader in *.vert.hlsl *.frag.hlsl; do
    [ -f "$shader" ] || continue

    base="${shader%.hlsl}"

    echo "Compiling $shader..."
    
    # 3. Execute the commands directly (removed 'echo' and invalid bash assignments)
    "$SHADERCROSS" "$shader" -o "${base}.spv"
    "$SHADERCROSS" "$shader" -o "${base}.dxil"
    "$SHADERCROSS" "$shader" -o "${base}.msl"
    
    echo "  -> Generated ${base}.spv, ${base}.dxil, ${base}.msl"
done

echo "Done."
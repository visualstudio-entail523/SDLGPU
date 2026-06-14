#!/bin/bash

SHADERCROSS="./SDL3_shadercross-3.0.0-linux-x64/bin/shadercross"
SHADER_DIR="./assets/shaders"

cd "$SHADER_DIR" || exit 1

for shader in *.vert.hlsl *.frag.hlsl; do
    [ -f "$shader" ] || continue

    base="${shader%.hlsl}"

    echo "Compiling $shader..."

    "$SHADERCROSS" "$shader" -o "${base}.spv"
    "$SHADERCROSS" "$shader" -o "${base}.dxil"
    "$SHADERCROSS" "$shader" -o "${base}.msl"
done

echo "Done."
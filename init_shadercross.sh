#!/bin/sh

BASE_DIR="vendored"

# Check if git is installed
if ! command -v git >/dev/null 2>&1; then
    echo "Error: Git is not installed or not found in PATH." >&2
    exit 1
fi

# Create base directory if it doesn't exist
mkdir -p "$BASE_DIR"
cd "$BASE_DIR" || exit 1

# Function to clone or update a repository
clone_or_update() {
    REPO_NAME=$1
    REPO_URL=$2
    BRANCH=$3
    DEPTH=$4

    if [ -d "$REPO_NAME" ]; then
        echo "Updating $REPO_NAME..."
        (cd "$REPO_NAME" && git pull && git submodule update --init --recursive)
    else
        echo "Cloning $REPO_NAME..."
        if [ "$DEPTH" = "1" ]; then
            git clone --depth 1 --recurse-submodules --shallow-submodules -b "$BRANCH" "$REPO_URL" "$REPO_NAME"
        else
            git clone --recurse-submodules -b "$BRANCH" "$REPO_URL" "$REPO_NAME"
        fi
    fi
}

# Process repositories
clone_or_update "SDL_shadercross" "https://github.com/libsdl-org/SDL_shadercross.git" "main" "1"

echo "Library setup complete!"
#!/bin/bash
# Quick build script for Fractal Explorer on macOS

set -e

SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
cd "$SCRIPT_DIR"

echo "🎨 Fractal Explorer - macOS Build Script"
echo "=========================================="

# Check for dependencies
if ! command -v brew &> /dev/null; then
    echo "❌ Homebrew not found. Installing..."
    /bin/bash -c "$(curl -fsSL https://raw.githubusercontent.com/Homebrew/install/HEAD/install.sh)"
fi

echo "✓ Homebrew found"

# Install SDL2 if needed
if ! brew ls --versions sdl2 > /dev/null; then
    echo "📦 Installing SDL2..."
    brew install sdl2
else
    echo "✓ SDL2 already installed"
fi

# Install CMake if needed
if ! brew ls --versions cmake > /dev/null; then
    echo "📦 Installing CMake..."
    brew install cmake
else
    echo "✓ CMake already installed"
fi

# Create build directory
if [ ! -d "build" ]; then
    echo "📁 Creating build directory..."
    mkdir build
fi

cd build

# Configure with CMake
echo "🔨 Configuring build..."
cmake .. -DCMAKE_BUILD_TYPE=Release

# Build
echo "🚀 Building..."
make -j4

echo ""
echo "✅ Build complete!"
echo ""
echo "To run:"
echo "  ./FractalExplorer"
echo ""

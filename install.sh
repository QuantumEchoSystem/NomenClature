#!/usr/bin/env bash
# NomenClature installation script

set -e

PREFIX="${PREFIX:-/usr/local}"
INSTALL_DIR="$PREFIX/bin"
MAN_DIR="$PREFIX/share/man/man1"

echo "Installing NomenClature to $PREFIX"

# Check if make is available
if ! command -v make &> /dev/null; then
    echo "Error: make not found. Please install build tools first."
    exit 1
fi

# Build
echo "Building..."
make clean || true
make -j$(nproc 2>/dev/null || sysctl -n hw.ncpu 2>/dev/null || echo 2)

# Test
echo "Running tests..."
make test

# Install binary
echo "Installing binary to $INSTALL_DIR..."
mkdir -p "$INSTALL_DIR"
cp nomenclature "$INSTALL_DIR/"
chmod +x "$INSTALL_DIR/nomenclature"

# Install man page (if available)
if [ -f "docs/nomenclature.1" ]; then
    echo "Installing man page to $MAN_DIR..."
    mkdir -p "$MAN_DIR"
    cp docs/nomenclature.1 "$MAN_DIR/"
fi

echo ""
echo "✓ Installation complete!"
echo ""
echo "Usage: nomenclature [OPTIONS] FILE|DIR"
echo "Try:   nomenclature --help"

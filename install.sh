#!/usr/bin/env bash
# NomenClature installation script

set -euo pipefail

PREFIX="${PREFIX:-/usr/local}"
INSTALL_DIR="$PREFIX/bin"
MAN_DIR="$PREFIX/share/man/man1"

SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
cd "$SCRIPT_DIR"

echo "Installing NomenClature to $PREFIX"

# Build
echo "Building..."
make clean || true
make -j"$(nproc 2>/dev/null || sysctl -n hw.ncpu 2>/dev/null || echo 2)"

# Install binary
echo "Installing binary to $INSTALL_DIR..."
mkdir -p "$INSTALL_DIR"
cp build/bin/nomenclature "$INSTALL_DIR/"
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

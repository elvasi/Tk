#!/bin/sh
# Build Tk with Tk only, no C compiler.
# Uses the shipped Tk binary in release/ to compile compiler/driver.tk.
set -e
cd "$(dirname "$0")/.."
mkdir -p build
if [ -f release/tk-linux ]; then TK=release/tk-linux; chmod +x "$TK";
elif [ -f release/tk-windows.exe ]; then TK=release/tk-windows.exe;
else echo "no release Tk binary found"; exit 1; fi
"$TK" build compiler/driver.tk build/tk
chmod +x build/tk 2>/dev/null || true
./build/tk --version
echo "Tk built by Tk, no C used."

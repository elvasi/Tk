#!/usr/bin/env bash
set -euo pipefail

ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
cd "$ROOT"

if [[ "${MSYSTEM:-}" != "UCRT64" ]]; then
  echo "Tk Windows build requires the MSYS2 UCRT64 shell." >&2
  echo "Open 'MSYS2 UCRT64' from the Start menu, then run: bash tools/windows-ucrt64.sh" >&2
  exit 2
fi

for tool in gcc cc make; do
  if ! command -v "$tool" >/dev/null 2>&1; then
    echo "Missing tool: $tool" >&2
    echo "Install in UCRT64 with: pacman -S --needed mingw-w64-ucrt-x86_64-gcc make" >&2
    exit 2
  fi
done

mkdir -p build dist
make clean
make CC=gcc

VERSION="$(./build/tk.exe run project/status.tks | awk '$1=="VERSION"{print $2}')"
if [[ -z "$VERSION" ]]; then
  echo "Unable to determine Tk version from project/status.tks" >&2
  exit 2
fi

printf 'Tk Windows toolchain: '
gcc --version | head -n 1
printf 'MSYSTEM: %s\n' "$MSYSTEM"
printf 'Tk version: %s\n' "$VERSION"

make test CC=gcc
make test-native CC=gcc
./build/tk.exe --version
./build/tk.exe run compiler/selfhost_lexer.tk

PACKAGE="dist/Tk-v${VERSION}-windows-ucrt64"
rm -rf "$PACKAGE" "dist/Tk-v${VERSION}-windows-ucrt64.zip"
mkdir -p "$PACKAGE/build"
cp build/tk.exe "$PACKAGE/build/tk.exe"
cp -R src compiler stdlib examples tests project docs bench spec vocab "$PACKAGE/"
cp README.md Makefile "$PACKAGE/"
cat > "$PACKAGE/RUN-WINDOWS.txt" <<'INFO'
Tk Windows UCRT64 development build

Open an MSYS2 UCRT64 terminal in this directory.
Run the bootstrap compiler:
  ./build/tk.exe --version
  ./build/tk.exe check examples/hello.tk
  ./build/tk.exe run examples/hello.tk

Build a native program (requires UCRT64 GCC on PATH):
  ./build/tk.exe build examples/hello.tk -o build/hello.tke

Run a generated .tke from PowerShell using:
  powershell -ExecutionPolicy Bypass -File tools/run-tke.ps1 build/hello.tke

This release still uses the C bootstrap and GCC for generated native programs.
It is not yet a standalone Tk self-hosted compiler.
INFO
mkdir -p "$PACKAGE/tools"
cp tools/run-tke.ps1 tools/tk.ps1 "$PACKAGE/tools/"

if command -v zip >/dev/null 2>&1; then
  (cd dist && zip -qr "Tk-v${VERSION}-windows-ucrt64.zip" "Tk-v${VERSION}-windows-ucrt64")
  echo "Windows package: dist/Tk-v${VERSION}-windows-ucrt64.zip"
else
  echo "zip not installed; runnable package directory created at $PACKAGE"
fi

echo "Tk Windows UCRT64 build and regression suite: PASS"

